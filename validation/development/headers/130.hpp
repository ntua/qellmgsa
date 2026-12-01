#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <optional>
#include <chrono>

namespace Data {

// ---------- Value Objects / Enums ----------
enum class DataChartType : std::uint8_t {
    BasicLine,
    LineWithAnnotations,
    BasicColumn
};

enum class DataChartFormat : std::uint8_t {
    PDF,
    PNG,
    SVG,
    HTML
};

enum class DataPaymentStatus : std::uint8_t {
    Pending,
    Authorized,
    Captured,
    Failed,
    Refunded
};

struct DataTimestampRange final {
    std::chrono::system_clock::time_point from;
    std::chrono::system_clock::time_point to;
};

struct DataFileBlob final {
    std::string filename;
    std::string contentType;
    std::vector<std::uint8_t> bytes;
};

struct DataChartPreview final {
    std::string chartId;
    DataChartType type;
    std::chrono::system_clock::time_point createdAt;
    std::string previewImageUrl;
};

struct DataGoogleIdentity final {
    std::string googleSubjectId;
    std::string email;
    std::string displayName;
    std::string profilePictureUrl;
};

struct DataQuotaPack final {
    std::string sku;
    std::uint32_t quotaAmount;
    std::uint64_t priceCents;
    std::string currency;
};

struct DataPaymentReceipt final {
    std::string paymentId;
    DataPaymentStatus status;
    std::uint64_t amountCents;
    std::string currency;
    std::chrono::system_clock::time_point createdAt;
};

// ---------- Entities ----------
class DataUserProfileEntity final {
public:
    std::string userId;
    std::string googleSubjectId;
    std::string name;
    std::string email;
    std::string profilePictureUrl;
    std::uint32_t remainingQuota{0};
    std::chrono::system_clock::time_point createdAt{};
    std::chrono::system_clock::time_point lastLoginAt{};

    DataUserProfileEntity() = default;
};

class DataChartEntity final {
public:
    std::string chartId;
    std::string userId;
    DataChartType type{DataChartType::BasicLine};
    std::string title;
    std::chrono::system_clock::time_point createdAt{};
    std::string sourceCsvHash;

    // Stored artifact locations (server-side)
    std::map<DataChartFormat, std::string> artifactUrlByFormat;
    std::optional<std::string> previewImageUrl;

    DataChartEntity() = default;
};

class DataQuotaLedgerEntryEntity final {
public:
    std::string entryId;
    std::string userId;
    std::int32_t delta{0}; // negative for charge, positive for purchase
    std::string reason;
    std::string relatedId; // chartId or paymentId
    std::chrono::system_clock::time_point createdAt{};

    DataQuotaLedgerEntryEntity() = default;
};

class DataPaymentTransactionEntity final {
public:
    std::string paymentId;
    std::string userId;
    std::string sku;
    std::uint64_t amountCents{0};
    std::string currency;
    DataPaymentStatus status{DataPaymentStatus::Pending};
    std::string gatewayReference;
    std::chrono::system_clock::time_point createdAt{};
    std::chrono::system_clock::time_point updatedAt{};

    DataPaymentTransactionEntity() = default;
};

// ---------- Repositories / Gateways (Data Tier) ----------
class DataUserProfileRepository final {
public:
    DataUserProfileRepository() = default;

    std::optional<DataUserProfileEntity> findByUserId(const std::string& userId) const;
    std::optional<DataUserProfileEntity> findByGoogleSubjectId(const std::string& googleSubjectId) const;

    void upsert(const DataUserProfileEntity& profile);
    void updateLastLogin(const std::string& userId, std::chrono::system_clock::time_point ts);
    void updateRemainingQuota(const std::string& userId, std::uint32_t remainingQuota);
};

class DataChartRepository final {
public:
    DataChartRepository() = default;

    std::optional<DataChartEntity> findByChartId(const std::string& chartId) const;
    std::vector<DataChartEntity> listByUserId(const std::string& userId, std::size_t limit, std::size_t offset) const;

    void insert(const DataChartEntity& chart);
    void updateArtifacts(const std::string& chartId, const std::map<DataChartFormat, std::string>& artifactUrlByFormat,
                         const std::optional<std::string>& previewImageUrl);
    void remove(const std::string& chartId);
};

class DataQuotaLedgerRepository final {
public:
    DataQuotaLedgerRepository() = default;

    void append(const DataQuotaLedgerEntryEntity& entry);
    std::vector<DataQuotaLedgerEntryEntity> listByUserId(const std::string& userId, std::size_t limit, std::size_t offset) const;
};

class DataPaymentTransactionRepository final {
public:
    DataPaymentTransactionRepository() = default;

    void insert(const DataPaymentTransactionEntity& tx);
    std::optional<DataPaymentTransactionEntity> findByPaymentId(const std::string& paymentId) const;
    void updateStatus(const std::string& paymentId, DataPaymentStatus status, const std::string& gatewayReference);
};

class DataChartArtifactStorage final {
public:
    DataChartArtifactStorage() = default;

    std::string saveArtifact(const std::string& chartId, DataChartFormat format, const DataFileBlob& blob);
    std::optional<DataFileBlob> loadArtifact(const std::string& chartId, DataChartFormat format) const;
    void deleteAllArtifacts(const std::string& chartId);
};

class DataTemplateRepository final {
public:
    DataTemplateRepository() = default;

    DataFileBlob getCsvTemplate(DataChartType type) const;
};

} // namespace Data

namespace Business {

// Forward declarations for cross-namespace dependencies (Data)
class BusinessAuthService;
class BusinessTemplateService;
class BusinessCsvValidationService;
class BusinessChartGenerationService;
class BusinessChartExportService;
class BusinessChartManagementService;
class BusinessDashboardService;
class BusinessQuotaService;
class BusinessPaymentService;
class BusinessUserProfileService;

} // namespace Business

namespace Presentation {

// Forward declarations for cross-namespace dependencies (Business)
class PresentationAuthController;
class PresentationTemplateController;
class PresentationChartController;
class PresentationDashboardController;
class PresentationProfileController;
class PresentationPaymentController;

} // namespace Presentation

namespace Business {

// ---------- Business DTOs / Enums ----------
enum class BusinessErrorCode : std::uint16_t {
    None,
    Unauthorized,
    Forbidden,
    NotFound,
    ValidationFailed,
    QuotaExceeded,
    PaymentFailed,
    InternalError
};

struct BusinessResult final {
    bool ok{true};
    BusinessErrorCode code{BusinessErrorCode::None};
    std::string message;

    static BusinessResult success();
    static BusinessResult failure(BusinessErrorCode code, const std::string& message);
};

struct BusinessSession final {
    std::string sessionId;
    std::string userId;
    std::string email;
    std::chrono::system_clock::time_point issuedAt{};
    std::chrono::system_clock::time_point expiresAt{};
};

struct BusinessUserProfileView final {
    std::string userId;
    std::string name;
    std::string email;
    std::string profilePictureUrl;
    std::uint32_t remainingQuota{0};
    std::chrono::system_clock::time_point createdAt{};
    std::chrono::system_clock::time_point lastLoginAt{};
};

struct BusinessChartCreateRequest final {
    Data::DataChartType type{Data::DataChartType::BasicLine};
    std::string title;
    Data::DataFileBlob csvFile;
};

struct BusinessChartCreateResponse final {
    std::string chartId;
    Data::DataChartType type{Data::DataChartType::BasicLine};
    std::chrono::system_clock::time_point createdAt{};
    std::optional<std::string> previewImageUrl;
};

struct BusinessChartHistoryItem final {
    std::string chartId;
    Data::DataChartType type{Data::DataChartType::BasicLine};
    std::string title;
    std::chrono::system_clock::time_point createdAt{};
    std::optional<std::string> previewImageUrl;
};

struct BusinessDashboardView final {
    std::string userId;
    std::vector<BusinessChartHistoryItem> history;
};

struct BusinessCsvValidationIssue final {
    std::string field;
    std::string message;
    std::size_t rowIndex{0};
};

struct BusinessCsvValidationReport final {
    bool valid{true};
    std::vector<BusinessCsvValidationIssue> issues;
};

struct BusinessPaymentInitiation final {
    std::string paymentId;
    std::string redirectUrl;
};

struct BusinessQuotaCharge final {
    std::uint32_t amount{1};
    std::string reason;
    std::string relatedId;
};

// ---------- Interfaces to external systems ----------
class BusinessGoogleOAuthClient final {
public:
    BusinessGoogleOAuthClient() = default;

    Data::DataGoogleIdentity exchangeAuthCodeForIdentity(const std::string& authorizationCode, const std::string& redirectUri) const;
};

class BusinessPaymentGatewayClient final {
public:
    BusinessPaymentGatewayClient() = default;

    BusinessPaymentInitiation createCheckoutSession(const std::string& userId, const Data::DataQuotaPack& pack,
                                                    const std::string& successUrl, const std::string& cancelUrl);
    Data::DataPaymentReceipt verifyAndCapture(const std::string& gatewayCallbackPayload);
};

// ---------- Core Services ----------
class BusinessAuthService final {
public:
    BusinessAuthService(Data::DataUserProfileRepository* userRepo,
                        BusinessGoogleOAuthClient* googleClient);

    BusinessSession loginWithGoogleAuthCode(const std::string& authorizationCode, const std::string& redirectUri);
    std::optional<BusinessSession> validateSession(const std::string& sessionId) const;
    void logout(const std::string& sessionId);

private:
    Data::DataUserProfileRepository* m_userRepo;
    BusinessGoogleOAuthClient* m_googleClient;
};

class BusinessTemplateService final {
public:
    BusinessTemplateService(Data::DataTemplateRepository* templateRepo);

    Data::DataFileBlob downloadCsvTemplate(Data::DataChartType type) const;

private:
    Data::DataTemplateRepository* m_templateRepo;
};

class BusinessCsvValidationService final {
public:
    BusinessCsvValidationService() = default;

    BusinessCsvValidationReport validateAgainstTemplate(Data::DataChartType type, const Data::DataFileBlob& csvFile) const;

private:
    bool hasMandatoryData(Data::DataChartType type, const std::vector<std::vector<std::string>>& rows) const;
};

class BusinessQuotaService final {
public:
    BusinessQuotaService(Data::DataUserProfileRepository* userRepo,
                         Data::DataQuotaLedgerRepository* ledgerRepo);

    bool hasSufficientQuota(const std::string& userId, std::uint32_t required) const;
    BusinessResult chargeQuota(const std::string& userId, const BusinessQuotaCharge& charge);
    BusinessResult addQuota(const std::string& userId, std::uint32_t amount, const std::string& reason, const std::string& relatedId);

private:
    Data::DataUserProfileRepository* m_userRepo;
    Data::DataQuotaLedgerRepository* m_ledgerRepo;
};

class BusinessChartGenerationService final {
public:
    BusinessChartGenerationService() = default;

    // Produces a Highcharts configuration (JSON) from CSV data
    std::string buildHighchartsOptions(Data::DataChartType type, const Data::DataFileBlob& csvFile) const;

private:
    std::string inferTitle(Data::DataChartType type, const Data::DataFileBlob& csvFile) const;
};

class BusinessChartExportService final {
public:
    BusinessChartExportService(Data::DataChartArtifactStorage* storage);

    // Exports and stores artifacts; returns URLs by format
    std::map<Data::DataChartFormat, std::string> exportAndStore(const std::string& chartId,
                                                                const std::string& highchartsOptionsJson,
                                                                const std::vector<Data::DataChartFormat>& formats);

    std::optional<Data::DataFileBlob> downloadArtifact(const std::string& chartId, Data::DataChartFormat format) const;

private:
    Data::DataChartArtifactStorage* m_storage;
};

class BusinessChartManagementService final {
public:
    BusinessChartManagementService(Data::DataChartRepository* chartRepo,
                                   BusinessCsvValidationService* csvValidator,
                                   BusinessChartGenerationService* generator,
                                   BusinessChartExportService* exporter,
                                   BusinessQuotaService* quotaService);

    BusinessResult validateCsv(Data::DataChartType type, const Data::DataFileBlob& csvFile, BusinessCsvValidationReport& outReport) const;

    BusinessResult createChart(const std::string& userId,
                               const BusinessChartCreateRequest& request,
                               BusinessChartCreateResponse& outResponse);

    std::optional<Data::DataChartEntity> getChart(const std::string& userId, const std::string& chartId) const;

    BusinessResult deleteChart(const std::string& userId, const std::string& chartId);

    std::optional<Data::DataFileBlob> downloadChart(const std::string& userId, const std::string& chartId, Data::DataChartFormat format) const;

private:
    Data::DataChartRepository* m_chartRepo;
    BusinessCsvValidationService* m_csvValidator;
    BusinessChartGenerationService* m_generator;
    BusinessChartExportService* m_exporter;
    BusinessQuotaService* m_quotaService;
};

class BusinessDashboardService final {
public:
    BusinessDashboardService(Data::DataChartRepository* chartRepo);

    BusinessDashboardView getDashboard(const std::string& userId, std::size_t limit, std::size_t offset) const;

private:
    Data::DataChartRepository* m_chartRepo;
};

class BusinessUserProfileService final {
public:
    BusinessUserProfileService(Data::DataUserProfileRepository* userRepo);

    std::optional<BusinessUserProfileView> getProfile(const std::string& userId) const;

private:
    Data::DataUserProfileRepository* m_userRepo;
};

class BusinessPaymentService final {
public:
    BusinessPaymentService(Data::DataPaymentTransactionRepository* paymentRepo,
                           BusinessPaymentGatewayClient* gatewayClient,
                           BusinessQuotaService* quotaService);

    BusinessPaymentInitiation startQuotaPurchase(const std::string& userId,
                                                 const Data::DataQuotaPack& pack,
                                                 const std::string& successUrl,
                                                 const std::string& cancelUrl);

    BusinessResult handleGatewayCallback(const std::string& gatewayCallbackPayload);

private:
    Data::DataPaymentTransactionRepository* m_paymentRepo;
    BusinessPaymentGatewayClient* m_gatewayClient;
    BusinessQuotaService* m_quotaService;
};

} // namespace Business

namespace Presentation {

// ---------- Presentation Models ----------
struct PresentationHttpRequest final {
    std::string method;
    std::string path;
    std::map<std::string, std::string> headers;
    std::map<std::string, std::string> query;
    std::string body;
};

struct PresentationHttpResponse final {
    int statusCode{200};
    std::map<std::string, std::string> headers;
    std::string body;
};

struct PresentationUploadedFile final {
    std::string filename;
    std::string contentType;
    std::vector<std::uint8_t> bytes;
};

struct PresentationUserContext final {
    std::string sessionId;
    std::string userId;
    std::string email;
};

// ---------- Controllers (UI/API Layer) ----------
class PresentationAuthController final {
public:
    PresentationAuthController(Business::BusinessAuthService* authService);

    PresentationHttpResponse beginGoogleLogin(const PresentationHttpRequest& req);
    PresentationHttpResponse googleCallback(const PresentationHttpRequest& req);
    PresentationHttpResponse logout(const PresentationHttpRequest& req);

private:
    Business::BusinessAuthService* m_authService;
};

class PresentationTemplateController final {
public:
    PresentationTemplateController(Business::BusinessTemplateService* templateService);

    PresentationHttpResponse downloadTemplate(const PresentationHttpRequest& req, Data::DataChartType type);

private:
    Business::BusinessTemplateService* m_templateService;
};

class PresentationChartController final {
public:
    PresentationChartController(Business::BusinessChartManagementService* chartService);

    PresentationHttpResponse validateCsv(const PresentationHttpRequest& req, Data::DataChartType type, const PresentationUploadedFile& csv);
    PresentationHttpResponse createChart(const PresentationHttpRequest& req, const Business::BusinessChartCreateRequest& createReq);
    PresentationHttpResponse downloadChart(const PresentationHttpRequest& req, const std::string& chartId, Data::DataChartFormat format);
    PresentationHttpResponse deleteChart(const PresentationHttpRequest& req, const std::string& chartId);

private:
    Business::BusinessChartManagementService* m_chartService;
};

class PresentationDashboardController final {
public:
    PresentationDashboardController(Business::BusinessDashboardService* dashboardService);

    PresentationHttpResponse getDashboard(const PresentationHttpRequest& req, std::size_t limit, std::size_t offset);

private:
    Business::BusinessDashboardService* m_dashboardService;
};

class PresentationProfileController final {
public:
    PresentationProfileController(Business::BusinessUserProfileService* profileService);

    PresentationHttpResponse getProfile(const PresentationHttpRequest& req);

private:
    Business::BusinessUserProfileService* m_profileService;
};

class PresentationPaymentController final {
public:
    PresentationPaymentController(Business::BusinessPaymentService* paymentService);

    PresentationHttpResponse startPurchase(const PresentationHttpRequest& req, const Data::DataQuotaPack& pack,
                                          const std::string& successUrl, const std::string& cancelUrl);
    PresentationHttpResponse gatewayCallback(const PresentationHttpRequest& req);

private:
    Business::BusinessPaymentService* m_paymentService;
};

// ---------- UI Support (Usability: guided workflows) ----------
class PresentationTooltipCatalog final {
public:
    PresentationTooltipCatalog() = default;

    std::string tooltipForField(const std::string& fieldKey) const;
    std::string validationHintForChartType(Data::DataChartType type) const;
};

class PresentationInputMapper final {
public:
    PresentationInputMapper() = default;

    Data::DataFileBlob toDataFileBlob(const PresentationUploadedFile& file) const;
    std::optional<std::string> getSessionIdFromRequest(const PresentationHttpRequest& req) const;
};

} // namespace Presentation