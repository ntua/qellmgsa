#pragma once

#include <cstdint>
#include <string>
#include <vector>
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

struct DataChartId final {
    std::string value;
};

struct DataUserId final {
    std::string value;
};

struct DataPaymentId final {
    std::string value;
};

struct DataQuotaTransactionId final {
    std::string value;
};

struct DataTimestamp final {
    std::chrono::system_clock::time_point value;
};

struct DataMoney final {
    std::string currency; // e.g., "USD"
    std::int64_t minorUnits{0}; // cents
};

// ---------- Entities ----------
class DataUserProfile final {
public:
    DataUserId id;
    std::string name;
    std::string email;
    std::string profilePictureUrl;

    std::int32_t remainingQuota{0};
    DataTimestamp createdAt;
    DataTimestamp lastLoginAt;
};

class DataChartRecord final {
public:
    DataChartId id;
    DataUserId ownerUserId;

    DataChartType chartType{DataChartType::BasicLine};
    std::string title;

    std::string sourceCsvStoragePath;
    std::string previewImageStoragePath; // e.g., PNG thumbnail

    std::string pdfStoragePath;
    std::string pngStoragePath;
    std::string svgStoragePath;
    std::string htmlStoragePath;

    DataTimestamp createdAt;
};

class DataQuotaTransaction final {
public:
    DataQuotaTransactionId id;
    DataUserId userId;

    std::int32_t delta{0}; // negative for charge, positive for purchase
    std::string reason;    // e.g., "ChartCreation", "QuotaPurchase"
    DataTimestamp createdAt;

    std::optional<DataPaymentId> paymentId;
};

class DataPaymentRecord final {
public:
    DataPaymentId id;
    DataUserId userId;

    DataMoney amount;
    std::int32_t quotaPurchased{0};
    DataPaymentStatus status{DataPaymentStatus::Pending};

    std::string gatewayProvider; // e.g., "Stripe"
    std::string gatewayReference;
    DataTimestamp createdAt;
};

// ---------- Repository Interfaces ----------
class DataUserProfileRepository final {
public:
    virtual ~DataUserProfileRepository() = default;

    virtual std::optional<DataUserProfile> FindByEmail(const std::string& email) const = 0;
    virtual std::optional<DataUserProfile> FindById(const DataUserId& id) const = 0;

    virtual DataUserProfile UpsertFromGoogle(
        const std::string& googleSubject,
        const std::string& name,
        const std::string& email,
        const std::string& profilePictureUrl,
        const DataTimestamp& loginAt
    ) = 0;

    virtual void UpdateRemainingQuota(const DataUserId& id, std::int32_t newRemainingQuota) = 0;
    virtual void UpdateLastLogin(const DataUserId& id, const DataTimestamp& loginAt) = 0;
};

class DataChartRecordRepository final {
public:
    virtual ~DataChartRecordRepository() = default;

    virtual DataChartRecord Create(const DataChartRecord& record) = 0;
    virtual std::optional<DataChartRecord> FindById(const DataChartId& id) const = 0;
    virtual std::vector<DataChartRecord> ListByUser(const DataUserId& userId, std::size_t limit, std::size_t offset) const = 0;

    virtual void UpdateArtifacts(
        const DataChartId& id,
        const std::string& pdfPath,
        const std::string& pngPath,
        const std::string& svgPath,
        const std::string& htmlPath,
        const std::string& previewPath
    ) = 0;

    virtual void Delete(const DataChartId& id) = 0;
};

class DataQuotaTransactionRepository final {
public:
    virtual ~DataQuotaTransactionRepository() = default;

    virtual DataQuotaTransaction Append(const DataQuotaTransaction& tx) = 0;
    virtual std::vector<DataQuotaTransaction> ListByUser(const DataUserId& userId, std::size_t limit, std::size_t offset) const = 0;
};

class DataPaymentRecordRepository final {
public:
    virtual ~DataPaymentRecordRepository() = default;

    virtual DataPaymentRecord Create(const DataPaymentRecord& payment) = 0;
    virtual std::optional<DataPaymentRecord> FindById(const DataPaymentId& id) const = 0;
    virtual void UpdateStatus(const DataPaymentId& id, DataPaymentStatus status, const std::string& gatewayReference) = 0;
};

// ---------- Storage / Infrastructure Interfaces ----------
class DataFileStorageGateway final {
public:
    virtual ~DataFileStorageGateway() = default;

    virtual std::string SaveBytes(const std::string& logicalPath, const std::vector<std::uint8_t>& bytes, const std::string& contentType) = 0;
    virtual std::vector<std::uint8_t> LoadBytes(const std::string& storagePath) const = 0;
    virtual void DeletePath(const std::string& storagePath) = 0;
};

class DataTemplateCatalog final {
public:
    virtual ~DataTemplateCatalog() = default;

    virtual std::vector<std::uint8_t> GetCsvTemplateBytes(DataChartType type) const = 0;
    virtual std::string GetCsvTemplateFilename(DataChartType type) const = 0;
};

} // namespace Data

namespace Business {

// Forward declarations for cross-namespace dependencies
namespace Data {
    class DataUserProfileRepository;
    class DataChartRecordRepository;
    class DataQuotaTransactionRepository;
    class DataPaymentRecordRepository;
    class DataFileStorageGateway;
    class DataTemplateCatalog;

    class DataUserProfile;
    class DataChartRecord;

    struct DataUserId;
    struct DataChartId;
    struct DataPaymentId;
    struct DataTimestamp;
    struct DataMoney;

    enum class DataChartType : std::uint8_t;
    enum class DataChartFormat : std::uint8_t;
    enum class DataPaymentStatus : std::uint8_t;
}

// ---------- Business DTOs / Enums ----------
enum class BusinessAuthProvider : std::uint8_t {
    Google = 0
};

enum class BusinessCsvValidationSeverity : std::uint8_t {
    Info = 0,
    Warning = 1,
    Error = 2
};

struct BusinessCsvValidationIssue final {
    BusinessCsvValidationSeverity severity{BusinessCsvValidationSeverity::Error};
    std::string message;
    std::optional<std::size_t> rowIndex;
    std::optional<std::size_t> columnIndex;
    std::optional<std::string> columnName;
};

struct BusinessCsvValidationResult final {
    bool ok{false};
    std::vector<BusinessCsvValidationIssue> issues;
};

struct BusinessGoogleIdTokenClaims final {
    std::string subject; // stable Google user id
    std::string name;
    std::string email;
    std::string pictureUrl;
};

struct BusinessSession final {
    std::string sessionToken;
    Data::DataUserId userId;
    BusinessAuthProvider provider{BusinessAuthProvider::Google};
    Data::DataTimestamp issuedAt;
    Data::DataTimestamp expiresAt;
};

struct BusinessChartArtifacts final {
    std::vector<std::uint8_t> pdf;
    std::vector<std::uint8_t> png;
    std::vector<std::uint8_t> svg;
    std::vector<std::uint8_t> html;
    std::vector<std::uint8_t> previewPng;
};

struct BusinessChartCreateRequest final {
    Data::DataChartType chartType;
    std::string title;
    std::vector<std::uint8_t> csvBytes;
    std::string csvFilename;
};

struct BusinessChartCreateResponse final {
    Data::DataChartId chartId;
    Data::DataChartType chartType;
    std::string title;
    Data::DataTimestamp createdAt;
};

struct BusinessDashboardItem final {
    Data::DataChartId chartId;
    Data::DataChartType chartType;
    std::string title;
    Data::DataTimestamp createdAt;
    std::string previewStoragePath;
};

struct BusinessUserProfileView final {
    Data::DataUserId userId;
    std::string name;
    std::string email;
    std::string profilePictureUrl;
    std::int32_t remainingQuota{0};
    Data::DataTimestamp createdAt;
    Data::DataTimestamp lastLoginAt;
};

struct BusinessQuotaPurchaseRequest final {
    std::int32_t quotaUnits{0};
    Data::DataMoney amount;
    std::string currency;
};

struct BusinessQuotaPurchaseResponse final {
    Data::DataPaymentId paymentId;
    std::string paymentRedirectUrl;
};

struct BusinessDownloadPayload final {
    std::string filename;
    std::string contentType;
    std::vector<std::uint8_t> bytes;
};

// ---------- Domain Services ----------
class BusinessGoogleAuthService final {
public:
    virtual ~BusinessGoogleAuthService() = default;

    virtual BusinessGoogleIdTokenClaims VerifyIdToken(const std::string& idToken) const = 0;
};

class BusinessSessionService final {
public:
    virtual ~BusinessSessionService() = default;

    virtual BusinessSession CreateSession(const Data::DataUserId& userId, BusinessAuthProvider provider) = 0;
    virtual std::optional<BusinessSession> ValidateSession(const std::string& sessionToken) const = 0;
    virtual void RevokeSession(const std::string& sessionToken) = 0;
};

class BusinessCsvTemplateService final {
public:
    explicit BusinessCsvTemplateService(Data::DataTemplateCatalog& templates);

    BusinessDownloadPayload DownloadTemplate(Data::DataChartType type) const;

private:
    Data::DataTemplateCatalog& templates_;
};

class BusinessCsvValidationService final {
public:
    virtual ~BusinessCsvValidationService() = default;

    virtual BusinessCsvValidationResult Validate(Data::DataChartType type, const std::vector<std::uint8_t>& csvBytes) const = 0;
};

class BusinessHighchartsRenderService final {
public:
    virtual ~BusinessHighchartsRenderService() = default;

    // Generates PDF/PNG/SVG/HTML + preview; must complete within performance budget (e.g., 3 seconds).
    virtual BusinessChartArtifacts RenderFromCsv(Data::DataChartType type, const std::string& title, const std::vector<std::uint8_t>& csvBytes) const = 0;
};

class BusinessQuotaService final {
public:
    BusinessQuotaService(
        Data::DataUserProfileRepository& users,
        Data::DataQuotaTransactionRepository& quotaTx
    );

    bool HasSufficientQuota(const Data::DataUserId& userId, std::int32_t requiredUnits) const;
    void ChargeQuotaOrThrow(const Data::DataUserId& userId, std::int32_t units, const std::string& reason);
    void CreditQuota(const Data::DataUserId& userId, std::int32_t units, const std::string& reason, const std::optional<Data::DataPaymentId>& paymentId);

private:
    Data::DataUserProfileRepository& users_;
    Data::DataQuotaTransactionRepository& quotaTx_;
};

class BusinessPaymentGatewayService final {
public:
    virtual ~BusinessPaymentGatewayService() = default;

    virtual BusinessQuotaPurchaseResponse CreateCheckoutSession(
        const Data::DataUserId& userId,
        std::int32_t quotaUnits,
        const Data::DataMoney& amount
    ) = 0;

    virtual Data::DataPaymentStatus VerifyAndParseWebhook(
        const std::string& payload,
        const std::string& signatureHeader,
        Data::DataPaymentId& outPaymentId,
        std::string& outGatewayReference
    ) const = 0;
};

// ---------- Application Services (Use Cases) ----------
class BusinessAuthApplicationService final {
public:
    BusinessAuthApplicationService(
        BusinessGoogleAuthService& googleAuth,
        BusinessSessionService& sessions,
        Data::DataUserProfileRepository& users
    );

    BusinessSession LoginWithGoogleIdToken(const std::string& idToken, const Data::DataTimestamp& now);
    void Logout(const std::string& sessionToken);

private:
    BusinessGoogleAuthService& googleAuth_;
    BusinessSessionService& sessions_;
    Data::DataUserProfileRepository& users_;
};

class BusinessChartApplicationService final {
public:
    BusinessChartApplicationService(
        Data::DataChartRecordRepository& charts,
        Data::DataFileStorageGateway& storage,
        BusinessCsvValidationService& csvValidator,
        BusinessHighchartsRenderService& renderer,
        BusinessQuotaService& quota
    );

    BusinessCsvValidationResult ValidateCsv(Data::DataChartType type, const std::vector<std::uint8_t>& csvBytes) const;

    BusinessChartCreateResponse CreateChart(
        const Data::DataUserId& userId,
        const BusinessChartCreateRequest& request,
        const Data::DataTimestamp& now
    );

    std::vector<BusinessDashboardItem> GetDashboard(const Data::DataUserId& userId, std::size_t limit, std::size_t offset) const;

    BusinessDownloadPayload DownloadChartArtifact(
        const Data::DataUserId& userId,
        const Data::DataChartId& chartId,
        Data::DataChartFormat format
    ) const;

    void DeleteChart(const Data::DataUserId& userId, const Data::DataChartId& chartId);

private:
    Data::DataChartRecordRepository& charts_;
    Data::DataFileStorageGateway& storage_;
    BusinessCsvValidationService& csvValidator_;
    BusinessHighchartsRenderService& renderer_;
    BusinessQuotaService& quota_;
};

class BusinessUserProfileApplicationService final {
public:
    explicit BusinessUserProfileApplicationService(Data::DataUserProfileRepository& users);

    BusinessUserProfileView GetProfile(const Data::DataUserId& userId) const;

private:
    Data::DataUserProfileRepository& users_;
};

class BusinessBillingApplicationService final {
public:
    BusinessBillingApplicationService(
        Data::DataPaymentRecordRepository& payments,
        BusinessPaymentGatewayService& gateway,
        BusinessQuotaService& quota
    );

    BusinessQuotaPurchaseResponse StartQuotaPurchase(
        const Data::DataUserId& userId,
        const BusinessQuotaPurchaseRequest& request,
        const Data::DataTimestamp& now
    );

    void HandlePaymentWebhook(
        const std::string& payload,
        const std::string& signatureHeader,
        const Data::DataTimestamp& now
    );

private:
    Data::DataPaymentRecordRepository& payments_;
    BusinessPaymentGatewayService& gateway_;
    BusinessQuotaService& quota_;
};

} // namespace Business

namespace Presentation {

// Forward declarations for cross-namespace dependencies
namespace Business {
    class BusinessAuthApplicationService;
    class BusinessChartApplicationService;
    class BusinessUserProfileApplicationService;
    class BusinessBillingApplicationService;

    struct BusinessSession;
    struct BusinessCsvValidationResult;
    struct BusinessChartCreateRequest;
    struct BusinessChartCreateResponse;
    struct BusinessDashboardItem;
    struct BusinessUserProfileView;
    struct BusinessQuotaPurchaseRequest;
    struct BusinessQuotaPurchaseResponse;
    struct BusinessDownloadPayload;
}

namespace Data {
    struct DataTimestamp;
    struct DataUserId;
    struct DataChartId;
    enum class DataChartType : std::uint8_t;
    enum class DataChartFormat : std::uint8_t;
}

// ---------- Presentation Models ----------
struct PresentationHttpRequest final {
    std::string method;
    std::string path;
    std::string authorizationHeader;
    std::string contentType;
    std::vector<std::uint8_t> body;
    std::string queryString;
};

struct PresentationHttpResponse final {
    int statusCode{200};
    std::string contentType{"application/json"};
    std::vector<std::uint8_t> body;
    std::vector<std::pair<std::string, std::string>> headers;
};

struct PresentationAuthViewModel final {
    std::string sessionToken;
    std::string userId;
    std::string name;
    std::string email;
    std::string profilePictureUrl;
    std::int32_t remainingQuota{0};
};

struct PresentationDashboardViewModel final {
    std::vector<Business::BusinessDashboardItem> items;
};

struct PresentationProfileViewModel final {
    Business::BusinessUserProfileView profile;
};

struct PresentationErrorViewModel final {
    std::string code;
    std::string message;
};

// ---------- Controllers (UI/API Layer) ----------
class PresentationAuthController final {
public:
    explicit PresentationAuthController(Business::BusinessAuthApplicationService& authApp);

    PresentationHttpResponse PostGoogleLogin(const PresentationHttpRequest& req, const Data::DataTimestamp& now);
    PresentationHttpResponse PostLogout(const PresentationHttpRequest& req);

private:
    Business::BusinessAuthApplicationService& authApp_;
};

class PresentationTemplateController final {
public:
    explicit PresentationTemplateController(Business::BusinessCsvTemplateService& templatesApp);

    PresentationHttpResponse GetTemplate(const PresentationHttpRequest& req, Data::DataChartType type) const;

private:
    Business::BusinessCsvTemplateService& templatesApp_;
};

class PresentationChartController final {
public:
    explicit PresentationChartController(Business::BusinessChartApplicationService& chartApp);

    PresentationHttpResponse PostValidateCsv(const PresentationHttpRequest& req, Data::DataChartType type) const;
    PresentationHttpResponse PostCreateChart(const PresentationHttpRequest& req, const Data::DataTimestamp& now);
    PresentationHttpResponse GetDashboard(const PresentationHttpRequest& req, std::size_t limit, std::size_t offset) const;
    PresentationHttpResponse GetDownloadChart(const PresentationHttpRequest& req, const Data::DataChartId& chartId, Data::DataChartFormat format) const;
    PresentationHttpResponse DeleteChart(const PresentationHttpRequest& req, const Data::DataChartId& chartId);

private:
    Business::BusinessChartApplicationService& chartApp_;
};

class PresentationProfileController final {
public:
    explicit PresentationProfileController(Business::BusinessUserProfileApplicationService& profileApp);

    PresentationHttpResponse GetProfile(const PresentationHttpRequest& req) const;

private:
    Business::BusinessUserProfileApplicationService& profileApp_;
};

class PresentationBillingController final {
public:
    explicit PresentationBillingController(Business::BusinessBillingApplicationService& billingApp);

    PresentationHttpResponse PostStartQuotaPurchase(const PresentationHttpRequest& req, const Data::DataTimestamp& now);
    PresentationHttpResponse PostPaymentWebhook(const PresentationHttpRequest& req, const Data::DataTimestamp& now);

private:
    Business::BusinessBillingApplicationService& billingApp_;
};

class PresentationStaticUiController final {
public:
    PresentationStaticUiController() = default;

    PresentationHttpResponse GetHomePage(const PresentationHttpRequest& req) const;
    PresentationHttpResponse GetAppShell(const PresentationHttpRequest& req) const;
};

// ---------- Presentation Utilities ----------
class PresentationRequestAuthenticator final {
public:
    explicit PresentationRequestAuthenticator(Business::BusinessSessionService& sessions);

    std::optional<Data::DataUserId> TryAuthenticate(const PresentationHttpRequest& req) const;

private:
    Business::BusinessSessionService& sessions_;
};

class PresentationGuidedWorkflowHints final {
public:
    PresentationGuidedWorkflowHints() = default;

    std::vector<std::string> GetCsvUploadHints(Data::DataChartType type) const;
    std::vector<std::string> GetValidationHintMessages(const Business::BusinessCsvValidationResult& result) const;
};

} // namespace Presentation