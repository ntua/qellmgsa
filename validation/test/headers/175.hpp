#include <cstdint>
#include <string>
#include <vector>
#include <map>
#include <optional>
#include <chrono>

namespace AuthService {

// Forward declarations (in-namespace)
class AuthGoogleOAuthClient;
class AuthTokenService;
class AuthUserIdentity;
class AuthSession;
class AuthAuthController;

// Data objects
class AuthUserIdentity final {
public:
    std::string googleSubjectId;
    std::string name;
    std::string email;
    std::string profilePictureUrl;
};

class AuthSession final {
public:
    std::string sessionId;
    std::string userId;
    std::string accessToken;
    std::string refreshToken;
    std::chrono::system_clock::time_point issuedAt{};
    std::chrono::system_clock::time_point expiresAt{};
};

// External integration
class AuthGoogleOAuthClient {
public:
    std::string getAuthorizationUrl(const std::string& redirectUri, const std::string& state) const;
    AuthUserIdentity exchangeCodeForIdentity(const std::string& authorizationCode, const std::string& redirectUri) const;
};

// Domain services
class AuthTokenService {
public:
    std::string mintAccessToken(const std::string& userId) const;
    std::string mintRefreshToken(const std::string& userId) const;
    bool validateAccessToken(const std::string& accessToken) const;
    std::string extractUserId(const std::string& accessToken) const;
};

// API layer
class AuthAuthController {
public:
    std::string beginGoogleLogin(const std::string& redirectUri) const;
    AuthSession completeGoogleLogin(const std::string& authorizationCode, const std::string& redirectUri) const;
    bool validateToken(const std::string& accessToken) const;
};

} // namespace AuthService

namespace UserService {

// Forward declarations (cross-namespace)
} // namespace UserService

namespace ChartService {

// Forward declarations (cross-namespace)
} // namespace ChartService

namespace TemplateService {

// Forward declarations (cross-namespace)
} // namespace TemplateService

namespace BillingService {

// Forward declarations (cross-namespace)
} // namespace BillingService

namespace NotificationService {

// Forward declarations (cross-namespace)
} // namespace NotificationService


namespace UserService {

// Forward declarations (cross-namespace)
namespace AuthService { class AuthUserIdentity; }

// In-namespace forward declarations
class UserUserProfile;
class UserQuotaAccount;
class UserProfileRepository;
class UserQuotaRepository;
class UserProfileService;
class UserQuotaService;
class UserProfileController;

// Entities / Value objects
class UserUserProfile final {
public:
    std::string userId;
    std::string name;
    std::string email;
    std::string profilePictureUrl;
    std::chrono::system_clock::time_point createdAt{};
    std::chrono::system_clock::time_point lastLoginAt{};
};

class UserQuotaAccount final {
public:
    std::string userId;
    std::int64_t remainingQuota{0};
    std::int64_t lifetimePurchasedQuota{0};
    std::chrono::system_clock::time_point updatedAt{};
};

// Persistence ports
class UserProfileRepository {
public:
    virtual ~UserProfileRepository() = default;
    virtual std::optional<UserUserProfile> findByUserId(const std::string& userId) const = 0;
    virtual std::optional<UserUserProfile> findByEmail(const std::string& email) const = 0;
    virtual void upsert(const UserUserProfile& profile) = 0;
};

class UserQuotaRepository {
public:
    virtual ~UserQuotaRepository() = default;
    virtual std::optional<UserQuotaAccount> findByUserId(const std::string& userId) const = 0;
    virtual void upsert(const UserQuotaAccount& quota) = 0;
};

// Domain services
class UserProfileService {
public:
    explicit UserProfileService(UserProfileRepository* profileRepo);

    UserUserProfile getProfile(const std::string& userId) const;
    UserUserProfile upsertFromGoogleIdentity(const AuthService::AuthUserIdentity& identity, const std::string& userId);
    void updateLastLogin(const std::string& userId, std::chrono::system_clock::time_point ts);

private:
    UserProfileRepository* profileRepo_{nullptr};
};

class UserQuotaService {
public:
    explicit UserQuotaService(UserQuotaRepository* quotaRepo);

    std::int64_t getRemainingQuota(const std::string& userId) const;
    bool hasQuota(const std::string& userId, std::int64_t required) const;
    void decrementQuota(const std::string& userId, std::int64_t amount);
    void addQuota(const std::string& userId, std::int64_t amount);

private:
    UserQuotaRepository* quotaRepo_{nullptr};
};

// API layer
class UserProfileController {
public:
    UserProfileController(UserProfileService* profileSvc, UserQuotaService* quotaSvc);

    UserUserProfile getMyProfile(const std::string& userId) const;
    std::int64_t getMyRemainingQuota(const std::string& userId) const;

private:
    UserProfileService* profileSvc_{nullptr};
    UserQuotaService* quotaSvc_{nullptr};
};

} // namespace UserService


namespace TemplateService {

// In-namespace forward declarations
class TemplateChartType;
class TemplateCsvTemplate;
class TemplateTemplateCatalog;
class TemplateTemplateGenerator;
class TemplateTemplateController;

// Enumerations / DTOs
class TemplateChartType final {
public:
    enum Value : std::uint8_t {
        BasicLine = 0,
        LineWithAnnotations = 1,
        BasicColumn = 2
    };
};

class TemplateCsvTemplate final {
public:
    TemplateChartType::Value chartType{TemplateChartType::BasicLine};
    std::string filename;
    std::string csvContent;
    std::vector<std::string> headers;
    std::vector<std::vector<std::string>> sampleRows;
    std::map<std::string, std::string> guidelines;
};

// Catalog / generation
class TemplateTemplateCatalog {
public:
    virtual ~TemplateTemplateCatalog() = default;
    virtual std::vector<TemplateChartType::Value> supportedChartTypes() const = 0;
    virtual TemplateCsvTemplate getTemplate(TemplateChartType::Value type) const = 0;
};

class TemplateTemplateGenerator {
public:
    explicit TemplateTemplateGenerator(TemplateTemplateCatalog* catalog);

    TemplateCsvTemplate generate(TemplateChartType::Value type) const;

private:
    TemplateTemplateCatalog* catalog_{nullptr};
};

// API layer
class TemplateTemplateController {
public:
    explicit TemplateTemplateController(TemplateTemplateGenerator* generator);

    std::vector<TemplateChartType::Value> listSupportedChartTypes() const;
    TemplateCsvTemplate downloadTemplate(TemplateChartType::Value type) const;

private:
    TemplateTemplateGenerator* generator_{nullptr};
};

} // namespace TemplateService


namespace ChartService {

// Forward declarations (cross-namespace)
namespace TemplateService { class TemplateChartType; }
namespace UserService { class UserQuotaService; }

// In-namespace forward declarations
class ChartChartFormat;
class ChartChartMetadata;
class ChartChartAsset;
class ChartCsvUpload;
class ChartCsvValidationError;
class ChartCsvValidator;
class ChartHighchartsSpecBuilder;
class ChartHighchartsRendererClient;
class ChartChartStorage;
class ChartChartRepository;
class ChartChartService;
class ChartChartController;

// Enumerations / DTOs
class ChartChartFormat final {
public:
    enum Value : std::uint8_t { PDF = 0, PNG = 1, SVG = 2, HTML = 3 };
};

class ChartCsvValidationError final {
public:
    std::string field;
    std::string message;
    std::size_t rowIndex{0};
    std::size_t columnIndex{0};
};

class ChartCsvUpload final {
public:
    std::string originalFilename;
    std::string csvContent;
    TemplateService::TemplateChartType::Value chartType;
};

class ChartChartAsset final {
public:
    ChartChartFormat::Value format{ChartChartFormat::PNG};
    std::string storageKey;
    std::string downloadUrl;
    std::chrono::system_clock::time_point createdAt{};
};

class ChartChartMetadata final {
public:
    std::string chartId;
    std::string userId;
    TemplateService::TemplateChartType::Value chartType;
    std::chrono::system_clock::time_point createdAt{};
    std::string highchartsJson;
    std::vector<ChartChartAsset> assets;
};

// Validation / rendering / storage ports
class ChartCsvValidator {
public:
    virtual ~ChartCsvValidator() = default;
    virtual std::vector<ChartCsvValidationError> validate(const ChartCsvUpload& upload) const = 0;
};

class ChartHighchartsSpecBuilder {
public:
    virtual ~ChartHighchartsSpecBuilder() = default;
    virtual std::string buildHighchartsJson(const ChartCsvUpload& upload) const = 0;
};

class ChartHighchartsRendererClient {
public:
    virtual ~ChartHighchartsRendererClient() = default;
    virtual std::string renderToPdf(const std::string& highchartsJson) const = 0;
    virtual std::string renderToPng(const std::string& highchartsJson) const = 0;
    virtual std::string renderToSvg(const std::string& highchartsJson) const = 0;
    virtual std::string renderToHtml(const std::string& highchartsJson) const = 0;
};

class ChartChartStorage {
public:
    virtual ~ChartChartStorage() = default;
    virtual ChartChartAsset storeAsset(const std::string& userId,
                                      const std::string& chartId,
                                      ChartChartFormat::Value format,
                                      const std::string& bytesOrText) = 0;
    virtual std::string getDownloadUrl(const std::string& storageKey) const = 0;
    virtual void deleteAsset(const std::string& storageKey) = 0;
};

class ChartChartRepository {
public:
    virtual ~ChartChartRepository() = default;
    virtual void saveMetadata(const ChartChartMetadata& meta) = 0;
    virtual std::optional<ChartChartMetadata> findById(const std::string& chartId) const = 0;
    virtual std::vector<ChartChartMetadata> listByUserId(const std::string& userId) const = 0;
    virtual void deleteById(const std::string& chartId) = 0;
};

// Domain service
class ChartChartService {
public:
    ChartChartService(ChartCsvValidator* validator,
                      ChartHighchartsSpecBuilder* specBuilder,
                      ChartHighchartsRendererClient* renderer,
                      ChartChartStorage* storage,
                      ChartChartRepository* repo,
                      UserService::UserQuotaService* quotaSvc);

    std::vector<ChartCsvValidationError> validateUpload(const ChartCsvUpload& upload) const;
    std::string renderPreviewHighchartsJson(const ChartCsvUpload& upload) const;

    ChartChartMetadata generateAndSaveAllFormats(const std::string& userId, const ChartCsvUpload& upload);

    std::vector<ChartChartMetadata> listHistory(const std::string& userId) const;
    std::optional<ChartChartMetadata> getChart(const std::string& userId, const std::string& chartId) const;
    void deleteChart(const std::string& userId, const std::string& chartId);

private:
    ChartCsvValidator* validator_{nullptr};
    ChartHighchartsSpecBuilder* specBuilder_{nullptr};
    ChartHighchartsRendererClient* renderer_{nullptr};
    ChartChartStorage* storage_{nullptr};
    ChartChartRepository* repo_{nullptr};
    UserService::UserQuotaService* quotaSvc_{nullptr};
};

// API layer
class ChartChartController {
public:
    explicit ChartChartController(ChartChartService* chartSvc);

    std::vector<ChartCsvValidationError> validateCsv(const std::string& userId, const ChartCsvUpload& upload) const;
    std::string previewChart(const std::string& userId, const ChartCsvUpload& upload) const;
    ChartChartMetadata confirmAndGenerate(const std::string& userId, const ChartCsvUpload& upload);

    std::vector<ChartChartMetadata> getHistory(const std::string& userId) const;
    std::optional<ChartChartMetadata> getChartDetails(const std::string& userId, const std::string& chartId) const;
    void deleteChart(const std::string& userId, const std::string& chartId);

private:
    ChartChartService* chartSvc_{nullptr};
};

} // namespace ChartService


namespace BillingService {

// Forward declarations (cross-namespace)
namespace UserService { class UserQuotaService; }
namespace NotificationService { class NotificationEmailService; }

// In-namespace forward declarations
class BillingQuotaPackage;
class BillingPaymentStatus;
class BillingPaymentRequest;
class BillingPaymentResult;
class BillingTransactionRecord;
class BillingPaymentGatewayClient;
class BillingTransactionRepository;
class BillingBillingService;
class BillingBillingController;

// DTOs / Entities
class BillingQuotaPackage final {
public:
    std::string packageId;
    std::string displayName;
    std::int64_t quotaAmount{0};
    std::int64_t priceCents{0};
    std::string currency;
};

class BillingPaymentStatus final {
public:
    enum Value : std::uint8_t { Pending = 0, Succeeded = 1, Failed = 2, Canceled = 3 };
};

class BillingPaymentRequest final {
public:
    std::string userId;
    std::string packageId;
    std::int64_t amountCents{0};
    std::string currency;
    std::string returnUrl;
    std::string cancelUrl;
};

class BillingPaymentResult final {
public:
    BillingPaymentStatus::Value status{BillingPaymentStatus::Pending};
    std::string gatewayTransactionId;
    std::string receiptUrl;
    std::string failureReason;
};

class BillingTransactionRecord final {
public:
    std::string transactionId;
    std::string userId;
    std::string packageId;
    std::int64_t quotaAmount{0};
    std::int64_t amountCents{0};
    std::string currency;
    BillingPaymentStatus::Value status{BillingPaymentStatus::Pending};
    std::chrono::system_clock::time_point createdAt{};
    std::chrono::system_clock::time_point updatedAt{};
    std::string gatewayTransactionId;
};

// Ports
class BillingPaymentGatewayClient {
public:
    virtual ~BillingPaymentGatewayClient() = default;
    virtual std::string createCheckoutSession(const BillingPaymentRequest& request) = 0;
    virtual BillingPaymentResult verifyPayment(const std::string& gatewayTransactionId) = 0;
};

class BillingTransactionRepository {
public:
    virtual ~BillingTransactionRepository() = default;
    virtual void save(const BillingTransactionRecord& record) = 0;
    virtual std::optional<BillingTransactionRecord> findByTransactionId(const std::string& transactionId) const = 0;
    virtual std::optional<BillingTransactionRecord> findByGatewayTransactionId(const std::string& gatewayTransactionId) const = 0;
    virtual std::vector<BillingTransactionRecord> listByUserId(const std::string& userId) const = 0;
};

// Domain service
class BillingBillingService {
public:
    BillingBillingService(BillingPaymentGatewayClient* gateway,
                          BillingTransactionRepository* txRepo,
                          UserService::UserQuotaService* quotaSvc,
                          NotificationService::NotificationEmailService* emailSvc);

    std::vector<BillingQuotaPackage> listQuotaPackages() const;

    std::string beginPurchase(const std::string& userId,
                              const BillingQuotaPackage& pkg,
                              const std::string& returnUrl,
                              const std::string& cancelUrl);

    BillingTransactionRecord handlePaymentCallback(const std::string& gatewayTransactionId);

private:
    BillingPaymentGatewayClient* gateway_{nullptr};
    BillingTransactionRepository* txRepo_{nullptr};
    UserService::UserQuotaService* quotaSvc_{nullptr};
    NotificationService::NotificationEmailService* emailSvc_{nullptr};
};

// API layer
class BillingBillingController {
public:
    explicit BillingBillingController(BillingBillingService* billingSvc);

    std::vector<BillingQuotaPackage> getQuotaPackages() const;
    std::string createCheckout(const std::string& userId,
                               const std::string& packageId,
                               const std::string& returnUrl,
                               const std::string& cancelUrl);

    BillingTransactionRecord paymentWebhook(const std::string& gatewayTransactionId);

private:
    BillingBillingService* billingSvc_{nullptr};
};

} // namespace BillingService


namespace NotificationService {

// In-namespace forward declarations
class NotificationEmailMessage;
class NotificationEmailProviderClient;
class NotificationEmailService;

// DTOs
class NotificationEmailMessage final {
public:
    std::string toEmail;
    std::string subject;
    std::string bodyText;
    std::string bodyHtml;
};

// Port
class NotificationEmailProviderClient {
public:
    virtual ~NotificationEmailProviderClient() = default;
    virtual void sendEmail(const NotificationEmailMessage& message) = 0;
};

// Domain service
class NotificationEmailService {
public:
    explicit NotificationEmailService(NotificationEmailProviderClient* provider);

    void sendPurchaseReceipt(const std::string& toEmail,
                             const std::string& receiptUrl,
                             const std::string& packageName,
                             std::int64_t amountCents,
                             const std::string& currency) const;

private:
    NotificationEmailProviderClient* provider_{nullptr};
};

} // namespace NotificationService