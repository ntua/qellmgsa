#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <optional>
#include <memory>
#include <chrono>

namespace Data {

// ---------- Common Types ----------
enum class ChartType : std::uint8_t {
    BasicLine = 0,
    LineWithAnnotations = 1,
    BasicColumn = 2
};

enum class ChartFormat : std::uint8_t {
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

// ---------- Entities / Records ----------
class DataUserProfileRecord final {
public:
    std::string userId; // internal id
    std::string googleSubject; // stable Google "sub"
    std::string name;
    std::string email;
    std::string profilePictureUrl;
    std::int32_t remainingQuota{0};
    std::chrono::system_clock::time_point createdAt{};
    std::chrono::system_clock::time_point lastLoginAt{};

    DataUserProfileRecord() = default;
};

class DataChartMetadataRecord final {
public:
    std::string chartId;
    std::string userId;
    ChartType type{ChartType::BasicLine};
    std::chrono::system_clock::time_point createdAt{};
    std::string highchartsJson; // chart options/data as JSON
    std::string title;

    DataChartMetadataRecord() = default;
};

class DataChartAssetRecord final {
public:
    std::string assetId;
    std::string chartId;
    ChartFormat format{ChartFormat::PNG};
    std::string storageUri; // path/url in object storage
    std::string contentType;
    std::uint64_t sizeBytes{0};

    DataChartAssetRecord() = default;
};

class DataPaymentTransactionRecord final {
public:
    std::string transactionId;
    std::string userId;
    std::int32_t quotaPurchased{0};
    std::int64_t amountCents{0};
    std::string currency; // e.g., "USD"
    PaymentStatus status{PaymentStatus::Pending};
    std::string paymentProvider; // e.g., "Stripe"
    std::string providerReference;
    std::chrono::system_clock::time_point createdAt{};

    DataPaymentTransactionRecord() = default;
};

// ---------- Repository Interfaces ----------
class DataUserProfileRepository {
public:
    virtual ~DataUserProfileRepository() = default;

    virtual std::optional<DataUserProfileRecord> findByUserId(const std::string& userId) const = 0;
    virtual std::optional<DataUserProfileRecord> findByGoogleSubject(const std::string& googleSubject) const = 0;

    virtual DataUserProfileRecord upsertFromGoogle(
        const std::string& googleSubject,
        const std::string& name,
        const std::string& email,
        const std::string& profilePictureUrl,
        const std::chrono::system_clock::time_point& loginAt
    ) = 0;

    virtual void updateRemainingQuota(const std::string& userId, std::int32_t newRemainingQuota) = 0;
    virtual void updateLastLogin(const std::string& userId, const std::chrono::system_clock::time_point& loginAt) = 0;
};

class DataChartRepository {
public:
    virtual ~DataChartRepository() = default;

    virtual DataChartMetadataRecord createChartMetadata(const DataChartMetadataRecord& record) = 0;
    virtual std::optional<DataChartMetadataRecord> findChartById(const std::string& chartId) const = 0;
    virtual std::vector<DataChartMetadataRecord> listChartsByUserId(const std::string& userId) const = 0;
    virtual void deleteChartById(const std::string& chartId) = 0;
};

class DataChartAssetRepository {
public:
    virtual ~DataChartAssetRepository() = default;

    virtual DataChartAssetRecord createAsset(const DataChartAssetRecord& record) = 0;
    virtual std::vector<DataChartAssetRecord> listAssetsByChartId(const std::string& chartId) const = 0;
    virtual std::optional<DataChartAssetRecord> findAsset(const std::string& chartId, ChartFormat format) const = 0;
    virtual void deleteAssetsByChartId(const std::string& chartId) = 0;
};

class DataTransactionRepository {
public:
    virtual ~DataTransactionRepository() = default;

    virtual DataPaymentTransactionRecord createTransaction(const DataPaymentTransactionRecord& record) = 0;
    virtual void updateTransactionStatus(
        const std::string& transactionId,
        PaymentStatus status,
        const std::string& providerReference
    ) = 0;

    virtual std::vector<DataPaymentTransactionRecord> listTransactionsByUserId(const std::string& userId) const = 0;
};

// ---------- Storage / Infrastructure Abstractions ----------
class DataObjectStorageGateway {
public:
    virtual ~DataObjectStorageGateway() = default;

    virtual std::string putObject(
        const std::string& key,
        const std::string& contentType,
        const std::vector<std::uint8_t>& bytes
    ) = 0;

    virtual std::vector<std::uint8_t> getObject(const std::string& uri) const = 0;
    virtual void deleteObject(const std::string& uri) = 0;
};

} // namespace Data

namespace Business {

// Forward declarations for cross-namespace dependencies
class BusinessAuthService;
class BusinessTemplateService;
class BusinessCsvValidationService;
class BusinessChartGenerationService;
class BusinessChartExportService;
class BusinessQuotaService;
class BusinessChartManagementService;
class BusinessPaymentService;
class BusinessProfileService;
class BusinessEmailService;
class BusinessHighchartsAdapter;
class BusinessPaymentGatewayAdapter;

} // namespace Business

namespace Presentation {

// Forward declarations for cross-namespace dependencies
class PresentationAuthController;
class PresentationTemplateController;
class PresentationChartController;
class PresentationHistoryController;
class PresentationQuotaController;
class PresentationProfileController;

} // namespace Presentation

namespace Business {

// Forward declarations to Data namespace types used in signatures
} // namespace Business

namespace Business {

// Cross-namespace forward declarations (Data)
} // namespace Business

namespace Business {

// ---------- DTOs / Value Objects ----------
class BusinessGoogleIdentity final {
public:
    std::string googleSubject;
    std::string name;
    std::string email;
    std::string profilePictureUrl;

    BusinessGoogleIdentity() = default;
};

class BusinessSession final {
public:
    std::string sessionToken;
    std::string userId;
    std::chrono::system_clock::time_point issuedAt{};
    std::chrono::system_clock::time_point expiresAt{};

    BusinessSession() = default;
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

    BusinessUserProfileView() = default;
};

class BusinessChartPreview final {
public:
    Data::ChartType type{Data::ChartType::BasicLine};
    std::string highchartsJson;
    std::string previewHtml; // rendered/embedded preview snippet
    std::vector<std::string> warnings;

    BusinessChartPreview() = default;
};

class BusinessChartCreateRequest final {
public:
    std::string userId;
    Data::ChartType type{Data::ChartType::BasicLine};
    std::string csvFileName;
    std::vector<std::uint8_t> csvBytes;

    BusinessChartCreateRequest() = default;
};

class BusinessChartCreateResult final {
public:
    std::string chartId;
    Data::ChartType type{Data::ChartType::BasicLine};
    std::chrono::system_clock::time_point createdAt{};
    std::vector<Data::ChartFormat> availableFormats;

    BusinessChartCreateResult() = default;
};

class BusinessChartHistoryItem final {
public:
    std::string chartId;
    Data::ChartType type{Data::ChartType::BasicLine};
    std::chrono::system_clock::time_point createdAt{};
    std::string title;
    std::string previewThumbnailUri;

    BusinessChartHistoryItem() = default;
};

class BusinessCsvValidationError final {
public:
    std::string message;
    std::string columnName;
    std::int32_t rowIndex{-1};

    BusinessCsvValidationError() = default;
};

class BusinessCsvValidationReport final {
public:
    bool valid{false};
    std::vector<BusinessCsvValidationError> errors;

    BusinessCsvValidationReport() = default;
};

class BusinessTemplateFile final {
public:
    Data::ChartType type{Data::ChartType::BasicLine};
    std::string fileName;
    std::string contentType; // "text/csv"
    std::vector<std::uint8_t> bytes;

    BusinessTemplateFile() = default;
};

class BusinessPaymentIntent final {
public:
    std::string transactionId;
    std::string redirectUrl;
    std::int32_t quotaToPurchase{0};
    std::int64_t amountCents{0};
    std::string currency;

    BusinessPaymentIntent() = default;
};

class BusinessPaymentConfirmation final {
public:
    std::string transactionId;
    Data::PaymentStatus status{Data::PaymentStatus::Pending};
    std::string providerReference;

    BusinessPaymentConfirmation() = default;
};

// ---------- External Integrations ----------
class BusinessGoogleOAuthClient {
public:
    virtual ~BusinessGoogleOAuthClient() = default;

    virtual BusinessGoogleIdentity verifyIdToken(const std::string& idToken) const = 0;
};

class BusinessHighchartsAdapter {
public:
    virtual ~BusinessHighchartsAdapter() = default;

    virtual std::string buildHighchartsJson(
        Data::ChartType type,
        const std::vector<std::vector<std::string>>& table
    ) const = 0;

    virtual std::string renderPreviewHtml(const std::string& highchartsJson) const = 0;
};

class BusinessPaymentGatewayAdapter {
public:
    virtual ~BusinessPaymentGatewayAdapter() = default;

    virtual BusinessPaymentIntent createCheckout(
        const std::string& userId,
        std::int32_t quotaToPurchase,
        std::int64_t amountCents,
        const std::string& currency,
        const std::string& successCallbackUrl,
        const std::string& cancelCallbackUrl
    ) = 0;

    virtual BusinessPaymentConfirmation confirmPayment(const std::string& providerPayload) = 0;
};

class BusinessEmailService {
public:
    virtual ~BusinessEmailService() = default;

    virtual void sendReceiptEmail(
        const std::string& toEmail,
        const std::string& subject,
        const std::string& body
    ) = 0;
};

// ---------- Domain Services ----------
class BusinessQuotaService final {
private:
    Data::DataUserProfileRepository& userRepo_;

public:
    explicit BusinessQuotaService(Data::DataUserProfileRepository& userRepo);

    bool hasQuota(const std::string& userId) const;
    void decrementQuotaOrThrow(const std::string& userId);
    void addQuota(const std::string& userId, std::int32_t amount);
};

class BusinessTemplateService final {
public:
    BusinessTemplateService();

    std::vector<Data::ChartType> supportedChartTypes() const;
    BusinessTemplateFile generateTemplate(Data::ChartType type) const;
};

class BusinessCsvParser final {
public:
    BusinessCsvParser();

    std::vector<std::vector<std::string>> parse(const std::vector<std::uint8_t>& csvBytes) const;
};

class BusinessCsvValidationService final {
public:
    BusinessCsvValidationService();

    BusinessCsvValidationReport validate(
        Data::ChartType type,
        const std::vector<std::vector<std::string>>& table
    ) const;
};

class BusinessChartGenerationService final {
private:
    BusinessHighchartsAdapter& highcharts_;

public:
    explicit BusinessChartGenerationService(BusinessHighchartsAdapter& highcharts);

    BusinessChartPreview generatePreview(
        Data::ChartType type,
        const std::vector<std::vector<std::string>>& table
    ) const;

    std::string generateHighchartsJson(
        Data::ChartType type,
        const std::vector<std::vector<std::string>>& table
    ) const;
};

class BusinessChartExportService final {
private:
    Data::DataObjectStorageGateway& storage_;

public:
    explicit BusinessChartExportService(Data::DataObjectStorageGateway& storage);

    std::vector<std::uint8_t> exportChart(Data::ChartFormat format, const std::string& highchartsJson) const;

    Data::DataChartAssetRecord storeExportedAsset(
        const std::string& chartId,
        Data::ChartFormat format,
        const std::vector<std::uint8_t>& bytes
    );
};

class BusinessChartManagementService final {
private:
    Data::DataChartRepository& chartRepo_;
    Data::DataChartAssetRepository& assetRepo_;
    Data::DataObjectStorageGateway& storage_;

public:
    BusinessChartManagementService(
        Data::DataChartRepository& chartRepo,
        Data::DataChartAssetRepository& assetRepo,
        Data::DataObjectStorageGateway& storage
    );

    std::vector<BusinessChartHistoryItem> listHistory(const std::string& userId) const;
    std::optional<Data::DataChartMetadataRecord> getChartMetadata(const std::string& chartId) const;
    std::vector<Data::DataChartAssetRecord> listAssets(const std::string& chartId) const;

    std::vector<std::uint8_t> downloadAssetBytes(const std::string& chartId, Data::ChartFormat format) const;

    void deleteChart(const std::string& userId, const std::string& chartId);
};

class BusinessProfileService final {
private:
    Data::DataUserProfileRepository& userRepo_;

public:
    explicit BusinessProfileService(Data::DataUserProfileRepository& userRepo);

    BusinessUserProfileView getProfile(const std::string& userId) const;
};

class BusinessAuthService final {
private:
    BusinessGoogleOAuthClient& googleClient_;
    Data::DataUserProfileRepository& userRepo_;

public:
    BusinessAuthService(BusinessGoogleOAuthClient& googleClient, Data::DataUserProfileRepository& userRepo);

    BusinessSession loginWithGoogleIdToken(const std::string& idToken);
    std::optional<BusinessUserProfileView> validateSession(const std::string& sessionToken) const;
};

class BusinessPaymentService final {
private:
    BusinessPaymentGatewayAdapter& gateway_;
    Data::DataTransactionRepository& txRepo_;
    Data::DataUserProfileRepository& userRepo_;
    BusinessEmailService& emailService_;
    BusinessQuotaService& quotaService_;

public:
    BusinessPaymentService(
        BusinessPaymentGatewayAdapter& gateway,
        Data::DataTransactionRepository& txRepo,
        Data::DataUserProfileRepository& userRepo,
        BusinessEmailService& emailService,
        BusinessQuotaService& quotaService
    );

    BusinessPaymentIntent startPurchase(
        const std::string& userId,
        std::int32_t quotaToPurchase,
        std::int64_t amountCents,
        const std::string& currency,
        const std::string& successCallbackUrl,
        const std::string& cancelCallbackUrl
    );

    BusinessPaymentConfirmation handleGatewayCallback(const std::string& providerPayload);
};

class BusinessChartOrchestrator final {
private:
    BusinessQuotaService& quotaService_;
    BusinessCsvParser& csvParser_;
    BusinessCsvValidationService& validator_;
    BusinessChartGenerationService& generator_;
    BusinessChartExportService& exporter_;
    Data::DataChartRepository& chartRepo_;
    Data::DataChartAssetRepository& assetRepo_;

public:
    BusinessChartOrchestrator(
        BusinessQuotaService& quotaService,
        BusinessCsvParser& csvParser,
        BusinessCsvValidationService& validator,
        BusinessChartGenerationService& generator,
        BusinessChartExportService& exporter,
        Data::DataChartRepository& chartRepo,
        Data::DataChartAssetRepository& assetRepo
    );

    BusinessCsvValidationReport validateCsv(Data::ChartType type, const std::vector<std::uint8_t>& csvBytes) const;

    BusinessChartPreview previewChart(Data::ChartType type, const std::vector<std::uint8_t>& csvBytes) const;

    BusinessChartCreateResult createChartAndExports(const BusinessChartCreateRequest& request);
};

} // namespace Business

namespace Presentation {

// ---------- Presentation Models ----------
class PresentationHttpRequest final {
public:
    std::string method;
    std::string path;
    std::string bearerToken;
    std::string contentType;
    std::vector<std::uint8_t> body;

    PresentationHttpRequest() = default;
};

class PresentationHttpResponse final {
public:
    int statusCode{200};
    std::string contentType;
    std::vector<std::uint8_t> body;

    PresentationHttpResponse() = default;
};

class PresentationErrorResponse final {
public:
    int statusCode{400};
    std::string message;
    std::vector<std::string> details;

    PresentationErrorResponse() = default;
};

class PresentationChartHistoryViewModel final {
public:
    std::vector<Business::BusinessChartHistoryItem> items;

    PresentationChartHistoryViewModel() = default;
};

class PresentationProfileViewModel final {
public:
    Business::BusinessUserProfileView profile;

    PresentationProfileViewModel() = default;
};

// ---------- Controllers (REST API Layer) ----------
class PresentationAuthController final {
private:
    Business::BusinessAuthService& authService_;

public:
    explicit PresentationAuthController(Business::BusinessAuthService& authService);

    PresentationHttpResponse postGoogleLogin(const PresentationHttpRequest& request);
};

class PresentationTemplateController final {
private:
    Business::BusinessTemplateService& templateService_;

public:
    explicit PresentationTemplateController(Business::BusinessTemplateService& templateService);

    PresentationHttpResponse getSupportedChartTypes(const PresentationHttpRequest& request);
    PresentationHttpResponse downloadCsvTemplate(const PresentationHttpRequest& request, Data::ChartType type);
};

class PresentationChartController final {
private:
    Business::BusinessAuthService& authService_;
    Business::BusinessChartOrchestrator& orchestrator_;
    Business::BusinessChartManagementService& chartMgmt_;

public:
    PresentationChartController(
        Business::BusinessAuthService& authService,
        Business::BusinessChartOrchestrator& orchestrator,
        Business::BusinessChartManagementService& chartMgmt
    );

    PresentationHttpResponse postValidateCsv(const PresentationHttpRequest& request, Data::ChartType type);
    PresentationHttpResponse postPreviewChart(const PresentationHttpRequest& request, Data::ChartType type);
    PresentationHttpResponse postGenerateChart(const PresentationHttpRequest& request, Data::ChartType type);

    PresentationHttpResponse getDownloadChartAsset(
        const PresentationHttpRequest& request,
        const std::string& chartId,
        Data::ChartFormat format
    );

    PresentationHttpResponse deleteChart(const PresentationHttpRequest& request, const std::string& chartId);
};

class PresentationHistoryController final {
private:
    Business::BusinessAuthService& authService_;
    Business::BusinessChartManagementService& chartMgmt_;

public:
    PresentationHistoryController(
        Business::BusinessAuthService& authService,
        Business::BusinessChartManagementService& chartMgmt
    );

    PresentationHttpResponse getChartHistory(const PresentationHttpRequest& request);
};

class PresentationQuotaController final {
private:
    Business::BusinessAuthService& authService_;
    Business::BusinessPaymentService& paymentService_;

public:
    PresentationQuotaController(
        Business::BusinessAuthService& authService,
        Business::BusinessPaymentService& paymentService
    );

    PresentationHttpResponse postStartPurchase(const PresentationHttpRequest& request);
    PresentationHttpResponse postPaymentCallback(const PresentationHttpRequest& request);
};

class PresentationProfileController final {
private:
    Business::BusinessAuthService& authService_;
    Business::BusinessProfileService& profileService_;

public:
    PresentationProfileController(
        Business::BusinessAuthService& authService,
        Business::BusinessProfileService& profileService
    );

    PresentationHttpResponse getMyProfile(const PresentationHttpRequest& request);
};

// ---------- Composition Root / App Wiring ----------
class PresentationApiRouter final {
private:
    PresentationAuthController& authController_;
    PresentationTemplateController& templateController_;
    PresentationChartController& chartController_;
    PresentationHistoryController& historyController_;
    PresentationQuotaController& quotaController_;
    PresentationProfileController& profileController_;

public:
    PresentationApiRouter(
        PresentationAuthController& authController,
        PresentationTemplateController& templateController,
        PresentationChartController& chartController,
        PresentationHistoryController& historyController,
        PresentationQuotaController& quotaController,
        PresentationProfileController& profileController
    );

    PresentationHttpResponse route(const PresentationHttpRequest& request);
};

} // namespace Presentation