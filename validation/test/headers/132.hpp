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
    Authorized,
    Captured,
    Failed,
    Refunded
};

enum class ChartJobStatus : std::uint8_t {
    Queued,
    Validating,
    Generating,
    Saving,
    Completed,
    Failed
};

// ---------- Entities ----------
class DataUserProfile {
public:
    std::string userId;
    std::string name;
    std::string email;
    std::string profilePictureUrl;
    std::int64_t remainingQuota = 0;
    std::chrono::system_clock::time_point createdAt{};
    std::chrono::system_clock::time_point lastLoginAt{};

    DataUserProfile() = default;
};

class DataChartRecord {
public:
    std::string chartId;
    std::string userId;
    ChartType chartType{ChartType::BasicLine};
    std::string title;
    std::string sourceCsvStorageKey;
    std::string previewImageStorageKey;
    std::map<ChartFormat, std::string> artifactStorageKeys;
    std::chrono::system_clock::time_point createdAt{};

    DataChartRecord() = default;
};

class DataQuotaTransaction {
public:
    std::string transactionId;
    std::string userId;
    std::int64_t delta = 0; // negative for consumption, positive for purchase
    std::string reason;
    std::chrono::system_clock::time_point createdAt{};

    DataQuotaTransaction() = default;
};

class DataPaymentOrder {
public:
    std::string orderId;
    std::string userId;
    std::string gatewayProvider;
    std::string gatewaySessionId;
    std::int64_t quotaUnits = 0;
    std::int64_t amountCents = 0;
    std::string currency;
    PaymentStatus status{PaymentStatus::Pending};
    std::chrono::system_clock::time_point createdAt{};

    DataPaymentOrder() = default;
};

// ---------- Persistence Abstractions ----------
class DataUserProfileRepository {
public:
    virtual ~DataUserProfileRepository() = default;

    virtual std::optional<DataUserProfile> FindById(const std::string& userId) const = 0;
    virtual std::optional<DataUserProfile> FindByEmail(const std::string& email) const = 0;
    virtual void Upsert(const DataUserProfile& profile) = 0;
    virtual void UpdateLastLogin(const std::string& userId,
                                 const std::chrono::system_clock::time_point& ts) = 0;
    virtual void UpdateRemainingQuota(const std::string& userId, std::int64_t newRemainingQuota) = 0;
};

class DataChartRecordRepository {
public:
    virtual ~DataChartRecordRepository() = default;

    virtual void Insert(const DataChartRecord& record) = 0;
    virtual std::optional<DataChartRecord> FindById(const std::string& chartId) const = 0;
    virtual std::vector<DataChartRecord> ListByUser(const std::string& userId,
                                                    std::size_t limit,
                                                    std::size_t offset) const = 0;
    virtual void DeleteById(const std::string& chartId, const std::string& userId) = 0;
};

class DataQuotaTransactionRepository {
public:
    virtual ~DataQuotaTransactionRepository() = default;

    virtual void Insert(const DataQuotaTransaction& tx) = 0;
    virtual std::vector<DataQuotaTransaction> ListByUser(const std::string& userId,
                                                         std::size_t limit,
                                                         std::size_t offset) const = 0;
};

class DataPaymentOrderRepository {
public:
    virtual ~DataPaymentOrderRepository() = default;

    virtual void Insert(const DataPaymentOrder& order) = 0;
    virtual std::optional<DataPaymentOrder> FindById(const std::string& orderId) const = 0;
    virtual void UpdateStatus(const std::string& orderId, PaymentStatus status) = 0;
    virtual void UpdateGatewaySession(const std::string& orderId, const std::string& gatewaySessionId) = 0;
};

// ---------- Storage / Files ----------
class DataBinaryObject {
public:
    std::vector<std::uint8_t> bytes;
    std::string contentType;

    DataBinaryObject() = default;
};

class DataObjectStorageGateway {
public:
    virtual ~DataObjectStorageGateway() = default;

    virtual std::string PutObject(const std::string& keyHint,
                                  const DataBinaryObject& obj) = 0;
    virtual std::optional<DataBinaryObject> GetObject(const std::string& storageKey) const = 0;
    virtual void DeleteObject(const std::string& storageKey) = 0;
};

} // namespace Data

namespace Business {

// Forward declarations for cross-namespace dependencies
class BusinessAuthService;
class BusinessTemplateService;
class BusinessCsvValidationService;
class BusinessChartGenerationService;
class BusinessChartArtifactService;
class BusinessDashboardService;
class BusinessQuotaService;
class BusinessPaymentService;
class BusinessUserProfileService;
class BusinessChartLifecycleService;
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

// Forward declarations for Data tier dependencies
} // namespace Business

namespace Business {

// ---------- DTOs / Requests / Responses ----------
class BusinessAuthSession {
public:
    std::string userId;
    std::string email;
    std::string displayName;
    std::string profilePictureUrl;
    std::string accessToken;
    std::chrono::system_clock::time_point issuedAt{};
    std::chrono::system_clock::time_point expiresAt{};

    BusinessAuthSession() = default;
};

class BusinessCsvTemplateDescriptor {
public:
    Data::ChartType chartType{Data::ChartType::BasicLine};
    std::string templateName;
    std::vector<std::string> columns;
    std::map<std::string, std::string> columnTypes; // column -> type name
    std::vector<std::string> mandatoryColumns;

    BusinessCsvTemplateDescriptor() = default;
};

class BusinessCsvValidationResult {
public:
    bool valid = false;
    std::vector<std::string> errors;
    std::vector<std::string> warnings;

    BusinessCsvValidationResult() = default;
};

class BusinessChartCreateRequest {
public:
    std::string userId;
    Data::ChartType chartType{Data::ChartType::BasicLine};
    std::string chartTitle;
    std::string originalFilename;
    Data::DataBinaryObject csvFile;

    BusinessChartCreateRequest() = default;
};

class BusinessChartCreateResult {
public:
    bool success = false;
    std::string chartId;
    std::vector<std::string> messages;
    BusinessCsvValidationResult validation;

    BusinessChartCreateResult() = default;
};

class BusinessChartArtifactBundle {
public:
    std::string chartId;
    std::map<Data::ChartFormat, Data::DataBinaryObject> artifacts;
    Data::DataBinaryObject previewPng;

    BusinessChartArtifactBundle() = default;
};

class BusinessDashboardItem {
public:
    std::string chartId;
    Data::ChartType chartType{Data::ChartType::BasicLine};
    std::string title;
    std::chrono::system_clock::time_point createdAt{};
    std::string previewImageStorageKey;

    BusinessDashboardItem() = default;
};

class BusinessDashboardPage {
public:
    std::vector<BusinessDashboardItem> items;
    std::size_t limit = 0;
    std::size_t offset = 0;

    BusinessDashboardPage() = default;
};

class BusinessProfileView {
public:
    std::string userId;
    std::string name;
    std::string email;
    std::string profilePictureUrl;
    std::int64_t remainingQuota = 0;
    std::chrono::system_clock::time_point createdAt{};
    std::chrono::system_clock::time_point lastLoginAt{};

    BusinessProfileView() = default;
};

class BusinessQuotaChargeResult {
public:
    bool charged = false;
    std::int64_t remainingQuota = 0;
    std::string message;

    BusinessQuotaChargeResult() = default;
};

class BusinessPaymentInitiationRequest {
public:
    std::string userId;
    std::int64_t quotaUnits = 0;
    std::int64_t amountCents = 0;
    std::string currency;

    BusinessPaymentInitiationRequest() = default;
};

class BusinessPaymentInitiationResult {
public:
    bool success = false;
    std::string orderId;
    std::string gatewayRedirectUrl;
    std::string message;

    BusinessPaymentInitiationResult() = default;
};

class BusinessPaymentConfirmation {
public:
    std::string orderId;
    std::string gatewayProvider;
    std::string gatewaySessionId;
    bool paid = false;

    BusinessPaymentConfirmation() = default;
};

// ---------- External Gateways (Business-facing) ----------
class BusinessGoogleOAuthGateway {
public:
    virtual ~BusinessGoogleOAuthGateway() = default;

    virtual std::optional<BusinessAuthSession> AuthenticateWithAuthorizationCode(
        const std::string& authorizationCode,
        const std::string& redirectUri) const = 0;
};

class BusinessHighchartsGateway {
public:
    virtual ~BusinessHighchartsGateway() = default;

    virtual std::string BuildChartOptionsJson(Data::ChartType chartType,
                                              const std::string& chartTitle,
                                              const std::vector<std::map<std::string, std::string>>& rows) const = 0;

    virtual BusinessChartArtifactBundle RenderArtifacts(const std::string& chartId,
                                                        const std::string& optionsJson,
                                                        const std::vector<Data::ChartFormat>& formats) const = 0;
};

class BusinessPaymentGateway {
public:
    virtual ~BusinessPaymentGateway() = default;

    virtual std::string CreateCheckoutSession(const std::string& orderId,
                                              std::int64_t amountCents,
                                              const std::string& currency,
                                              const std::string& description,
                                              const std::string& successUrl,
                                              const std::string& cancelUrl) const = 0;

    virtual bool VerifyAndParseCallback(const std::string& payload,
                                        const std::string& signature,
                                        BusinessPaymentConfirmation& outConfirmation) const = 0;
};

// ---------- Policies / Cross-cutting ----------
class BusinessAvailabilityPolicy {
public:
    virtual ~BusinessAvailabilityPolicy() = default;

    virtual bool PreferAvailabilityOverConsistency() const = 0;
    virtual std::chrono::milliseconds ChartGenerationSla() const = 0; // e.g., 3000ms
};

class BusinessSecurityPolicy {
public:
    virtual ~BusinessSecurityPolicy() = default;

    virtual bool RequireSsl() const = 0;
    virtual bool ValidateCsrfToken(const std::string& token) const = 0;
};

// ---------- Core Services ----------
class BusinessUserProfileService {
public:
    virtual ~BusinessUserProfileService() = default;

    virtual BusinessProfileView GetProfile(const std::string& userId) const = 0;
    virtual void UpsertFromGoogleSession(const BusinessAuthSession& session) = 0;
    virtual void UpdateLastLogin(const std::string& userId) = 0;
};

class BusinessAuthService {
public:
    virtual ~BusinessAuthService() = default;

    virtual std::optional<BusinessAuthSession> LoginWithGoogleAuthorizationCode(
        const std::string& authorizationCode,
        const std::string& redirectUri) = 0;

    virtual void Logout(const std::string& accessToken) = 0;
};

class BusinessTemplateService {
public:
    virtual ~BusinessTemplateService() = default;

    virtual std::vector<BusinessCsvTemplateDescriptor> ListSupportedTemplates() const = 0;
    virtual std::optional<Data::DataBinaryObject> DownloadTemplateCsv(Data::ChartType chartType) const = 0;
    virtual std::optional<BusinessCsvTemplateDescriptor> GetTemplateDescriptor(Data::ChartType chartType) const = 0;
};

class BusinessCsvParsingService {
public:
    virtual ~BusinessCsvParsingService() = default;

    virtual std::vector<std::map<std::string, std::string>> ParseToRows(const Data::DataBinaryObject& csvFile) const = 0;
};

class BusinessCsvValidationService {
public:
    virtual ~BusinessCsvValidationService() = default;

    virtual BusinessCsvValidationResult Validate(const BusinessCsvTemplateDescriptor& tmpl,
                                                 const Data::DataBinaryObject& csvFile) const = 0;
};

class BusinessQuotaService {
public:
    virtual ~BusinessQuotaService() = default;

    virtual bool HasSufficientQuota(const std::string& userId, std::int64_t requiredUnits) const = 0;
    virtual BusinessQuotaChargeResult ChargeForChartCreation(const std::string& userId,
                                                             const std::string& chartId,
                                                             std::int64_t units) = 0;
    virtual void CreditPurchasedQuota(const std::string& userId,
                                      const std::string& orderId,
                                      std::int64_t units) = 0;
};

class BusinessChartArtifactService {
public:
    virtual ~BusinessChartArtifactService() = default;

    virtual void SaveArtifacts(const BusinessChartArtifactBundle& bundle,
                               Data::DataChartRecord& inOutRecord) = 0;

    virtual std::optional<Data::DataBinaryObject> DownloadArtifact(const std::string& chartId,
                                                                   const std::string& userId,
                                                                   Data::ChartFormat format) const = 0;

    virtual void DeleteArtifacts(const Data::DataChartRecord& record) = 0;
};

class BusinessChartGenerationService {
public:
    virtual ~BusinessChartGenerationService() = default;

    virtual BusinessChartArtifactBundle Generate(const std::string& chartId,
                                                 Data::ChartType chartType,
                                                 const std::string& chartTitle,
                                                 const Data::DataBinaryObject& csvFile,
                                                 const std::vector<Data::ChartFormat>& formats) const = 0;
};

class BusinessChartLifecycleService {
public:
    virtual ~BusinessChartLifecycleService() = default;

    virtual BusinessChartCreateResult CreateChart(const BusinessChartCreateRequest& req) = 0;
    virtual void DeleteChart(const std::string& chartId, const std::string& userId) = 0;
};

class BusinessDashboardService {
public:
    virtual ~BusinessDashboardService() = default;

    virtual BusinessDashboardPage GetHistory(const std::string& userId,
                                             std::size_t limit,
                                             std::size_t offset) const = 0;
};

class BusinessPaymentService {
public:
    virtual ~BusinessPaymentService() = default;

    virtual BusinessPaymentInitiationResult InitiateQuotaPurchase(const BusinessPaymentInitiationRequest& req,
                                                                  const std::string& successUrl,
                                                                  const std::string& cancelUrl) = 0;

    virtual bool HandleGatewayCallback(const std::string& payload,
                                       const std::string& signature) = 0;
};

// ---------- Orchestrator / Application Facade ----------
class BusinessApplicationFacade {
public:
    virtual ~BusinessApplicationFacade() = default;

    virtual std::optional<BusinessAuthSession> Login(const std::string& authorizationCode,
                                                     const std::string& redirectUri) = 0;

    virtual BusinessProfileView GetProfile(const std::string& userId) const = 0;

    virtual std::vector<BusinessCsvTemplateDescriptor> ListTemplates() const = 0;
    virtual std::optional<Data::DataBinaryObject> DownloadTemplate(Data::ChartType chartType) const = 0;

    virtual BusinessChartCreateResult CreateChart(const BusinessChartCreateRequest& req) = 0;
    virtual BusinessDashboardPage GetDashboard(const std::string& userId,
                                               std::size_t limit,
                                               std::size_t offset) const = 0;

    virtual std::optional<Data::DataBinaryObject> DownloadChart(const std::string& chartId,
                                                                const std::string& userId,
                                                                Data::ChartFormat format) const = 0;

    virtual void DeleteChart(const std::string& chartId, const std::string& userId) = 0;

    virtual BusinessPaymentInitiationResult BuyQuota(const BusinessPaymentInitiationRequest& req,
                                                     const std::string& successUrl,
                                                     const std::string& cancelUrl) = 0;

    virtual bool PaymentCallback(const std::string& payload,
                                 const std::string& signature) = 0;
};

// ---------- Business Service Implementations (as classes for diagram completeness) ----------
class BusinessAuthServiceImpl final : public BusinessAuthService {
public:
    BusinessAuthServiceImpl(const BusinessGoogleOAuthGateway& googleGateway,
                            BusinessUserProfileService& profileService);

    std::optional<BusinessAuthSession> LoginWithGoogleAuthorizationCode(
        const std::string& authorizationCode,
        const std::string& redirectUri) override;

    void Logout(const std::string& accessToken) override;

private:
    const BusinessGoogleOAuthGateway& google_;
    BusinessUserProfileService& profiles_;
};

class BusinessUserProfileServiceImpl final : public BusinessUserProfileService {
public:
    BusinessUserProfileServiceImpl(Data::DataUserProfileRepository& repo);

    BusinessProfileView GetProfile(const std::string& userId) const override;
    void UpsertFromGoogleSession(const BusinessAuthSession& session) override;
    void UpdateLastLogin(const std::string& userId) override;

private:
    Data::DataUserProfileRepository& repo_;
};

class BusinessTemplateServiceImpl final : public BusinessTemplateService {
public:
    BusinessTemplateServiceImpl();

    std::vector<BusinessCsvTemplateDescriptor> ListSupportedTemplates() const override;
    std::optional<Data::DataBinaryObject> DownloadTemplateCsv(Data::ChartType chartType) const override;
    std::optional<BusinessCsvTemplateDescriptor> GetTemplateDescriptor(Data::ChartType chartType) const override;

private:
    std::vector<BusinessCsvTemplateDescriptor> templates_;
    std::map<Data::ChartType, Data::DataBinaryObject> templateFiles_;
};

class BusinessCsvParsingServiceImpl final : public BusinessCsvParsingService {
public:
    BusinessCsvParsingServiceImpl();

    std::vector<std::map<std::string, std::string>> ParseToRows(const Data::DataBinaryObject& csvFile) const override;
};

class BusinessCsvValidationServiceImpl final : public BusinessCsvValidationService {
public:
    BusinessCsvValidationServiceImpl(BusinessCsvParsingService& parser);

    BusinessCsvValidationResult Validate(const BusinessCsvTemplateDescriptor& tmpl,
                                         const Data::DataBinaryObject& csvFile) const override;

private:
    BusinessCsvParsingService& parser_;
};

class BusinessQuotaServiceImpl final : public BusinessQuotaService {
public:
    BusinessQuotaServiceImpl(Data::DataUserProfileRepository& userRepo,
                             Data::DataQuotaTransactionRepository& txRepo);

    bool HasSufficientQuota(const std::string& userId, std::int64_t requiredUnits) const override;
    BusinessQuotaChargeResult ChargeForChartCreation(const std::string& userId,
                                                     const std::string& chartId,
                                                     std::int64_t units) override;
    void CreditPurchasedQuota(const std::string& userId,
                              const std::string& orderId,
                              std::int64_t units) override;

private:
    Data::DataUserProfileRepository& users_;
    Data::DataQuotaTransactionRepository& txs_;
};

class BusinessChartGenerationServiceImpl final : public BusinessChartGenerationService {
public:
    BusinessChartGenerationServiceImpl(BusinessHighchartsGateway& highcharts,
                                       BusinessCsvParsingService& parser,
                                       BusinessAvailabilityPolicy& availabilityPolicy);

    BusinessChartArtifactBundle Generate(const std::string& chartId,
                                         Data::ChartType chartType,
                                         const std::string& chartTitle,
                                         const Data::DataBinaryObject& csvFile,
                                         const std::vector<Data::ChartFormat>& formats) const override;

private:
    BusinessHighchartsGateway& highcharts_;
    BusinessCsvParsingService& parser_;
    BusinessAvailabilityPolicy& availability_;
};

class BusinessChartArtifactServiceImpl final : public BusinessChartArtifactService {
public:
    BusinessChartArtifactServiceImpl(Data::DataObjectStorageGateway& storage,
                                     Data::DataChartRecordRepository& charts);

    void SaveArtifacts(const BusinessChartArtifactBundle& bundle,
                       Data::DataChartRecord& inOutRecord) override;

    std::optional<Data::DataBinaryObject> DownloadArtifact(const std::string& chartId,
                                                           const std::string& userId,
                                                           Data::ChartFormat format) const override;

    void DeleteArtifacts(const Data::DataChartRecord& record) override;

private:
    Data::DataObjectStorageGateway& storage_;
    Data::DataChartRecordRepository& charts_;
};

class BusinessChartLifecycleServiceImpl final : public BusinessChartLifecycleService {
public:
    BusinessChartLifecycleServiceImpl(BusinessTemplateService& templates,
                                      BusinessCsvValidationService& validator,
                                      BusinessChartGenerationService& generator,
                                      BusinessChartArtifactService& artifacts,
                                      BusinessQuotaService& quota,
                                      Data::DataChartRecordRepository& chartRepo,
                                      Data::DataObjectStorageGateway& storage);

    BusinessChartCreateResult CreateChart(const BusinessChartCreateRequest& req) override;
    void DeleteChart(const std::string& chartId, const std::string& userId) override;

private:
    BusinessTemplateService& templates_;
    BusinessCsvValidationService& validator_;
    BusinessChartGenerationService& generator_;
    BusinessChartArtifactService& artifacts_;
    BusinessQuotaService& quota_;
    Data::DataChartRecordRepository& chartRepo_;
    Data::DataObjectStorageGateway& storage_;
};

class BusinessDashboardServiceImpl final : public BusinessDashboardService {
public:
    BusinessDashboardServiceImpl(Data::DataChartRecordRepository& chartRepo);

    BusinessDashboardPage GetHistory(const std::string& userId,
                                     std::size_t limit,
                                     std::size_t offset) const override;

private:
    Data::DataChartRecordRepository& chartRepo_;
};

class BusinessPaymentServiceImpl final : public BusinessPaymentService {
public:
    BusinessPaymentServiceImpl(BusinessPaymentGateway& gateway,
                               Data::DataPaymentOrderRepository& orders,
                               BusinessQuotaService& quota);

    BusinessPaymentInitiationResult InitiateQuotaPurchase(const BusinessPaymentInitiationRequest& req,
                                                          const std::string& successUrl,
                                                          const std::string& cancelUrl) override;

    bool HandleGatewayCallback(const std::string& payload,
                               const std::string& signature) override;

private:
    BusinessPaymentGateway& gateway_;
    Data::DataPaymentOrderRepository& orders_;
    BusinessQuotaService& quota_;
};

class BusinessApplicationFacadeImpl final : public BusinessApplicationFacade {
public:
    BusinessApplicationFacadeImpl(BusinessAuthService& auth,
                                  BusinessUserProfileService& profiles,
                                  BusinessTemplateService& templates,
                                  BusinessChartLifecycleService& charts,
                                  BusinessDashboardService& dashboard,
                                  BusinessChartArtifactService& artifacts,
                                  BusinessPaymentService& payments);

    std::optional<BusinessAuthSession> Login(const std::string& authorizationCode,
                                             const std::string& redirectUri) override;

    BusinessProfileView GetProfile(const std::string& userId) const override;

    std::vector<BusinessCsvTemplateDescriptor> ListTemplates() const override;
    std::optional<Data::DataBinaryObject> DownloadTemplate(Data::ChartType chartType) const override;

    BusinessChartCreateResult CreateChart(const BusinessChartCreateRequest& req) override;
    BusinessDashboardPage GetDashboard(const std::string& userId,
                                       std::size_t limit,
                                       std::size_t offset) const override;

    std::optional<Data::DataBinaryObject> DownloadChart(const std::string& chartId,
                                                        const std::string& userId,
                                                        Data::ChartFormat format) const override;

    void DeleteChart(const std::string& chartId, const std::string& userId) override;

    BusinessPaymentInitiationResult BuyQuota(const BusinessPaymentInitiationRequest& req,
                                             const std::string& successUrl,
                                             const std::string& cancelUrl) override;

    bool PaymentCallback(const std::string& payload,
                         const std::string& signature) override;

private:
    BusinessAuthService& auth_;
    BusinessUserProfileService& profiles_;
    BusinessTemplateService& templates_;
    BusinessChartLifecycleService& charts_;
    BusinessDashboardService& dashboard_;
    BusinessChartArtifactService& artifacts_;
    BusinessPaymentService& payments_;
};

} // namespace Business

namespace Presentation {

// Forward declarations for Data tier types used in signatures
} // namespace Presentation

namespace Presentation {

// ---------- Presentation Models ----------
class PresentationHttpRequest {
public:
    std::string method;
    std::string path;
    std::map<std::string, std::string> headers;
    std::map<std::string, std::string> query;
    std::map<std::string, std::string> form;
    std::string body;

    PresentationHttpRequest() = default;
};

class PresentationHttpResponse {
public:
    int statusCode = 200;
    std::map<std::string, std::string> headers;
    std::string body;

    PresentationHttpResponse() = default;
};

class PresentationFileUpload {
public:
    std::string filename;
    std::string contentType;
    Data::DataBinaryObject content;

    PresentationFileUpload() = default;
};

class PresentationSessionContext {
public:
    std::string userId;
    std::string accessToken;
    bool authenticated = false;

    PresentationSessionContext() = default;
};

// ---------- UI / Controller Layer ----------
class PresentationSslEnforcer {
public:
    virtual ~PresentationSslEnforcer() = default;
    virtual bool IsSslRequest(const PresentationHttpRequest& req) const = 0;
};

class PresentationAuthController {
public:
    PresentationAuthController(Business::BusinessApplicationFacade& app,
                               PresentationSslEnforcer& ssl,
                               Business::BusinessSecurityPolicy& security);

    PresentationHttpResponse GoogleLoginCallback(const PresentationHttpRequest& req);
    PresentationHttpResponse Logout(const PresentationHttpRequest& req);

private:
    Business::BusinessApplicationFacade& app_;
    PresentationSslEnforcer& ssl_;
    Business::BusinessSecurityPolicy& security_;
};

class PresentationTemplateController {
public:
    PresentationTemplateController(Business::BusinessApplicationFacade& app,
                                   PresentationSslEnforcer& ssl,
                                   Business::BusinessSecurityPolicy& security);

    PresentationHttpResponse ListTemplates(const PresentationHttpRequest& req);
    PresentationHttpResponse DownloadTemplate(const PresentationHttpRequest& req, Data::ChartType chartType);

private:
    Business::BusinessApplicationFacade& app_;
    PresentationSslEnforcer& ssl_;
    Business::BusinessSecurityPolicy& security_;
};

class PresentationChartController {
public:
    PresentationChartController(Business::BusinessApplicationFacade& app,
                                PresentationSslEnforcer& ssl,
                                Business::BusinessSecurityPolicy& security);

    PresentationHttpResponse UploadAndCreateChart(const PresentationHttpRequest& req,
                                                 const PresentationSessionContext& session,
                                                 Data::ChartType chartType,
                                                 const std::string& chartTitle,
                                                 const PresentationFileUpload& csvUpload);

    PresentationHttpResponse DownloadChart(const PresentationHttpRequest& req,
                                           const PresentationSessionContext& session,
                                           const std::string& chartId,
                                           Data::ChartFormat format);

    PresentationHttpResponse DeleteChart(const PresentationHttpRequest& req,
                                         const PresentationSessionContext& session,
                                         const std::string& chartId);

private:
    Business::BusinessApplicationFacade& app_;
    PresentationSslEnforcer& ssl_;
    Business::BusinessSecurityPolicy& security_;
};

class PresentationDashboardController {
public:
    PresentationDashboardController(Business::BusinessApplicationFacade& app,
                                    PresentationSslEnforcer& ssl,
                                    Business::BusinessSecurityPolicy& security);

    PresentationHttpResponse GetDashboard(const PresentationHttpRequest& req,
                                          const PresentationSessionContext& session,
                                          std::size_t limit,
                                          std::size_t offset);

private:
    Business::BusinessApplicationFacade& app_;
    PresentationSslEnforcer& ssl_;
    Business::BusinessSecurityPolicy& security_;
};

class PresentationProfileController {
public:
    PresentationProfileController(Business::BusinessApplicationFacade& app,
                                  PresentationSslEnforcer& ssl,
                                  Business::BusinessSecurityPolicy& security);

    PresentationHttpResponse GetProfile(const PresentationHttpRequest& req,
                                        const PresentationSessionContext& session);

private:
    Business::BusinessApplicationFacade& app_;
    PresentationSslEnforcer& ssl_;
    Business::BusinessSecurityPolicy& security_;
};

class PresentationPaymentController {
public:
    PresentationPaymentController(Business::BusinessApplicationFacade& app,
                                  PresentationSslEnforcer& ssl,
                                  Business::BusinessSecurityPolicy& security);

    PresentationHttpResponse StartQuotaPurchase(const PresentationHttpRequest& req,
                                                const PresentationSessionContext& session,
                                                std::int64_t quotaUnits,
                                                std::int64_t amountCents,
                                                const std::string& currency,
                                                const std::string& successUrl,
                                                const std::string& cancelUrl);

    PresentationHttpResponse PaymentGatewayCallback(const PresentationHttpRequest& req,
                                                    const std::string& signatureHeader);

private:
    Business::BusinessApplicationFacade& app_;
    PresentationSslEnforcer& ssl_;
    Business::BusinessSecurityPolicy& security_;
};

// ---------- View Composition (guided workflows / hints) ----------
class PresentationTooltipHintService {
public:
    PresentationTooltipHintService();

    std::string HintForCsvUpload(Data::ChartType chartType) const;
    std::string HintForValidationError(const std::string& errorCodeOrMessage) const;
};

class PresentationDashboardViewModelBuilder {
public:
    PresentationDashboardViewModelBuilder();

    std::string BuildDashboardHtml(const Business::BusinessDashboardPage& page) const;
};

class PresentationProfileViewModelBuilder {
public:
    PresentationProfileViewModelBuilder();

    std::string BuildProfileHtml(const Business::BusinessProfileView& profile) const;
};

} // namespace Presentation