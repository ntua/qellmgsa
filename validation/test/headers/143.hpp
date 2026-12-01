#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <optional>
#include <chrono>

namespace Data {

// ---------- Value Objects / Enums ----------
enum class ChartType : std::uint8_t {
    BasicLine,
    LineWithAnnotations,
    BasicColumn
};

enum class ExportFormat : std::uint8_t {
    PDF,
    PNG,
    SVG,
    HTML
};

enum class PaymentStatus : std::uint8_t {
    Pending,
    Succeeded,
    Failed,
    Canceled
};

struct CsvValidationError {
    std::string field;
    std::string message;
};

struct CsvValidationResult {
    bool ok{false};
    std::vector<CsvValidationError> errors;
};

struct ChartPreview {
    std::string highchartsJson; // preview-ready Highcharts options JSON
};

struct ChartExportArtifact {
    ExportFormat format{ExportFormat::PNG};
    std::string storageUri;     // where the artifact is stored (path/url)
    std::string contentType;    // e.g., "image/png", "application/pdf"
    std::uint64_t sizeBytes{0};
};

struct QuotaPackage {
    std::string packageId;
    std::string displayName;
    std::uint32_t quotaAmount{0};
    std::uint64_t priceCents{0};
    std::string currency; // e.g., "USD"
};

// ---------- Entities ----------
class UserProfileRecord {
public:
    std::string userId; // internal id
    std::string name;
    std::string profilePictureUrl;
    std::string email;
    std::uint32_t remainingQuota{0};
    std::chrono::system_clock::time_point createdAt{};
    std::chrono::system_clock::time_point lastLoginAt{};
};

class ChartMetadataRecord {
public:
    std::string chartId;
    std::string userId;
    ChartType type{ChartType::BasicLine};
    std::chrono::system_clock::time_point createdAt{};
    std::string highchartsJson; // stored Highcharts chart object/options JSON
};

class ChartArtifactRecord {
public:
    std::string artifactId;
    std::string chartId;
    ExportFormat format{ExportFormat::PNG};
    std::string storageUri;
    std::uint64_t sizeBytes{0};
    std::chrono::system_clock::time_point createdAt{};
};

class PaymentTransactionRecord {
public:
    std::string transactionId;
    std::string userId;
    std::string gatewayName;      // e.g., "Stripe", "PayPal"
    std::string gatewayPaymentId; // external reference
    PaymentStatus status{PaymentStatus::Pending};
    std::uint64_t amountCents{0};
    std::string currency;
    std::uint32_t quotaPurchased{0};
    std::chrono::system_clock::time_point createdAt{};
};

// ---------- Repository Interfaces ----------
class UserProfileRepository {
public:
    virtual ~UserProfileRepository() = default;

    virtual std::optional<UserProfileRecord> findByUserId(const std::string& userId) const = 0;
    virtual std::optional<UserProfileRecord> findByEmail(const std::string& email) const = 0;

    virtual void upsert(const UserProfileRecord& record) = 0;
    virtual void updateLastLogin(const std::string& userId,
                                 const std::chrono::system_clock::time_point& ts) = 0;

    virtual bool decrementQuotaIfAvailable(const std::string& userId, std::uint32_t amount) = 0;
    virtual void incrementQuota(const std::string& userId, std::uint32_t amount) = 0;
};

class ChartMetadataRepository {
public:
    virtual ~ChartMetadataRepository() = default;

    virtual std::optional<ChartMetadataRecord> findByChartId(const std::string& chartId) const = 0;
    virtual std::vector<ChartMetadataRecord> listByUserId(const std::string& userId) const = 0;

    virtual void insert(const ChartMetadataRecord& record) = 0;
    virtual void removeByChartId(const std::string& chartId) = 0;
};

class ChartArtifactRepository {
public:
    virtual ~ChartArtifactRepository() = default;

    virtual std::vector<ChartArtifactRecord> listByChartId(const std::string& chartId) const = 0;
    virtual std::optional<ChartArtifactRecord> findByChartIdAndFormat(const std::string& chartId,
                                                                      ExportFormat format) const = 0;

    virtual void insert(const ChartArtifactRecord& record) = 0;
    virtual void removeByChartId(const std::string& chartId) = 0;
};

class PaymentTransactionRepository {
public:
    virtual ~PaymentTransactionRepository() = default;

    virtual void insert(const PaymentTransactionRecord& record) = 0;
    virtual void updateStatus(const std::string& transactionId, PaymentStatus status) = 0;
    virtual std::optional<PaymentTransactionRecord> findByTransactionId(const std::string& transactionId) const = 0;
    virtual std::vector<PaymentTransactionRecord> listByUserId(const std::string& userId) const = 0;
};

// ---------- Storage / External Data Gateways ----------
class FileStorageGateway {
public:
    virtual ~FileStorageGateway() = default;

    virtual std::string saveBytes(const std::string& pathHint,
                                 const std::vector<std::uint8_t>& bytes,
                                 const std::string& contentType) = 0;

    virtual std::vector<std::uint8_t> loadBytes(const std::string& storageUri) const = 0;
    virtual void deleteObject(const std::string& storageUri) = 0;
};

} // namespace Data

namespace Business {

// Forward declarations for cross-namespace dependencies
class AuthGoogleOAuthClient;
class PaymentGatewayClient;
class EmailNotificationService;

} // namespace Business

namespace Presentation {

// Forward declarations for cross-namespace dependencies
class WebAuthController;
class WebTemplateController;
class WebChartController;
class WebQuotaController;
class WebProfileController;

} // namespace Presentation

namespace Business {

// Forward declarations for Data types used in Business interfaces
// (Allowed: forward declarations only for cross-namespace dependencies)
} // namespace Business

namespace Business {

// ---------- DTOs / Requests / Responses ----------
struct AuthenticatedUser {
    std::string userId;
    std::string name;
    std::string email;
    std::string profilePictureUrl;
};

struct GoogleIdToken {
    std::string raw;
};

struct TemplateDownload {
    Data::ChartType chartType{Data::ChartType::BasicLine};
    std::string filename;
    std::string csvContent;
};

struct CsvUploadRequest {
    std::string userId;
    Data::ChartType chartType{Data::ChartType::BasicLine};
    std::string originalFilename;
    std::string csvContent;
};

struct ChartGenerationResult {
    std::string chartId;
    Data::ChartType chartType{Data::ChartType::BasicLine};
    Data::ChartPreview preview;
    std::vector<Data::ChartExportArtifact> artifacts;
    std::chrono::system_clock::time_point createdAt{};
};

struct ChartHistoryItem {
    std::string chartId;
    Data::ChartType chartType{Data::ChartType::BasicLine};
    std::chrono::system_clock::time_point createdAt{};
    std::optional<std::string> previewImageUri; // e.g., PNG thumbnail if available
};

struct PurchaseQuotaRequest {
    std::string userId;
    std::string packageId;
    std::string successReturnUrl;
    std::string cancelReturnUrl;
};

struct PurchaseQuotaResult {
    std::string transactionId;
    Data::PaymentStatus status{Data::PaymentStatus::Pending};
    std::string redirectUrl; // payment gateway checkout url
};

struct UserProfileView {
    std::string userId;
    std::string name;
    std::string email;
    std::string profilePictureUrl;
    std::uint32_t remainingQuota{0};
    std::chrono::system_clock::time_point createdAt{};
    std::chrono::system_clock::time_point lastLoginAt{};
};

// ---------- Domain Services ----------
class AuthService {
public:
    virtual ~AuthService() = default;

    virtual AuthenticatedUser loginWithGoogle(const GoogleIdToken& idToken) = 0;
};

class TemplateService {
public:
    virtual ~TemplateService() = default;

    virtual std::vector<Data::ChartType> supportedChartTypes() const = 0;
    virtual TemplateDownload downloadTemplate(Data::ChartType chartType) const = 0;
};

class CsvValidationService {
public:
    virtual ~CsvValidationService() = default;

    virtual Data::CsvValidationResult validate(Data::ChartType chartType,
                                               const std::string& csvContent) const = 0;
};

class HighchartsOptionsBuilder {
public:
    virtual ~HighchartsOptionsBuilder() = default;

    virtual std::string buildOptionsJson(Data::ChartType chartType,
                                         const std::string& csvContent) const = 0;
};

class ChartExportService {
public:
    virtual ~ChartExportService() = default;

    virtual std::vector<Data::ChartExportArtifact> exportAllFormats(const std::string& chartId,
                                                                    const std::string& highchartsOptionsJson) = 0;

    virtual Data::ChartExportArtifact exportSingleFormat(const std::string& chartId,
                                                         const std::string& highchartsOptionsJson,
                                                         Data::ExportFormat format) = 0;
};

class QuotaService {
public:
    virtual ~QuotaService() = default;

    virtual bool hasQuota(const std::string& userId, std::uint32_t required) const = 0;
    virtual bool consumeQuota(const std::string& userId, std::uint32_t amount) = 0;
    virtual void addQuota(const std::string& userId, std::uint32_t amount) = 0;
};

class ChartService {
public:
    virtual ~ChartService() = default;

    virtual Data::ChartPreview renderPreview(Data::ChartType chartType,
                                             const std::string& csvContent) const = 0;

    virtual ChartGenerationResult generateAndSave(const CsvUploadRequest& request) = 0;

    virtual std::vector<ChartHistoryItem> listHistory(const std::string& userId) const = 0;

    virtual std::optional<Data::ChartExportArtifact> getArtifact(const std::string& userId,
                                                                 const std::string& chartId,
                                                                 Data::ExportFormat format) const = 0;

    virtual void deleteChart(const std::string& userId, const std::string& chartId) = 0;
};

class PaymentService {
public:
    virtual ~PaymentService() = default;

    virtual std::vector<Data::QuotaPackage> listQuotaPackages() const = 0;

    virtual PurchaseQuotaResult startPurchase(const PurchaseQuotaRequest& request) = 0;

    virtual void handleGatewayWebhook(const std::string& gatewayName,
                                      const std::string& webhookPayload) = 0;
};

class ProfileService {
public:
    virtual ~ProfileService() = default;

    virtual UserProfileView getProfile(const std::string& userId) const = 0;
};

// ---------- External Integrations (Business-facing interfaces) ----------
class AuthGoogleOAuthClient {
public:
    virtual ~AuthGoogleOAuthClient() = default;

    virtual AuthenticatedUser verifyIdTokenAndGetUser(const GoogleIdToken& idToken) const = 0;
};

class PaymentGatewayClient {
public:
    virtual ~PaymentGatewayClient() = default;

    virtual std::string createCheckoutSession(const std::string& transactionId,
                                              std::uint64_t amountCents,
                                              const std::string& currency,
                                              const std::string& successReturnUrl,
                                              const std::string& cancelReturnUrl) = 0;

    virtual Data::PaymentStatus parseWebhookAndGetStatus(const std::string& webhookPayload,
                                                         std::string& outGatewayPaymentId) const = 0;
};

class EmailNotificationService {
public:
    virtual ~EmailNotificationService() = default;

    virtual void sendReceiptEmail(const std::string& toEmail,
                                  const std::string& subject,
                                  const std::string& body) = 0;
};

// ---------- Application Service Implementations (Orchestrators) ----------
class AuthApplicationService final : public AuthService {
public:
    AuthApplicationService(Data::UserProfileRepository& userRepo,
                           AuthGoogleOAuthClient& googleClient);

    AuthenticatedUser loginWithGoogle(const GoogleIdToken& idToken) override;

private:
    Data::UserProfileRepository& userRepo_;
    AuthGoogleOAuthClient& googleClient_;
};

class TemplateApplicationService final : public TemplateService {
public:
    TemplateApplicationService();

    std::vector<Data::ChartType> supportedChartTypes() const override;
    TemplateDownload downloadTemplate(Data::ChartType chartType) const override;
};

class CsvValidationApplicationService final : public CsvValidationService {
public:
    CsvValidationApplicationService();

    Data::CsvValidationResult validate(Data::ChartType chartType,
                                       const std::string& csvContent) const override;
};

class HighchartsOptionsApplicationBuilder final : public HighchartsOptionsBuilder {
public:
    HighchartsOptionsApplicationBuilder();

    std::string buildOptionsJson(Data::ChartType chartType,
                                 const std::string& csvContent) const override;
};

class QuotaApplicationService final : public QuotaService {
public:
    QuotaApplicationService(Data::UserProfileRepository& userRepo);

    bool hasQuota(const std::string& userId, std::uint32_t required) const override;
    bool consumeQuota(const std::string& userId, std::uint32_t amount) override;
    void addQuota(const std::string& userId, std::uint32_t amount) override;

private:
    Data::UserProfileRepository& userRepo_;
};

class ChartExportApplicationService final : public ChartExportService {
public:
    ChartExportApplicationService(Data::FileStorageGateway& storage,
                                  Data::ChartArtifactRepository& artifactRepo);

    std::vector<Data::ChartExportArtifact> exportAllFormats(const std::string& chartId,
                                                            const std::string& highchartsOptionsJson) override;

    Data::ChartExportArtifact exportSingleFormat(const std::string& chartId,
                                                 const std::string& highchartsOptionsJson,
                                                 Data::ExportFormat format) override;

private:
    Data::FileStorageGateway& storage_;
    Data::ChartArtifactRepository& artifactRepo_;
};

class ChartApplicationService final : public ChartService {
public:
    ChartApplicationService(Data::ChartMetadataRepository& chartRepo,
                            Data::ChartArtifactRepository& artifactRepo,
                            Data::FileStorageGateway& storage,
                            CsvValidationService& csvValidator,
                            HighchartsOptionsBuilder& optionsBuilder,
                            ChartExportService& exporter,
                            QuotaService& quotaService);

    Data::ChartPreview renderPreview(Data::ChartType chartType,
                                     const std::string& csvContent) const override;

    ChartGenerationResult generateAndSave(const CsvUploadRequest& request) override;

    std::vector<ChartHistoryItem> listHistory(const std::string& userId) const override;

    std::optional<Data::ChartExportArtifact> getArtifact(const std::string& userId,
                                                         const std::string& chartId,
                                                         Data::ExportFormat format) const override;

    void deleteChart(const std::string& userId, const std::string& chartId) override;

private:
    Data::ChartMetadataRepository& chartRepo_;
    Data::ChartArtifactRepository& artifactRepo_;
    Data::FileStorageGateway& storage_;
    CsvValidationService& csvValidator_;
    HighchartsOptionsBuilder& optionsBuilder_;
    ChartExportService& exporter_;
    QuotaService& quotaService_;
};

class PaymentApplicationService final : public PaymentService {
public:
    PaymentApplicationService(Data::UserProfileRepository& userRepo,
                              Data::PaymentTransactionRepository& txRepo,
                              PaymentGatewayClient& gatewayClient,
                              EmailNotificationService& emailer);

    std::vector<Data::QuotaPackage> listQuotaPackages() const override;

    PurchaseQuotaResult startPurchase(const PurchaseQuotaRequest& request) override;

    void handleGatewayWebhook(const std::string& gatewayName,
                              const std::string& webhookPayload) override;

private:
    Data::UserProfileRepository& userRepo_;
    Data::PaymentTransactionRepository& txRepo_;
    PaymentGatewayClient& gatewayClient_;
    EmailNotificationService& emailer_;
};

class ProfileApplicationService final : public ProfileService {
public:
    ProfileApplicationService(Data::UserProfileRepository& userRepo);

    UserProfileView getProfile(const std::string& userId) const override;

private:
    Data::UserProfileRepository& userRepo_;
};

} // namespace Business

namespace Presentation {

// ---------- HTTP Models ----------
enum class HttpMethod : std::uint8_t {
    GET,
    POST,
    DELETE_
};

struct HttpRequest {
    HttpMethod method{HttpMethod::GET};
    std::string path;
    std::string queryString;
    std::string body;
    std::vector<std::pair<std::string, std::string>> headers;
};

struct HttpResponse {
    int statusCode{200};
    std::string contentType{"application/json"};
    std::string body;
    std::vector<std::pair<std::string, std::string>> headers;
};

struct SessionContext {
    std::string userId;
    bool authenticated{false};
};

// ---------- Presentation Utilities ----------
class JsonSerializer {
public:
    virtual ~JsonSerializer() = default;

    virtual std::string toJson(const Business::UserProfileView& view) const = 0;
    virtual std::string toJson(const std::vector<Business::ChartHistoryItem>& items) const = 0;
    virtual std::string toJson(const Business::PurchaseQuotaResult& result) const = 0;
    virtual std::string toJson(const Data::CsvValidationResult& result) const = 0;
};

class SessionManager {
public:
    virtual ~SessionManager() = default;

    virtual SessionContext resolveSession(const HttpRequest& request) const = 0;
};

// ---------- Controllers ----------
class WebAuthController {
public:
    WebAuthController(Business::AuthService& authService,
                      SessionManager& sessionManager,
                      JsonSerializer& json);

    HttpResponse postGoogleLogin(const HttpRequest& request);

private:
    Business::AuthService& authService_;
    SessionManager& sessionManager_;
    JsonSerializer& json_;
};

class WebTemplateController {
public:
    WebTemplateController(Business::TemplateService& templateService,
                          SessionManager& sessionManager);

    HttpResponse getSupportedChartTypes(const HttpRequest& request);
    HttpResponse getCsvTemplate(const HttpRequest& request);

private:
    Business::TemplateService& templateService_;
    SessionManager& sessionManager_;
};

class WebChartController {
public:
    WebChartController(Business::ChartService& chartService,
                       Business::CsvValidationService& csvValidator,
                       SessionManager& sessionManager,
                       JsonSerializer& json);

    HttpResponse postValidateCsv(const HttpRequest& request);
    HttpResponse postRenderPreview(const HttpRequest& request);
    HttpResponse postGenerateChart(const HttpRequest& request);

    HttpResponse getHistory(const HttpRequest& request);
    HttpResponse getDownload(const HttpRequest& request);
    HttpResponse deleteChart(const HttpRequest& request);

private:
    Business::ChartService& chartService_;
    Business::CsvValidationService& csvValidator_;
    SessionManager& sessionManager_;
    JsonSerializer& json_;
};

class WebQuotaController {
public:
    WebQuotaController(Business::PaymentService& paymentService,
                       SessionManager& sessionManager,
                       JsonSerializer& json);

    HttpResponse getQuotaPackages(const HttpRequest& request);
    HttpResponse postPurchase(const HttpRequest& request);
    HttpResponse postPaymentWebhook(const HttpRequest& request);

private:
    Business::PaymentService& paymentService_;
    SessionManager& sessionManager_;
    JsonSerializer& json_;
};

class WebProfileController {
public:
    WebProfileController(Business::ProfileService& profileService,
                         SessionManager& sessionManager,
                         JsonSerializer& json);

    HttpResponse getMyProfile(const HttpRequest& request);

private:
    Business::ProfileService& profileService_;
    SessionManager& sessionManager_;
    JsonSerializer& json_;
};

// ---------- Router / Application ----------
class WebRouter {
public:
    WebRouter(WebAuthController& auth,
              WebTemplateController& tmpl,
              WebChartController& chart,
              WebQuotaController& quota,
              WebProfileController& profile);

    HttpResponse route(const HttpRequest& request);

private:
    WebAuthController& auth_;
    WebTemplateController& tmpl_;
    WebChartController& chart_;
    WebQuotaController& quota_;
    WebProfileController& profile_;
};

} // namespace Presentation