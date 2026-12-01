#pragma once

#include <string>
#include <vector>
#include <memory>
#include <cstdint>
#include <chrono>

namespace Data {

// ---------- Enums / Value Objects ----------
enum class ChartType : std::uint8_t {
    BasicLine,
    LineWithAnnotations,
    BasicColumn
};

enum class ChartFormat : std::uint8_t {
    PDF,
    PNG,
    SVG,
    HTML
};

enum class PaymentStatus : std::uint8_t {
    Pending,
    Succeeded,
    Failed,
    Refunded
};

struct CsvColumnSpec {
    std::string name;
    std::string dataType;      // e.g., "string", "number", "datetime"
    bool mandatory{false};
};

struct CsvTemplateSpec {
    ChartType chartType{ChartType::BasicLine};
    std::vector<CsvColumnSpec> columns;
};

struct CsvValidationIssue {
    std::string message;
    std::size_t rowIndex{0};
    std::size_t columnIndex{0};
    bool isError{true};
};

struct CsvValidationResult {
    bool valid{false};
    std::vector<CsvValidationIssue> issues;
};

struct ChartPreviewInfo {
    std::string chartId;
    ChartType chartType{ChartType::BasicLine};
    std::string title;
    std::string previewUrl; // small image or rendered HTML snippet URL
    std::chrono::system_clock::time_point createdAt{};
};

struct OAuthTokenInfo {
    std::string accessToken;
    std::string idToken;
    std::chrono::system_clock::time_point expiresAt{};
};

struct GoogleProfileInfo {
    std::string googleSubjectId;
    std::string name;
    std::string email;
    std::string pictureUrl;
};

struct PaymentReceiptInfo {
    std::string paymentId;
    PaymentStatus status{PaymentStatus::Pending};
    std::string currency;
    std::int64_t amountMinor{0}; // cents
    std::chrono::system_clock::time_point createdAt{};
};

struct QuotaPackInfo {
    std::string sku;
    std::string name;
    std::int64_t quotaUnits{0};
    std::string currency;
    std::int64_t priceMinor{0};
};

// ---------- Entities ----------
class UserAccountEntity final {
public:
    std::string userId;
    std::string googleSubjectId;
    std::string name;
    std::string email;
    std::string profilePictureUrl;
    std::int64_t remainingQuota{0};
    std::chrono::system_clock::time_point createdAt{};
    std::chrono::system_clock::time_point lastLoginAt{};
};

class ChartEntity final {
public:
    std::string chartId;
    std::string ownerUserId;
    ChartType chartType{ChartType::BasicLine};
    std::string title;
    std::string sourceCsvStorageKey;
    std::string highchartsOptionsJson;
    std::chrono::system_clock::time_point createdAt{};
    bool deleted{false};
};

class ChartAssetEntity final {
public:
    std::string assetId;
    std::string chartId;
    ChartFormat format{ChartFormat::PNG};
    std::string storageKey;
    std::chrono::system_clock::time_point createdAt{};
};

class QuotaTransactionEntity final {
public:
    std::string transactionId;
    std::string userId;
    std::int64_t delta{0}; // negative for charge, positive for purchase
    std::string reason;
    std::chrono::system_clock::time_point createdAt{};
};

class PaymentTransactionEntity final {
public:
    std::string paymentId;
    std::string userId;
    std::string gatewayName;
    std::string gatewayReference;
    PaymentStatus status{PaymentStatus::Pending};
    std::string currency;
    std::int64_t amountMinor{0};
    std::string sku;
    std::chrono::system_clock::time_point createdAt{};
};

// ---------- Repository Interfaces ----------
class UserAccountRepository final {
public:
    UserAccountRepository() = default;
    ~UserAccountRepository() = default;

    std::shared_ptr<UserAccountEntity> findByUserId(const std::string& userId) const;
    std::shared_ptr<UserAccountEntity> findByGoogleSubjectId(const std::string& subjectId) const;
    std::shared_ptr<UserAccountEntity> findByEmail(const std::string& email) const;

    void upsert(const UserAccountEntity& user);
    void updateLastLogin(const std::string& userId, std::chrono::system_clock::time_point ts);
    void updateRemainingQuota(const std::string& userId, std::int64_t newRemainingQuota);
};

class ChartRepository final {
public:
    ChartRepository() = default;
    ~ChartRepository() = default;

    std::shared_ptr<ChartEntity> findByChartId(const std::string& chartId) const;
    std::vector<ChartEntity> listByOwnerUserId(const std::string& userId, std::size_t limit, std::size_t offset) const;

    void insert(const ChartEntity& chart);
    void markDeleted(const std::string& chartId, bool deleted);
};

class ChartAssetRepository final {
public:
    ChartAssetRepository() = default;
    ~ChartAssetRepository() = default;

    std::vector<ChartAssetEntity> listByChartId(const std::string& chartId) const;
    std::shared_ptr<ChartAssetEntity> findByChartIdAndFormat(const std::string& chartId, ChartFormat format) const;

    void insert(const ChartAssetEntity& asset);
    void deleteByChartId(const std::string& chartId);
};

class QuotaTransactionRepository final {
public:
    QuotaTransactionRepository() = default;
    ~QuotaTransactionRepository() = default;

    void insert(const QuotaTransactionEntity& tx);
    std::vector<QuotaTransactionEntity> listByUserId(const std::string& userId, std::size_t limit, std::size_t offset) const;
};

class PaymentTransactionRepository final {
public:
    PaymentTransactionRepository() = default;
    ~PaymentTransactionRepository() = default;

    void insert(const PaymentTransactionEntity& tx);
    void updateStatus(const std::string& paymentId, PaymentStatus status, const std::string& gatewayReference);

    std::shared_ptr<PaymentTransactionEntity> findByPaymentId(const std::string& paymentId) const;
    std::vector<PaymentTransactionEntity> listByUserId(const std::string& userId, std::size_t limit, std::size_t offset) const;
};

// ---------- Storage / Infrastructure Abstractions ----------
class ObjectStorageGateway final {
public:
    ObjectStorageGateway() = default;
    ~ObjectStorageGateway() = default;

    std::string putObject(const std::string& contentType, const std::vector<std::uint8_t>& bytes);
    std::vector<std::uint8_t> getObject(const std::string& storageKey) const;
    void deleteObject(const std::string& storageKey);

    std::string createSignedDownloadUrl(const std::string& storageKey, std::chrono::seconds ttl) const;
};

class TemplateCatalogDataSource final {
public:
    TemplateCatalogDataSource() = default;
    ~TemplateCatalogDataSource() = default;

    CsvTemplateSpec getTemplateSpec(ChartType type) const;
    std::vector<std::uint8_t> getTemplateCsvBytes(ChartType type) const;
};

} // namespace Data

namespace Business {

// Forward declarations for cross-namespace dependencies
class GoogleOAuthClient;
class PaymentGatewayClient;
class HighchartsRenderClient;

} // namespace Business

namespace Presentation {

// Forward declarations for cross-namespace dependencies
class WebSessionContext;

} // namespace Presentation

namespace Business {

// Forward declarations (Data)
} // namespace Business

namespace Business {

// ---------- DTOs / Requests ----------
struct AuthLoginRequest {
    std::string authorizationCode;
    std::string redirectUri;
};

struct AuthLoginResult {
    bool success{false};
    std::string userId;
    std::string displayName;
    std::string email;
    std::string profilePictureUrl;
    std::int64_t remainingQuota{0};
    std::string errorMessage;
};

struct ChartCreateRequest {
    std::string userId;
    Data::ChartType chartType{Data::ChartType::BasicLine};
    std::string title;
    std::vector<std::uint8_t> csvBytes;
    std::string csvFileName;
};

struct ChartCreateResult {
    bool success{false};
    std::string chartId;
    Data::CsvValidationResult validation;
    std::string errorMessage;
};

struct ChartDownloadRequest {
    std::string userId;
    std::string chartId;
    Data::ChartFormat format{Data::ChartFormat::PNG};
};

struct ChartDownloadResult {
    bool success{false};
    std::string signedUrl;
    std::string errorMessage;
};

struct DashboardQuery {
    std::string userId;
    std::size_t limit{20};
    std::size_t offset{0};
};

struct DashboardResult {
    std::vector<Data::ChartPreviewInfo> items;
};

struct ProfileResult {
    std::string userId;
    std::string name;
    std::string email;
    std::string profilePictureUrl;
    std::int64_t remainingQuota{0};
    std::chrono::system_clock::time_point createdAt{};
    std::chrono::system_clock::time_point lastLoginAt{};
};

struct QuotaPurchaseRequest {
    std::string userId;
    std::string sku;
    std::string successCallbackUrl;
    std::string cancelCallbackUrl;
};

struct QuotaPurchaseResult {
    bool success{false};
    std::string paymentId;
    std::string redirectUrl;
    std::string errorMessage;
};

struct PaymentWebhookEvent {
    std::string gatewayName;
    std::string gatewayReference;
    std::string paymentId;
    Data::PaymentStatus status{Data::PaymentStatus::Pending};
    std::string rawPayload;
};

struct PaymentWebhookResult {
    bool accepted{false};
    std::string errorMessage;
};

// ---------- Domain Services ----------
class GoogleOAuthClient final {
public:
    GoogleOAuthClient() = default;
    ~GoogleOAuthClient() = default;

    Data::OAuthTokenInfo exchangeAuthorizationCode(const std::string& authorizationCode, const std::string& redirectUri) const;
    Data::GoogleProfileInfo fetchProfile(const Data::OAuthTokenInfo& token) const;
};

class PaymentGatewayClient final {
public:
    PaymentGatewayClient() = default;
    ~PaymentGatewayClient() = default;

    std::string createCheckoutSession(const std::string& paymentId,
                                      const std::string& sku,
                                      const std::string& currency,
                                      std::int64_t amountMinor,
                                      const std::string& successCallbackUrl,
                                      const std::string& cancelCallbackUrl) const;

    bool verifyWebhookSignature(const std::string& rawPayload, const std::string& signatureHeader) const;
};

class HighchartsRenderClient final {
public:
    HighchartsRenderClient() = default;
    ~HighchartsRenderClient() = default;

    std::vector<std::uint8_t> renderToPng(const std::string& highchartsOptionsJson) const;
    std::vector<std::uint8_t> renderToSvg(const std::string& highchartsOptionsJson) const;
    std::vector<std::uint8_t> renderToPdf(const std::string& highchartsOptionsJson) const;
    std::vector<std::uint8_t> renderToHtml(const std::string& highchartsOptionsJson) const;
};

class CsvTemplateService final {
public:
    explicit CsvTemplateService(Data::TemplateCatalogDataSource& templateSource);
    ~CsvTemplateService() = default;

    Data::CsvTemplateSpec getTemplateSpec(Data::ChartType type) const;
    std::vector<std::uint8_t> downloadTemplateCsv(Data::ChartType type) const;

private:
    Data::TemplateCatalogDataSource& m_templateSource;
};

class CsvValidationService final {
public:
    explicit CsvValidationService(const CsvTemplateService& templateService);
    ~CsvValidationService() = default;

    Data::CsvValidationResult validate(Data::ChartType type, const std::vector<std::uint8_t>& csvBytes) const;

private:
    const CsvTemplateService& m_templateService;
};

class ChartOptionsBuilder final {
public:
    ChartOptionsBuilder() = default;
    ~ChartOptionsBuilder() = default;

    std::string buildHighchartsOptionsJson(Data::ChartType type,
                                          const std::string& title,
                                          const std::vector<std::uint8_t>& csvBytes) const;
};

class QuotaPolicyService final {
public:
    QuotaPolicyService() = default;
    ~QuotaPolicyService() = default;

    std::int64_t quotaCostForChartCreation(Data::ChartType type) const;
};

class QuotaAccountingService final {
public:
    QuotaAccountingService(Data::UserAccountRepository& userRepo,
                           Data::QuotaTransactionRepository& quotaTxRepo);
    ~QuotaAccountingService() = default;

    bool hasSufficientQuota(const std::string& userId, std::int64_t required) const;
    void chargeQuota(const std::string& userId, std::int64_t amount, const std::string& reason);
    void addQuota(const std::string& userId, std::int64_t amount, const std::string& reason);

private:
    Data::UserAccountRepository& m_userRepo;
    Data::QuotaTransactionRepository& m_quotaTxRepo;
};

class ChartStorageService final {
public:
    ChartStorageService(Data::ObjectStorageGateway& storage,
                        Data::ChartAssetRepository& assetRepo);
    ~ChartStorageService() = default;

    std::string saveSourceCsv(const std::vector<std::uint8_t>& csvBytes, const std::string& contentType);
    std::string saveRenderedAsset(const std::string& chartId, Data::ChartFormat format,
                                  const std::vector<std::uint8_t>& bytes, const std::string& contentType);

    std::string createSignedDownloadUrlForAsset(const std::string& chartId, Data::ChartFormat format,
                                                std::chrono::seconds ttl) const;

    void deleteAllAssetsForChart(const std::string& chartId);

private:
    Data::ObjectStorageGateway& m_storage;
    Data::ChartAssetRepository& m_assetRepo;
};

class ChartGenerationService final {
public:
    ChartGenerationService(CsvValidationService& csvValidator,
                           ChartOptionsBuilder& optionsBuilder,
                           HighchartsRenderClient& renderer,
                           ChartStorageService& chartStorage);
    ~ChartGenerationService() = default;

    ChartCreateResult generateAndPersist(const ChartCreateRequest& req,
                                        Data::ChartRepository& chartRepo);

private:
    CsvValidationService& m_csvValidator;
    ChartOptionsBuilder& m_optionsBuilder;
    HighchartsRenderClient& m_renderer;
    ChartStorageService& m_chartStorage;
};

class UserProfileService final {
public:
    explicit UserProfileService(Data::UserAccountRepository& userRepo);
    ~UserProfileService() = default;

    ProfileResult getProfile(const std::string& userId) const;

private:
    Data::UserAccountRepository& m_userRepo;
};

class DashboardService final {
public:
    DashboardService(Data::ChartRepository& chartRepo,
                     Data::ChartAssetRepository& assetRepo,
                     Data::ObjectStorageGateway& storage);
    ~DashboardService() = default;

    DashboardResult getDashboard(const DashboardQuery& query) const;

private:
    Data::ChartRepository& m_chartRepo;
    Data::ChartAssetRepository& m_assetRepo;
    Data::ObjectStorageGateway& m_storage;
};

class AuthenticationService final {
public:
    AuthenticationService(GoogleOAuthClient& googleClient,
                          Data::UserAccountRepository& userRepo);
    ~AuthenticationService() = default;

    AuthLoginResult loginWithGoogle(const AuthLoginRequest& req);

private:
    GoogleOAuthClient& m_googleClient;
    Data::UserAccountRepository& m_userRepo;
};

class ChartManagementService final {
public:
    ChartManagementService(Data::ChartRepository& chartRepo,
                           ChartStorageService& chartStorage);
    ~ChartManagementService() = default;

    bool deleteChart(const std::string& userId, const std::string& chartId);
    ChartDownloadResult downloadChart(const ChartDownloadRequest& req, std::chrono::seconds ttl) const;

private:
    Data::ChartRepository& m_chartRepo;
    ChartStorageService& m_chartStorage;
};

class QuotaCommerceService final {
public:
    QuotaCommerceService(PaymentGatewayClient& gateway,
                         Data::PaymentTransactionRepository& paymentRepo);
    ~QuotaCommerceService() = default;

    std::vector<Data::QuotaPackInfo> listQuotaPacks() const;
    QuotaPurchaseResult startPurchase(const QuotaPurchaseRequest& req);

private:
    PaymentGatewayClient& m_gateway;
    Data::PaymentTransactionRepository& m_paymentRepo;
};

class PaymentWebhookService final {
public:
    PaymentWebhookService(Data::PaymentTransactionRepository& paymentRepo,
                          QuotaAccountingService& quotaAccounting);
    ~PaymentWebhookService() = default;

    PaymentWebhookResult handleEvent(const PaymentWebhookEvent& evt);

private:
    Data::PaymentTransactionRepository& m_paymentRepo;
    QuotaAccountingService& m_quotaAccounting;
};

// ---------- Facade / Application Service ----------
class ChartAppService final {
public:
    ChartAppService(AuthenticationService& auth,
                    CsvTemplateService& templates,
                    ChartGenerationService& generation,
                    ChartManagementService& management,
                    DashboardService& dashboard,
                    UserProfileService& profile,
                    QuotaPolicyService& quotaPolicy,
                    QuotaAccountingService& quotaAccounting,
                    QuotaCommerceService& commerce,
                    PaymentWebhookService& webhook,
                    Data::ChartRepository& chartRepo);
    ~ChartAppService() = default;

    AuthLoginResult loginWithGoogle(const AuthLoginRequest& req);

    std::vector<std::uint8_t> downloadCsvTemplate(Data::ChartType type) const;

    ChartCreateResult createChart(const ChartCreateRequest& req);

    DashboardResult getDashboard(const DashboardQuery& query) const;

    ProfileResult getProfile(const std::string& userId) const;

    ChartDownloadResult downloadChart(const ChartDownloadRequest& req, std::chrono::seconds ttl) const;

    bool deleteChart(const std::string& userId, const std::string& chartId);

    std::vector<Data::QuotaPackInfo> listQuotaPacks() const;
    QuotaPurchaseResult startQuotaPurchase(const QuotaPurchaseRequest& req);

    PaymentWebhookResult handlePaymentWebhook(const PaymentWebhookEvent& evt);

private:
    AuthenticationService& m_auth;
    CsvTemplateService& m_templates;
    ChartGenerationService& m_generation;
    ChartManagementService& m_management;
    DashboardService& m_dashboard;
    UserProfileService& m_profile;
    QuotaPolicyService& m_quotaPolicy;
    QuotaAccountingService& m_quotaAccounting;
    QuotaCommerceService& m_commerce;
    PaymentWebhookService& m_webhook;
    Data::ChartRepository& m_chartRepo;
};

} // namespace Business

namespace Presentation {

// Forward declarations (Business)
class HttpRequest;
class HttpResponse;

// ---------- Presentation Models ----------
struct UiTooltipHint {
    std::string field;
    std::string message;
};

struct UiValidationHint {
    std::string field;
    std::string message;
    bool isError{true};
};

struct UiDashboardViewModel {
    std::string userId;
    std::string displayName;
    std::int64_t remainingQuota{0};
    std::vector<Data::ChartPreviewInfo> history;
};

struct UiProfileViewModel {
    std::string userId;
    std::string name;
    std::string email;
    std::string profilePictureUrl;
    std::int64_t remainingQuota{0};
    std::string createdAtIso;
    std::string lastLoginAtIso;
};

struct UiTemplateDownloadViewModel {
    Data::ChartType chartType{Data::ChartType::BasicLine};
    std::string fileName;
    std::vector<std::uint8_t> bytes;
};

struct UiChartCreateViewModel {
    bool success{false};
    std::string chartId;
    std::vector<UiValidationHint> validationHints;
    std::string errorMessage;
};

struct UiChartDownloadViewModel {
    bool success{false};
    std::string signedUrl;
    std::string errorMessage;
};

struct UiQuotaPacksViewModel {
    std::vector<Data::QuotaPackInfo> packs;
};

struct UiQuotaPurchaseViewModel {
    bool success{false};
    std::string redirectUrl;
    std::string errorMessage;
};

// ---------- Web / Controller Layer ----------
class WebSessionContext final {
public:
    WebSessionContext() = default;
    ~WebSessionContext() = default;

    bool isAuthenticated() const;
    std::string currentUserId() const;

    void signIn(const std::string& userId);
    void signOut();
};

class HttpRequest final {
public:
    HttpRequest() = default;
    ~HttpRequest() = default;

    std::string header(const std::string& name) const;
    std::string queryParam(const std::string& name) const;
    std::string formField(const std::string& name) const;

    std::vector<std::uint8_t> fileBytes(const std::string& fieldName) const;
    std::string fileName(const std::string& fieldName) const;

    std::string body() const;
};

class HttpResponse final {
public:
    HttpResponse() = default;
    ~HttpResponse() = default;

    void setStatus(int statusCode);
    void setHeader(const std::string& name, const std::string& value);
    void setJsonBody(const std::string& json);
    void setBinaryBody(const std::vector<std::uint8_t>& bytes, const std::string& contentType);
    void redirect(const std::string& url);
};

class SslEnforcementFilter final {
public:
    SslEnforcementFilter() = default;
    ~SslEnforcementFilter() = default;

    bool isSslRequired() const;
    bool validateRequestIsSsl(const HttpRequest& req) const;
};

class RateLimitFilter final {
public:
    RateLimitFilter() = default;
    ~RateLimitFilter() = default;

    bool allowRequest(const std::string& clientKey) const;
};

class AuthController final {
public:
    AuthController(Business::ChartAppService& app, WebSessionContext& session);
    ~AuthController() = default;

    void getLoginPage(const HttpRequest& req, HttpResponse& res);
    void googleCallback(const HttpRequest& req, HttpResponse& res);
    void logout(const HttpRequest& req, HttpResponse& res);

private:
    Business::ChartAppService& m_app;
    WebSessionContext& m_session;
};

class TemplateController final {
public:
    TemplateController(Business::ChartAppService& app, WebSessionContext& session);
    ~TemplateController() = default;

    void downloadTemplate(const HttpRequest& req, HttpResponse& res);

private:
    Business::ChartAppService& m_app;
    WebSessionContext& m_session;
};

class ChartController final {
public:
    ChartController(Business::ChartAppService& app, WebSessionContext& session);
    ~ChartController() = default;

    void showCreateWizard(const HttpRequest& req, HttpResponse& res);
    void uploadCsvAndCreateChart(const HttpRequest& req, HttpResponse& res);
    void downloadChart(const HttpRequest& req, HttpResponse& res);
    void deleteChart(const HttpRequest& req, HttpResponse& res);

private:
    Business::ChartAppService& m_app;
    WebSessionContext& m_session;
};

class DashboardController final {
public:
    DashboardController(Business::ChartAppService& app, WebSessionContext& session);
    ~DashboardController() = default;

    void showDashboard(const HttpRequest& req, HttpResponse& res);

private:
    Business::ChartAppService& m_app;
    WebSessionContext& m_session;
};

class ProfileController final {
public:
    ProfileController(Business::ChartAppService& app, WebSessionContext& session);
    ~ProfileController() = default;

    void showProfile(const HttpRequest& req, HttpResponse& res);

private:
    Business::ChartAppService& m_app;
    WebSessionContext& m_session;
};

class QuotaController final {
public:
    QuotaController(Business::ChartAppService& app, WebSessionContext& session);
    ~QuotaController() = default;

    void listQuotaPacks(const HttpRequest& req, HttpResponse& res);
    void startPurchase(const HttpRequest& req, HttpResponse& res);

private:
    Business::ChartAppService& m_app;
    WebSessionContext& m_session;
};

class PaymentWebhookController final {
public:
    explicit PaymentWebhookController(Business::ChartAppService& app);
    ~PaymentWebhookController() = default;

    void handleWebhook(const HttpRequest& req, HttpResponse& res);

private:
    Business::ChartAppService& m_app;
};

// ---------- View / Formatting ----------
class ViewModelMapper final {
public:
    ViewModelMapper() = default;
    ~ViewModelMapper() = default;

    UiDashboardViewModel toDashboardViewModel(const Business::DashboardResult& r,
                                             const Business::ProfileResult& p) const;

    UiProfileViewModel toProfileViewModel(const Business::ProfileResult& p) const;

    UiChartCreateViewModel toChartCreateViewModel(const Business::ChartCreateResult& r) const;

    UiChartDownloadViewModel toChartDownloadViewModel(const Business::ChartDownloadResult& r) const;

    UiQuotaPacksViewModel toQuotaPacksViewModel(const std::vector<Data::QuotaPackInfo>& packs) const;

    UiQuotaPurchaseViewModel toQuotaPurchaseViewModel(const Business::QuotaPurchaseResult& r) const;

    std::vector<UiValidationHint> toUiValidationHints(const Data::CsvValidationResult& v) const;
};

class GuidedWorkflowHintService final {
public:
    GuidedWorkflowHintService() = default;
    ~GuidedWorkflowHintService() = default;

    std::vector<UiTooltipHint> tooltipsForChartType(Data::ChartType type) const;
    std::vector<UiTooltipHint> tooltipsForCsvUpload() const;
};

} // namespace Presentation