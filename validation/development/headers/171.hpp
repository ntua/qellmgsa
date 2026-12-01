#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <map>
#include <optional>
#include <chrono>

namespace AuthService { class AuthUserProfile; }
namespace ChartService { class ChartChartRecord; class ChartChartExport; }
namespace QuotaService { class QuotaQuotaAccount; class QuotaQuotaTransaction; }
namespace PaymentService { class PaymentPaymentIntent; class PaymentPaymentReceipt; }
namespace NotificationService { class NotificationEmailMessage; }

namespace AuthService {

enum class AuthOAuthProvider : std::uint8_t { Google = 0 };

struct AuthOAuthToken {
    std::string accessToken;
    std::string idToken;
    std::chrono::system_clock::time_point expiresAt;
};

struct AuthGoogleProfile {
    std::string googleSubjectId;
    std::string name;
    std::string email;
    std::string pictureUrl;
};

class AuthUserProfile {
public:
    std::string userId;
    std::string name;
    std::string email;
    std::string profilePictureUrl;
    std::int64_t remainingQuota{0};
    std::chrono::system_clock::time_point createdAt{};
    std::chrono::system_clock::time_point lastLoginAt{};
};

class AuthSession {
public:
    std::string sessionId;
    std::string userId;
    std::chrono::system_clock::time_point issuedAt{};
    std::chrono::system_clock::time_point expiresAt{};
};

class AuthUserRepository {
public:
    virtual ~AuthUserRepository() = default;
    virtual std::optional<AuthUserProfile> findByEmail(const std::string& email) const = 0;
    virtual std::optional<AuthUserProfile> findByUserId(const std::string& userId) const = 0;
    virtual AuthUserProfile upsertFromGoogleProfile(const AuthGoogleProfile& gp) = 0;
    virtual void updateLastLogin(const std::string& userId, std::chrono::system_clock::time_point ts) = 0;
    virtual void updateRemainingQuota(const std::string& userId, std::int64_t remainingQuota) = 0;
};

class AuthSessionRepository {
public:
    virtual ~AuthSessionRepository() = default;
    virtual AuthSession createSession(const std::string& userId,
                                     std::chrono::system_clock::time_point issuedAt,
                                     std::chrono::system_clock::time_point expiresAt) = 0;
    virtual std::optional<AuthSession> findBySessionId(const std::string& sessionId) const = 0;
    virtual void revokeSession(const std::string& sessionId) = 0;
};

class AuthGoogleOAuthClient {
public:
    virtual ~AuthGoogleOAuthClient() = default;
    virtual AuthOAuthToken exchangeAuthCodeForToken(const std::string& authCode, const std::string& redirectUri) = 0;
    virtual AuthGoogleProfile fetchProfile(const AuthOAuthToken& token) = 0;
};

class AuthTokenService {
public:
    virtual ~AuthTokenService() = default;
    virtual std::string issueJwtForUser(const std::string& userId, std::chrono::system_clock::time_point expiresAt) = 0;
    virtual std::optional<std::string> verifyJwtAndGetUserId(const std::string& jwt) const = 0;
};

class AuthProfileService {
private:
    AuthUserRepository* userRepo_{nullptr};
public:
    explicit AuthProfileService(AuthUserRepository* userRepo);
    AuthUserProfile getProfile(const std::string& userId) const;
};

class AuthAuthenticationService {
private:
    AuthGoogleOAuthClient* googleClient_{nullptr};
    AuthUserRepository* userRepo_{nullptr};
    AuthSessionRepository* sessionRepo_{nullptr};
    AuthTokenService* tokenSvc_{nullptr};
public:
    AuthAuthenticationService(AuthGoogleOAuthClient* googleClient,
                             AuthUserRepository* userRepo,
                             AuthSessionRepository* sessionRepo,
                             AuthTokenService* tokenSvc);

    std::string loginWithGoogleAuthCode(const std::string& authCode, const std::string& redirectUri);
    void logout(const std::string& sessionId);
};

class AuthAuthController {
private:
    AuthAuthenticationService* authSvc_{nullptr};
public:
    explicit AuthAuthController(AuthAuthenticationService* authSvc);

    std::string postGoogleLogin(const std::string& authCode, const std::string& redirectUri);
    void postLogout(const std::string& sessionId);
};

class AuthProfileController {
private:
    AuthProfileService* profileSvc_{nullptr};
public:
    explicit AuthProfileController(AuthProfileService* profileSvc);

    AuthUserProfile getMyProfile(const std::string& userId) const;
};

} // namespace AuthService

namespace ChartService {

enum class ChartType : std::uint8_t {
    BasicLine = 0,
    LineWithAnnotations = 1,
    BasicColumn = 2
};

enum class ChartExportFormat : std::uint8_t { PDF = 0, PNG = 1, SVG = 2, HTML = 3 };

struct ChartCsvTemplate {
    ChartType type{ChartType::BasicLine};
    std::string filename;
    std::string csvContent;
};

struct ChartCsvValidationError {
    std::string field;
    std::string message;
    std::size_t rowIndex{0};
    std::size_t columnIndex{0};
};

struct ChartCsvValidationResult {
    bool ok{false};
    std::vector<ChartCsvValidationError> errors;
};

struct ChartHighchartsOptions {
    std::string json; // Highcharts options JSON
};

class ChartChartExport {
public:
    std::string exportId;
    std::string chartId;
    ChartExportFormat format{ChartExportFormat::PNG};
    std::string storageUri;
    std::chrono::system_clock::time_point createdAt{};
};

class ChartChartRecord {
public:
    std::string chartId;
    std::string userId;
    ChartType type{ChartType::BasicLine};
    std::chrono::system_clock::time_point createdAt{};
    ChartHighchartsOptions options;
    std::map<ChartExportFormat, std::string> exportUris; // format -> storageUri
    std::string previewImageUri;
};

class ChartTemplateService {
public:
    ChartTemplateService() = default;
    ChartCsvTemplate getTemplate(ChartType type) const;
};

class ChartCsvParser {
public:
    ChartCsvParser() = default;
    std::vector<std::vector<std::string>> parse(const std::string& csvContent) const;
};

class ChartCsvValidator {
public:
    ChartCsvValidator() = default;
    ChartCsvValidationResult validate(ChartType type, const std::vector<std::vector<std::string>>& table) const;
};

class ChartHighchartsRenderer {
public:
    virtual ~ChartHighchartsRenderer() = default;
    virtual ChartHighchartsOptions buildOptionsFromCsv(ChartType type, const std::vector<std::vector<std::string>>& table) const = 0;
    virtual std::string renderPreviewImageUri(const ChartHighchartsOptions& options) const = 0;
};

class ChartExportService {
public:
    virtual ~ChartExportService() = default;
    virtual std::map<ChartExportFormat, std::string> exportAll(const ChartHighchartsOptions& options,
                                                               const std::string& chartId) = 0;
};

class ChartStorageRepository {
public:
    virtual ~ChartStorageRepository() = default;
    virtual ChartChartRecord saveChart(const ChartChartRecord& record) = 0;
    virtual std::optional<ChartChartRecord> findByChartId(const std::string& chartId) const = 0;
    virtual std::vector<ChartChartRecord> listByUserId(const std::string& userId) const = 0;
    virtual void deleteByChartId(const std::string& chartId) = 0;
};

class ChartQuotaClient {
public:
    virtual ~ChartQuotaClient() = default;
    virtual bool hasQuota(const std::string& userId, std::int64_t required) const = 0;
    virtual bool consumeQuota(const std::string& userId, std::int64_t amount, const std::string& reasonRef) = 0;
};

class ChartGenerationService {
private:
    ChartCsvParser* parser_{nullptr};
    ChartCsvValidator* validator_{nullptr};
    ChartHighchartsRenderer* renderer_{nullptr};
    ChartExportService* exporter_{nullptr};
    ChartStorageRepository* repo_{nullptr};
    ChartQuotaClient* quotaClient_{nullptr};
public:
    ChartGenerationService(ChartCsvParser* parser,
                           ChartCsvValidator* validator,
                           ChartHighchartsRenderer* renderer,
                           ChartExportService* exporter,
                           ChartStorageRepository* repo,
                           ChartQuotaClient* quotaClient);

    ChartCsvValidationResult validateCsv(ChartType type, const std::string& csvContent) const;
    ChartHighchartsOptions preview(ChartType type, const std::string& csvContent) const;

    ChartChartRecord generateAndStore(const std::string& userId,
                                      ChartType type,
                                      const std::string& csvContent);
};

class ChartHistoryService {
private:
    ChartStorageRepository* repo_{nullptr};
public:
    explicit ChartHistoryService(ChartStorageRepository* repo);

    std::vector<ChartChartRecord> listHistory(const std::string& userId) const;
    std::optional<ChartChartRecord> getChart(const std::string& userId, const std::string& chartId) const;
    void deleteChart(const std::string& userId, const std::string& chartId);
};

class ChartTemplateController {
private:
    ChartTemplateService* tmplSvc_{nullptr};
public:
    explicit ChartTemplateController(ChartTemplateService* tmplSvc);

    ChartCsvTemplate getTemplate(ChartType type) const;
};

class ChartGenerationController {
private:
    ChartGenerationService* genSvc_{nullptr};
public:
    explicit ChartGenerationController(ChartGenerationService* genSvc);

    ChartCsvValidationResult postValidate(const std::string& userId, ChartType type, const std::string& csvContent) const;
    ChartHighchartsOptions postPreview(const std::string& userId, ChartType type, const std::string& csvContent) const;
    ChartChartRecord postGenerate(const std::string& userId, ChartType type, const std::string& csvContent);
};

class ChartHistoryController {
private:
    ChartHistoryService* histSvc_{nullptr};
public:
    explicit ChartHistoryController(ChartHistoryService* histSvc);

    std::vector<ChartChartRecord> getHistory(const std::string& userId) const;
    std::optional<ChartChartRecord> getChart(const std::string& userId, const std::string& chartId) const;
    void deleteChart(const std::string& userId, const std::string& chartId);
};

} // namespace ChartService

namespace QuotaService {

class QuotaQuotaAccount {
public:
    std::string userId;
    std::int64_t remainingQuota{0};
    std::chrono::system_clock::time_point updatedAt{};
};

enum class QuotaTransactionType : std::uint8_t { Purchase = 0, Consume = 1, Adjust = 2 };

class QuotaQuotaTransaction {
public:
    std::string transactionId;
    std::string userId;
    QuotaTransactionType type{QuotaTransactionType::Purchase};
    std::int64_t amount{0}; // positive for purchase/adjust, negative for consume
    std::string referenceId; // chartId or paymentIntentId
    std::chrono::system_clock::time_point createdAt{};
};

class QuotaAccountRepository {
public:
    virtual ~QuotaAccountRepository() = default;
    virtual std::optional<QuotaQuotaAccount> findByUserId(const std::string& userId) const = 0;
    virtual QuotaQuotaAccount upsert(const QuotaQuotaAccount& account) = 0;
};

class QuotaTransactionRepository {
public:
    virtual ~QuotaTransactionRepository() = default;
    virtual QuotaQuotaTransaction add(const QuotaQuotaTransaction& tx) = 0;
    virtual std::vector<QuotaQuotaTransaction> listByUserId(const std::string& userId) const = 0;
};

class QuotaAuthProfileClient {
public:
    virtual ~QuotaAuthProfileClient() = default;
    virtual void updateRemainingQuotaInProfile(const std::string& userId, std::int64_t remainingQuota) = 0;
};

class QuotaManagementService {
private:
    QuotaAccountRepository* accountRepo_{nullptr};
    QuotaTransactionRepository* txRepo_{nullptr};
    QuotaAuthProfileClient* authClient_{nullptr};
public:
    QuotaManagementService(QuotaAccountRepository* accountRepo,
                           QuotaTransactionRepository* txRepo,
                           QuotaAuthProfileClient* authClient);

    bool hasQuota(const std::string& userId, std::int64_t required) const;
    bool consumeQuota(const std::string& userId, std::int64_t amount, const std::string& chartId);
    void addPurchasedQuota(const std::string& userId, std::int64_t amount, const std::string& paymentIntentId);

    QuotaQuotaAccount getAccount(const std::string& userId) const;
    std::vector<QuotaQuotaTransaction> getTransactions(const std::string& userId) const;
};

class QuotaController {
private:
    QuotaManagementService* quotaSvc_{nullptr};
public:
    explicit QuotaController(QuotaManagementService* quotaSvc);

    bool getHasQuota(const std::string& userId, std::int64_t required) const;
    bool postConsume(const std::string& userId, std::int64_t amount, const std::string& chartId);
    void postAddPurchased(const std::string& userId, std::int64_t amount, const std::string& paymentIntentId);

    QuotaQuotaAccount getAccount(const std::string& userId) const;
    std::vector<QuotaQuotaTransaction> getTransactions(const std::string& userId) const;
};

} // namespace QuotaService

namespace PaymentService {

enum class PaymentProvider : std::uint8_t { Stripe = 0, PayPal = 1 };

enum class PaymentStatus : std::uint8_t { Created = 0, Pending = 1, Succeeded = 2, Failed = 3, Canceled = 4 };

class PaymentQuotaPackage {
public:
    std::string packageId;
    std::string displayName;
    std::int64_t quotaAmount{0};
    std::int64_t priceCents{0};
    std::string currency; // e.g., "USD"
};

class PaymentPaymentIntent {
public:
    std::string paymentIntentId;
    std::string userId;
    PaymentProvider provider{PaymentProvider::Stripe};
    PaymentStatus status{PaymentStatus::Created};
    std::string providerReference;
    std::int64_t amountCents{0};
    std::string currency;
    std::string packageId;
    std::chrono::system_clock::time_point createdAt{};
    std::chrono::system_clock::time_point updatedAt{};
};

class PaymentPaymentReceipt {
public:
    std::string receiptId;
    std::string paymentIntentId;
    std::string userId;
    std::int64_t amountCents{0};
    std::string currency;
    std::string receiptUrl;
    std::chrono::system_clock::time_point issuedAt{};
};

class PaymentIntentRepository {
public:
    virtual ~PaymentIntentRepository() = default;
    virtual PaymentPaymentIntent create(const PaymentPaymentIntent& intent) = 0;
    virtual std::optional<PaymentPaymentIntent> findById(const std::string& paymentIntentId) const = 0;
    virtual void updateStatus(const std::string& paymentIntentId, PaymentStatus status, const std::string& providerReference) = 0;
};

class PaymentReceiptRepository {
public:
    virtual ~PaymentReceiptRepository() = default;
    virtual PaymentPaymentReceipt add(const PaymentPaymentReceipt& receipt) = 0;
    virtual std::optional<PaymentPaymentReceipt> findByPaymentIntentId(const std::string& paymentIntentId) const = 0;
};

class PaymentGatewayClient {
public:
    virtual ~PaymentGatewayClient() = default;
    virtual std::string createProviderCheckoutSession(const PaymentPaymentIntent& intent) = 0;
    virtual PaymentStatus verifyPayment(const std::string& providerReference) const = 0;
    virtual std::string fetchReceiptUrl(const std::string& providerReference) const = 0;
};

class PaymentQuotaClient {
public:
    virtual ~PaymentQuotaClient() = default;
    virtual void addPurchasedQuota(const std::string& userId, std::int64_t amount, const std::string& paymentIntentId) = 0;
};

class PaymentNotificationClient {
public:
    virtual ~PaymentNotificationClient() = default;
    virtual void sendReceiptEmail(const NotificationService::NotificationEmailMessage& message) = 0;
};

class PaymentCatalogService {
public:
    PaymentCatalogService() = default;
    std::vector<PaymentQuotaPackage> listPackages() const;
    std::optional<PaymentQuotaPackage> getPackage(const std::string& packageId) const;
};

class PaymentProcessingService {
private:
    PaymentCatalogService* catalog_{nullptr};
    PaymentGatewayClient* gateway_{nullptr};
    PaymentIntentRepository* intentRepo_{nullptr};
    PaymentReceiptRepository* receiptRepo_{nullptr};
    PaymentQuotaClient* quotaClient_{nullptr};
    PaymentNotificationClient* notifClient_{nullptr};
public:
    PaymentProcessingService(PaymentCatalogService* catalog,
                             PaymentGatewayClient* gateway,
                             PaymentIntentRepository* intentRepo,
                             PaymentReceiptRepository* receiptRepo,
                             PaymentQuotaClient* quotaClient,
                             PaymentNotificationClient* notifClient);

    PaymentPaymentIntent createIntent(const std::string& userId, PaymentProvider provider, const std::string& packageId);
    std::string startCheckout(const std::string& paymentIntentId);
    PaymentStatus confirmPayment(const std::string& paymentIntentId);

    std::optional<PaymentPaymentReceipt> getReceipt(const std::string& paymentIntentId) const;
};

class PaymentController {
private:
    PaymentCatalogService* catalog_{nullptr};
    PaymentProcessingService* processing_{nullptr};
public:
    PaymentController(PaymentCatalogService* catalog, PaymentProcessingService* processing);

    std::vector<PaymentQuotaPackage> getPackages() const;
    PaymentPaymentIntent postCreateIntent(const std::string& userId, PaymentProvider provider, const std::string& packageId);
    std::string postStartCheckout(const std::string& paymentIntentId);
    PaymentStatus postConfirm(const std::string& paymentIntentId);
    std::optional<PaymentPaymentReceipt> getReceipt(const std::string& paymentIntentId) const;
};

} // namespace PaymentService

namespace NotificationService {

enum class NotificationChannel : std::uint8_t { Email = 0 };

class NotificationEmailMessage {
public:
    std::string messageId;
    std::string toEmail;
    std::string subject;
    std::string bodyText;
    std::string bodyHtml;
    std::chrono::system_clock::time_point createdAt{};
};

class NotificationEmailProviderClient {
public:
    virtual ~NotificationEmailProviderClient() = default;
    virtual void send(const NotificationEmailMessage& msg) = 0;
};

class NotificationMessageRepository {
public:
    virtual ~NotificationMessageRepository() = default;
    virtual NotificationEmailMessage add(const NotificationEmailMessage& msg) = 0;
    virtual std::optional<NotificationEmailMessage> findById(const std::string& messageId) const = 0;
};

class NotificationComposer {
public:
    NotificationComposer() = default;
    NotificationEmailMessage composePaymentReceipt(const std::string& toEmail,
                                                  const std::string& receiptUrl,
                                                  std::int64_t amountCents,
                                                  const std::string& currency) const;
};

class NotificationDispatchService {
private:
    NotificationEmailProviderClient* provider_{nullptr};
    NotificationMessageRepository* repo_{nullptr};
public:
    NotificationDispatchService(NotificationEmailProviderClient* provider,
                                NotificationMessageRepository* repo);

    void sendEmail(const NotificationEmailMessage& msg);
};

class NotificationController {
private:
    NotificationDispatchService* dispatch_{nullptr};
public:
    explicit NotificationController(NotificationDispatchService* dispatch);

    void postSendEmail(const NotificationEmailMessage& msg);
};

} // namespace NotificationService