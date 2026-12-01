#pragma once

#include <cstdint>
#include <string>
#include <vector>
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

enum class DataQuotaTransactionType : std::uint8_t {
    ChargeForChartCreation,
    Purchase
};

struct DataCsvColumnSpec final {
    std::string name;
    std::string dataType;     // e.g., "string", "number", "date"
    bool mandatory{false};
};

struct DataCsvTemplateSpec final {
    DataChartType chartType{DataChartType::BasicLine};
    std::vector<DataCsvColumnSpec> columns;
};

struct DataChartPreview final {
    std::string chartId;
    DataChartType chartType{DataChartType::BasicLine};
    std::string previewImageUrl; // e.g., PNG thumbnail
    std::chrono::system_clock::time_point createdAt{};
};

struct DataOAuthProfile final {
    std::string provider;     // "Google"
    std::string providerUserId;
    std::string name;
    std::string email;
    std::string pictureUrl;
};

struct DataPaymentReceipt final {
    std::string paymentId;
    DataPaymentStatus status{DataPaymentStatus::Pending};
    std::string currency;
    std::int64_t amountMinor{0}; // cents
    std::chrono::system_clock::time_point createdAt{};
};

// ---------- Entities ----------
class DataUserRecord final {
public:
    std::string userId;
    std::string name;
    std::string email;
    std::string profilePictureUrl;
    std::int64_t remainingQuota{0};
    std::chrono::system_clock::time_point createdAt{};
    std::chrono::system_clock::time_point lastLoginAt{};

    std::string googleProviderUserId;
};

class DataChartRecord final {
public:
    std::string chartId;
    std::string ownerUserId;
    DataChartType chartType{DataChartType::BasicLine};
    std::string title;
    std::string sourceCsvPath;
    std::string generatedHtmlPath;
    std::string generatedPdfPath;
    std::string generatedPngPath;
    std::string generatedSvgPath;
    std::string previewPngPath;
    std::chrono::system_clock::time_point createdAt{};
};

class DataQuotaLedgerEntry final {
public:
    std::string entryId;
    std::string userId;
    DataQuotaTransactionType type{DataQuotaTransactionType::ChargeForChartCreation};
    std::int64_t delta{0}; // negative for charge, positive for purchase
    std::string referenceId; // chartId or paymentId
    std::chrono::system_clock::time_point createdAt{};
};

class DataPaymentRecord final {
public:
    std::string paymentId;
    std::string userId;
    std::string gateway;
    DataPaymentStatus status{DataPaymentStatus::Pending};
    std::string currency;
    std::int64_t amountMinor{0};
    std::int64_t quotaPurchased{0};
    std::chrono::system_clock::time_point createdAt{};
};

// ---------- Repository Interfaces ----------
class DataUserRepository {
public:
    virtual ~DataUserRepository() = default;

    virtual std::optional<DataUserRecord> findById(const std::string& userId) const = 0;
    virtual std::optional<DataUserRecord> findByEmail(const std::string& email) const = 0;
    virtual std::optional<DataUserRecord> findByGoogleProviderId(const std::string& providerUserId) const = 0;

    virtual DataUserRecord upsertFromGoogleProfile(const DataOAuthProfile& profile,
                                                   const std::chrono::system_clock::time_point& now) = 0;

    virtual void updateLastLogin(const std::string& userId,
                                 const std::chrono::system_clock::time_point& now) = 0;

    virtual void updateRemainingQuota(const std::string& userId, std::int64_t newQuota) = 0;
};

class DataChartRepository {
public:
    virtual ~DataChartRepository() = default;

    virtual std::optional<DataChartRecord> findById(const std::string& chartId) const = 0;
    virtual std::vector<DataChartRecord> listByOwner(const std::string& userId,
                                                     std::size_t limit,
                                                     std::size_t offset) const = 0;

    virtual DataChartRecord create(const DataChartRecord& record) = 0;
    virtual void updatePaths(const std::string& chartId,
                             const std::string& htmlPath,
                             const std::string& pdfPath,
                             const std::string& pngPath,
                             const std::string& svgPath,
                             const std::string& previewPngPath) = 0;

    virtual void remove(const std::string& chartId) = 0;
};

class DataQuotaLedgerRepository {
public:
    virtual ~DataQuotaLedgerRepository() = default;

    virtual std::vector<DataQuotaLedgerEntry> listByUser(const std::string& userId,
                                                         std::size_t limit,
                                                         std::size_t offset) const = 0;

    virtual DataQuotaLedgerEntry append(const DataQuotaLedgerEntry& entry) = 0;
};

class DataPaymentRepository {
public:
    virtual ~DataPaymentRepository() = default;

    virtual std::optional<DataPaymentRecord> findById(const std::string& paymentId) const = 0;
    virtual DataPaymentRecord create(const DataPaymentRecord& record) = 0;
    virtual void updateStatus(const std::string& paymentId, DataPaymentStatus status) = 0;
};

// ---------- Storage / Template Providers ----------
class DataTemplateCatalog {
public:
    virtual ~DataTemplateCatalog() = default;

    virtual DataCsvTemplateSpec getTemplate(DataChartType chartType) const = 0;
    virtual std::string getTemplateDownloadUrl(DataChartType chartType) const = 0;
};

class DataFileStorage {
public:
    virtual ~DataFileStorage() = default;

    virtual std::string saveUploadedCsv(const std::string& userId,
                                        const std::string& originalFilename,
                                        const std::string& bytes) = 0;

    virtual std::string saveGeneratedArtifact(const std::string& userId,
                                              const std::string& chartId,
                                              DataChartFormat format,
                                              const std::string& bytes) = 0;

    virtual std::string readFileBytes(const std::string& path) const = 0;
    virtual void deleteFile(const std::string& path) = 0;
};

} // namespace Data

namespace Business {

// Forward declarations for cross-namespace dependencies
class BusinessAuthService;
class BusinessUserService;
class BusinessTemplateService;
class BusinessCsvValidationService;
class BusinessChartGenerationService;
class BusinessChartService;
class BusinessQuotaService;
class BusinessPaymentService;
class BusinessDashboardService;

class BusinessGoogleOAuthClient;
class BusinessPaymentGatewayClient;
class BusinessHighchartsRenderer;

class BusinessSslPolicy;
class BusinessAvailabilityPolicy;

} // namespace Business

namespace Presentation {

// Forward declarations for cross-namespace dependencies
class PresentationAuthController;
class PresentationTemplateController;
class PresentationChartController;
class PresentationDashboardController;
class PresentationProfileController;
class PresentationPaymentController;

class PresentationSessionContext;
class PresentationHttpRequest;
class PresentationHttpResponse;
class PresentationFileUpload;
class PresentationViewModelFactory;

} // namespace Presentation

namespace Business {

// ---------- Enums / DTOs ----------
enum class BusinessChartType : std::uint8_t {
    BasicLine,
    LineWithAnnotations,
    BasicColumn
};

enum class BusinessChartFormat : std::uint8_t {
    PDF,
    PNG,
    SVG,
    HTML
};

enum class BusinessCsvValidationErrorCode : std::uint8_t {
    MissingMandatoryColumn,
    UnexpectedColumn,
    InvalidDataType,
    MissingMandatoryData,
    EmptyFile,
    ParseError
};

struct BusinessCsvValidationIssue final {
    BusinessCsvValidationErrorCode code{BusinessCsvValidationErrorCode::ParseError};
    std::string message;
    std::size_t row{0};
    std::size_t column{0};
};

struct BusinessCsvValidationResult final {
    bool ok{false};
    std::vector<BusinessCsvValidationIssue> issues;
};

struct BusinessAuthResult final {
    bool ok{false};
    std::string userId;
    std::string email;
    std::string displayName;
    std::string pictureUrl;
};

struct BusinessUserProfile final {
    std::string userId;
    std::string name;
    std::string email;
    std::string profilePictureUrl;
    std::int64_t remainingQuota{0};
    std::chrono::system_clock::time_point createdAt{};
    std::chrono::system_clock::time_point lastLoginAt{};
};

struct BusinessChartCreateRequest final {
    std::string userId;
    BusinessChartType chartType{BusinessChartType::BasicLine};
    std::string title;
    std::string originalCsvFilename;
    std::string csvBytes;
};

struct BusinessChartArtifacts final {
    std::string htmlPath;
    std::string pdfPath;
    std::string pngPath;
    std::string svgPath;
    std::string previewPngPath;
};

struct BusinessChartSummary final {
    std::string chartId;
    BusinessChartType chartType{BusinessChartType::BasicLine};
    std::string title;
    std::chrono::system_clock::time_point createdAt{};
    std::string previewImageUrl;
};

struct BusinessDashboard final {
    std::string userId;
    std::vector<BusinessChartSummary> charts;
};

struct BusinessPaymentIntent final {
    std::string userId;
    std::string currency;
    std::int64_t amountMinor{0};
    std::int64_t quotaToPurchase{0};
    std::string returnUrl;
};

struct BusinessPaymentResult final {
    bool ok{false};
    std::string paymentId;
    std::string redirectUrl;
};

// ---------- Policies (Non-functional) ----------
class BusinessSslPolicy {
public:
    virtual ~BusinessSslPolicy() = default;
    virtual bool isSslRequired() const = 0;
    virtual void enforceOrThrow(bool requestIsSsl) const = 0;
};

class BusinessAvailabilityPolicy {
public:
    virtual ~BusinessAvailabilityPolicy() = default;

    // Prefer availability over consistency: allow degraded operations when dependencies fail.
    virtual bool allowDegradedReads() const = 0;
    virtual bool allowDegradedWrites() const = 0;
};

// ---------- External Clients ----------
class BusinessGoogleOAuthClient {
public:
    virtual ~BusinessGoogleOAuthClient() = default;

    virtual Data::DataOAuthProfile exchangeAuthCodeForProfile(const std::string& authCode,
                                                              const std::string& redirectUri) const = 0;
};

class BusinessPaymentGatewayClient {
public:
    virtual ~BusinessPaymentGatewayClient() = default;

    virtual Data::DataPaymentReceipt createCheckoutSession(const std::string& userId,
                                                           const std::string& currency,
                                                           std::int64_t amountMinor,
                                                           const std::string& returnUrl) = 0;

    virtual Data::DataPaymentReceipt fetchPaymentStatus(const std::string& paymentId) const = 0;
};

class BusinessHighchartsRenderer {
public:
    virtual ~BusinessHighchartsRenderer() = default;

    virtual std::string renderHtml(BusinessChartType type,
                                   const std::string& title,
                                   const std::string& normalizedDataJson) const = 0;

    virtual std::string exportToPdf(const std::string& html) const = 0;
    virtual std::string exportToPng(const std::string& html) const = 0;
    virtual std::string exportToSvg(const std::string& html) const = 0;

    virtual std::string renderPreviewPng(const std::string& html) const = 0;
};

// ---------- Core Services ----------
class BusinessAuthService {
public:
    BusinessAuthService(std::shared_ptr<BusinessGoogleOAuthClient> googleClient,
                        std::shared_ptr<Data::DataUserRepository> userRepo);

    BusinessAuthResult authenticateWithGoogleAuthCode(const std::string& authCode,
                                                      const std::string& redirectUri,
                                                      const std::chrono::system_clock::time_point& now);

private:
    std::shared_ptr<BusinessGoogleOAuthClient> googleClient_;
    std::shared_ptr<Data::DataUserRepository> userRepo_;
};

class BusinessTemplateService {
public:
    BusinessTemplateService(std::shared_ptr<Data::DataTemplateCatalog> templateCatalog);

    std::string getTemplateDownloadUrl(BusinessChartType chartType) const;
    Data::DataCsvTemplateSpec getTemplateSpec(BusinessChartType chartType) const;

private:
    std::shared_ptr<Data::DataTemplateCatalog> templateCatalog_;
};

class BusinessCsvValidationService {
public:
    BusinessCsvValidationService(std::shared_ptr<Data::DataTemplateCatalog> templateCatalog);

    BusinessCsvValidationResult validateCsv(BusinessChartType chartType,
                                           const std::string& csvBytes) const;

private:
    std::shared_ptr<Data::DataTemplateCatalog> templateCatalog_;
};

class BusinessQuotaService {
public:
    BusinessQuotaService(std::shared_ptr<Data::DataUserRepository> userRepo,
                         std::shared_ptr<Data::DataQuotaLedgerRepository> ledgerRepo);

    bool hasSufficientQuota(const std::string& userId, std::int64_t required) const;
    void chargeForChartCreation(const std::string& userId,
                                const std::string& chartId,
                                std::int64_t cost,
                                const std::chrono::system_clock::time_point& now);

    void addPurchasedQuota(const std::string& userId,
                           const std::string& paymentId,
                           std::int64_t quotaAmount,
                           const std::chrono::system_clock::time_point& now);

private:
    std::shared_ptr<Data::DataUserRepository> userRepo_;
    std::shared_ptr<Data::DataQuotaLedgerRepository> ledgerRepo_;
};

class BusinessChartGenerationService {
public:
    BusinessChartGenerationService(std::shared_ptr<BusinessHighchartsRenderer> renderer);

    // Converts CSV to normalized JSON and renders chart artifacts.
    BusinessChartArtifacts generate(BusinessChartType chartType,
                                    const std::string& title,
                                    const std::string& csvBytes) const;

private:
    std::shared_ptr<BusinessHighchartsRenderer> renderer_;
};

class BusinessChartService {
public:
    BusinessChartService(std::shared_ptr<Data::DataChartRepository> chartRepo,
                         std::shared_ptr<Data::DataFileStorage> storage,
                         std::shared_ptr<BusinessCsvValidationService> csvValidator,
                         std::shared_ptr<BusinessChartGenerationService> generator,
                         std::shared_ptr<BusinessQuotaService> quotaService);

    // Cost is charged per chart creation.
    Data::DataChartRecord createChartFromCsv(const BusinessChartCreateRequest& request,
                                            std::int64_t quotaCost,
                                            const std::chrono::system_clock::time_point& now);

    std::string downloadChartArtifact(const std::string& userId,
                                      const std::string& chartId,
                                      BusinessChartFormat format) const;

    void deleteChart(const std::string& userId, const std::string& chartId);

private:
    std::shared_ptr<Data::DataChartRepository> chartRepo_;
    std::shared_ptr<Data::DataFileStorage> storage_;
    std::shared_ptr<BusinessCsvValidationService> csvValidator_;
    std::shared_ptr<BusinessChartGenerationService> generator_;
    std::shared_ptr<BusinessQuotaService> quotaService_;
};

class BusinessDashboardService {
public:
    BusinessDashboardService(std::shared_ptr<Data::DataChartRepository> chartRepo);

    BusinessDashboard getDashboard(const std::string& userId,
                                   std::size_t limit,
                                   std::size_t offset) const;

private:
    std::shared_ptr<Data::DataChartRepository> chartRepo_;
};

class BusinessUserService {
public:
    BusinessUserService(std::shared_ptr<Data::DataUserRepository> userRepo);

    BusinessUserProfile getProfile(const std::string& userId) const;

private:
    std::shared_ptr<Data::DataUserRepository> userRepo_;
};

class BusinessPaymentService {
public:
    BusinessPaymentService(std::shared_ptr<BusinessPaymentGatewayClient> gatewayClient,
                           std::shared_ptr<Data::DataPaymentRepository> paymentRepo,
                           std::shared_ptr<BusinessQuotaService> quotaService);

    BusinessPaymentResult startQuotaPurchase(const BusinessPaymentIntent& intent,
                                             const std::chrono::system_clock::time_point& now);

    // Called by webhook/controller after gateway confirmation.
    void confirmPaymentAndGrantQuota(const std::string& paymentId,
                                     const std::chrono::system_clock::time_point& now);

private:
    std::shared_ptr<BusinessPaymentGatewayClient> gatewayClient_;
    std::shared_ptr<Data::DataPaymentRepository> paymentRepo_;
    std::shared_ptr<BusinessQuotaService> quotaService_;
};

} // namespace Business

namespace Presentation {

// ---------- HTTP / Session Abstractions ----------
class PresentationHttpRequest final {
public:
    std::string method;
    std::string path;
    bool isSsl{true};

    std::string queryParam(const std::string& key) const;
    std::string header(const std::string& key) const;
    std::string body() const;
};

class PresentationHttpResponse final {
public:
    int statusCode{200};
    std::string contentType;
    std::string bodyBytes;
    std::vector<std::pair<std::string, std::string>> headers;

    void setRedirect(const std::string& url, int status = 302);
};

class PresentationSessionContext final {
public:
    std::string userId;
    bool authenticated{false};
};

class PresentationFileUpload final {
public:
    std::string filename;
    std::string bytes;
};

// ---------- View Models ----------
struct PresentationProfileViewModel final {
    std::string name;
    std::string email;
    std::string pictureUrl;
    std::int64_t remainingQuota{0};
    std::string createdAtIso;
    std::string lastLoginAtIso;
};

struct PresentationChartHistoryItemViewModel final {
    std::string chartId;
    std::string title;
    std::string chartTypeLabel;
    std::string createdAtIso;
    std::string previewUrl;
};

struct PresentationDashboardViewModel final {
    std::vector<PresentationChartHistoryItemViewModel> items;
};

struct PresentationValidationHintViewModel final {
    bool ok{false};
    std::vector<std::string> messages;
};

class PresentationViewModelFactory {
public:
    PresentationViewModelFactory() = default;

    PresentationProfileViewModel toProfileVM(const Business::BusinessUserProfile& profile) const;
    PresentationDashboardViewModel toDashboardVM(const Business::BusinessDashboard& dashboard) const;
    PresentationValidationHintViewModel toValidationVM(const Business::BusinessCsvValidationResult& result) const;
};

// ---------- Controllers ----------
class PresentationAuthController {
public:
    PresentationAuthController(std::shared_ptr<Business::BusinessAuthService> authService,
                               std::shared_ptr<Business::BusinessSslPolicy> sslPolicy);

    PresentationHttpResponse beginGoogleLogin(const PresentationHttpRequest& req) const;
    PresentationHttpResponse googleCallback(const PresentationHttpRequest& req,
                                           PresentationSessionContext& session,
                                           const std::chrono::system_clock::time_point& now) const;

private:
    std::shared_ptr<Business::BusinessAuthService> authService_;
    std::shared_ptr<Business::BusinessSslPolicy> sslPolicy_;
};

class PresentationTemplateController {
public:
    PresentationTemplateController(std::shared_ptr<Business::BusinessTemplateService> templateService,
                                   std::shared_ptr<Business::BusinessSslPolicy> sslPolicy);

    PresentationHttpResponse downloadTemplate(const PresentationHttpRequest& req,
                                              const PresentationSessionContext& session) const;

private:
    std::shared_ptr<Business::BusinessTemplateService> templateService_;
    std::shared_ptr<Business::BusinessSslPolicy> sslPolicy_;
};

class PresentationChartController {
public:
    PresentationChartController(std::shared_ptr<Business::BusinessChartService> chartService,
                                std::shared_ptr<Business::BusinessCsvValidationService> csvValidator,
                                std::shared_ptr<Business::BusinessSslPolicy> sslPolicy,
                                std::shared_ptr<PresentationViewModelFactory> vmFactory);

    PresentationHttpResponse validateCsv(const PresentationHttpRequest& req,
                                        const PresentationSessionContext& session,
                                        const PresentationFileUpload& upload) const;

    PresentationHttpResponse createChart(const PresentationHttpRequest& req,
                                        const PresentationSessionContext& session,
                                        const PresentationFileUpload& upload,
                                        const std::chrono::system_clock::time_point& now) const;

    PresentationHttpResponse downloadChart(const PresentationHttpRequest& req,
                                          const PresentationSessionContext& session) const;

    PresentationHttpResponse deleteChart(const PresentationHttpRequest& req,
                                        const PresentationSessionContext& session) const;

private:
    std::shared_ptr<Business::BusinessChartService> chartService_;
    std::shared_ptr<Business::BusinessCsvValidationService> csvValidator_;
    std::shared_ptr<Business::BusinessSslPolicy> sslPolicy_;
    std::shared_ptr<PresentationViewModelFactory> vmFactory_;
};

class PresentationDashboardController {
public:
    PresentationDashboardController(std::shared_ptr<Business::BusinessDashboardService> dashboardService,
                                    std::shared_ptr<Business::BusinessSslPolicy> sslPolicy,
                                    std::shared_ptr<PresentationViewModelFactory> vmFactory);

    PresentationHttpResponse showDashboard(const PresentationHttpRequest& req,
                                          const PresentationSessionContext& session) const;

private:
    std::shared_ptr<Business::BusinessDashboardService> dashboardService_;
    std::shared_ptr<Business::BusinessSslPolicy> sslPolicy_;
    std::shared_ptr<PresentationViewModelFactory> vmFactory_;
};

class PresentationProfileController {
public:
    PresentationProfileController(std::shared_ptr<Business::BusinessUserService> userService,
                                  std::shared_ptr<Business::BusinessSslPolicy> sslPolicy,
                                  std::shared_ptr<PresentationViewModelFactory> vmFactory);

    PresentationHttpResponse showProfile(const PresentationHttpRequest& req,
                                         const PresentationSessionContext& session) const;

private:
    std::shared_ptr<Business::BusinessUserService> userService_;
    std::shared_ptr<Business::BusinessSslPolicy> sslPolicy_;
    std::shared_ptr<PresentationViewModelFactory> vmFactory_;
};

class PresentationPaymentController {
public:
    PresentationPaymentController(std::shared_ptr<Business::BusinessPaymentService> paymentService,
                                  std::shared_ptr<Business::BusinessSslPolicy> sslPolicy);

    PresentationHttpResponse startPurchase(const PresentationHttpRequest& req,
                                          const PresentationSessionContext& session,
                                          const std::chrono::system_clock::time_point& now) const;

    PresentationHttpResponse paymentWebhook(const PresentationHttpRequest& req,
                                           const std::chrono::system_clock::time_point& now) const;

private:
    std::shared_ptr<Business::BusinessPaymentService> paymentService_;
    std::shared_ptr<Business::BusinessSslPolicy> sslPolicy_;
};

} // namespace Presentation