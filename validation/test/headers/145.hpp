#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <memory>
#include <optional>
#include <chrono>

namespace Data {

// ---------- Value Objects / Enums ----------
enum class ChartType : std::uint8_t {
    BasicLine = 0,
    LineWithAnnotations = 1,
    BasicColumn = 2
};

enum class ExportFormat : std::uint8_t {
    PDF = 0,
    PNG = 1,
    SVG = 2,
    HTML = 3
};

enum class PaymentStatus : std::uint8_t {
    Pending = 0,
    Succeeded = 1,
    Failed = 2,
    Canceled = 3
};

// ---------- Entities ----------
class UserProfileEntity final {
public:
    std::string userId; // internal id (maps to Google subject)
    std::string name;
    std::string profilePictureUrl;
    std::string email;
    std::int32_t remainingQuota{0};
    std::chrono::system_clock::time_point createdAt{};
    std::chrono::system_clock::time_point lastLoginAt{};

    UserProfileEntity() = default;
};

class ChartMetadataEntity final {
public:
    std::string chartId;
    std::string userId;
    ChartType type{ChartType::BasicLine};
    std::chrono::system_clock::time_point createdAt{};
    std::string highchartsJson; // Highcharts chart object serialized
    std::string title;

    ChartMetadataEntity() = default;
};

class ChartAssetEntity final {
public:
    std::string assetId;
    std::string chartId;
    ExportFormat format{ExportFormat::PNG};
    std::string storageUri; // path/url in storage
    std::chrono::system_clock::time_point createdAt{};

    ChartAssetEntity() = default;
};

class QuotaTransactionEntity final {
public:
    std::string transactionId;
    std::string userId;
    std::int32_t quotaAmount{0};
    std::string currency;
    std::int64_t amountMinor{0}; // cents
    PaymentStatus status{PaymentStatus::Pending};
    std::string paymentProvider;
    std::string providerReference;
    std::chrono::system_clock::time_point createdAt{};

    QuotaTransactionEntity() = default;
};

// ---------- Repository Interfaces ----------
class UserProfileRepository final {
public:
    UserProfileRepository() = default;
    ~UserProfileRepository() = default;

    std::optional<UserProfileEntity> findByUserId(const std::string& userId) const;
    std::optional<UserProfileEntity> findByEmail(const std::string& email) const;

    void upsert(const UserProfileEntity& profile);
    void updateLastLogin(const std::string& userId, std::chrono::system_clock::time_point ts);
    void incrementQuota(const std::string& userId, std::int32_t delta);
    bool decrementQuotaIfAvailable(const std::string& userId, std::int32_t amount);
};

class ChartRepository final {
public:
    ChartRepository() = default;
    ~ChartRepository() = default;

    void createChartMetadata(const ChartMetadataEntity& meta);
    std::optional<ChartMetadataEntity> findChartById(const std::string& chartId) const;
    std::vector<ChartMetadataEntity> listChartsForUser(const std::string& userId) const;
    void deleteChart(const std::string& chartId);
};

class ChartAssetRepository final {
public:
    ChartAssetRepository() = default;
    ~ChartAssetRepository() = default;

    void createAsset(const ChartAssetEntity& asset);
    std::optional<ChartAssetEntity> findAsset(const std::string& chartId, ExportFormat format) const;
    std::vector<ChartAssetEntity> listAssetsForChart(const std::string& chartId) const;
    void deleteAssetsForChart(const std::string& chartId);
};

class TransactionRepository final {
public:
    TransactionRepository() = default;
    ~TransactionRepository() = default;

    void createTransaction(const QuotaTransactionEntity& tx);
    std::optional<QuotaTransactionEntity> findByTransactionId(const std::string& transactionId) const;
    void updateStatus(const std::string& transactionId, PaymentStatus status, const std::string& providerReference);
};

class StorageGateway final {
public:
    StorageGateway() = default;
    ~StorageGateway() = default;

    // Stores bytes and returns a storage URI.
    std::string putObject(const std::string& key, const std::vector<std::uint8_t>& bytes, const std::string& contentType);
    std::vector<std::uint8_t> getObject(const std::string& uri) const;
    void deleteObject(const std::string& uri);
};

} // namespace Data

namespace Business {

// Forward declarations for cross-namespace dependencies
class GoogleOAuthClient;
class PaymentGatewayClient;
class EmailSenderClient;

} // namespace Business

namespace Presentation {

// Forward declarations for cross-namespace dependencies
class HttpRequest;
class HttpResponse;

} // namespace Presentation

namespace Business {

// ---------- DTOs / Requests / Responses ----------
class AuthenticatedUserInfo final {
public:
    std::string userId; // internal id (google subject)
    std::string name;
    std::string email;
    std::string profilePictureUrl;

    AuthenticatedUserInfo() = default;
};

class CsvTemplateDescriptor final {
public:
    Data::ChartType chartType{Data::ChartType::BasicLine};
    std::string fileName;
    std::string csvContent; // template content

    CsvTemplateDescriptor() = default;
};

class CsvUploadRequest final {
public:
    std::string userId;
    Data::ChartType chartType{Data::ChartType::BasicLine};
    std::string originalFileName;
    std::string csvContent;

    CsvUploadRequest() = default;
};

class CsvValidationError final {
public:
    std::string message;
    std::string columnName;
    std::int32_t rowIndex{-1};

    CsvValidationError() = default;
};

class CsvValidationResult final {
public:
    bool ok{false};
    std::vector<CsvValidationError> errors;

    CsvValidationResult() = default;
};

class ChartPreviewResult final {
public:
    Data::ChartType chartType{Data::ChartType::BasicLine};
    std::string highchartsJson; // preview chart object
    std::string previewHtml;    // optional rendered snippet

    ChartPreviewResult() = default;
};

class ChartCreationResult final {
public:
    std::string chartId;
    std::vector<Data::ExportFormat> exportedFormats;
    std::int32_t remainingQuota{0};

    ChartCreationResult() = default;
};

class ChartHistoryItem final {
public:
    std::string chartId;
    Data::ChartType chartType{Data::ChartType::BasicLine};
    std::chrono::system_clock::time_point createdAt{};
    std::string title;
    std::string previewAssetUri; // e.g., PNG thumbnail

    ChartHistoryItem() = default;
};

class ChartHistoryResult final {
public:
    std::vector<ChartHistoryItem> items;

    ChartHistoryResult() = default;
};

class ChartDownloadResult final {
public:
    std::string fileName;
    std::string contentType;
    std::vector<std::uint8_t> bytes;

    ChartDownloadResult() = default;
};

class UserProfileView final {
public:
    std::string name;
    std::string email;
    std::string profilePictureUrl;
    std::int32_t remainingQuota{0};
    std::chrono::system_clock::time_point createdAt{};
    std::chrono::system_clock::time_point lastLoginAt{};

    UserProfileView() = default;
};

class QuotaPackage final {
public:
    std::string packageId;
    std::int32_t quotaAmount{0};
    std::string currency;
    std::int64_t priceMinor{0};

    QuotaPackage() = default;
};

class PurchaseQuotaRequest final {
public:
    std::string userId;
    std::string packageId;

    PurchaseQuotaRequest() = default;
};

class PurchaseQuotaResult final {
public:
    std::string transactionId;
    Data::PaymentStatus status{Data::PaymentStatus::Pending};
    std::string redirectUrl; // payment gateway redirect

    PurchaseQuotaResult() = default;
};

class PaymentCallbackRequest final {
public:
    std::string transactionId;
    std::string providerReference;
    bool success{false};

    PaymentCallbackRequest() = default;
};

// ---------- Domain Services ----------
class CsvTemplateService final {
public:
    CsvTemplateService() = default;
    ~CsvTemplateService() = default;

    CsvTemplateDescriptor getTemplate(Data::ChartType chartType) const;
};

class CsvValidationService final {
public:
    CsvValidationService() = default;
    ~CsvValidationService() = default;

    CsvValidationResult validate(Data::ChartType chartType, const std::string& csvContent) const;
};

class HighchartsChartBuilder final {
public:
    HighchartsChartBuilder() = default;
    ~HighchartsChartBuilder() = default;

    // Converts validated CSV into Highcharts JSON chart object.
    std::string buildHighchartsJson(Data::ChartType chartType, const std::string& csvContent) const;
};

class ChartExportService final {
public:
    ChartExportService() = default;
    ~ChartExportService() = default;

    // Exports Highcharts JSON into bytes for a given format.
    std::vector<std::uint8_t> exportChart(Data::ExportFormat format, const std::string& highchartsJson) const;
    std::string contentTypeFor(Data::ExportFormat format) const;
    std::string fileExtensionFor(Data::ExportFormat format) const;
};

class QuotaPolicyService final {
public:
    QuotaPolicyService() = default;
    ~QuotaPolicyService() = default;

    bool canConsumeOne(const Data::UserProfileEntity& profile) const;
};

// ---------- External Integration Clients (Business tier) ----------
class GoogleOAuthClient final {
public:
    GoogleOAuthClient() = default;
    ~GoogleOAuthClient() = default;

    // Validates token and returns user info from Google.
    AuthenticatedUserInfo authenticateWithIdToken(const std::string& googleIdToken) const;
};

class PaymentGatewayClient final {
public:
    PaymentGatewayClient() = default;
    ~PaymentGatewayClient() = default;

    // Creates a payment session and returns redirect URL and provider reference.
    std::string createCheckoutSession(const std::string& transactionId,
                                     std::int64_t amountMinor,
                                     const std::string& currency,
                                     const std::string& description) const;

    // Verifies callback authenticity and status.
    bool verifyCallback(const std::string& transactionId, const std::string& providerReference) const;
};

class EmailSenderClient final {
public:
    EmailSenderClient() = default;
    ~EmailSenderClient() = default;

    void sendReceiptEmail(const std::string& toEmail,
                          const std::string& subject,
                          const std::string& body) const;
};

// ---------- Application Services (Use-case orchestration) ----------
class AuthApplicationService final {
public:
    AuthApplicationService(Data::UserProfileRepository& userRepo,
                           GoogleOAuthClient& oauthClient);

    AuthenticatedUserInfo loginWithGoogle(const std::string& googleIdToken);

private:
    Data::UserProfileRepository& userRepo_;
    GoogleOAuthClient& oauthClient_;
};

class ChartApplicationService final {
public:
    ChartApplicationService(Data::UserProfileRepository& userRepo,
                            Data::ChartRepository& chartRepo,
                            Data::ChartAssetRepository& assetRepo,
                            Data::StorageGateway& storage,
                            CsvValidationService& csvValidator,
                            HighchartsChartBuilder& chartBuilder,
                            ChartExportService& exporter,
                            QuotaPolicyService& quotaPolicy);

    ChartPreviewResult previewFromCsv(const CsvUploadRequest& request) const;

    // Validates, checks quota, generates chart, exports all formats, persists metadata/assets, decrements quota.
    ChartCreationResult createChartFromCsv(const CsvUploadRequest& request);

    ChartHistoryResult listHistory(const std::string& userId) const;

    ChartDownloadResult downloadChart(const std::string& userId,
                                      const std::string& chartId,
                                      Data::ExportFormat format) const;

    void deleteChart(const std::string& userId, const std::string& chartId);

private:
    Data::UserProfileRepository& userRepo_;
    Data::ChartRepository& chartRepo_;
    Data::ChartAssetRepository& assetRepo_;
    Data::StorageGateway& storage_;
    CsvValidationService& csvValidator_;
    HighchartsChartBuilder& chartBuilder_;
    ChartExportService& exporter_;
    QuotaPolicyService& quotaPolicy_;
};

class ProfileApplicationService final {
public:
    ProfileApplicationService(Data::UserProfileRepository& userRepo);

    UserProfileView getProfile(const std::string& userId) const;

private:
    Data::UserProfileRepository& userRepo_;
};

class QuotaStoreApplicationService final {
public:
    QuotaStoreApplicationService(Data::UserProfileRepository& userRepo,
                                 Data::TransactionRepository& txRepo,
                                 PaymentGatewayClient& paymentClient,
                                 EmailSenderClient& emailClient);

    std::vector<QuotaPackage> listPackages() const;

    PurchaseQuotaResult purchase(const PurchaseQuotaRequest& request);

    // Called by payment webhook/callback handler.
    void handlePaymentCallback(const PaymentCallbackRequest& callback);

private:
    Data::UserProfileRepository& userRepo_;
    Data::TransactionRepository& txRepo_;
    PaymentGatewayClient& paymentClient_;
    EmailSenderClient& emailClient_;
};

} // namespace Business

namespace Presentation {

// Forward declarations for cross-namespace dependencies
} // namespace Presentation

namespace Presentation {

// ---------- HTTP Abstractions ----------
class HttpRequest final {
public:
    std::string method;
    std::string path;
    std::string body;
    std::vector<std::pair<std::string, std::string>> headers;
    std::vector<std::pair<std::string, std::string>> query;

    HttpRequest() = default;
};

class HttpResponse final {
public:
    int statusCode{200};
    std::string contentType{"application/json"};
    std::string body;
    std::vector<std::pair<std::string, std::string>> headers;

    HttpResponse() = default;
};

// ---------- Controllers (REST) ----------
class AuthController final {
public:
    explicit AuthController(Business::AuthApplicationService& authApp);

    HttpResponse postGoogleLogin(const HttpRequest& req);

private:
    Business::AuthApplicationService& authApp_;
};

class TemplateController final {
public:
    explicit TemplateController(Business::CsvTemplateService& templateSvc);

    HttpResponse getCsvTemplate(const HttpRequest& req); // expects chartType in query

private:
    Business::CsvTemplateService& templateSvc_;
};

class ChartController final {
public:
    explicit ChartController(Business::ChartApplicationService& chartApp);

    HttpResponse postPreview(const HttpRequest& req);
    HttpResponse postGenerate(const HttpRequest& req);
    HttpResponse getHistory(const HttpRequest& req);
    HttpResponse getDownload(const HttpRequest& req); // chartId + format
    HttpResponse deleteChart(const HttpRequest& req); // chartId

private:
    Business::ChartApplicationService& chartApp_;
};

class ProfileController final {
public:
    explicit ProfileController(Business::ProfileApplicationService& profileApp);

    HttpResponse getMyProfile(const HttpRequest& req);

private:
    Business::ProfileApplicationService& profileApp_;
};

class QuotaController final {
public:
    explicit QuotaController(Business::QuotaStoreApplicationService& quotaApp);

    HttpResponse getPackages(const HttpRequest& req);
    HttpResponse postPurchase(const HttpRequest& req);
    HttpResponse postPaymentCallback(const HttpRequest& req);

private:
    Business::QuotaStoreApplicationService& quotaApp_;
};

// ---------- Presentation Utilities ----------
class RequestAuthContext final {
public:
    RequestAuthContext() = default;

    // Extracts authenticated userId from request (e.g., session/JWT header).
    std::optional<std::string> tryGetUserId(const HttpRequest& req) const;
};

class JsonSerializer final {
public:
    JsonSerializer() = default;

    // Minimal signatures for controller usage.
    std::string toJson(const Business::AuthenticatedUserInfo& dto) const;
    std::string toJson(const Business::CsvTemplateDescriptor& dto) const;
    std::string toJson(const Business::CsvValidationResult& dto) const;
    std::string toJson(const Business::ChartPreviewResult& dto) const;
    std::string toJson(const Business::ChartCreationResult& dto) const;
    std::string toJson(const Business::ChartHistoryResult& dto) const;
    std::string toJson(const Business::UserProfileView& dto) const;
    std::string toJson(const std::vector<Business::QuotaPackage>& dto) const;

    Business::CsvUploadRequest parseCsvUploadRequest(const std::string& jsonBody) const;
    Business::PurchaseQuotaRequest parsePurchaseQuotaRequest(const std::string& jsonBody) const;
    Business::PaymentCallbackRequest parsePaymentCallbackRequest(const std::string& jsonBody) const;
};

class Router final {
public:
    Router(AuthController& auth,
           TemplateController& tmpl,
           ChartController& chart,
           ProfileController& profile,
           QuotaController& quota);

    HttpResponse dispatch(const HttpRequest& req);

private:
    AuthController& auth_;
    TemplateController& tmpl_;
    ChartController& chart_;
    ProfileController& profile_;
    QuotaController& quota_;
};

} // namespace Presentation