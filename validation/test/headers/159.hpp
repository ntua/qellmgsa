#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <optional>
#include <chrono>

namespace AuthService {
class UserIdentity;
class GoogleOAuthClient;
class AuthToken;
class AuthSession;
class AuthController;
class AuthServiceFacade;
class AuthRepository;
class AuthAuditLogger;
}

namespace UserService {
class UserProfile;
class UserQuotaWallet;
class UserProfileController;
class UserProfileServiceFacade;
class UserRepository;
class QuotaPolicy;
class UserEventPublisher;
}

namespace TemplateService {
class ChartTemplate;
class TemplateCatalog;
class TemplateController;
class TemplateServiceFacade;
class TemplateRepository;
class TemplateVersion;
}

namespace CsvValidationService {
class CsvFile;
class CsvSchema;
class CsvValidator;
class CsvValidationResult;
class CsvValidationController;
class CsvValidationServiceFacade;
class CsvParsingEngine;
class CsvTypeCoercionRules;
}

namespace ChartGenerationService {
class ChartRequest;
class ChartOptions;
class HighchartsRenderer;
class ChartArtifact;
class ChartGenerationController;
class ChartGenerationServiceFacade;
class ChartJob;
class ChartJobQueue;
class ChartJobScheduler;
}

namespace StorageService {
class StoredChart;
class ChartStorageController;
class ChartStorageServiceFacade;
class ObjectStorageClient;
class StorageRepository;
class FileLocator;
class ContentHasher;
}

namespace DashboardService {
class DashboardController;
class DashboardServiceFacade;
class ChartHistoryItem;
class ChartPreview;
class DashboardQueryRepository;
class Pagination;
}

namespace BillingService {
class QuotaPurchaseOrder;
class PaymentGatewayClient;
class BillingController;
class BillingServiceFacade;
class QuotaLedger;
class QuotaCharge;
class BillingRepository;
class Invoice;
}

namespace AuthService {

class UserIdentity final {
public:
    std::string googleSubjectId;
    std::string email;
    std::string displayName;
    std::string profilePictureUrl;
};

class AuthToken final {
public:
    std::string accessToken;
    std::string refreshToken;
    std::chrono::system_clock::time_point expiresAt;
};

class AuthSession final {
public:
    std::string sessionId;
    UserIdentity identity;
    AuthToken token;
    std::chrono::system_clock::time_point createdAt;
    std::chrono::system_clock::time_point lastSeenAt;
};

class GoogleOAuthClient final {
public:
    AuthToken exchangeAuthCodeForToken(const std::string& authCode, const std::string& redirectUri) const;
    UserIdentity fetchUserIdentity(const AuthToken& token) const;
    bool revokeToken(const AuthToken& token) const;
};

class AuthRepository final {
public:
    void upsertSession(const AuthSession& session);
    std::optional<AuthSession> findSessionById(const std::string& sessionId) const;
    void deleteSession(const std::string& sessionId);
};

class AuthAuditLogger final {
public:
    void logLogin(const UserIdentity& identity, const std::chrono::system_clock::time_point& at);
    void logLogout(const std::string& sessionId, const std::chrono::system_clock::time_point& at);
    void logAuthFailure(const std::string& reason, const std::chrono::system_clock::time_point& at);
};

class AuthServiceFacade final {
public:
    AuthServiceFacade(GoogleOAuthClient* oauthClient,
                      AuthRepository* repository,
                      AuthAuditLogger* auditLogger);

    AuthSession authenticateWithGoogleAuthCode(const std::string& authCode, const std::string& redirectUri);
    std::optional<AuthSession> validateSession(const std::string& sessionId) const;
    void logout(const std::string& sessionId);

private:
    GoogleOAuthClient* oauthClient_;
    AuthRepository* repository_;
    AuthAuditLogger* auditLogger_;
};

class AuthController final {
public:
    explicit AuthController(AuthServiceFacade* facade);

    AuthSession loginWithGoogle(const std::string& authCode, const std::string& redirectUri);
    std::optional<AuthSession> getSession(const std::string& sessionId) const;
    void logout(const std::string& sessionId);

private:
    AuthServiceFacade* facade_;
};

} // namespace AuthService

namespace UserService {

class UserQuotaWallet final {
public:
    std::int64_t remainingQuota = 0;

    bool canConsume(std::int64_t amount) const;
    void consume(std::int64_t amount);
    void add(std::int64_t amount);
};

class UserProfile final {
public:
    std::string userId;
    std::string email;
    std::string name;
    std::string profilePictureUrl;

    UserQuotaWallet quotaWallet;

    std::chrono::system_clock::time_point createdAt;
    std::chrono::system_clock::time_point lastLoginAt;
};

class QuotaPolicy final {
public:
    std::int64_t chartCreationCost(const std::string& chartType) const;
};

class UserRepository final {
public:
    void upsertProfile(const UserProfile& profile);
    std::optional<UserProfile> findByUserId(const std::string& userId) const;
    std::optional<UserProfile> findByEmail(const std::string& email) const;
    void updateLastLogin(const std::string& userId, const std::chrono::system_clock::time_point& at);
    void updateQuota(const std::string& userId, const UserQuotaWallet& wallet);
};

class UserEventPublisher final {
public:
    void publishUserLoggedIn(const std::string& userId, const std::chrono::system_clock::time_point& at);
    void publishQuotaChanged(const std::string& userId, std::int64_t newRemainingQuota, const std::chrono::system_clock::time_point& at);
};

class UserProfileServiceFacade final {
public:
    UserProfileServiceFacade(UserRepository* repository,
                             QuotaPolicy* quotaPolicy,
                             UserEventPublisher* publisher);

    UserProfile ensureProfileFromGoogleIdentity(const std::string& userId,
                                               const std::string& email,
                                               const std::string& name,
                                               const std::string& profilePictureUrl,
                                               const std::chrono::system_clock::time_point& loginAt);

    std::optional<UserProfile> getProfile(const std::string& userId) const;

    bool chargeQuotaForChartCreation(const std::string& userId, const std::string& chartType);
    void addQuota(const std::string& userId, std::int64_t amount);

private:
    UserRepository* repository_;
    QuotaPolicy* quotaPolicy_;
    UserEventPublisher* publisher_;
};

class UserProfileController final {
public:
    explicit UserProfileController(UserProfileServiceFacade* facade);

    std::optional<UserProfile> getMyProfile(const std::string& userId) const;
    bool chargeForChartCreation(const std::string& userId, const std::string& chartType);
    void addQuotaToUser(const std::string& userId, std::int64_t amount);

private:
    UserProfileServiceFacade* facade_;
};

} // namespace UserService

namespace TemplateService {

enum class ChartType : std::uint8_t {
    BasicLine = 0,
    LineWithAnnotations = 1,
    BasicColumn = 2
};

class TemplateVersion final {
public:
    std::string versionId;
    std::chrono::system_clock::time_point createdAt;
};

class ChartTemplate final {
public:
    std::string templateId;
    ChartType chartType;
    TemplateVersion version;

    std::string csvTemplateContent;
    std::string schemaId;
};

class TemplateRepository final {
public:
    void upsertTemplate(const ChartTemplate& t);
    std::optional<ChartTemplate> findByChartType(ChartType type) const;
    std::vector<ChartTemplate> listAll() const;
};

class TemplateCatalog final {
public:
    explicit TemplateCatalog(TemplateRepository* repo);

    std::optional<ChartTemplate> getTemplate(ChartType type) const;
    std::vector<ChartTemplate> listTemplates() const;

private:
    TemplateRepository* repo_;
};

class TemplateServiceFacade final {
public:
    explicit TemplateServiceFacade(TemplateCatalog* catalog);

    std::optional<ChartTemplate> downloadCsvTemplate(ChartType type) const;
    std::vector<ChartTemplate> listSupportedTemplates() const;

private:
    TemplateCatalog* catalog_;
};

class TemplateController final {
public:
    explicit TemplateController(TemplateServiceFacade* facade);

    std::optional<ChartTemplate> getTemplateForDownload(ChartType type) const;
    std::vector<ChartTemplate> getSupportedTemplates() const;

private:
    TemplateServiceFacade* facade_;
};

} // namespace TemplateService

namespace CsvValidationService {

class CsvFile final {
public:
    std::string originalFileName;
    std::string contentType;
    std::string rawBytes;
};

class CsvSchema final {
public:
    std::string schemaId;
    std::vector<std::string> columns;
    std::map<std::string, std::string> columnTypes;
    std::vector<std::string> mandatoryColumns;
};

class CsvValidationResult final {
public:
    bool ok = false;
    std::vector<std::string> errors;
    std::vector<std::string> warnings;
};

class CsvParsingEngine final {
public:
    std::vector<std::vector<std::string>> parseRows(const CsvFile& file) const;
};

class CsvTypeCoercionRules final {
public:
    bool isValueCompatible(const std::string& declaredType, const std::string& value) const;
};

class CsvValidator final {
public:
    CsvValidator(CsvParsingEngine* parser, CsvTypeCoercionRules* rules);

    CsvValidationResult validateAgainstSchema(const CsvFile& file, const CsvSchema& schema) const;

private:
    CsvParsingEngine* parser_;
    CsvTypeCoercionRules* rules_;
};

class CsvValidationServiceFacade final {
public:
    explicit CsvValidationServiceFacade(CsvValidator* validator);

    CsvValidationResult validateUpload(const CsvFile& file, const CsvSchema& schema) const;

private:
    CsvValidator* validator_;
};

class CsvValidationController final {
public:
    explicit CsvValidationController(CsvValidationServiceFacade* facade);

    CsvValidationResult validateCsv(const CsvFile& file, const CsvSchema& schema) const;

private:
    CsvValidationServiceFacade* facade_;
};

} // namespace CsvValidationService

namespace ChartGenerationService {

enum class ArtifactFormat : std::uint8_t {
    PDF = 0,
    PNG = 1,
    SVG = 2,
    HTML = 3
};

class ChartOptions final {
public:
    std::string title;
    std::string subtitle;
    std::map<std::string, std::string> highchartsOptionsJson;
};

class ChartRequest final {
public:
    std::string requestId;
    std::string userId;

    std::string chartType;
    std::string templateId;

    std::string csvRawBytes;
    ChartOptions options;

    std::chrono::system_clock::time_point requestedAt;
};

class ChartArtifact final {
public:
    std::string artifactId;
    ArtifactFormat format;
    std::string bytes;
    std::string contentType;
};

class HighchartsRenderer final {
public:
    std::string renderHtml(const ChartRequest& request) const;
    ChartArtifact renderToFormat(const std::string& renderedHtml, ArtifactFormat format) const;
};

class ChartJob final {
public:
    std::string jobId;
    ChartRequest request;
    std::chrono::system_clock::time_point enqueuedAt;
};

class ChartJobQueue final {
public:
    void enqueue(const ChartJob& job);
    std::optional<ChartJob> tryDequeue();
};

class ChartJobScheduler final {
public:
    explicit ChartJobScheduler(ChartJobQueue* queue);

    void schedule(const ChartJob& job);

private:
    ChartJobQueue* queue_;
};

class ChartGenerationServiceFacade final {
public:
    ChartGenerationServiceFacade(HighchartsRenderer* renderer,
                                 ChartJobScheduler* scheduler);

    std::string submitChartGeneration(const ChartRequest& request);
    std::vector<ChartArtifact> generateSynchronously(const ChartRequest& request,
                                                     const std::vector<ArtifactFormat>& formats) const;

private:
    HighchartsRenderer* renderer_;
    ChartJobScheduler* scheduler_;
};

class ChartGenerationController final {
public:
    explicit ChartGenerationController(ChartGenerationServiceFacade* facade);

    std::string createChart(const ChartRequest& request);
    std::vector<ChartArtifact> createChartSync(const ChartRequest& request,
                                               const std::vector<ArtifactFormat>& formats) const;

private:
    ChartGenerationServiceFacade* facade_;
};

} // namespace ChartGenerationService

namespace StorageService {

class FileLocator final {
public:
    std::string bucket;
    std::string objectKey;
    std::string url;
};

class ContentHasher final {
public:
    std::string sha256(const std::string& bytes) const;
};

class StoredChart final {
public:
    std::string chartId;
    std::string userId;
    std::string chartType;
    std::string title;

    std::chrono::system_clock::time_point createdAt;

    std::map<std::string, FileLocator> artifactsByFormat;
    std::string previewPngUrl;
};

class ObjectStorageClient final {
public:
    FileLocator putObject(const std::string& bucket,
                          const std::string& objectKey,
                          const std::string& bytes,
                          const std::string& contentType) const;

    std::string getObject(const std::string& bucket, const std::string& objectKey) const;
    void deleteObject(const std::string& bucket, const std::string& objectKey) const;
};

class StorageRepository final {
public:
    void upsertStoredChart(const StoredChart& chart);
    std::optional<StoredChart> findChartById(const std::string& chartId) const;
    std::vector<StoredChart> listChartsByUser(const std::string& userId, std::size_t limit, std::size_t offset) const;
    void deleteChartRecord(const std::string& chartId);
};

class ChartStorageServiceFacade final {
public:
    ChartStorageServiceFacade(ObjectStorageClient* objectClient,
                              StorageRepository* repository,
                              ContentHasher* hasher);

    StoredChart persistChartArtifacts(const std::string& userId,
                                     const std::string& chartType,
                                     const std::string& title,
                                     const std::map<std::string, std::pair<std::string, std::string>>& artifactsBytesAndContentType);

    std::optional<StoredChart> getChart(const std::string& chartId) const;
    std::vector<StoredChart> listUserCharts(const std::string& userId, std::size_t limit, std::size_t offset) const;

    std::optional<std::string> downloadArtifactBytes(const std::string& chartId, const std::string& formatKey) const;
    void deleteChart(const std::string& chartId);

private:
    ObjectStorageClient* objectClient_;
    StorageRepository* repository_;
    ContentHasher* hasher_;
};

class ChartStorageController final {
public:
    explicit ChartStorageController(ChartStorageServiceFacade* facade);

    StoredChart saveChart(const std::string& userId,
                          const std::string& chartType,
                          const std::string& title,
                          const std::map<std::string, std::pair<std::string, std::string>>& artifactsBytesAndContentType);

    std::optional<StoredChart> getChartById(const std::string& chartId) const;
    std::vector<StoredChart> getMyCharts(const std::string& userId, std::size_t limit, std::size_t offset) const;

    std::optional<std::string> downloadChartArtifact(const std::string& chartId, const std::string& formatKey) const;
    void deleteMyChart(const std::string& chartId);

private:
    ChartStorageServiceFacade* facade_;
};

} // namespace StorageService

namespace DashboardService {

class Pagination final {
public:
    std::size_t limit = 20;
    std::size_t offset = 0;
};

class ChartPreview final {
public:
    std::string chartId;
    std::string previewImageUrl;
};

class ChartHistoryItem final {
public:
    std::string chartId;
    std::string chartType;
    std::string title;
    std::chrono::system_clock::time_point createdAt;
    ChartPreview preview;
};

class DashboardQueryRepository final {
public:
    std::vector<ChartHistoryItem> listHistoryForUser(const std::string& userId, const Pagination& page) const;
    std::optional<ChartHistoryItem> getHistoryItem(const std::string& userId, const std::string& chartId) const;
};

class DashboardServiceFacade final {
public:
    explicit DashboardServiceFacade(DashboardQueryRepository* repo);

    std::vector<ChartHistoryItem> getUserChartHistory(const std::string& userId, const Pagination& page) const;
    std::optional<ChartHistoryItem> getChartHistoryItem(const std::string& userId, const std::string& chartId) const;

private:
    DashboardQueryRepository* repo_;
};

class DashboardController final {
public:
    explicit DashboardController(DashboardServiceFacade* facade);

    std::vector<ChartHistoryItem> getMyDashboard(const std::string& userId, const Pagination& page) const;
    std::optional<ChartHistoryItem> getMyChartHistoryItem(const std::string& userId, const std::string& chartId) const;

private:
    DashboardServiceFacade* facade_;
};

} // namespace DashboardService

namespace BillingService {

enum class PaymentStatus : std::uint8_t {
    Pending = 0,
    Authorized = 1,
    Captured = 2,
    Failed = 3,
    Refunded = 4
};

class QuotaCharge final {
public:
    std::string chargeId;
    std::string userId;
    std::string reason;
    std::int64_t amount = 0;
    std::chrono::system_clock::time_point chargedAt;
};

class QuotaLedger final {
public:
    void recordCharge(const QuotaCharge& charge);
    std::int64_t totalChargedForUser(const std::string& userId) const;
};

class Invoice final {
public:
    std::string invoiceId;
    std::string userId;
    std::int64_t quotaAmount = 0;
    std::int64_t priceCents = 0;
    std::string currency;
    PaymentStatus status = PaymentStatus::Pending;
    std::chrono::system_clock::time_point createdAt;
};

class QuotaPurchaseOrder final {
public:
    std::string orderId;
    std::string userId;
    std::int64_t quotaAmount = 0;
    std::int64_t priceCents = 0;
    std::string currency;
    PaymentStatus status = PaymentStatus::Pending;
    std::chrono::system_clock::time_point createdAt;
};

class PaymentGatewayClient final {
public:
    std::string createCheckoutSession(const QuotaPurchaseOrder& order, const std::string& successUrl, const std::string& cancelUrl) const;
    PaymentStatus queryPaymentStatus(const std::string& gatewaySessionId) const;
    bool refund(const std::string& gatewaySessionId, std::int64_t amountCents) const;
};

class BillingRepository final {
public:
    void upsertOrder(const QuotaPurchaseOrder& order);
    std::optional<QuotaPurchaseOrder> findOrderById(const std::string& orderId) const;

    void upsertInvoice(const Invoice& invoice);
    std::optional<Invoice> findInvoiceById(const std::string& invoiceId) const;
};

class BillingServiceFacade final {
public:
    BillingServiceFacade(PaymentGatewayClient* gateway,
                         BillingRepository* repository,
                         QuotaLedger* ledger);

    QuotaPurchaseOrder createQuotaPurchase(const std::string& userId,
                                          std::int64_t quotaAmount,
                                          std::int64_t priceCents,
                                          const std::string& currency);

    std::string startCheckout(const std::string& orderId, const std::string& successUrl, const std::string& cancelUrl);

    PaymentStatus refreshOrderStatus(const std::string& orderId);

    void recordChartCreationCharge(const std::string& userId, std::int64_t amount, const std::string& reason);

private:
    PaymentGatewayClient* gateway_;
    BillingRepository* repository_;
    QuotaLedger* ledger_;
};

class BillingController final {
public:
    explicit BillingController(BillingServiceFacade* facade);

    QuotaPurchaseOrder buyQuota(const std::string& userId,
                               std::int64_t quotaAmount,
                               std::int64_t priceCents,
                               const std::string& currency);

    std::string beginPayment(const std::string& orderId, const std::string& successUrl, const std::string& cancelUrl);
    PaymentStatus getPaymentStatus(const std::string& orderId);

    void chargeForChartCreation(const std::string& userId, std::int64_t amount, const std::string& reason);

private:
    BillingServiceFacade* facade_;
};

} // namespace BillingService