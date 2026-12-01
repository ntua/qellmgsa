#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <map>
#include <optional>
#include <chrono>

namespace Data {

// ---------- Value Objects / Enums ----------
enum class DataChartType : std::uint8_t {
    BasicLine,
    LineWithAnnotations,
    BasicColumn
};

enum class DataExportFormat : std::uint8_t {
    PDF,
    PNG,
    SVG,
    HTML
};

enum class DataPaymentStatus : std::uint8_t {
    Pending,
    Succeeded,
    Failed,
    Canceled
};

// ---------- Entities ----------
class DataUserProfileEntity final {
public:
    std::string userId;
    std::string name;
    std::string email;
    std::string profilePictureUrl;
    std::int32_t remainingQuota{0};
    std::chrono::system_clock::time_point createdAt{};
    std::chrono::system_clock::time_point lastLoginAt{};

    DataUserProfileEntity() = default;
};

class DataChartMetadataEntity final {
public:
    std::string chartId;
    std::string ownerUserId;
    DataChartType chartType{DataChartType::BasicLine};
    std::chrono::system_clock::time_point createdAt{};
    std::string highchartsJson; // stored Highcharts chart object (JSON)

    DataChartMetadataEntity() = default;
};

class DataChartAssetEntity final {
public:
    std::string assetId;
    std::string chartId;
    DataExportFormat format{DataExportFormat::PNG};
    std::string storageUri; // path/url to stored file
    std::chrono::system_clock::time_point createdAt{};

    DataChartAssetEntity() = default;
};

class DataQuotaTransactionEntity final {
public:
    std::string transactionId;
    std::string userId;
    std::int32_t purchasedQuota{0};
    std::int64_t amountCents{0};
    std::string currency; // e.g., "USD"
    DataPaymentStatus status{DataPaymentStatus::Pending};
    std::string paymentProvider; // e.g., "Stripe"
    std::string providerReference;
    std::chrono::system_clock::time_point createdAt{};

    DataQuotaTransactionEntity() = default;
};

// ---------- Repository Interfaces ----------
class DataUserProfileRepository {
public:
    virtual ~DataUserProfileRepository() = default;

    virtual std::optional<DataUserProfileEntity> FindByUserId(const std::string& userId) const = 0;
    virtual std::optional<DataUserProfileEntity> FindByEmail(const std::string& email) const = 0;
    virtual void Upsert(const DataUserProfileEntity& profile) = 0;
    virtual void UpdateLastLogin(const std::string& userId,
                                 const std::chrono::system_clock::time_point& ts) = 0;
    virtual bool TryDecrementQuota(const std::string& userId, std::int32_t amount) = 0;
    virtual void IncrementQuota(const std::string& userId, std::int32_t amount) = 0;
};

class DataChartRepository {
public:
    virtual ~DataChartRepository() = default;

    virtual void CreateChartMetadata(const DataChartMetadataEntity& chart) = 0;
    virtual std::optional<DataChartMetadataEntity> FindChartById(const std::string& chartId) const = 0;
    virtual std::vector<DataChartMetadataEntity> ListChartsByUser(const std::string& userId) const = 0;
    virtual void DeleteChart(const std::string& chartId) = 0;
};

class DataChartAssetRepository {
public:
    virtual ~DataChartAssetRepository() = default;

    virtual void CreateAsset(const DataChartAssetEntity& asset) = 0;
    virtual std::optional<DataChartAssetEntity> FindAsset(const std::string& chartId,
                                                          DataExportFormat format) const = 0;
    virtual std::vector<DataChartAssetEntity> ListAssetsForChart(const std::string& chartId) const = 0;
    virtual void DeleteAssetsForChart(const std::string& chartId) = 0;
};

class DataTransactionRepository {
public:
    virtual ~DataTransactionRepository() = default;

    virtual void CreateTransaction(const DataQuotaTransactionEntity& tx) = 0;
    virtual std::optional<DataQuotaTransactionEntity> FindById(const std::string& transactionId) const = 0;
    virtual void UpdateStatus(const std::string& transactionId,
                              DataPaymentStatus status,
                              const std::string& providerReference) = 0;
    virtual std::vector<DataQuotaTransactionEntity> ListByUser(const std::string& userId) const = 0;
};

// ---------- Storage / Infrastructure Interfaces ----------
class DataFileStorageGateway {
public:
    virtual ~DataFileStorageGateway() = default;

    virtual std::string SaveBytes(const std::string& logicalPath,
                                 const std::vector<std::uint8_t>& bytes,
                                 const std::string& contentType) = 0; // returns storageUri
    virtual std::vector<std::uint8_t> LoadBytes(const std::string& storageUri) const = 0;
    virtual void Delete(const std::string& storageUri) = 0;
};

} // namespace Data

namespace Business {

// Forward declarations for cross-namespace dependencies
class BusinessUserProfileService;
class BusinessChartService;
class BusinessQuotaService;
class BusinessTemplateService;
class BusinessAuthService;

} // namespace Business

namespace Presentation {

// Forward declarations for cross-namespace dependencies
class PresentationAuthController;
class PresentationTemplateController;
class PresentationChartController;
class PresentationQuotaController;
class PresentationProfileController;

} // namespace Presentation

namespace Business {

// ---------- Business Enums / DTOs ----------
enum class BusinessChartType : std::uint8_t {
    BasicLine,
    LineWithAnnotations,
    BasicColumn
};

enum class BusinessExportFormat : std::uint8_t {
    PDF,
    PNG,
    SVG,
    HTML
};

enum class BusinessPaymentProvider : std::uint8_t {
    Stripe,
    PayPal
};

enum class BusinessPaymentState : std::uint8_t {
    Pending,
    Succeeded,
    Failed,
    Canceled
};

class BusinessUserProfileDTO final {
public:
    std::string userId;
    std::string name;
    std::string email;
    std::string profilePictureUrl;
    std::int32_t remainingQuota{0};
    std::chrono::system_clock::time_point createdAt{};
    std::chrono::system_clock::time_point lastLoginAt{};

    BusinessUserProfileDTO() = default;
};

class BusinessChartSummaryDTO final {
public:
    std::string chartId;
    BusinessChartType chartType{BusinessChartType::BasicLine};
    std::chrono::system_clock::time_point createdAt{};
    std::string previewAssetUri; // optional: points to a PNG/SVG preview if available

    BusinessChartSummaryDTO() = default;
};

class BusinessChartDetailDTO final {
public:
    std::string chartId;
    std::string ownerUserId;
    BusinessChartType chartType{BusinessChartType::BasicLine};
    std::chrono::system_clock::time_point createdAt{};
    std::string highchartsJson;
    std::map<BusinessExportFormat, std::string> assetUrisByFormat;

    BusinessChartDetailDTO() = default;
};

class BusinessCsvValidationError final {
public:
    std::string message;
    std::size_t rowIndex{0};    // 1-based if applicable
    std::string columnName;

    BusinessCsvValidationError() = default;
};

class BusinessCsvValidationResult final {
public:
    bool ok{false};
    std::vector<BusinessCsvValidationError> errors;

    BusinessCsvValidationResult() = default;
};

class BusinessChartGenerationRequest final {
public:
    std::string userId;
    BusinessChartType chartType{BusinessChartType::BasicLine};
    std::string csvContent; // raw CSV text
    bool saveAllFormats{true};

    BusinessChartGenerationRequest() = default;
};

class BusinessChartGenerationResult final {
public:
    bool ok{false};
    std::string chartId;
    std::string highchartsJson;
    std::map<BusinessExportFormat, std::string> assetUrisByFormat;
    std::vector<BusinessCsvValidationError> validationErrors;
    std::string failureReason;

    BusinessChartGenerationResult() = default;
};

class BusinessQuotaPurchaseRequest final {
public:
    std::string userId;
    std::int32_t quotaToPurchase{0};
    std::int64_t amountCents{0};
    std::string currency;
    BusinessPaymentProvider provider{BusinessPaymentProvider::Stripe};

    BusinessQuotaPurchaseRequest() = default;
};

class BusinessQuotaPurchaseResult final {
public:
    bool ok{false};
    std::string transactionId;
    BusinessPaymentState state{BusinessPaymentState::Pending};
    std::string redirectUrl; // payment gateway redirect
    std::string failureReason;

    BusinessQuotaPurchaseResult() = default;
};

// ---------- External Gateways ----------
class BusinessGoogleOAuthGateway {
public:
    virtual ~BusinessGoogleOAuthGateway() = default;

    virtual bool VerifyIdToken(const std::string& idToken) const = 0;
    virtual std::string ExtractEmail(const std::string& idToken) const = 0;
    virtual std::string ExtractName(const std::string& idToken) const = 0;
    virtual std::string ExtractPictureUrl(const std::string& idToken) const = 0;
    virtual std::string ExtractSubjectUserId(const std::string& idToken) const = 0;
};

class BusinessPaymentGateway {
public:
    virtual ~BusinessPaymentGateway() = default;

    virtual std::string CreateCheckoutSession(const std::string& transactionId,
                                              std::int64_t amountCents,
                                              const std::string& currency,
                                              const std::string& description,
                                              const std::string& successUrl,
                                              const std::string& cancelUrl) = 0; // returns redirectUrl

    virtual BusinessPaymentState VerifyPayment(const std::string& providerReference) const = 0;
};

class BusinessEmailGateway {
public:
    virtual ~BusinessEmailGateway() = default;

    virtual void SendReceiptEmail(const std::string& toEmail,
                                  const std::string& subject,
                                  const std::string& body) = 0;
};

// ---------- CSV / Template / Chart Rendering ----------
class BusinessCsvTemplateService {
public:
    virtual ~BusinessCsvTemplateService() = default;

    virtual std::string GetTemplateCsv(BusinessChartType type) const = 0;
    virtual std::vector<std::string> GetExpectedHeaders(BusinessChartType type) const = 0;
};

class BusinessCsvParser {
public:
    virtual ~BusinessCsvParser() = default;

    virtual std::vector<std::vector<std::string>> Parse(const std::string& csvContent) const = 0;
};

class BusinessCsvValidator {
public:
    virtual ~BusinessCsvValidator() = default;

    virtual BusinessCsvValidationResult Validate(BusinessChartType type,
                                                 const std::string& csvContent) const = 0;
};

class BusinessHighchartsSpecBuilder {
public:
    virtual ~BusinessHighchartsSpecBuilder() = default;

    virtual std::string BuildHighchartsJson(BusinessChartType type,
                                            const std::string& csvContent) const = 0;
};

class BusinessChartExporter {
public:
    virtual ~BusinessChartExporter() = default;

    virtual std::vector<std::uint8_t> Export(BusinessExportFormat format,
                                             const std::string& highchartsJson) const = 0;
    virtual std::string ContentTypeFor(BusinessExportFormat format) const = 0;
    virtual std::string FileExtensionFor(BusinessExportFormat format) const = 0;
};

// ---------- Core Services ----------
class BusinessAuthService final {
public:
    BusinessAuthService(BusinessGoogleOAuthGateway& oauthGateway,
                        Data::DataUserProfileRepository& userRepo);

    BusinessUserProfileDTO LoginWithGoogleIdToken(const std::string& idToken);

private:
    BusinessGoogleOAuthGateway& oauth_;
    Data::DataUserProfileRepository& users_;
};

class BusinessUserProfileService final {
public:
    BusinessUserProfileService(Data::DataUserProfileRepository& userRepo);

    BusinessUserProfileDTO GetProfile(const std::string& userId) const;

private:
    Data::DataUserProfileRepository& users_;
};

class BusinessTemplateService final {
public:
    BusinessTemplateService(BusinessCsvTemplateService& templateSvc);

    std::string DownloadTemplateCsv(BusinessChartType type) const;

private:
    BusinessCsvTemplateService& templates_;
};

class BusinessQuotaService final {
public:
    BusinessQuotaService(Data::DataUserProfileRepository& userRepo,
                         Data::DataTransactionRepository& txRepo,
                         BusinessPaymentGateway& paymentGateway,
                         BusinessEmailGateway& emailGateway);

    bool HasQuota(const std::string& userId) const;
    bool TryConsumeOneQuota(const std::string& userId);

    BusinessQuotaPurchaseResult StartPurchase(const BusinessQuotaPurchaseRequest& req,
                                              const std::string& successUrl,
                                              const std::string& cancelUrl);

    BusinessQuotaPurchaseResult ConfirmPurchase(const std::string& transactionId,
                                                const std::string& providerReference);

private:
    Data::DataUserProfileRepository& users_;
    Data::DataTransactionRepository& txs_;
    BusinessPaymentGateway& payments_;
    BusinessEmailGateway& email_;
};

class BusinessChartService final {
public:
    BusinessChartService(Data::DataChartRepository& chartRepo,
                         Data::DataChartAssetRepository& assetRepo,
                         Data::DataFileStorageGateway& storage,
                         BusinessCsvValidator& validator,
                         BusinessHighchartsSpecBuilder& specBuilder,
                         BusinessChartExporter& exporter,
                         BusinessQuotaService& quotaService);

    BusinessChartGenerationResult GenerateFromCsv(const BusinessChartGenerationRequest& req);

    std::vector<BusinessChartSummaryDTO> ListHistory(const std::string& userId) const;
    BusinessChartDetailDTO GetChartDetail(const std::string& userId, const std::string& chartId) const;

    std::vector<std::uint8_t> DownloadChartAsset(const std::string& userId,
                                                 const std::string& chartId,
                                                 BusinessExportFormat format) const;

    void DeleteChart(const std::string& userId, const std::string& chartId);

private:
    Data::DataChartRepository& charts_;
    Data::DataChartAssetRepository& assets_;
    Data::DataFileStorageGateway& storage_;
    BusinessCsvValidator& validator_;
    BusinessHighchartsSpecBuilder& specBuilder_;
    BusinessChartExporter& exporter_;
    BusinessQuotaService& quota_;
};

} // namespace Business

namespace Presentation {

// ---------- Presentation Models ----------
class PresentationHttpRequest final {
public:
    std::string method;
    std::string path;
    std::map<std::string, std::string> headers;
    std::map<std::string, std::string> query;
    std::string body;

    PresentationHttpRequest() = default;
};

class PresentationHttpResponse final {
public:
    int statusCode{200};
    std::map<std::string, std::string> headers;
    std::string body;
    std::vector<std::uint8_t> binaryBody;

    PresentationHttpResponse() = default;
};

class PresentationSessionContext final {
public:
    std::string userId;
    std::string email;
    bool authenticated{false};

    PresentationSessionContext() = default;
};

class PresentationChartHistoryItemVM final {
public:
    std::string chartId;
    std::string chartTypeLabel;
    std::string createdAtIso;
    std::string previewUri;

    PresentationChartHistoryItemVM() = default;
};

class PresentationProfileVM final {
public:
    std::string name;
    std::string email;
    std::string profilePictureUrl;
    std::string quotaLabel; // e.g., "15 remaining"
    std::string createdAtIso;
    std::string lastLoginIso;

    PresentationProfileVM() = default;
};

// ---------- Controllers (REST) ----------
class PresentationAuthController final {
public:
    PresentationAuthController(Business::BusinessAuthService& authService);

    PresentationHttpResponse PostGoogleLogin(const PresentationHttpRequest& req);

private:
    Business::BusinessAuthService& auth_;
};

class PresentationTemplateController final {
public:
    PresentationTemplateController(Business::BusinessTemplateService& templateService);

    PresentationHttpResponse GetTemplateCsv(const PresentationHttpRequest& req);

private:
    Business::BusinessTemplateService& templates_;
};

class PresentationChartController final {
public:
    PresentationChartController(Business::BusinessChartService& chartService);

    PresentationHttpResponse PostUploadCsvGenerate(const PresentationHttpRequest& req);
    PresentationHttpResponse GetHistory(const PresentationHttpRequest& req);
    PresentationHttpResponse GetChartDetail(const PresentationHttpRequest& req);
    PresentationHttpResponse GetDownloadAsset(const PresentationHttpRequest& req);
    PresentationHttpResponse DeleteChart(const PresentationHttpRequest& req);

private:
    Business::BusinessChartService& charts_;
};

class PresentationQuotaController final {
public:
    PresentationQuotaController(Business::BusinessQuotaService& quotaService);

    PresentationHttpResponse PostStartPurchase(const PresentationHttpRequest& req);
    PresentationHttpResponse PostConfirmPurchase(const PresentationHttpRequest& req);

private:
    Business::BusinessQuotaService& quota_;
};

class PresentationProfileController final {
public:
    PresentationProfileController(Business::BusinessUserProfileService& profileService);

    PresentationHttpResponse GetMyProfile(const PresentationHttpRequest& req);

private:
    Business::BusinessUserProfileService& profiles_;
};

// ---------- Routing / Middleware ----------
class PresentationAuthMiddleware final {
public:
    PresentationAuthMiddleware();

    PresentationSessionContext ResolveSession(const PresentationHttpRequest& req) const;
    bool RequireAuthenticated(const PresentationSessionContext& session) const;

private:
    std::string authHeaderName_;
};

class PresentationRouter final {
public:
    PresentationRouter(PresentationAuthController& authController,
                       PresentationTemplateController& templateController,
                       PresentationChartController& chartController,
                       PresentationQuotaController& quotaController,
                       PresentationProfileController& profileController,
                       PresentationAuthMiddleware& authMiddleware);

    PresentationHttpResponse Dispatch(const PresentationHttpRequest& req);

private:
    PresentationAuthController& auth_;
    PresentationTemplateController& templates_;
    PresentationChartController& charts_;
    PresentationQuotaController& quota_;
    PresentationProfileController& profile_;
    PresentationAuthMiddleware& middleware_;
};

} // namespace Presentation