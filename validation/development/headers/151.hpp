#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <optional>
#include <chrono>

namespace AuthService { class AuthUserProfile; }
namespace TemplateService { class TemplateCatalog; class TemplateDefinition; }
namespace UploadValidationService { class UploadValidationResult; class CsvUploadSession; }
namespace ChartGenerationService { class ChartGenerationJob; class ChartArtifactBundle; }
namespace StorageDashboardService { class StoredChartRecord; class ChartPreview; class DashboardViewModel; }
namespace QuotaBillingService { class QuotaAccount; class PaymentReceipt; class QuotaPurchaseOrder; }

// ===================== AuthService =====================
namespace AuthService {

enum class AuthProvider : uint8_t { Google = 0 };

class AuthToken {
public:
    std::string accessToken;
    std::string idToken;
    std::chrono::system_clock::time_point expiresAt;
};

class AuthUserProfile {
public:
    std::string userId;
    std::string name;
    std::string email;
    std::string profilePictureUrl;
    std::chrono::system_clock::time_point accountCreatedAt;
    std::chrono::system_clock::time_point lastLoginAt;
};

class GoogleOAuthClient {
public:
    AuthToken exchangeAuthCodeForToken(const std::string& authCode, const std::string& redirectUri) const;
    AuthUserProfile fetchUserProfile(const AuthToken& token) const;
};

class AuthSession {
public:
    std::string sessionId;
    std::string userId;
    std::chrono::system_clock::time_point createdAt;
    std::chrono::system_clock::time_point lastSeenAt;
    bool isActive;
};

class AuthSessionStore {
public:
    virtual ~AuthSessionStore() = default;
    virtual void save(const AuthSession& session) = 0;
    virtual std::optional<AuthSession> findBySessionId(const std::string& sessionId) const = 0;
    virtual void revoke(const std::string& sessionId) = 0;
};

class AuthUserRepository {
public:
    virtual ~AuthUserRepository() = default;
    virtual std::optional<AuthUserProfile> findByUserId(const std::string& userId) const = 0;
    virtual std::optional<AuthUserProfile> findByEmail(const std::string& email) const = 0;
    virtual AuthUserProfile upsertFromProvider(const AuthUserProfile& providerProfile) = 0;
    virtual void updateLastLogin(const std::string& userId, std::chrono::system_clock::time_point ts) = 0;
};

class AuthServiceFacade {
public:
    AuthServiceFacade(GoogleOAuthClient* googleClient,
                      AuthUserRepository* userRepo,
                      AuthSessionStore* sessionStore);

    AuthSession loginWithGoogleAuthCode(const std::string& authCode, const std::string& redirectUri);
    std::optional<AuthUserProfile> getProfileBySession(const std::string& sessionId) const;
    void logout(const std::string& sessionId);

private:
    GoogleOAuthClient* m_googleClient;
    AuthUserRepository* m_userRepo;
    AuthSessionStore* m_sessionStore;
};

class AuthApiController {
public:
    explicit AuthApiController(AuthServiceFacade* authFacade);

    AuthSession postGoogleLogin(const std::string& authCode, const std::string& redirectUri);
    void postLogout(const std::string& sessionId);
    std::optional<AuthUserProfile> getMe(const std::string& sessionId) const;

private:
    AuthServiceFacade* m_authFacade;
};

} // namespace AuthService

// ===================== TemplateService =====================
namespace TemplateService {

enum class ChartType : uint8_t {
    BasicLine = 0,
    LineWithAnnotations = 1,
    BasicColumn = 2
};

enum class CsvDataType : uint8_t {
    String = 0,
    Integer = 1,
    Decimal = 2,
    Date = 3,
    DateTime = 4,
    Boolean = 5
};

class TemplateColumnSpec {
public:
    std::string name;
    CsvDataType type;
    bool mandatory;
};

class TemplateDefinition {
public:
    std::string templateId;
    ChartType chartType;
    std::string displayName;
    std::vector<TemplateColumnSpec> columns;

    std::string toCsvHeaderLine() const;
};

class TemplateCatalog {
public:
    TemplateCatalog();

    std::vector<TemplateDefinition> listSupportedTemplates() const;
    std::optional<TemplateDefinition> getTemplateByChartType(ChartType type) const;
    std::optional<TemplateDefinition> getTemplateById(const std::string& templateId) const;

private:
    std::vector<TemplateDefinition> m_templates;
};

class TemplateFileRenderer {
public:
    std::string renderCsvTemplate(const TemplateDefinition& def) const;
};

class TemplateApiController {
public:
    TemplateApiController(TemplateCatalog* catalog, TemplateFileRenderer* renderer);

    std::vector<TemplateDefinition> getTemplates() const;
    std::optional<std::string> downloadTemplateCsv(ChartType type) const;

private:
    TemplateCatalog* m_catalog;
    TemplateFileRenderer* m_renderer;
};

} // namespace TemplateService

// ===================== UploadValidationService =====================
namespace UploadValidationService {

enum class ValidationSeverity : uint8_t { Info = 0, Warning = 1, Error = 2 };

class ValidationIssue {
public:
    ValidationSeverity severity;
    std::string message;
    std::optional<size_t> rowIndex;
    std::optional<size_t> columnIndex;
    std::optional<std::string> columnName;
};

class UploadValidationResult {
public:
    bool valid;
    std::vector<ValidationIssue> issues;
};

class CsvFileMetadata {
public:
    std::string originalFileName;
    std::string contentType;
    size_t sizeBytes;
};

class CsvUploadSession {
public:
    std::string uploadId;
    std::string userId;
    std::string templateId;
    CsvFileMetadata metadata;
    std::chrono::system_clock::time_point createdAt;
};

class CsvParser {
public:
    std::vector<std::vector<std::string>> parse(const std::string& csvContent) const;
};

class CsvSchemaValidator {
public:
    UploadValidationResult validateAgainstTemplate(
        const std::vector<std::vector<std::string>>& table,
        const TemplateService::TemplateDefinition& templateDef) const;
};

class UploadRepository {
public:
    virtual ~UploadRepository() = default;
    virtual void saveSession(const CsvUploadSession& session) = 0;
    virtual std::optional<CsvUploadSession> findSession(const std::string& uploadId) const = 0;
    virtual void saveRawCsv(const std::string& uploadId, const std::string& csvContent) = 0;
    virtual std::optional<std::string> loadRawCsv(const std::string& uploadId) const = 0;
    virtual void deleteUpload(const std::string& uploadId) = 0;
};

class UploadValidationOrchestrator {
public:
    UploadValidationOrchestrator(TemplateService::TemplateCatalog* templateCatalog,
                                 UploadRepository* uploadRepo,
                                 CsvParser* parser,
                                 CsvSchemaValidator* validator);

    CsvUploadSession createUploadSession(const std::string& userId,
                                         const std::string& templateId,
                                         const CsvFileMetadata& metadata);

    UploadValidationResult uploadAndValidateCsv(const std::string& uploadId,
                                                const std::string& csvContent);

    std::optional<std::vector<std::vector<std::string>>> getParsedTableIfValid(const std::string& uploadId) const;

private:
    TemplateService::TemplateCatalog* m_templateCatalog;
    UploadRepository* m_uploadRepo;
    CsvParser* m_parser;
    CsvSchemaValidator* m_validator;
};

class UploadApiController {
public:
    explicit UploadApiController(UploadValidationOrchestrator* orchestrator);

    CsvUploadSession postCreateUploadSession(const std::string& userId,
                                             const std::string& templateId,
                                             const CsvFileMetadata& metadata);

    UploadValidationResult postUploadCsv(const std::string& uploadId, const std::string& csvContent);

private:
    UploadValidationOrchestrator* m_orchestrator;
};

} // namespace UploadValidationService

// ===================== ChartGenerationService =====================
namespace ChartGenerationService {

enum class ArtifactFormat : uint8_t { PDF = 0, PNG = 1, SVG = 2, HTML = 3 };

class ChartDataPoint {
public:
    std::string x;
    double y;
    std::optional<std::string> annotation;
};

class ChartDataset {
public:
    std::string seriesName;
    std::vector<ChartDataPoint> points;
};

class ChartSpec {
public:
    std::string title;
    TemplateService::ChartType chartType;
    std::vector<ChartDataset> datasets;
};

class HighchartsOptionsBuilder {
public:
    std::string buildOptionsJson(const ChartSpec& spec) const;
};

class HighchartsRendererClient {
public:
    std::string renderToSvg(const std::string& highchartsOptionsJson) const;
    std::string renderToPngBase64(const std::string& highchartsOptionsJson) const;
    std::string renderToPdfBase64(const std::string& highchartsOptionsJson) const;
    std::string renderToHtml(const std::string& highchartsOptionsJson) const;
};

class ChartArtifact {
public:
    ArtifactFormat format;
    std::string contentType;
    std::vector<uint8_t> bytes;
};

class ChartArtifactBundle {
public:
    std::string bundleId;
    std::vector<ChartArtifact> artifacts;
};

class ChartGenerationJob {
public:
    std::string jobId;
    std::string userId;
    std::string uploadId;
    std::string templateId;
    std::chrono::system_clock::time_point createdAt;
};

class ChartDataMapper {
public:
    ChartSpec mapFromValidatedTable(const std::vector<std::vector<std::string>>& table,
                                    const TemplateService::TemplateDefinition& templateDef) const;
};

class ChartGenerationRepository {
public:
    virtual ~ChartGenerationRepository() = default;
    virtual void saveJob(const ChartGenerationJob& job) = 0;
    virtual std::optional<ChartGenerationJob> findJob(const std::string& jobId) const = 0;
};

class ChartGenerationFacade {
public:
    ChartGenerationFacade(TemplateService::TemplateCatalog* templateCatalog,
                          UploadValidationService::UploadRepository* uploadRepo,
                          HighchartsOptionsBuilder* optionsBuilder,
                          HighchartsRendererClient* rendererClient,
                          ChartDataMapper* mapper,
                          ChartGenerationRepository* jobRepo);

    ChartGenerationJob createJob(const std::string& userId,
                                 const std::string& uploadId,
                                 const std::string& templateId);

    ChartArtifactBundle generateAllArtifacts(const std::string& jobId);

private:
    TemplateService::TemplateCatalog* m_templateCatalog;
    UploadValidationService::UploadRepository* m_uploadRepo;
    HighchartsOptionsBuilder* m_optionsBuilder;
    HighchartsRendererClient* m_rendererClient;
    ChartDataMapper* m_mapper;
    ChartGenerationRepository* m_jobRepo;
};

class ChartGenerationApiController {
public:
    explicit ChartGenerationApiController(ChartGenerationFacade* facade);

    ChartGenerationJob postCreateJob(const std::string& userId,
                                     const std::string& uploadId,
                                     const std::string& templateId);

    ChartArtifactBundle postGenerateArtifacts(const std::string& jobId);

private:
    ChartGenerationFacade* m_facade;
};

} // namespace ChartGenerationService

// ===================== StorageDashboardService =====================
namespace StorageDashboardService {

enum class StoredChartStatus : uint8_t { Ready = 0, Deleted = 1 };

class ChartPreview {
public:
    std::string chartId;
    std::string title;
    TemplateService::ChartType chartType;
    std::string previewPngUrl;
    std::chrono::system_clock::time_point createdAt;
};

class StoredChartRecord {
public:
    std::string chartId;
    std::string userId;
    std::string title;
    TemplateService::ChartType chartType;
    std::string templateId;
    std::string uploadId;
    std::string artifactBundleId;
    StoredChartStatus status;
    std::chrono::system_clock::time_point createdAt;
};

class ArtifactLocator {
public:
    std::string pdfUrl;
    std::string pngUrl;
    std::string svgUrl;
    std::string htmlUrl;
};

class DashboardViewModel {
public:
    std::string userId;
    std::vector<ChartPreview> history;
};

class ChartStorageRepository {
public:
    virtual ~ChartStorageRepository() = default;
    virtual void saveChartRecord(const StoredChartRecord& record) = 0;
    virtual std::optional<StoredChartRecord> findByChartId(const std::string& chartId) const = 0;
    virtual std::vector<StoredChartRecord> listByUserId(const std::string& userId, size_t limit, size_t offset) const = 0;
    virtual void markDeleted(const std::string& chartId) = 0;
};

class ArtifactStorageGateway {
public:
    virtual ~ArtifactStorageGateway() = default;
    virtual std::string storeArtifactBundle(const ChartGenerationService::ChartArtifactBundle& bundle) = 0;
    virtual std::optional<ArtifactLocator> resolveArtifactUrls(const std::string& artifactBundleId) const = 0;
    virtual void deleteArtifactBundle(const std::string& artifactBundleId) = 0;
};

class DashboardAssembler {
public:
    DashboardViewModel buildDashboard(const std::string& userId,
                                      const std::vector<StoredChartRecord>& records,
                                      const std::map<std::string, ArtifactLocator>& locatorsByBundleId) const;
};

class ChartLifecycleManager {
public:
    ChartLifecycleManager(ChartStorageRepository* chartRepo,
                          ArtifactStorageGateway* artifactGateway);

    StoredChartRecord persistGeneratedChart(const std::string& userId,
                                            const std::string& title,
                                            TemplateService::ChartType chartType,
                                            const std::string& templateId,
                                            const std::string& uploadId,
                                            const ChartGenerationService::ChartArtifactBundle& bundle);

    std::optional<ArtifactLocator> getDownloadLinks(const std::string& chartId) const;
    void deleteChart(const std::string& chartId);

private:
    ChartStorageRepository* m_chartRepo;
    ArtifactStorageGateway* m_artifactGateway;
};

class DashboardQueryService {
public:
    DashboardQueryService(ChartStorageRepository* chartRepo,
                          ArtifactStorageGateway* artifactGateway,
                          DashboardAssembler* assembler);

    DashboardViewModel getDashboard(const std::string& userId, size_t limit, size_t offset) const;

private:
    ChartStorageRepository* m_chartRepo;
    ArtifactStorageGateway* m_artifactGateway;
    DashboardAssembler* m_assembler;
};

class StorageDashboardApiController {
public:
    StorageDashboardApiController(ChartLifecycleManager* lifecycle,
                                  DashboardQueryService* dashboardQuery);

    DashboardViewModel getDashboard(const std::string& userId, size_t limit, size_t offset) const;
    std::optional<ArtifactLocator> getChartDownloads(const std::string& chartId) const;
    void deleteChart(const std::string& chartId);

private:
    ChartLifecycleManager* m_lifecycle;
    DashboardQueryService* m_dashboardQuery;
};

} // namespace StorageDashboardService

// ===================== QuotaBillingService =====================
namespace QuotaBillingService {

enum class PaymentStatus : uint8_t { Pending = 0, Authorized = 1, Captured = 2, Failed = 3, Refunded = 4 };

class QuotaAccount {
public:
    std::string userId;
    int64_t remainingQuota;
    std::chrono::system_clock::time_point createdAt;
    std::chrono::system_clock::time_point updatedAt;
};

class QuotaTransaction {
public:
    std::string transactionId;
    std::string userId;
    int64_t delta;
    std::string reason;
    std::chrono::system_clock::time_point createdAt;
};

class QuotaPurchaseOrder {
public:
    std::string orderId;
    std::string userId;
    int64_t quotaUnits;
    int64_t amountCents;
    std::string currency;
    PaymentStatus status;
    std::chrono::system_clock::time_point createdAt;
};

class PaymentReceipt {
public:
    std::string receiptId;
    std::string orderId;
    PaymentStatus status;
    std::string gatewayReference;
    std::chrono::system_clock::time_point createdAt;
};

class QuotaRepository {
public:
    virtual ~QuotaRepository() = default;
    virtual std::optional<QuotaAccount> findAccount(const std::string& userId) const = 0;
    virtual QuotaAccount createIfMissing(const std::string& userId) = 0;
    virtual void updateRemaining(const std::string& userId, int64_t newRemaining) = 0;
    virtual void appendTransaction(const QuotaTransaction& tx) = 0;
};

class OrderRepository {
public:
    virtual ~OrderRepository() = default;
    virtual void saveOrder(const QuotaPurchaseOrder& order) = 0;
    virtual std::optional<QuotaPurchaseOrder> findOrder(const std::string& orderId) const = 0;
    virtual void updateOrderStatus(const std::string& orderId, PaymentStatus status) = 0;
    virtual void saveReceipt(const PaymentReceipt& receipt) = 0;
};

class PaymentGatewayClient {
public:
    virtual ~PaymentGatewayClient() = default;
    virtual std::string createCheckoutSession(const QuotaPurchaseOrder& order) = 0;
    virtual PaymentReceipt capturePayment(const std::string& gatewaySessionId) = 0;
};

class QuotaPolicy {
public:
    int64_t chartCreationCostUnits() const;
};

class QuotaServiceFacade {
public:
    QuotaServiceFacade(QuotaRepository* quotaRepo,
                       OrderRepository* orderRepo,
                       PaymentGatewayClient* paymentGateway,
                       QuotaPolicy* policy);

    QuotaAccount ensureAccount(const std::string& userId);
    bool canCreateChart(const std::string& userId) const;
    void chargeForChartCreation(const std::string& userId, const std::string& chartId);

    QuotaPurchaseOrder createPurchaseOrder(const std::string& userId,
                                           int64_t quotaUnits,
                                           int64_t amountCents,
                                           const std::string& currency);

    std::string startCheckout(const std::string& orderId);
    PaymentReceipt confirmPaymentAndCreditQuota(const std::string& orderId, const std::string& gatewaySessionId);

private:
    QuotaRepository* m_quotaRepo;
    OrderRepository* m_orderRepo;
    PaymentGatewayClient* m_paymentGateway;
    QuotaPolicy* m_policy;
};

class QuotaBillingApiController {
public:
    explicit QuotaBillingApiController(QuotaServiceFacade* facade);

    QuotaAccount getQuota(const std::string& userId);
    void postChargeChartCreation(const std::string& userId, const std::string& chartId);

    QuotaPurchaseOrder postCreateOrder(const std::string& userId,
                                       int64_t quotaUnits,
                                       int64_t amountCents,
                                       const std::string& currency);

    std::string postStartCheckout(const std::string& orderId);
    PaymentReceipt postConfirmPayment(const std::string& orderId, const std::string& gatewaySessionId);

private:
    QuotaServiceFacade* m_facade;
};

} // namespace QuotaBillingService