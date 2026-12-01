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
    BasicLine = 0,
    LineWithAnnotations = 1,
    BasicColumn = 2
};

enum class DataChartFormat : std::uint8_t {
    PDF = 0,
    PNG = 1,
    SVG = 2,
    HTML = 3
};

enum class DataPaymentStatus : std::uint8_t {
    Pending = 0,
    Succeeded = 1,
    Failed = 2,
    Canceled = 3
};

enum class DataQuotaTransactionType : std::uint8_t {
    ChargeForChart = 0,
    Purchase = 1,
    Refund = 2,
    AdminAdjustment = 3
};

struct DataTimestamp {
    std::chrono::system_clock::time_point value{};
};

struct DataMoney {
    std::string currency; // e.g. "USD"
    std::int64_t minorUnits{0}; // cents
};

struct DataChartPreview {
    std::string mimeType;   // e.g. "image/png"
    std::string dataBase64; // small thumbnail/preview
};

struct DataCsvTemplateDefinition {
    DataChartType chartType{DataChartType::BasicLine};
    std::string templateName;
    std::vector<std::string> columns;
    std::vector<std::string> columnTypes; // e.g. "date","number","string"
    std::vector<bool> mandatory;
};

// ---------- Entities ----------
class DataUserProfileEntity {
public:
    std::string userId; // internal id
    std::string googleSubject; // stable Google sub
    std::string name;
    std::string email;
    std::string profilePictureUrl;

    std::int64_t remainingQuota{0};

    DataTimestamp createdAt;
    DataTimestamp lastLoginAt;
};

class DataChartEntity {
public:
    std::string chartId;
    std::string userId;

    DataChartType chartType{DataChartType::BasicLine};
    std::string title;

    DataTimestamp createdAt;

    // Storage references for generated artifacts
    std::map<DataChartFormat, std::string> artifactUris; // server paths/URIs
    std::optional<DataChartPreview> preview;

    // Original upload references
    std::string uploadedCsvUri;
    std::string uploadedCsvOriginalName;
};

class DataQuotaTransactionEntity {
public:
    std::string transactionId;
    std::string userId;

    DataQuotaTransactionType type{DataQuotaTransactionType::ChargeForChart};
    std::int64_t delta{0}; // +purchase, -charge
    std::string reason;

    DataTimestamp createdAt;
};

class DataPaymentOrderEntity {
public:
    std::string orderId;
    std::string userId;

    DataMoney amount;
    std::int64_t quotaUnitsToGrant{0};

    DataPaymentStatus status{DataPaymentStatus::Pending};
    std::string paymentGatewayReference;

    DataTimestamp createdAt;
    std::optional<DataTimestamp> completedAt;
};

// ---------- Repository Interfaces ----------
class DataUserProfileRepository {
public:
    virtual ~DataUserProfileRepository() = default;

    virtual std::optional<DataUserProfileEntity> findByUserId(const std::string& userId) const = 0;
    virtual std::optional<DataUserProfileEntity> findByGoogleSubject(const std::string& googleSubject) const = 0;

    virtual void upsert(const DataUserProfileEntity& profile) = 0;
    virtual void updateLastLogin(const std::string& userId, const DataTimestamp& ts) = 0;
    virtual void updateRemainingQuota(const std::string& userId, std::int64_t newQuota) = 0;
};

class DataChartRepository {
public:
    virtual ~DataChartRepository() = default;

    virtual std::optional<DataChartEntity> findByChartId(const std::string& chartId) const = 0;
    virtual std::vector<DataChartEntity> listByUserId(const std::string& userId, std::size_t limit, std::size_t offset) const = 0;

    virtual void insert(const DataChartEntity& chart) = 0;
    virtual void updateArtifacts(const std::string& chartId, const std::map<DataChartFormat, std::string>& artifactUris) = 0;
    virtual void updatePreview(const std::string& chartId, const DataChartPreview& preview) = 0;

    virtual void remove(const std::string& chartId) = 0;
};

class DataQuotaTransactionRepository {
public:
    virtual ~DataQuotaTransactionRepository() = default;

    virtual void insert(const DataQuotaTransactionEntity& tx) = 0;
    virtual std::vector<DataQuotaTransactionEntity> listByUserId(const std::string& userId, std::size_t limit, std::size_t offset) const = 0;
};

class DataPaymentOrderRepository {
public:
    virtual ~DataPaymentOrderRepository() = default;

    virtual std::optional<DataPaymentOrderEntity> findByOrderId(const std::string& orderId) const = 0;
    virtual void insert(const DataPaymentOrderEntity& order) = 0;
    virtual void updateStatus(const std::string& orderId, DataPaymentStatus status, const std::string& gatewayRef) = 0;
};

// ---------- Storage / External Data Gateways ----------
class DataFileStorageGateway {
public:
    virtual ~DataFileStorageGateway() = default;

    virtual std::string saveUploadedCsv(const std::string& userId,
                                        const std::string& originalFileName,
                                        const std::string& csvBytes) = 0;

    virtual std::string saveChartArtifact(const std::string& userId,
                                         const std::string& chartId,
                                         DataChartFormat format,
                                         const std::string& bytes) = 0;

    virtual std::string loadBytesByUri(const std::string& uri) const = 0;
    virtual void deleteByUri(const std::string& uri) = 0;
};

class DataTemplateCatalog {
public:
    virtual ~DataTemplateCatalog() = default;

    virtual DataCsvTemplateDefinition getTemplate(DataChartType chartType) const = 0;
    virtual std::string getTemplateCsvBytes(DataChartType chartType) const = 0;
};

class DataDistributedLockGateway {
public:
    virtual ~DataDistributedLockGateway() = default;

    virtual bool tryAcquire(const std::string& key, std::chrono::milliseconds ttl) = 0;
    virtual void release(const std::string& key) = 0;
};

} // namespace Data

namespace Business {

// Forward declarations for cross-namespace dependencies
class BusinessAuthService;
class BusinessUserProfileService;
class BusinessTemplateService;
class BusinessCsvValidationService;
class BusinessChartGenerationService;
class BusinessChartService;
class BusinessQuotaService;
class BusinessPaymentService;
class BusinessDashboardService;
class BusinessSecurityPolicy;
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

} // namespace Presentation

namespace Business {

// Forward declarations for Data dependencies
namespace Data {
    class DataUserProfileRepository;
    class DataChartRepository;
    class DataQuotaTransactionRepository;
    class DataPaymentOrderRepository;
    class DataFileStorageGateway;
    class DataTemplateCatalog;
    class DataDistributedLockGateway;

    class DataUserProfileEntity;
    class DataChartEntity;
    class DataPaymentOrderEntity;

    enum class DataChartType : std::uint8_t;
    enum class DataChartFormat : std::uint8_t;
    enum class DataPaymentStatus : std::uint8_t;

    struct DataCsvTemplateDefinition;
    struct DataTimestamp;
    struct DataMoney;
}

// ---------- DTOs / Domain Models ----------
struct BusinessGoogleIdentity {
    std::string googleSubject;
    std::string name;
    std::string email;
    std::string profilePictureUrl;
};

struct BusinessSessionToken {
    std::string token;
    Data::DataTimestamp issuedAt;
    Data::DataTimestamp expiresAt;
};

struct BusinessUserProfileView {
    std::string userId;
    std::string name;
    std::string email;
    std::string profilePictureUrl;
    std::int64_t remainingQuota{0};
    Data::DataTimestamp createdAt;
    Data::DataTimestamp lastLoginAt;
};

struct BusinessCsvUpload {
    std::string originalFileName;
    std::string csvBytes;
};

struct BusinessCsvValidationError {
    std::string message;
    std::size_t row{0};
    std::size_t column{0};
    std::string columnName;
};

struct BusinessCsvValidationResult {
    bool ok{false};
    std::vector<BusinessCsvValidationError> errors;
};

struct BusinessChartRequest {
    Data::DataChartType chartType;
    std::string title;
    BusinessCsvUpload upload;
};

struct BusinessChartArtifactBundle {
    std::map<Data::DataChartFormat, std::string> bytesByFormat; // generated bytes
    std::optional<std::string> previewPngBytes; // for dashboard preview
};

struct BusinessChartSummary {
    std::string chartId;
    Data::DataChartType chartType;
    std::string title;
    Data::DataTimestamp createdAt;
    std::optional<std::string> previewMimeType;
    std::optional<std::string> previewDataBase64;
};

struct BusinessDashboardPage {
    std::vector<BusinessChartSummary> charts;
    std::size_t limit{0};
    std::size_t offset{0};
};

struct BusinessPaymentOrderRequest {
    Data::DataMoney amount;
    std::int64_t quotaUnitsToBuy{0};
    std::string successCallbackUrl;
    std::string cancelCallbackUrl;
};

struct BusinessPaymentOrderResponse {
    std::string orderId;
    std::string paymentRedirectUrl;
};

struct BusinessPaymentWebhookEvent {
    std::string gatewayReference;
    std::string orderId;
    Data::DataPaymentStatus status;
};

// ---------- Policies / Cross-cutting ----------
class BusinessSecurityPolicy {
public:
    virtual ~BusinessSecurityPolicy() = default;
    virtual bool requireSsl(const std::string& requestScheme) const = 0;
};

class BusinessAvailabilityPolicy {
public:
    virtual ~BusinessAvailabilityPolicy() = default;

    // Prefer availability over consistency during partitions: allow degraded operations.
    virtual bool allowDegradedReads() const = 0;
    virtual bool allowDegradedWrites() const = 0;
};

// ---------- Services ----------
class BusinessAuthService {
public:
    virtual ~BusinessAuthService() = default;

    virtual BusinessSessionToken authenticateWithGoogleIdToken(const std::string& googleIdToken) = 0;
    virtual std::optional<std::string> validateSessionToken(const std::string& sessionToken) const = 0; // returns userId
    virtual void logout(const std::string& sessionToken) = 0;
};

class BusinessUserProfileService {
public:
    virtual ~BusinessUserProfileService() = default;

    virtual BusinessUserProfileView getProfile(const std::string& userId) const = 0;
    virtual BusinessUserProfileView upsertFromGoogleIdentity(const BusinessGoogleIdentity& identity,
                                                            const Data::DataTimestamp& loginTs) = 0;
};

class BusinessTemplateService {
public:
    virtual ~BusinessTemplateService() = default;

    virtual Data::DataCsvTemplateDefinition getTemplateDefinition(Data::DataChartType chartType) const = 0;
    virtual std::string downloadTemplateCsv(Data::DataChartType chartType) const = 0;
};

class BusinessCsvValidationService {
public:
    virtual ~BusinessCsvValidationService() = default;

    virtual BusinessCsvValidationResult validateAgainstTemplate(const std::string& csvBytes,
                                                               const Data::DataCsvTemplateDefinition& tmpl) const = 0;
};

class BusinessQuotaService {
public:
    virtual ~BusinessQuotaService() = default;

    virtual bool hasSufficientQuota(const std::string& userId, std::int64_t requiredUnits) const = 0;
    virtual void chargeQuotaForChartCreation(const std::string& userId, const std::string& chartId, std::int64_t units) = 0;
    virtual void grantPurchasedQuota(const std::string& userId, const std::string& orderId, std::int64_t units) = 0;
};

class BusinessChartGenerationService {
public:
    virtual ~BusinessChartGenerationService() = default;

    // Must complete within 3 seconds (enforced by caller/timeouts).
    virtual BusinessChartArtifactBundle generateWithHighcharts(Data::DataChartType chartType,
                                                              const std::string& title,
                                                              const std::string& csvBytes) const = 0;
};

class BusinessChartService {
public:
    virtual ~BusinessChartService() = default;

    virtual std::string createChartFromCsv(const std::string& userId, const BusinessChartRequest& request) = 0;
    virtual std::string downloadChartArtifact(const std::string& userId, const std::string& chartId, Data::DataChartFormat format) const = 0;
    virtual void deleteChart(const std::string& userId, const std::string& chartId) = 0;
};

class BusinessDashboardService {
public:
    virtual ~BusinessDashboardService() = default;

    virtual BusinessDashboardPage getHistory(const std::string& userId, std::size_t limit, std::size_t offset) const = 0;
};

class BusinessPaymentService {
public:
    virtual ~BusinessPaymentService() = default;

    virtual BusinessPaymentOrderResponse createPaymentOrder(const std::string& userId, const BusinessPaymentOrderRequest& request) = 0;
    virtual void handlePaymentWebhook(const BusinessPaymentWebhookEvent& event) = 0;
};

// ---------- Concrete Orchestrator (optional composition root helper) ----------
class BusinessApplicationFacade {
public:
    BusinessApplicationFacade(std::shared_ptr<BusinessAuthService> auth,
                              std::shared_ptr<BusinessUserProfileService> profiles,
                              std::shared_ptr<BusinessTemplateService> templates,
                              std::shared_ptr<BusinessChartService> charts,
                              std::shared_ptr<BusinessDashboardService> dashboard,
                              std::shared_ptr<BusinessPaymentService> payments,
                              std::shared_ptr<BusinessSecurityPolicy> security,
                              std::shared_ptr<BusinessAvailabilityPolicy> availability);

    std::shared_ptr<BusinessAuthService> authService() const;
    std::shared_ptr<BusinessUserProfileService> userProfileService() const;
    std::shared_ptr<BusinessTemplateService> templateService() const;
    std::shared_ptr<BusinessChartService> chartService() const;
    std::shared_ptr<BusinessDashboardService> dashboardService() const;
    std::shared_ptr<BusinessPaymentService> paymentService() const;
    std::shared_ptr<BusinessSecurityPolicy> securityPolicy() const;
    std::shared_ptr<BusinessAvailabilityPolicy> availabilityPolicy() const;

private:
    std::shared_ptr<BusinessAuthService> m_auth;
    std::shared_ptr<BusinessUserProfileService> m_profiles;
    std::shared_ptr<BusinessTemplateService> m_templates;
    std::shared_ptr<BusinessChartService> m_charts;
    std::shared_ptr<BusinessDashboardService> m_dashboard;
    std::shared_ptr<BusinessPaymentService> m_payments;
    std::shared_ptr<BusinessSecurityPolicy> m_security;
    std::shared_ptr<BusinessAvailabilityPolicy> m_availability;
};

// ---------- Service Implementations (interfaces to Data layer) ----------
class BusinessAuthServiceImpl final : public BusinessAuthService {
public:
    BusinessAuthServiceImpl(std::shared_ptr<Data::DataUserProfileRepository> userRepo,
                            std::shared_ptr<BusinessUserProfileService> profileService);

    BusinessSessionToken authenticateWithGoogleIdToken(const std::string& googleIdToken) override;
    std::optional<std::string> validateSessionToken(const std::string& sessionToken) const override;
    void logout(const std::string& sessionToken) override;

private:
    std::shared_ptr<Data::DataUserProfileRepository> m_userRepo;
    std::shared_ptr<BusinessUserProfileService> m_profileService;
};

class BusinessUserProfileServiceImpl final : public BusinessUserProfileService {
public:
    explicit BusinessUserProfileServiceImpl(std::shared_ptr<Data::DataUserProfileRepository> userRepo);

    BusinessUserProfileView getProfile(const std::string& userId) const override;
    BusinessUserProfileView upsertFromGoogleIdentity(const BusinessGoogleIdentity& identity,
                                                    const Data::DataTimestamp& loginTs) override;

private:
    std::shared_ptr<Data::DataUserProfileRepository> m_userRepo;
};

class BusinessTemplateServiceImpl final : public BusinessTemplateService {
public:
    explicit BusinessTemplateServiceImpl(std::shared_ptr<Data::DataTemplateCatalog> catalog);

    Data::DataCsvTemplateDefinition getTemplateDefinition(Data::DataChartType chartType) const override;
    std::string downloadTemplateCsv(Data::DataChartType chartType) const override;

private:
    std::shared_ptr<Data::DataTemplateCatalog> m_catalog;
};

class BusinessCsvValidationServiceImpl final : public BusinessCsvValidationService {
public:
    BusinessCsvValidationServiceImpl();

    BusinessCsvValidationResult validateAgainstTemplate(const std::string& csvBytes,
                                                       const Data::DataCsvTemplateDefinition& tmpl) const override;
};

class BusinessQuotaServiceImpl final : public BusinessQuotaService {
public:
    BusinessQuotaServiceImpl(std::shared_ptr<Data::DataUserProfileRepository> userRepo,
                             std::shared_ptr<Data::DataQuotaTransactionRepository> quotaRepo,
                             std::shared_ptr<Data::DataDistributedLockGateway> lockGateway);

    bool hasSufficientQuota(const std::string& userId, std::int64_t requiredUnits) const override;
    void chargeQuotaForChartCreation(const std::string& userId, const std::string& chartId, std::int64_t units) override;
    void grantPurchasedQuota(const std::string& userId, const std::string& orderId, std::int64_t units) override;

private:
    std::shared_ptr<Data::DataUserProfileRepository> m_userRepo;
    std::shared_ptr<Data::DataQuotaTransactionRepository> m_quotaRepo;
    std::shared_ptr<Data::DataDistributedLockGateway> m_lockGateway;
};

class BusinessChartGenerationServiceImpl final : public BusinessChartGenerationService {
public:
    BusinessChartGenerationServiceImpl();

    BusinessChartArtifactBundle generateWithHighcharts(Data::DataChartType chartType,
                                                      const std::string& title,
                                                      const std::string& csvBytes) const override;
};

class BusinessChartServiceImpl final : public BusinessChartService {
public:
    BusinessChartServiceImpl(std::shared_ptr<Data::DataChartRepository> chartRepo,
                             std::shared_ptr<Data::DataFileStorageGateway> storage,
                             std::shared_ptr<BusinessTemplateService> templates,
                             std::shared_ptr<BusinessCsvValidationService> validator,
                             std::shared_ptr<BusinessChartGenerationService> generator,
                             std::shared_ptr<BusinessQuotaService> quota);

    std::string createChartFromCsv(const std::string& userId, const BusinessChartRequest& request) override;
    std::string downloadChartArtifact(const std::string& userId, const std::string& chartId, Data::DataChartFormat format) const override;
    void deleteChart(const std::string& userId, const std::string& chartId) override;

private:
    std::shared_ptr<Data::DataChartRepository> m_chartRepo;
    std::shared_ptr<Data::DataFileStorageGateway> m_storage;
    std::shared_ptr<BusinessTemplateService> m_templates;
    std::shared_ptr<BusinessCsvValidationService> m_validator;
    std::shared_ptr<BusinessChartGenerationService> m_generator;
    std::shared_ptr<BusinessQuotaService> m_quota;
};

class BusinessDashboardServiceImpl final : public BusinessDashboardService {
public:
    explicit BusinessDashboardServiceImpl(std::shared_ptr<Data::DataChartRepository> chartRepo);

    BusinessDashboardPage getHistory(const std::string& userId, std::size_t limit, std::size_t offset) const override;

private:
    std::shared_ptr<Data::DataChartRepository> m_chartRepo;
};

class BusinessPaymentServiceImpl final : public BusinessPaymentService {
public:
    BusinessPaymentServiceImpl(std::shared_ptr<Data::DataPaymentOrderRepository> orderRepo,
                               std::shared_ptr<BusinessQuotaService> quotaService);

    BusinessPaymentOrderResponse createPaymentOrder(const std::string& userId, const BusinessPaymentOrderRequest& request) override;
    void handlePaymentWebhook(const BusinessPaymentWebhookEvent& event) override;

private:
    std::shared_ptr<Data::DataPaymentOrderRepository> m_orderRepo;
    std::shared_ptr<BusinessQuotaService> m_quotaService;
};

class BusinessSecurityPolicyImpl final : public BusinessSecurityPolicy {
public:
    BusinessSecurityPolicyImpl();
    bool requireSsl(const std::string& requestScheme) const override;
};

class BusinessAvailabilityPolicyImpl final : public BusinessAvailabilityPolicy {
public:
    BusinessAvailabilityPolicyImpl();
    bool allowDegradedReads() const override;
    bool allowDegradedWrites() const override;
};

} // namespace Business

namespace Presentation {

// Forward declarations for Business dependencies
namespace Business {
    class BusinessApplicationFacade;
    class BusinessAuthService;
    class BusinessTemplateService;
    class BusinessChartService;
    class BusinessDashboardService;
    class BusinessUserProfileService;
    class BusinessPaymentService;

    struct BusinessChartRequest;
    struct BusinessPaymentOrderRequest;
    struct BusinessPaymentWebhookEvent;

    struct BusinessSessionToken;
    struct BusinessUserProfileView;
    struct BusinessDashboardPage;
    struct BusinessPaymentOrderResponse;

    enum class DataChartType : std::uint8_t;   // not used; kept out intentionally
}

// Forward declarations for Data enums used in signatures
namespace Data {
    enum class DataChartType : std::uint8_t;
    enum class DataChartFormat : std::uint8_t;
}

// ---------- Presentation Models ----------
struct PresentationHttpRequest {
    std::string method;
    std::string path;
    std::string scheme; // "http"/"https"
    std::map<std::string, std::string> headers;
    std::map<std::string, std::string> query;
    std::string body;
};

struct PresentationHttpResponse {
    int statusCode{200};
    std::map<std::string, std::string> headers;
    std::string body;
};

struct PresentationFileResponse {
    int statusCode{200};
    std::string fileName;
    std::string mimeType;
    std::string bytes;
};

struct PresentationErrorView {
    std::string code;
    std::string message;
    std::vector<std::string> details;
};

struct PresentationChartCreateForm {
    Data::DataChartType chartType;
    std::string title;
    std::string csvOriginalFileName;
    std::string csvBytes;
};

struct PresentationQuotaPurchaseForm {
    std::string currency;
    std::int64_t minorUnits{0};
    std::int64_t quotaUnitsToBuy{0};
    std::string successCallbackUrl;
    std::string cancelCallbackUrl;
};

// ---------- Controllers ----------
class PresentationAuthController {
public:
    explicit PresentationAuthController(std::shared_ptr<Business::BusinessAuthService> auth,
                                        std::shared_ptr<Business::BusinessUserProfileService> profiles);

    PresentationHttpResponse googleLogin(const PresentationHttpRequest& req); // expects googleIdToken in body
    PresentationHttpResponse logout(const PresentationHttpRequest& req);

private:
    std::shared_ptr<Business::BusinessAuthService> m_auth;
    std::shared_ptr<Business::BusinessUserProfileService> m_profiles;
};

class PresentationTemplateController {
public:
    explicit PresentationTemplateController(std::shared_ptr<Business::BusinessTemplateService> templates);

    PresentationFileResponse downloadCsvTemplate(const PresentationHttpRequest& req, Data::DataChartType chartType);

private:
    std::shared_ptr<Business::BusinessTemplateService> m_templates;
};

class PresentationChartController {
public:
    explicit PresentationChartController(std::shared_ptr<Business::BusinessChartService> charts,
                                         std::shared_ptr<Business::BusinessAuthService> auth);

    PresentationHttpResponse createChart(const PresentationHttpRequest& req, const PresentationChartCreateForm& form);
    PresentationFileResponse downloadChart(const PresentationHttpRequest& req, const std::string& chartId, Data::DataChartFormat format);
    PresentationHttpResponse deleteChart(const PresentationHttpRequest& req, const std::string& chartId);

private:
    std::shared_ptr<Business::BusinessChartService> m_charts;
    std::shared_ptr<Business::BusinessAuthService> m_auth;
};

class PresentationDashboardController {
public:
    explicit PresentationDashboardController(std::shared_ptr<Business::BusinessDashboardService> dashboard,
                                             std::shared_ptr<Business::BusinessAuthService> auth);

    PresentationHttpResponse getHistory(const PresentationHttpRequest& req, std::size_t limit, std::size_t offset);

private:
    std::shared_ptr<Business::BusinessDashboardService> m_dashboard;
    std::shared_ptr<Business::BusinessAuthService> m_auth;
};

class PresentationProfileController {
public:
    explicit PresentationProfileController(std::shared_ptr<Business::BusinessUserProfileService> profiles,
                                           std::shared_ptr<Business::BusinessAuthService> auth);

    PresentationHttpResponse getMyProfile(const PresentationHttpRequest& req);

private:
    std::shared_ptr<Business::BusinessUserProfileService> m_profiles;
    std::shared_ptr<Business::BusinessAuthService> m_auth;
};

class PresentationPaymentController {
public:
    explicit PresentationPaymentController(std::shared_ptr<Business::BusinessPaymentService> payments,
                                           std::shared_ptr<Business::BusinessAuthService> auth);

    PresentationHttpResponse createOrder(const PresentationHttpRequest& req, const PresentationQuotaPurchaseForm& form);
    PresentationHttpResponse paymentWebhook(const PresentationHttpRequest& req); // gateway posts event

private:
    std::shared_ptr<Business::BusinessPaymentService> m_payments;
    std::shared_ptr<Business::BusinessAuthService> m_auth;
};

// ---------- UI Composition / Routing ----------
class PresentationRouter {
public:
    PresentationRouter(std::shared_ptr<PresentationAuthController> auth,
                       std::shared_ptr<PresentationTemplateController> templates,
                       std::shared_ptr<PresentationChartController> charts,
                       std::shared_ptr<PresentationDashboardController> dashboard,
                       std::shared_ptr<PresentationProfileController> profile,
                       std::shared_ptr<PresentationPaymentController> payments);

    PresentationHttpResponse route(const PresentationHttpRequest& req);

private:
    std::shared_ptr<PresentationAuthController> m_auth;
    std::shared_ptr<PresentationTemplateController> m_templates;
    std::shared_ptr<PresentationChartController> m_charts;
    std::shared_ptr<PresentationDashboardController> m_dashboard;
    std::shared_ptr<PresentationProfileController> m_profile;
    std::shared_ptr<PresentationPaymentController> m_payments;
};

class PresentationViewRenderer {
public:
    PresentationViewRenderer();

    std::string renderError(const PresentationErrorView& err) const;
    std::string renderDashboardJson(const Business::BusinessDashboardPage& page) const;
    std::string renderProfileJson(const Business::BusinessUserProfileView& profile) const;
    std::string renderPaymentOrderJson(const Business::BusinessPaymentOrderResponse& order) const;
};

} // namespace Presentation