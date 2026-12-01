#pragma once

#include <cstdint>
#include <string>
#include <vector>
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
    std::string userId; // internal id
    std::string name;   // from Google
    std::string email;  // from Google
    std::string profilePictureUrl; // from Google
    std::int32_t remainingQuota{0};
    std::chrono::system_clock::time_point createdAt{};
    std::chrono::system_clock::time_point lastLoginAt{};
};

class DataChartEntity final {
public:
    std::string chartId;
    std::string ownerUserId;
    DataChartType type{DataChartType::BasicLine};
    std::chrono::system_clock::time_point createdAt{};
    std::string highchartsJson; // stored Highcharts chart object (JSON)
};

class DataChartAssetEntity final {
public:
    std::string assetId;
    std::string chartId;
    DataExportFormat format{DataExportFormat::PNG};
    std::string storageUri; // path/url in storage
    std::chrono::system_clock::time_point createdAt{};
};

class DataQuotaTransactionEntity final {
public:
    std::string transactionId;
    std::string userId;
    std::int32_t purchasedQuota{0};
    std::string paymentProvider; // e.g., Stripe/PayPal
    std::string providerPaymentId;
    DataPaymentStatus status{DataPaymentStatus::Pending};
    std::chrono::system_clock::time_point createdAt{};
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
    virtual void UpdateRemainingQuota(const std::string& userId, std::int32_t newRemainingQuota) = 0;
};

class DataChartRepository {
public:
    virtual ~DataChartRepository() = default;

    virtual void Create(const DataChartEntity& chart) = 0;
    virtual std::optional<DataChartEntity> FindById(const std::string& chartId) const = 0;
    virtual std::vector<DataChartEntity> ListByOwner(const std::string& ownerUserId) const = 0;
    virtual void DeleteById(const std::string& chartId) = 0;
};

class DataChartAssetRepository {
public:
    virtual ~DataChartAssetRepository() = default;

    virtual void Create(const DataChartAssetEntity& asset) = 0;
    virtual std::vector<DataChartAssetEntity> ListByChartId(const std::string& chartId) const = 0;
    virtual std::optional<DataChartAssetEntity> FindByChartIdAndFormat(const std::string& chartId,
                                                                       DataExportFormat format) const = 0;
    virtual void DeleteByChartId(const std::string& chartId) = 0;
};

class DataQuotaTransactionRepository {
public:
    virtual ~DataQuotaTransactionRepository() = default;

    virtual void Create(const DataQuotaTransactionEntity& tx) = 0;
    virtual std::optional<DataQuotaTransactionEntity> FindById(const std::string& transactionId) const = 0;
    virtual std::vector<DataQuotaTransactionEntity> ListByUserId(const std::string& userId) const = 0;
    virtual void UpdateStatus(const std::string& transactionId, DataPaymentStatus status) = 0;
};

// ---------- Storage / Infrastructure Abstractions ----------
class DataBinaryObjectStorage {
public:
    virtual ~DataBinaryObjectStorage() = default;

    virtual std::string PutObject(const std::string& key,
                                  const std::vector<std::uint8_t>& bytes,
                                  const std::string& contentType) = 0; // returns storageUri
    virtual std::vector<std::uint8_t> GetObject(const std::string& storageUri) const = 0;
    virtual void DeleteObject(const std::string& storageUri) = 0;
};

} // namespace Data

namespace Business {

// Forward declarations for cross-namespace dependencies
class BusinessUserProfileService;
class BusinessChartService;
class BusinessQuotaService;
class BusinessPaymentService;
class BusinessTemplateService;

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

// Forward declarations for Data dependencies
namespace Data {
class DataUserProfileRepository;
class DataChartRepository;
class DataChartAssetRepository;
class DataQuotaTransactionRepository;
class DataBinaryObjectStorage;
enum class DataChartType : std::uint8_t;
enum class DataExportFormat : std::uint8_t;
enum class DataPaymentStatus : std::uint8_t;
class DataUserProfileEntity;
class DataChartEntity;
class DataChartAssetEntity;
class DataQuotaTransactionEntity;
} // namespace Data

// ---------- Business DTOs / Models ----------
class BusinessGoogleIdentity final {
public:
    std::string googleSubject; // stable Google user id
    std::string name;
    std::string email;
    std::string pictureUrl;
};

class BusinessUserProfileView final {
public:
    std::string userId;
    std::string name;
    std::string email;
    std::string profilePictureUrl;
    std::int32_t remainingQuota{0};
    std::chrono::system_clock::time_point createdAt{};
    std::chrono::system_clock::time_point lastLoginAt{};
};

class BusinessCsvTemplate final {
public:
    Data::DataChartType chartType{};
    std::string filename;
    std::string csvContent; // headers + sample rows + guidelines
};

class BusinessCsvUpload final {
public:
    Data::DataChartType chartType{};
    std::string originalFilename;
    std::string csvContent;
};

class BusinessCsvValidationError final {
public:
    std::string message;
    std::optional<std::size_t> rowIndex;
    std::optional<std::size_t> columnIndex;
    std::optional<std::string> columnName;
};

class BusinessCsvValidationResult final {
public:
    bool valid{false};
    std::vector<BusinessCsvValidationError> errors;
};

class BusinessHighchartsConfig final {
public:
    std::string json; // Highcharts configuration JSON
};

class BusinessChartPreview final {
public:
    Data::DataChartType chartType{};
    BusinessHighchartsConfig config;
};

class BusinessChartRecord final {
public:
    std::string chartId;
    std::string ownerUserId;
    Data::DataChartType chartType{};
    std::chrono::system_clock::time_point createdAt{};
    std::string previewSvgDataUri; // lightweight preview representation
};

class BusinessChartAssetDescriptor final {
public:
    Data::DataExportFormat format{};
    std::string storageUri;
};

class BusinessChartDetails final {
public:
    BusinessChartRecord record;
    BusinessHighchartsConfig config;
    std::vector<BusinessChartAssetDescriptor> assets;
};

class BusinessQuotaPackage final {
public:
    std::string packageId;
    std::int32_t quotaAmount{0};
    std::int64_t priceCents{0};
    std::string currency; // e.g., "USD"
    std::string displayName;
};

class BusinessPaymentRequest final {
public:
    std::string userId;
    BusinessQuotaPackage package;
    std::string successReturnUrl;
    std::string cancelReturnUrl;
};

class BusinessPaymentRedirect final {
public:
    std::string transactionId;
    std::string redirectUrl; // payment gateway URL
};

class BusinessPaymentResult final {
public:
    std::string transactionId;
    Data::DataPaymentStatus status{};
    std::string providerPaymentId;
};

// ---------- Domain Services ----------
class BusinessAuthService {
public:
    virtual ~BusinessAuthService() = default;

    virtual BusinessGoogleIdentity VerifyGoogleIdToken(const std::string& idToken) const = 0;
};

class BusinessUserProfileService {
public:
    BusinessUserProfileService(Data::DataUserProfileRepository& userRepo);

    BusinessUserProfileView UpsertFromGoogleIdentity(const BusinessGoogleIdentity& identity,
                                                     const std::chrono::system_clock::time_point& now);
    BusinessUserProfileView GetProfile(const std::string& userId) const;

private:
    Data::DataUserProfileRepository& userRepo_;
};

class BusinessQuotaService {
public:
    BusinessQuotaService(Data::DataUserProfileRepository& userRepo);

    bool HasQuota(const std::string& userId) const;
    void ConsumeOneQuotaOrThrow(const std::string& userId);
    void AddQuota(const std::string& userId, std::int32_t amount);

private:
    Data::DataUserProfileRepository& userRepo_;
};

class BusinessTemplateService {
public:
    BusinessTemplateService();

    std::vector<Data::DataChartType> ListSupportedChartTypes() const;
    BusinessCsvTemplate BuildTemplate(Data::DataChartType chartType) const;

private:
    std::string BuildBasicLineTemplate() const;
    std::string BuildLineWithAnnotationsTemplate() const;
    std::string BuildBasicColumnTemplate() const;
};

class BusinessCsvValidator {
public:
    BusinessCsvValidator();

    BusinessCsvValidationResult Validate(const BusinessCsvUpload& upload) const;

private:
    BusinessCsvValidationResult ValidateHeaders(const BusinessCsvUpload& upload) const;
    BusinessCsvValidationResult ValidateDataTypes(const BusinessCsvUpload& upload) const;
    BusinessCsvValidationResult ValidateMandatoryFields(const BusinessCsvUpload& upload) const;
};

class BusinessHighchartsConfigBuilder {
public:
    BusinessHighchartsConfigBuilder();

    BusinessHighchartsConfig BuildFromCsv(const BusinessCsvUpload& upload) const;
};

class BusinessChartExporter {
public:
    virtual ~BusinessChartExporter() = default;

    virtual std::vector<std::uint8_t> Export(const BusinessHighchartsConfig& config,
                                             Data::DataExportFormat format) const = 0;
    virtual std::string ContentTypeFor(Data::DataExportFormat format) const = 0;
    virtual std::string FileExtensionFor(Data::DataExportFormat format) const = 0;
};

class BusinessChartService {
public:
    BusinessChartService(Data::DataChartRepository& chartRepo,
                         Data::DataChartAssetRepository& assetRepo,
                         Data::DataBinaryObjectStorage& storage,
                         BusinessQuotaService& quotaService,
                         BusinessCsvValidator& csvValidator,
                         BusinessHighchartsConfigBuilder& configBuilder,
                         BusinessChartExporter& exporter);

    BusinessCsvValidationResult ValidateCsv(const BusinessCsvUpload& upload) const;
    BusinessChartPreview BuildPreview(const BusinessCsvUpload& upload) const;

    // Generates chart, saves assets (PDF/PNG/SVG/HTML), decrements quota by 1
    BusinessChartDetails GenerateAndPersist(const std::string& userId,
                                           const BusinessCsvUpload& upload,
                                           const std::chrono::system_clock::time_point& now);

    std::vector<BusinessChartRecord> ListHistory(const std::string& userId) const;
    BusinessChartDetails GetChartDetails(const std::string& userId, const std::string& chartId) const;

    std::vector<std::uint8_t> DownloadAsset(const std::string& userId,
                                            const std::string& chartId,
                                            Data::DataExportFormat format) const;

    void DeleteChart(const std::string& userId, const std::string& chartId);

private:
    Data::DataChartRepository& chartRepo_;
    Data::DataChartAssetRepository& assetRepo_;
    Data::DataBinaryObjectStorage& storage_;
    BusinessQuotaService& quotaService_;
    BusinessCsvValidator& csvValidator_;
    BusinessHighchartsConfigBuilder& configBuilder_;
    BusinessChartExporter& exporter_;
};

class BusinessPaymentGateway {
public:
    virtual ~BusinessPaymentGateway() = default;

    virtual BusinessPaymentRedirect CreateCheckoutSession(const BusinessPaymentRequest& request) = 0;
    virtual BusinessPaymentResult VerifyAndParseCallback(const std::string& callbackPayload) const = 0;
};

class BusinessEmailService {
public:
    virtual ~BusinessEmailService() = default;

    virtual void SendReceiptEmail(const std::string& toEmail,
                                  const std::string& subject,
                                  const std::string& body) = 0;
};

class BusinessPaymentService {
public:
    BusinessPaymentService(Data::DataQuotaTransactionRepository& txRepo,
                           BusinessPaymentGateway& gateway,
                           BusinessQuotaService& quotaService,
                           BusinessEmailService& emailService,
                           Data::DataUserProfileRepository& userRepo);

    std::vector<BusinessQuotaPackage> ListQuotaPackages() const;

    BusinessPaymentRedirect StartPurchase(const BusinessPaymentRequest& request,
                                          const std::chrono::system_clock::time_point& now);

    // Called by webhook/callback handler
    void HandlePaymentCallback(const std::string& callbackPayload,
                               const std::chrono::system_clock::time_point& now);

private:
    Data::DataQuotaTransactionRepository& txRepo_;
    BusinessPaymentGateway& gateway_;
    BusinessQuotaService& quotaService_;
    BusinessEmailService& emailService_;
    Data::DataUserProfileRepository& userRepo_;
};

} // namespace Business

namespace Presentation {

// Forward declarations for Business dependencies
namespace Business {
class BusinessAuthService;
class BusinessUserProfileService;
class BusinessTemplateService;
class BusinessChartService;
class BusinessPaymentService;
class BusinessCsvUpload;
class BusinessCsvTemplate;
class BusinessCsvValidationResult;
class BusinessChartPreview;
class BusinessChartRecord;
class BusinessChartDetails;
class BusinessUserProfileView;
class BusinessPaymentRequest;
class BusinessPaymentRedirect;
} // namespace Business

namespace Data {
enum class DataChartType : std::uint8_t;
enum class DataExportFormat : std::uint8_t;
} // namespace Data

// ---------- Presentation Models (API) ----------
class PresentationApiResponse final {
public:
    int httpStatus{200};
    std::string contentType{"application/json"};
    std::string body;
};

class PresentationAuthRequest final {
public:
    std::string googleIdToken;
};

class PresentationAuthResponse final {
public:
    std::string userId;
    std::string sessionToken; // opaque token for subsequent calls
};

class PresentationTemplateDownloadRequest final {
public:
    Data::DataChartType chartType{};
};

class PresentationTemplateDownloadResponse final {
public:
    std::string filename;
    std::string contentType{"text/csv"};
    std::string csvContent;
};

class PresentationChartUploadRequest final {
public:
    std::string sessionToken;
    Data::DataChartType chartType{};
    std::string originalFilename;
    std::string csvContent;
};

class PresentationChartValidateResponse final {
public:
    bool valid{false};
    std::vector<std::string> errors;
};

class PresentationChartPreviewResponse final {
public:
    std::string highchartsJson;
};

class PresentationChartGenerateResponse final {
public:
    std::string chartId;
};

class PresentationChartHistoryResponse final {
public:
    std::vector<std::string> chartIds;
};

class PresentationChartDetailsResponse final {
public:
    std::string chartId;
    std::string highchartsJson;
    std::vector<std::string> availableFormats; // "PDF","PNG","SVG","HTML"
};

class PresentationChartDownloadRequest final {
public:
    std::string sessionToken;
    std::string chartId;
    Data::DataExportFormat format{};
};

class PresentationBinaryDownloadResponse final {
public:
    std::string filename;
    std::string contentType;
    std::vector<std::uint8_t> bytes;
};

class PresentationChartDeleteRequest final {
public:
    std::string sessionToken;
    std::string chartId;
};

class PresentationProfileResponse final {
public:
    std::string name;
    std::string email;
    std::string profilePictureUrl;
    std::int32_t remainingQuota{0};
    std::string createdAtIso;
    std::string lastLoginAtIso;
};

class PresentationQuotaPackagesResponse final {
public:
    std::vector<std::string> packageIds;
};

class PresentationPurchaseQuotaRequest final {
public:
    std::string sessionToken;
    std::string packageId;
    std::string successReturnUrl;
    std::string cancelReturnUrl;
};

class PresentationPurchaseQuotaResponse final {
public:
    std::string transactionId;
    std::string redirectUrl;
};

class PresentationPaymentCallbackRequest final {
public:
    std::string callbackPayload;
};

// ---------- Session / Security ----------
class PresentationSession final {
public:
    std::string sessionToken;
    std::string userId;
    std::chrono::system_clock::time_point issuedAt{};
    std::chrono::system_clock::time_point expiresAt{};
};

class PresentationSessionManager {
public:
    virtual ~PresentationSessionManager() = default;

    virtual PresentationSession CreateSession(const std::string& userId,
                                              const std::chrono::system_clock::time_point& now) = 0;
    virtual std::optional<PresentationSession> ValidateSession(const std::string& sessionToken,
                                                               const std::chrono::system_clock::time_point& now) const = 0;
    virtual void RevokeSession(const std::string& sessionToken) = 0;
};

// ---------- Controllers (REST endpoints) ----------
class PresentationAuthController final {
public:
    PresentationAuthController(Business::BusinessAuthService& authService,
                               Business::BusinessUserProfileService& profileService,
                               PresentationSessionManager& sessionManager);

    PresentationApiResponse LoginWithGoogle(const PresentationAuthRequest& request,
                                            const std::chrono::system_clock::time_point& now);

private:
    Business::BusinessAuthService& authService_;
    Business::BusinessUserProfileService& profileService_;
    PresentationSessionManager& sessionManager_;
};

class PresentationTemplateController final {
public:
    PresentationTemplateController(Business::BusinessTemplateService& templateService,
                                   PresentationSessionManager& sessionManager);

    PresentationApiResponse ListSupportedChartTypes(const std::string& sessionToken,
                                                    const std::chrono::system_clock::time_point& now);

    PresentationTemplateDownloadResponse DownloadTemplate(const PresentationTemplateDownloadRequest& request,
                                                         const std::string& sessionToken,
                                                         const std::chrono::system_clock::time_point& now);

private:
    Business::BusinessTemplateService& templateService_;
    PresentationSessionManager& sessionManager_;
};

class PresentationChartController final {
public:
    PresentationChartController(Business::BusinessChartService& chartService,
                                PresentationSessionManager& sessionManager);

    PresentationChartValidateResponse ValidateCsv(const PresentationChartUploadRequest& request,
                                                 const std::chrono::system_clock::time_point& now);

    PresentationChartPreviewResponse PreviewChart(const PresentationChartUploadRequest& request,
                                                  const std::chrono::system_clock::time_point& now);

    PresentationChartGenerateResponse GenerateChart(const PresentationChartUploadRequest& request,
                                                    const std::chrono::system_clock::time_point& now);

    PresentationChartHistoryResponse ListHistory(const std::string& sessionToken,
                                                 const std::chrono::system_clock::time_point& now);

    PresentationChartDetailsResponse GetChartDetails(const std::string& sessionToken,
                                                    const std::string& chartId,
                                                    const std::chrono::system_clock::time_point& now);

    PresentationBinaryDownloadResponse DownloadChart(const PresentationChartDownloadRequest& request,
                                                    const std::chrono::system_clock::time_point& now);

    PresentationApiResponse DeleteChart(const PresentationChartDeleteRequest& request,
                                        const std::chrono::system_clock::time_point& now);

private:
    Business::BusinessChartService& chartService_;
    PresentationSessionManager& sessionManager_;
};

class PresentationQuotaController final {
public:
    PresentationQuotaController(Business::BusinessPaymentService& paymentService,
                                PresentationSessionManager& sessionManager);

    PresentationQuotaPackagesResponse ListPackages(const std::string& sessionToken,
                                                   const std::chrono::system_clock::time_point& now);

    PresentationPurchaseQuotaResponse Purchase(const PresentationPurchaseQuotaRequest& request,
                                               const std::chrono::system_clock::time_point& now);

    PresentationApiResponse PaymentCallback(const PresentationPaymentCallbackRequest& request,
                                            const std::chrono::system_clock::time_point& now);

private:
    Business::BusinessPaymentService& paymentService_;
    PresentationSessionManager& sessionManager_;
};

class PresentationProfileController final {
public:
    PresentationProfileController(Business::BusinessUserProfileService& profileService,
                                  PresentationSessionManager& sessionManager);

    PresentationProfileResponse GetMyProfile(const std::string& sessionToken,
                                            const std::chrono::system_clock::time_point& now);

private:
    Business::BusinessUserProfileService& profileService_;
    PresentationSessionManager& sessionManager_;
};

} // namespace Presentation