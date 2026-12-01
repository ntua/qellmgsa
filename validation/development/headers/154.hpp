#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <optional>

namespace AuthService {
class AuthGoogleOAuthClient;
class AuthTokenService;
class AuthSession;
class AuthUserIdentity;
class AuthController;
class AuthUserProfileClient;
}

namespace UserService {
class UserProfile;
class UserQuotaWallet;
class UserProfileRepository;
class UserQuotaRepository;
class UserProfileService;
class UserQuotaService;
class UserController;
class UserAuthClient;
class UserPaymentClient;
}

namespace TemplateService {
class TemplateChartType;
class TemplateColumnSpec;
class TemplateSchema;
class TemplateRepository;
class TemplateService;
class TemplateController;
}

namespace UploadValidationService {
class ValidationCsvParser;
class ValidationRule;
class ValidationResult;
class ValidationSchemaClient;
class ValidationService;
class ValidationController;
}

namespace ChartGenerationService {
class ChartHighchartsAdapter;
class ChartOptionsBuilder;
class ChartRenderRequest;
class ChartArtifact;
class ChartGenerator;
class ChartStorageClient;
class ChartQuotaClient;
class ChartGenerationController;
}

namespace ChartStorageService {
class StorageChartRecord;
class StorageArtifactRecord;
class StorageRepository;
class StorageFileStore;
class StorageService;
class StorageController;
}

namespace DashboardService {
class DashboardChartSummary;
class DashboardService;
class DashboardController;
class DashboardStorageClient;
class DashboardUserClient;
}

namespace PaymentService {
class PaymentGatewayAdapter;
class PaymentInvoice;
class PaymentReceipt;
class PaymentPlan;
class PaymentService;
class PaymentController;
class PaymentUserClient;
class PaymentQuotaClient;
}

// ======================= AuthService =======================
namespace AuthService {

class AuthUserIdentity {
public:
    std::string googleSubjectId;
    std::string email;
    std::string displayName;
    std::string profilePictureUrl;
};

class AuthSession {
public:
    std::string sessionId;
    std::string accessToken;
    std::string refreshToken;
    std::int64_t issuedAtEpochMs{0};
    std::int64_t expiresAtEpochMs{0};
    AuthUserIdentity identity;
};

class AuthGoogleOAuthClient {
public:
    virtual ~AuthGoogleOAuthClient() = default;
    virtual AuthUserIdentity exchangeAuthCodeForIdentity(const std::string& authCode,
                                                        const std::string& redirectUri) = 0;
    virtual AuthUserIdentity validateIdToken(const std::string& idToken) = 0;
};

class AuthTokenService {
public:
    virtual ~AuthTokenService() = default;
    virtual AuthSession createSession(const AuthUserIdentity& identity) = 0;
    virtual bool validateAccessToken(const std::string& accessToken) = 0;
    virtual std::optional<AuthUserIdentity> getIdentityFromAccessToken(const std::string& accessToken) = 0;
    virtual void revokeSession(const std::string& sessionId) = 0;
};

class AuthUserProfileClient {
public:
    virtual ~AuthUserProfileClient() = default;
    virtual void upsertUserFromGoogleIdentity(const AuthUserIdentity& identity,
                                             std::int64_t loginEpochMs) = 0;
};

class AuthController {
public:
    AuthController(AuthGoogleOAuthClient* googleClient,
                   AuthTokenService* tokenService,
                   AuthUserProfileClient* userProfileClient);

    AuthSession loginWithGoogleAuthCode(const std::string& authCode, const std::string& redirectUri);
    AuthSession loginWithGoogleIdToken(const std::string& idToken);
    void logout(const std::string& sessionId);
    bool introspect(const std::string& accessToken);

private:
    AuthGoogleOAuthClient* googleClient_{nullptr};
    AuthTokenService* tokenService_{nullptr};
    AuthUserProfileClient* userProfileClient_{nullptr};
};

} // namespace AuthService

// ======================= UserService =======================
namespace UserService {

class UserProfile {
public:
    std::string userId;
    std::string email;
    std::string name;
    std::string profilePictureUrl;
    std::int64_t createdAtEpochMs{0};
    std::int64_t lastLoginEpochMs{0};
};

class UserQuotaWallet {
public:
    std::string userId;
    std::int64_t remainingQuota{0};
    std::int64_t updatedAtEpochMs{0};
};

class UserProfileRepository {
public:
    virtual ~UserProfileRepository() = default;
    virtual std::optional<UserProfile> findByUserId(const std::string& userId) = 0;
    virtual std::optional<UserProfile> findByEmail(const std::string& email) = 0;
    virtual void upsert(const UserProfile& profile) = 0;
};

class UserQuotaRepository {
public:
    virtual ~UserQuotaRepository() = default;
    virtual std::optional<UserQuotaWallet> findByUserId(const std::string& userId) = 0;
    virtual void upsert(const UserQuotaWallet& wallet) = 0;
};

class UserAuthClient {
public:
    virtual ~UserAuthClient() = default;
    virtual bool validateAccessToken(const std::string& accessToken) = 0;
    virtual std::optional<std::string> getUserIdFromAccessToken(const std::string& accessToken) = 0;
};

class UserPaymentClient {
public:
    virtual ~UserPaymentClient() = default;
    virtual void recordQuotaPurchase(const std::string& userId,
                                    const std::string& receiptId,
                                    std::int64_t quotaAmount,
                                    std::int64_t paidCents) = 0;
};

class UserProfileService {
public:
    UserProfileService(UserProfileRepository* profileRepo);

    void upsertFromGoogleIdentity(const std::string& email,
                                 const std::string& name,
                                 const std::string& profilePictureUrl,
                                 std::int64_t loginEpochMs);
    std::optional<UserProfile> getProfile(const std::string& userId);

private:
    UserProfileRepository* profileRepo_{nullptr};
};

class UserQuotaService {
public:
    UserQuotaService(UserQuotaRepository* quotaRepo);

    std::int64_t getRemainingQuota(const std::string& userId);
    bool tryConsumeQuota(const std::string& userId, std::int64_t amount);
    void addQuota(const std::string& userId, std::int64_t amount);

private:
    UserQuotaRepository* quotaRepo_{nullptr};
};

class UserController {
public:
    UserController(UserAuthClient* authClient,
                   UserProfileService* profileService,
                   UserQuotaService* quotaService);

    UserProfile getMyProfile(const std::string& accessToken);
    std::int64_t getMyRemainingQuota(const std::string& accessToken);
    bool consumeQuotaForChartCreation(const std::string& userId, std::int64_t amount);
    void addQuotaToUser(const std::string& userId, std::int64_t amount);

private:
    UserAuthClient* authClient_{nullptr};
    UserProfileService* profileService_{nullptr};
    UserQuotaService* quotaService_{nullptr};
};

} // namespace UserService

// ======================= TemplateService =======================
namespace TemplateService {

class TemplateChartType {
public:
    enum class Kind : std::uint8_t {
        BasicLine = 1,
        LineWithAnnotations = 2,
        BasicColumn = 3
    };

    Kind kind{Kind::BasicLine};
    std::string displayName;
};

class TemplateColumnSpec {
public:
    std::string columnName;
    std::string dataType;          // e.g., "string", "number", "datetime"
    bool mandatory{true};
    std::string description;
};

class TemplateSchema {
public:
    TemplateChartType chartType;
    std::vector<TemplateColumnSpec> columns;
    std::string csvTemplateContent; // downloadable CSV template
    std::string version;
};

class TemplateRepository {
public:
    virtual ~TemplateRepository() = default;
    virtual std::optional<TemplateSchema> getSchema(TemplateChartType::Kind kind) = 0;
    virtual std::vector<TemplateSchema> listSchemas() = 0;
};

class TemplateService {
public:
    TemplateService(TemplateRepository* repo);

    std::vector<TemplateSchema> listSupportedTemplates();
    TemplateSchema getTemplate(TemplateChartType::Kind kind);

private:
    TemplateRepository* repo_{nullptr};
};

class TemplateController {
public:
    TemplateController(TemplateService* service);

    std::vector<TemplateSchema> listTemplates();
    std::string downloadCsvTemplate(TemplateChartType::Kind kind);

private:
    TemplateService* service_{nullptr};
};

} // namespace TemplateService

// ======================= UploadValidationService =======================
namespace UploadValidationService {

class ValidationCsvParser {
public:
    virtual ~ValidationCsvParser() = default;
    virtual std::vector<std::string> parseHeader(const std::string& csvContent) = 0;
    virtual std::vector<std::vector<std::string>> parseRows(const std::string& csvContent) = 0;
};

class ValidationRule {
public:
    virtual ~ValidationRule() = default;
    virtual bool check(const std::vector<std::string>& header,
                       const std::vector<std::vector<std::string>>& rows,
                       std::vector<std::string>& outErrors) = 0;
};

class ValidationResult {
public:
    bool ok{false};
    std::vector<std::string> errors;
    std::size_t rowCount{0};
};

class ValidationSchemaClient {
public:
    virtual ~ValidationSchemaClient() = default;
    virtual std::string getTemplateVersionForChartType(std::uint8_t chartTypeKind) = 0;
    virtual std::vector<std::pair<std::string, std::string>> getColumnNameAndType(std::uint8_t chartTypeKind) = 0;
    virtual std::vector<std::string> getMandatoryColumns(std::uint8_t chartTypeKind) = 0;
};

class ValidationService {
public:
    ValidationService(ValidationCsvParser* parser,
                      ValidationSchemaClient* schemaClient,
                      const std::vector<ValidationRule*>& rules);

    ValidationResult validateCsv(std::uint8_t chartTypeKind, const std::string& csvContent);

private:
    ValidationCsvParser* parser_{nullptr};
    ValidationSchemaClient* schemaClient_{nullptr};
    std::vector<ValidationRule*> rules_;
};

class ValidationController {
public:
    ValidationController(ValidationService* service);

    ValidationResult validateUpload(std::uint8_t chartTypeKind, const std::string& csvContent);

private:
    ValidationService* service_{nullptr};
};

} // namespace UploadValidationService

// ======================= ChartGenerationService =======================
namespace ChartGenerationService {

class ChartRenderRequest {
public:
    std::string userId;
    std::string requestId;
    std::uint8_t chartTypeKind{0};
    std::string csvContent;
    std::map<std::string, std::string> uiOptions; // e.g., title, subtitle
    std::int64_t requestedAtEpochMs{0};
};

class ChartArtifact {
public:
    enum class Format : std::uint8_t { PDF = 1, PNG = 2, SVG = 3, HTML = 4 };

    std::string artifactId;
    std::string chartId;
    Format format{Format::PNG};
    std::string contentType;
    std::string storageUri;
    std::int64_t sizeBytes{0};
};

class ChartHighchartsAdapter {
public:
    virtual ~ChartHighchartsAdapter() = default;
    virtual std::string buildHighchartsHtml(std::uint8_t chartTypeKind,
                                           const std::string& csvContent,
                                           const std::map<std::string, std::string>& uiOptions) = 0;
    virtual std::vector<std::pair<ChartArtifact::Format, std::string>> renderAllFormats(const std::string& highchartsHtml) = 0;
};

class ChartOptionsBuilder {
public:
    virtual ~ChartOptionsBuilder() = default;
    virtual std::map<std::string, std::string> normalizeUiOptions(const std::map<std::string, std::string>& uiOptions) = 0;
};

class ChartStorageClient {
public:
    virtual ~ChartStorageClient() = default;
    virtual std::string createChartRecord(const std::string& userId,
                                         std::uint8_t chartTypeKind,
                                         const std::string& previewArtifactUri,
                                         std::int64_t createdAtEpochMs) = 0;
    virtual ChartArtifact storeArtifact(const std::string& chartId,
                                        ChartArtifact::Format format,
                                        const std::string& bytesOrText) = 0;
    virtual void markChartReady(const std::string& chartId) = 0;
};

class ChartQuotaClient {
public:
    virtual ~ChartQuotaClient() = default;
    virtual bool tryConsumeQuota(const std::string& userId, std::int64_t amount) = 0;
};

class ChartGenerator {
public:
    ChartGenerator(ChartHighchartsAdapter* adapter,
                   ChartOptionsBuilder* optionsBuilder,
                   ChartStorageClient* storageClient,
                   ChartQuotaClient* quotaClient);

    std::string generateChart(const ChartRenderRequest& request);

private:
    ChartHighchartsAdapter* adapter_{nullptr};
    ChartOptionsBuilder* optionsBuilder_{nullptr};
    ChartStorageClient* storageClient_{nullptr};
    ChartQuotaClient* quotaClient_{nullptr};
};

class ChartGenerationController {
public:
    ChartGenerationController(ChartGenerator* generator);

    std::string createChartFromCsv(const ChartRenderRequest& request);

private:
    ChartGenerator* generator_{nullptr};
};

} // namespace ChartGenerationService

// ======================= ChartStorageService =======================
namespace ChartStorageService {

class StorageArtifactRecord {
public:
    std::string artifactId;
    std::string chartId;
    std::uint8_t format{0}; // mirrors ChartGenerationService::ChartArtifact::Format
    std::string contentType;
    std::string storageUri;
    std::int64_t sizeBytes{0};
    std::int64_t createdAtEpochMs{0};
};

class StorageChartRecord {
public:
    std::string chartId;
    std::string userId;
    std::uint8_t chartTypeKind{0};
    std::string previewArtifactUri;
    bool ready{false};
    bool deleted{false};
    std::int64_t createdAtEpochMs{0};
    std::vector<StorageArtifactRecord> artifacts;
};

class StorageRepository {
public:
    virtual ~StorageRepository() = default;
    virtual void insertChart(StorageChartRecord& inOutChart) = 0;
    virtual std::optional<StorageChartRecord> findChartById(const std::string& chartId) = 0;
    virtual std::vector<StorageChartRecord> listChartsByUser(const std::string& userId,
                                                             std::size_t limit,
                                                             std::size_t offset) = 0;
    virtual void updateChart(const StorageChartRecord& chart) = 0;
    virtual void insertArtifact(StorageArtifactRecord& inOutArtifact) = 0;
    virtual std::optional<StorageArtifactRecord> findArtifactById(const std::string& artifactId) = 0;
};

class StorageFileStore {
public:
    virtual ~StorageFileStore() = default;
    virtual std::string putObject(const std::string& key, const std::string& bytesOrText, const std::string& contentType) = 0;
    virtual std::string getObject(const std::string& uri) = 0;
    virtual void deleteObject(const std::string& uri) = 0;
};

class StorageService {
public:
    StorageService(StorageRepository* repo, StorageFileStore* fileStore);

    std::string createChartRecord(const std::string& userId,
                                 std::uint8_t chartTypeKind,
                                 const std::string& previewArtifactUri,
                                 std::int64_t createdAtEpochMs);
    StorageArtifactRecord storeArtifact(const std::string& chartId,
                                        std::uint8_t format,
                                        const std::string& bytesOrText,
                                        const std::string& contentType);
    void markChartReady(const std::string& chartId);
    std::vector<StorageChartRecord> listUserCharts(const std::string& userId, std::size_t limit, std::size_t offset);
    std::optional<StorageChartRecord> getChart(const std::string& chartId);
    std::string downloadArtifact(const std::string& artifactId);
    void deleteChart(const std::string& userId, const std::string& chartId);

private:
    StorageRepository* repo_{nullptr};
    StorageFileStore* fileStore_{nullptr};
};

class StorageController {
public:
    StorageController(StorageService* service);

    std::string createChart(const std::string& userId,
                            std::uint8_t chartTypeKind,
                            const std::string& previewArtifactUri,
                            std::int64_t createdAtEpochMs);
    StorageArtifactRecord uploadArtifact(const std::string& chartId,
                                         std::uint8_t format,
                                         const std::string& bytesOrText,
                                         const std::string& contentType);
    void setChartReady(const std::string& chartId);
    std::vector<StorageChartRecord> listCharts(const std::string& userId, std::size_t limit, std::size_t offset);
    std::string download(const std::string& artifactId);
    void removeChart(const std::string& userId, const std::string& chartId);

private:
    StorageService* service_{nullptr};
};

} // namespace ChartStorageService

// ======================= DashboardService =======================
namespace DashboardService {

class DashboardChartSummary {
public:
    std::string chartId;
    std::uint8_t chartTypeKind{0};
    std::string previewArtifactUri;
    bool ready{false};
    std::int64_t createdAtEpochMs{0};
};

class DashboardStorageClient {
public:
    virtual ~DashboardStorageClient() = default;
    virtual std::vector<DashboardChartSummary> listUserChartSummaries(const std::string& userId,
                                                                      std::size_t limit,
                                                                      std::size_t offset) = 0;
};

class DashboardUserClient {
public:
    virtual ~DashboardUserClient() = default;
    virtual std::string getUserDisplayName(const std::string& userId) = 0;
    virtual std::string getUserProfilePictureUrl(const std::string& userId) = 0;
    virtual std::int64_t getUserRemainingQuota(const std::string& userId) = 0;
};

class DashboardService {
public:
    DashboardService(DashboardStorageClient* storageClient,
                     DashboardUserClient* userClient);

    std::vector<DashboardChartSummary> getChartHistory(const std::string& userId, std::size_t limit, std::size_t offset);
    std::int64_t getRemainingQuota(const std::string& userId);

private:
    DashboardStorageClient* storageClient_{nullptr};
    DashboardUserClient* userClient_{nullptr};
};

class DashboardController {
public:
    DashboardController(DashboardService* service);

    std::vector<DashboardChartSummary> getMyDashboard(const std::string& userId, std::size_t limit, std::size_t offset);
    std::int64_t getMyQuota(const std::string& userId);

private:
    DashboardService* service_{nullptr};
};

} // namespace DashboardService

// ======================= PaymentService =======================
namespace PaymentService {

class PaymentPlan {
public:
    std::string planId;
    std::string displayName;
    std::int64_t quotaAmount{0};
    std::int64_t priceCents{0};
    std::string currency;
};

class PaymentInvoice {
public:
    std::string invoiceId;
    std::string userId;
    std::string planId;
    std::int64_t amountCents{0};
    std::string currency;
    std::string status; // created, pending, paid, failed
    std::int64_t createdAtEpochMs{0};
};

class PaymentReceipt {
public:
    std::string receiptId;
    std::string invoiceId;
    std::string gatewayTransactionId;
    std::int64_t paidCents{0};
    std::string currency;
    std::int64_t paidAtEpochMs{0};
};

class PaymentGatewayAdapter {
public:
    virtual ~PaymentGatewayAdapter() = default;
    virtual std::string createCheckoutSession(const PaymentInvoice& invoice,
                                              const std::string& successUrl,
                                              const std::string& cancelUrl) = 0;
    virtual bool verifyWebhookSignature(const std::string& payload, const std::string& signatureHeader) = 0;
    virtual PaymentReceipt parseSuccessfulPayment(const std::string& webhookPayload) = 0;
};

class PaymentUserClient {
public:
    virtual ~PaymentUserClient() = default;
    virtual bool userExists(const std::string& userId) = 0;
};

class PaymentQuotaClient {
public:
    virtual ~PaymentQuotaClient() = default;
    virtual void addQuota(const std::string& userId, std::int64_t amount) = 0;
};

class PaymentService {
public:
    PaymentService(PaymentGatewayAdapter* gateway,
                   PaymentUserClient* userClient,
                   PaymentQuotaClient* quotaClient);

    PaymentInvoice createInvoice(const std::string& userId, const PaymentPlan& plan, std::int64_t nowEpochMs);
    std::string startCheckout(const PaymentInvoice& invoice, const std::string& successUrl, const std::string& cancelUrl);
    PaymentReceipt handleWebhook(const std::string& payload, const std::string& signatureHeader);

private:
    PaymentGatewayAdapter* gateway_{nullptr};
    PaymentUserClient* userClient_{nullptr};
    PaymentQuotaClient* quotaClient_{nullptr};
};

class PaymentController {
public:
    PaymentController(PaymentService* service);

    std::string buyQuota(const std::string& userId,
                         const PaymentPlan& plan,
                         const std::string& successUrl,
                         const std::string& cancelUrl,
                         std::int64_t nowEpochMs);
    PaymentReceipt paymentWebhook(const std::string& payload, const std::string& signatureHeader);

private:
    PaymentService* service_{nullptr};
};

} // namespace PaymentService