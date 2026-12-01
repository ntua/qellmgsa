#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <optional>
#include <chrono>

namespace AuthService {
class AuthGoogleOAuthClient;
class AuthTokenService;
class AuthSession;
class AuthUserIdentity;
class AuthController;
class AuthServiceFacade;
} // namespace AuthService

namespace UserService {
class UserProfile;
class UserQuotaAccount;
class UserProfileRepository;
class UserQuotaRepository;
class UserProfileController;
class UserQuotaController;
class UserServiceFacade;
} // namespace UserService

namespace TemplateService {
class TemplateChartType;
class TemplateColumnSpec;
class TemplateSchema;
class TemplateRepository;
class TemplateController;
class TemplateServiceFacade;
} // namespace TemplateService

namespace UploadValidationService {
class ValidationCsvParser;
class ValidationRuleSet;
class ValidationResult;
class ValidationController;
class ValidationServiceFacade;
} // namespace UploadValidationService

namespace ChartService {
class ChartHighchartsAdapter;
class ChartModel;
class ChartRenderRequest;
class ChartRenderResult;
class ChartExportArtifact;
class ChartExportService;
class ChartController;
class ChartServiceFacade;
} // namespace ChartService

namespace StorageService {
class StorageObjectRef;
class StorageBinaryObject;
class StorageMetadata;
class StorageRepository;
class StorageController;
class StorageServiceFacade;
} // namespace StorageService

namespace DashboardService {
class DashboardChartHistoryItem;
class DashboardPreview;
class DashboardController;
class DashboardServiceFacade;
} // namespace DashboardService

namespace BillingService {
class BillingQuotaPlan;
class BillingPaymentGatewayClient;
class BillingPaymentSession;
class BillingTransaction;
class BillingController;
class BillingServiceFacade;
} // namespace BillingService

namespace AuthService {

class AuthUserIdentity final {
public:
    std::string googleSubjectId;
    std::string email;
    std::string displayName;
    std::string profilePictureUrl;
};

class AuthSession final {
public:
    std::string sessionId;
    std::string accessToken;
    std::string refreshToken;
    std::chrono::system_clock::time_point issuedAt{};
    std::chrono::system_clock::time_point expiresAt{};
    AuthUserIdentity identity;
};

class AuthGoogleOAuthClient final {
public:
    std::string authorizationEndpoint;
    std::string tokenEndpoint;
    std::string clientId;
    std::string clientSecret;
    std::string redirectUri;

    std::string BuildAuthUrl(const std::string& state, const std::string& nonce) const;
    AuthSession ExchangeCodeForSession(const std::string& authorizationCode) const;
    AuthUserIdentity FetchUserInfo(const std::string& accessToken) const;
};

class AuthTokenService final {
public:
    std::string SignServiceToken(const AuthUserIdentity& identity) const;
    bool VerifyServiceToken(const std::string& token) const;
    AuthUserIdentity DecodeServiceToken(const std::string& token) const;
};

class AuthServiceFacade final {
public:
    AuthServiceFacade(AuthGoogleOAuthClient* oauthClient, AuthTokenService* tokenService);

    AuthSession LoginWithGoogleAuthCode(const std::string& authorizationCode);
    std::string IssueServiceToken(const AuthUserIdentity& identity) const;
    bool ValidateServiceToken(const std::string& token) const;

private:
    AuthGoogleOAuthClient* oauthClient_;
    AuthTokenService* tokenService_;
};

class AuthController final {
public:
    explicit AuthController(AuthServiceFacade* facade);

    std::string GetGoogleLoginUrl(const std::string& state, const std::string& nonce) const;
    AuthSession CallbackExchangeCode(const std::string& authorizationCode);
    bool ValidateToken(const std::string& token) const;

private:
    AuthServiceFacade* facade_;
};

} // namespace AuthService

namespace UserService {

class UserProfile final {
public:
    std::string userId;
    std::string googleSubjectId;
    std::string name;
    std::string email;
    std::string profilePictureUrl;
    std::chrono::system_clock::time_point createdAt{};
    std::chrono::system_clock::time_point lastLoginAt{};
};

class UserQuotaAccount final {
public:
    std::string userId;
    std::int64_t remainingQuota{0};
    std::chrono::system_clock::time_point updatedAt{};
};

class UserProfileRepository final {
public:
    UserProfile FindByGoogleSubjectId(const std::string& googleSubjectId) const;
    UserProfile FindByUserId(const std::string& userId) const;
    void UpsertProfile(const UserProfile& profile);
    void UpdateLastLogin(const std::string& userId, std::chrono::system_clock::time_point ts);
};

class UserQuotaRepository final {
public:
    UserQuotaAccount GetQuota(const std::string& userId) const;
    void SetQuota(const std::string& userId, std::int64_t remainingQuota);
    bool TryConsumeQuota(const std::string& userId, std::int64_t amount);
    void AddQuota(const std::string& userId, std::int64_t amount);
};

class UserServiceFacade final {
public:
    UserServiceFacade(UserProfileRepository* profileRepo, UserQuotaRepository* quotaRepo);

    UserProfile EnsureUserFromGoogleIdentity(const std::string& googleSubjectId,
                                            const std::string& name,
                                            const std::string& email,
                                            const std::string& profilePictureUrl,
                                            std::chrono::system_clock::time_point now);

    UserProfile GetProfile(const std::string& userId) const;
    UserQuotaAccount GetQuotaAccount(const std::string& userId) const;

    bool ConsumeQuotaForChartCreation(const std::string& userId, std::int64_t amount);
    void CreditQuotaFromPurchase(const std::string& userId, std::int64_t amount);

private:
    UserProfileRepository* profileRepo_;
    UserQuotaRepository* quotaRepo_;
};

class UserProfileController final {
public:
    explicit UserProfileController(UserServiceFacade* facade);

    UserProfile GetMyProfile(const std::string& userId) const;
    UserProfile UpsertFromGoogle(const std::string& googleSubjectId,
                                 const std::string& name,
                                 const std::string& email,
                                 const std::string& profilePictureUrl,
                                 std::chrono::system_clock::time_point now);

private:
    UserServiceFacade* facade_;
};

class UserQuotaController final {
public:
    explicit UserQuotaController(UserServiceFacade* facade);

    UserQuotaAccount GetMyQuota(const std::string& userId) const;
    bool ConsumeForChart(const std::string& userId, std::int64_t amount);
    void CreditFromBilling(const std::string& userId, std::int64_t amount);

private:
    UserServiceFacade* facade_;
};

} // namespace UserService

namespace TemplateService {

class TemplateChartType final {
public:
    enum class Kind : std::uint8_t {
        BasicLine = 0,
        LineWithAnnotations = 1,
        BasicColumn = 2
    };

    Kind kind{Kind::BasicLine};
    std::string displayName;
};

class TemplateColumnSpec final {
public:
    std::string columnName;
    std::string dataType;          // e.g., "string", "number", "datetime"
    bool mandatory{false};
    std::optional<std::string> formatHint; // e.g., date format
};

class TemplateSchema final {
public:
    TemplateChartType chartType;
    std::vector<TemplateColumnSpec> columns;
    std::string csvTemplateContent; // downloadable template
    std::string version;
};

class TemplateRepository final {
public:
    TemplateSchema GetSchema(TemplateChartType::Kind kind) const;
    std::vector<TemplateChartType> ListSupportedChartTypes() const;
};

class TemplateServiceFacade final {
public:
    explicit TemplateServiceFacade(TemplateRepository* repo);

    std::vector<TemplateChartType> GetSupportedChartTypes() const;
    TemplateSchema GetTemplateSchema(TemplateChartType::Kind kind) const;
    std::string DownloadCsvTemplate(TemplateChartType::Kind kind) const;

private:
    TemplateRepository* repo_;
};

class TemplateController final {
public:
    explicit TemplateController(TemplateServiceFacade* facade);

    std::vector<TemplateChartType> ListChartTypes() const;
    std::string DownloadTemplateCsv(TemplateChartType::Kind kind) const;
    TemplateSchema GetSchema(TemplateChartType::Kind kind) const;

private:
    TemplateServiceFacade* facade_;
};

} // namespace TemplateService

namespace UploadValidationService {

class ValidationResult final {
public:
    bool ok{false};
    std::vector<std::string> errors;
    std::vector<std::string> warnings;
    std::size_t rowCount{0};
};

class ValidationRuleSet final {
public:
    std::vector<std::string> mandatoryColumns;
    std::map<std::string, std::string> columnTypes; // column -> type
    std::map<std::string, std::string> formatHints; // column -> hint

    bool HasColumn(const std::string& name) const;
    std::optional<std::string> GetType(const std::string& name) const;
};

class ValidationCsvParser final {
public:
    std::vector<std::string> ParseHeader(const std::string& csvContent) const;
    std::vector<std::vector<std::string>> ParseRows(const std::string& csvContent) const;
};

class ValidationServiceFacade final {
public:
    ValidationServiceFacade(ValidationCsvParser* parser);

    ValidationResult ValidateCsvAgainstRules(const std::string& csvContent,
                                            const ValidationRuleSet& rules) const;

private:
    ValidationCsvParser* parser_;
};

class ValidationController final {
public:
    explicit ValidationController(ValidationServiceFacade* facade);

    ValidationResult ValidateUpload(const std::string& csvContent,
                                   const ValidationRuleSet& rules) const;

private:
    ValidationServiceFacade* facade_;
};

} // namespace UploadValidationService

namespace ChartService {

class ChartModel final {
public:
    std::string chartId;
    std::string userId;
    std::string title;
    std::string chartType; // mirrors template kind name
    std::string sourceCsvObjectKey; // reference to stored CSV
    std::chrono::system_clock::time_point createdAt{};
    std::map<std::string, std::string> options; // e.g., theme, locale
};

class ChartRenderRequest final {
public:
    std::string userId;
    std::string chartType;
    std::string csvContent;
    std::string title;
    std::map<std::string, std::string> options;
};

class ChartExportArtifact final {
public:
    enum class Format : std::uint8_t { PDF = 0, PNG = 1, SVG = 2, HTML = 3 };

    std::string artifactId;
    std::string chartId;
    Format format{Format::PNG};
    std::string storageObjectKey;
    std::string mimeType;
    std::chrono::system_clock::time_point createdAt{};
};

class ChartRenderResult final {
public:
    ChartModel chart;
    std::vector<ChartExportArtifact> artifacts;
    std::string previewSvg; // lightweight preview for dashboard
};

class ChartHighchartsAdapter final {
public:
    std::string BuildHighchartsConfigJson(const std::string& chartType,
                                         const std::string& csvContent,
                                         const std::map<std::string, std::string>& options) const;

    std::string RenderToSvg(const std::string& highchartsConfigJson) const;
    std::vector<std::uint8_t> RenderToPng(const std::string& highchartsConfigJson) const;
    std::vector<std::uint8_t> RenderToPdf(const std::string& highchartsConfigJson) const;
    std::string RenderToHtml(const std::string& highchartsConfigJson) const;
};

class ChartExportService final {
public:
    explicit ChartExportService(ChartHighchartsAdapter* adapter);

    ChartExportArtifact ExportSvg(const std::string& chartId, const std::string& configJson) const;
    ChartExportArtifact ExportPng(const std::string& chartId, const std::string& configJson) const;
    ChartExportArtifact ExportPdf(const std::string& chartId, const std::string& configJson) const;
    ChartExportArtifact ExportHtml(const std::string& chartId, const std::string& configJson) const;

private:
    ChartHighchartsAdapter* adapter_;
};

class ChartServiceFacade final {
public:
    ChartServiceFacade(ChartHighchartsAdapter* adapter, ChartExportService* exportService);

    ChartRenderResult GenerateChart(const ChartRenderRequest& request);
    std::vector<ChartExportArtifact> RegenerateExports(const ChartModel& chart,
                                                      const std::string& csvContent);

private:
    ChartHighchartsAdapter* adapter_;
    ChartExportService* exportService_;
};

class ChartController final {
public:
    explicit ChartController(ChartServiceFacade* facade);

    ChartRenderResult CreateChartFromCsv(const ChartRenderRequest& request);
    std::vector<ChartExportArtifact> ReExport(const ChartModel& chart, const std::string& csvContent);

private:
    ChartServiceFacade* facade_;
};

} // namespace ChartService

namespace StorageService {

class StorageObjectRef final {
public:
    std::string objectKey;
    std::string bucket;
    std::string region;
};

class StorageMetadata final {
public:
    std::string contentType;
    std::int64_t contentLength{0};
    std::map<std::string, std::string> tags;
    std::chrono::system_clock::time_point createdAt{};
};

class StorageBinaryObject final {
public:
    StorageObjectRef ref;
    StorageMetadata metadata;
    std::vector<std::uint8_t> bytes;
};

class StorageRepository final {
public:
    StorageObjectRef PutBytes(const std::string& objectKey,
                              const std::vector<std::uint8_t>& bytes,
                              const StorageMetadata& metadata);

    StorageObjectRef PutString(const std::string& objectKey,
                               const std::string& content,
                               const StorageMetadata& metadata);

    StorageBinaryObject GetObject(const StorageObjectRef& ref) const;
    void DeleteObject(const StorageObjectRef& ref);
    bool Exists(const StorageObjectRef& ref) const;
};

class StorageServiceFacade final {
public:
    explicit StorageServiceFacade(StorageRepository* repo);

    StorageObjectRef SaveCsv(const std::string& userId, const std::string& chartId, const std::string& csvContent);
    StorageObjectRef SaveArtifactBytes(const std::string& userId,
                                      const std::string& chartId,
                                      const std::string& artifactId,
                                      const std::vector<std::uint8_t>& bytes,
                                      const std::string& contentType);

    StorageObjectRef SaveArtifactString(const std::string& userId,
                                       const std::string& chartId,
                                       const std::string& artifactId,
                                       const std::string& content,
                                       const std::string& contentType);

    std::string LoadCsvAsString(const StorageObjectRef& ref) const;
    StorageBinaryObject Download(const StorageObjectRef& ref) const;
    void Delete(const StorageObjectRef& ref);

private:
    StorageRepository* repo_;
};

class StorageController final {
public:
    explicit StorageController(StorageServiceFacade* facade);

    StorageObjectRef UploadCsv(const std::string& userId, const std::string& chartId, const std::string& csvContent);
    StorageBinaryObject DownloadObject(const StorageObjectRef& ref) const;
    void DeleteObject(const StorageObjectRef& ref);

private:
    StorageServiceFacade* facade_;
};

} // namespace StorageService

namespace DashboardService {

class DashboardPreview final {
public:
    std::string chartId;
    std::string previewSvg;
};

class DashboardChartHistoryItem final {
public:
    std::string chartId;
    std::string title;
    std::string chartType;
    std::chrono::system_clock::time_point createdAt{};
    DashboardPreview preview;
    std::vector<std::string> availableFormats; // "pdf","png","svg","html"
};

class DashboardServiceFacade final {
public:
    DashboardServiceFacade();

    std::vector<DashboardChartHistoryItem> GetUserChartHistory(const std::string& userId,
                                                              std::size_t limit,
                                                              std::size_t offset) const;

    void RecordChartCreated(const DashboardChartHistoryItem& item);
    void RecordChartDeleted(const std::string& userId, const std::string& chartId);
    void RecordArtifactAvailable(const std::string& userId,
                                 const std::string& chartId,
                                 const std::string& format);

private:
    std::map<std::string, std::vector<DashboardChartHistoryItem>> historyByUser_;
};

class DashboardController final {
public:
    explicit DashboardController(DashboardServiceFacade* facade);

    std::vector<DashboardChartHistoryItem> GetMyDashboard(const std::string& userId,
                                                         std::size_t limit,
                                                         std::size_t offset) const;

private:
    DashboardServiceFacade* facade_;
};

} // namespace DashboardService

namespace BillingService {

class BillingQuotaPlan final {
public:
    std::string planId;
    std::string displayName;
    std::int64_t quotaAmount{0};
    std::int64_t priceCents{0};
    std::string currency; // e.g., "USD"
};

class BillingPaymentSession final {
public:
    std::string sessionId;
    std::string userId;
    std::string planId;
    std::int64_t amountCents{0};
    std::string currency;
    std::string paymentUrl;
    std::chrono::system_clock::time_point createdAt{};
    std::chrono::system_clock::time_point expiresAt{};
};

class BillingTransaction final {
public:
    enum class Status : std::uint8_t { Pending = 0, Succeeded = 1, Failed = 2, Refunded = 3 };

    std::string transactionId;
    std::string userId;
    std::string planId;
    std::int64_t amountCents{0};
    std::string currency;
    Status status{Status::Pending};
    std::string gatewayReference;
    std::chrono::system_clock::time_point createdAt{};
    std::chrono::system_clock::time_point updatedAt{};
};

class BillingPaymentGatewayClient final {
public:
    std::string gatewayBaseUrl;
    std::string apiKey;

    BillingPaymentSession CreateCheckoutSession(const std::string& userId,
                                                const BillingQuotaPlan& plan,
                                                const std::string& successUrl,
                                                const std::string& cancelUrl) const;

    BillingTransaction VerifyWebhookAndParseTransaction(const std::string& webhookPayload,
                                                        const std::string& signatureHeader) const;
};

class BillingServiceFacade final {
public:
    BillingServiceFacade(BillingPaymentGatewayClient* gatewayClient);

    std::vector<BillingQuotaPlan> ListPlans() const;
    BillingPaymentSession StartPurchase(const std::string& userId,
                                        const std::string& planId,
                                        const std::string& successUrl,
                                        const std::string& cancelUrl);

    BillingTransaction HandleGatewayWebhook(const std::string& webhookPayload,
                                           const std::string& signatureHeader);

private:
    BillingPaymentGatewayClient* gatewayClient_;
    std::map<std::string, BillingQuotaPlan> plansById_;
};

class BillingController final {
public:
    explicit BillingController(BillingServiceFacade* facade);

    std::vector<BillingQuotaPlan> GetQuotaPlans() const;
    BillingPaymentSession CreateCheckout(const std::string& userId,
                                         const std::string& planId,
                                         const std::string& successUrl,
                                         const std::string& cancelUrl);

    BillingTransaction Webhook(const std::string& webhookPayload,
                               const std::string& signatureHeader);

private:
    BillingServiceFacade* facade_;
};

} // namespace BillingService

// Cross-namespace associations (forward-declared only; no additional namespaces)
namespace AuthService { class AuthController; class AuthServiceFacade; }
namespace UserService { class UserServiceFacade; class UserProfileController; class UserQuotaController; }
namespace TemplateService { class TemplateServiceFacade; class TemplateController; class TemplateSchema; class TemplateChartType; }
namespace UploadValidationService { class ValidationServiceFacade; class ValidationController; class ValidationRuleSet; class ValidationResult; }
namespace ChartService { class ChartServiceFacade; class ChartController; class ChartRenderRequest; class ChartRenderResult; class ChartModel; class ChartExportArtifact; }
namespace StorageService { class StorageServiceFacade; class StorageController; class StorageObjectRef; class StorageBinaryObject; }
namespace DashboardService { class DashboardServiceFacade; class DashboardController; class DashboardChartHistoryItem; }
namespace BillingService { class BillingServiceFacade; class BillingController; class BillingTransaction; class BillingPaymentSession; class BillingQuotaPlan; }

// Documented key microservice interactions via member associations inside facades/controllers
namespace UploadValidationService {

class ValidationRuleSetBuilder final {
public:
    ValidationRuleSetBuilder();

    ValidationRuleSet FromTemplateSchema(const TemplateService::TemplateSchema& schema) const;

private:
    int reserved_{0};
};

} // namespace UploadValidationService

namespace ChartService {

class ChartOrchestrationCoordinator final {
public:
    ChartOrchestrationCoordinator(TemplateService::TemplateServiceFacade* templateFacade,
                                  UploadValidationService::ValidationServiceFacade* validationFacade,
                                  UploadValidationService::ValidationRuleSetBuilder* ruleSetBuilder,
                                  StorageService::StorageServiceFacade* storageFacade,
                                  UserService::UserServiceFacade* userFacade,
                                  DashboardService::DashboardServiceFacade* dashboardFacade,
                                  ChartServiceFacade* chartFacade);

    ChartRenderResult CreateChartEndToEnd(const std::string& userId,
                                         TemplateService::TemplateChartType::Kind kind,
                                         const std::string& csvContent,
                                         const std::string& title,
                                         const std::map<std::string, std::string>& options);

    StorageService::StorageBinaryObject DownloadArtifact(const std::string& userId,
                                                        const std::string& chartId,
                                                        ChartExportArtifact::Format format) const;

    void DeleteChart(const std::string& userId, const std::string& chartId);

private:
    TemplateService::TemplateServiceFacade* templateFacade_;
    UploadValidationService::ValidationServiceFacade* validationFacade_;
    UploadValidationService::ValidationRuleSetBuilder* ruleSetBuilder_;
    StorageService::StorageServiceFacade* storageFacade_;
    UserService::UserServiceFacade* userFacade_;
    DashboardService::DashboardServiceFacade* dashboardFacade_;
    ChartServiceFacade* chartFacade_;
};

} // namespace ChartService

namespace BillingService {

class BillingUserQuotaIntegrator final {
public:
    BillingUserQuotaIntegrator(BillingServiceFacade* billingFacade,
                               UserService::UserServiceFacade* userFacade);

    void ApplySuccessfulTransactionToQuota(const BillingTransaction& tx);

private:
    BillingServiceFacade* billingFacade_;
    UserService::UserServiceFacade* userFacade_;
};

} // namespace BillingService