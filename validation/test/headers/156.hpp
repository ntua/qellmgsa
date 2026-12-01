#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <optional>
#include <chrono>

namespace AuthService {
class AuthGoogleOAuthClient;
class AuthTokenService;
class AuthSession;
class AuthUserIdentity;
class AuthUserRepositoryClient;
class AuthAuditLogger;
class AuthRateLimiter;
}

namespace UserService {
class UserProfile;
class UserQuotaWallet;
class UserProfileRepository;
class UserQuotaRepository;
class UserProfileService;
class UserQuotaService;
class UserProfileController;
class UserQuotaController;
class UserAuthVerifierClient;
class UserEventPublisher;
}

namespace TemplateService {
class TemplateCatalog;
class TemplateDefinition;
class TemplateFieldSpec;
class TemplateDownloadController;
class TemplateServiceFacade;
}

namespace CsvService {
class CsvUploadController;
class CsvStorage;
class CsvFileMetadata;
class CsvParser;
class CsvSchemaValidator;
class CsvValidationResult;
class CsvTemplateClient;
class CsvMalwareScanner;
}

namespace ChartService {
class ChartGenerationController;
class ChartJob;
class ChartJobQueue;
class ChartRendererHighchartsAdapter;
class ChartDataModel;
class ChartFormatExporter;
class ChartStorage;
class ChartMetadata;
class ChartPreviewGenerator;
class ChartQuotaClient;
class ChartCsvClient;
class ChartEventPublisher;
}

namespace DashboardService {
class DashboardController;
class DashboardServiceFacade;
class DashboardChartHistoryItem;
class DashboardChartQueryClient;
class DashboardUserProfileClient;
}

namespace PaymentService {
class PaymentController;
class PaymentGatewayClient;
class PaymentTransaction;
class PaymentReceipt;
class PaymentCatalog;
class PaymentQuotaPack;
class PaymentOrderService;
class PaymentUserQuotaClient;
class PaymentEventPublisher;
}

namespace CommonGateway {
class ApiGatewayRouter;
class GatewaySslEnforcer;
class GatewayAuthMiddleware;
class GatewayRateLimiter;
class GatewayRequestContext;
class GatewayServiceRegistryClient;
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
    std::chrono::system_clock::time_point issuedAt;
    std::chrono::system_clock::time_point expiresAt;
    AuthUserIdentity identity;
};

class AuthGoogleOAuthClient {
public:
    std::string buildAuthorizationUrl(const std::string& redirectUri, const std::string& state) const;
    AuthUserIdentity exchangeCodeForIdentity(const std::string& authorizationCode, const std::string& redirectUri) const;
    bool verifyIdToken(const std::string& idToken) const;
};

class AuthTokenService {
public:
    AuthSession createSession(const AuthUserIdentity& identity) const;
    bool validateAccessToken(const std::string& accessToken) const;
    std::optional<AuthUserIdentity> parseIdentity(const std::string& accessToken) const;
    void revokeSession(const std::string& sessionId) const;
};

class AuthAuditLogger {
public:
    void logLoginSuccess(const std::string& email, const std::string& ip) const;
    void logLoginFailure(const std::string& email, const std::string& ip, const std::string& reason) const;
    void logLogout(const std::string& email, const std::string& ip) const;
};

class AuthRateLimiter {
public:
    bool allow(const std::string& key, std::uint32_t cost) const;
};

class AuthUserRepositoryClient {
public:
    void upsertUserFromGoogle(const AuthUserIdentity& identity) const;
    void updateLastLogin(const std::string& email, const std::chrono::system_clock::time_point& ts) const;
};

class AuthController {
public:
    AuthController(AuthGoogleOAuthClient* oauthClient,
                   AuthTokenService* tokenService,
                   AuthUserRepositoryClient* userRepoClient,
                   AuthAuditLogger* auditLogger,
                   AuthRateLimiter* rateLimiter);

    std::string startGoogleLogin(const std::string& redirectUri, const std::string& state) const;
    AuthSession handleGoogleCallback(const std::string& authorizationCode, const std::string& redirectUri, const std::string& ip) const;
    void logout(const std::string& sessionId, const std::string& accessToken, const std::string& ip) const;

private:
    AuthGoogleOAuthClient* oauthClient_;
    AuthTokenService* tokenService_;
    AuthUserRepositoryClient* userRepoClient_;
    AuthAuditLogger* auditLogger_;
    AuthRateLimiter* rateLimiter_;
};

} // namespace AuthService

// ======================= UserService =======================
namespace UserService {

class UserProfile {
public:
    std::string userId;
    std::string name;
    std::string email;
    std::string profilePictureUrl;
    std::chrono::system_clock::time_point createdAt;
    std::chrono::system_clock::time_point lastLoginAt;
};

class UserQuotaWallet {
public:
    std::string userId;
    std::int64_t remainingQuota;
    std::chrono::system_clock::time_point updatedAt;
};

class UserProfileRepository {
public:
    std::optional<UserProfile> findByEmail(const std::string& email) const;
    std::optional<UserProfile> findByUserId(const std::string& userId) const;
    void upsert(const UserProfile& profile) const;
    void updateLastLogin(const std::string& userId, const std::chrono::system_clock::time_point& ts) const;
};

class UserQuotaRepository {
public:
    std::optional<UserQuotaWallet> findByUserId(const std::string& userId) const;
    void setRemainingQuota(const std::string& userId, std::int64_t remaining) const;
    void addQuota(const std::string& userId, std::int64_t delta) const;
    bool tryConsumeQuota(const std::string& userId, std::int64_t cost) const;
};

class UserAuthVerifierClient {
public:
    bool validateAccessToken(const std::string& accessToken) const;
    std::optional<std::string> getUserIdFromToken(const std::string& accessToken) const;
    std::optional<std::string> getEmailFromToken(const std::string& accessToken) const;
};

class UserEventPublisher {
public:
    void publishQuotaChanged(const std::string& userId, std::int64_t newRemaining) const;
    void publishProfileUpdated(const std::string& userId) const;
};

class UserProfileService {
public:
    UserProfileService(UserProfileRepository* profileRepo, UserEventPublisher* publisher);

    UserProfile getProfile(const std::string& userId) const;
    void upsertFromGoogle(const std::string& userId,
                          const std::string& name,
                          const std::string& email,
                          const std::string& pictureUrl,
                          const std::chrono::system_clock::time_point& createdAt,
                          const std::chrono::system_clock::time_point& lastLoginAt) const;

private:
    UserProfileRepository* profileRepo_;
    UserEventPublisher* publisher_;
};

class UserQuotaService {
public:
    UserQuotaService(UserQuotaRepository* quotaRepo, UserEventPublisher* publisher);

    std::int64_t getRemainingQuota(const std::string& userId) const;
    bool consumeForChartCreation(const std::string& userId, std::int64_t cost) const;
    void addPurchasedQuota(const std::string& userId, std::int64_t amount) const;

private:
    UserQuotaRepository* quotaRepo_;
    UserEventPublisher* publisher_;
};

class UserProfileController {
public:
    UserProfileController(UserAuthVerifierClient* authClient, UserProfileService* profileService, UserQuotaService* quotaService);

    UserProfile getMyProfile(const std::string& accessToken) const;
    std::int64_t getMyRemainingQuota(const std::string& accessToken) const;

private:
    UserAuthVerifierClient* authClient_;
    UserProfileService* profileService_;
    UserQuotaService* quotaService_;
};

class UserQuotaController {
public:
    UserQuotaController(UserAuthVerifierClient* authClient, UserQuotaService* quotaService);

    std::int64_t getRemainingQuota(const std::string& accessToken) const;

private:
    UserAuthVerifierClient* authClient_;
    UserQuotaService* quotaService_;
};

} // namespace UserService

// ======================= TemplateService =======================
namespace TemplateService {

enum class TemplateChartType : std::uint8_t {
    BasicLine = 0,
    LineWithAnnotations = 1,
    BasicColumn = 2
};

class TemplateFieldSpec {
public:
    std::string columnName;
    std::string dataType; // e.g., "string", "number", "date"
    bool mandatory;
};

class TemplateDefinition {
public:
    TemplateChartType chartType;
    std::string templateName;
    std::vector<TemplateFieldSpec> fields;
    std::string csvHeaderLine;
};

class TemplateCatalog {
public:
    std::vector<TemplateChartType> listSupportedTypes() const;
    TemplateDefinition getTemplate(TemplateChartType type) const;
    std::string getTemplateCsv(TemplateChartType type) const;
};

class TemplateServiceFacade {
public:
    TemplateServiceFacade(TemplateCatalog* catalog);

    std::vector<TemplateChartType> listSupportedTypes() const;
    TemplateDefinition getTemplateDefinition(TemplateChartType type) const;
    std::string downloadTemplateCsv(TemplateChartType type) const;

private:
    TemplateCatalog* catalog_;
};

class TemplateDownloadController {
public:
    TemplateDownloadController(TemplateServiceFacade* facade);

    std::string downloadTemplate(TemplateChartType type) const;
    TemplateDefinition getTemplateDefinition(TemplateChartType type) const;

private:
    TemplateServiceFacade* facade_;
};

} // namespace TemplateService

// ======================= CsvService =======================
namespace CsvService {

class CsvFileMetadata {
public:
    std::string csvFileId;
    std::string userId;
    std::string originalFilename;
    std::string contentType;
    std::uint64_t sizeBytes;
    std::chrono::system_clock::time_point uploadedAt;
};

class CsvValidationResult {
public:
    bool ok;
    std::vector<std::string> errors;
    std::vector<std::string> warnings;
};

class CsvStorage {
public:
    std::string store(const std::string& userId, const std::string& originalFilename, const std::string& bytes) const;
    std::optional<std::string> load(const std::string& csvFileId) const;
    void remove(const std::string& csvFileId) const;
    std::optional<CsvFileMetadata> getMetadata(const std::string& csvFileId) const;
};

class CsvParser {
public:
    std::vector<std::vector<std::string>> parse(const std::string& csvBytes) const;
    std::vector<std::string> parseHeader(const std::string& csvBytes) const;
};

class CsvSchemaValidator {
public:
    CsvValidationResult validate(const std::vector<std::string>& header,
                                 const std::vector<std::vector<std::string>>& rows,
                                 const TemplateService::TemplateDefinition& templateDef) const;
};

class CsvMalwareScanner {
public:
    bool scan(const std::string& bytes) const;
};

class CsvTemplateClient {
public:
    TemplateService::TemplateDefinition getTemplateDefinition(TemplateService::TemplateChartType type) const;
};

class CsvUploadController {
public:
    CsvUploadController(CsvStorage* storage,
                        CsvParser* parser,
                        CsvSchemaValidator* validator,
                        CsvTemplateClient* templateClient,
                        CsvMalwareScanner* malwareScanner);

    std::string uploadCsv(const std::string& userId,
                          TemplateService::TemplateChartType chartType,
                          const std::string& originalFilename,
                          const std::string& bytes) const;

    CsvValidationResult validateCsv(const std::string& csvFileId,
                                   TemplateService::TemplateChartType chartType) const;

    void deleteCsv(const std::string& csvFileId) const;

private:
    CsvStorage* storage_;
    CsvParser* parser_;
    CsvSchemaValidator* validator_;
    CsvTemplateClient* templateClient_;
    CsvMalwareScanner* malwareScanner_;
};

} // namespace CsvService

// ======================= ChartService =======================
namespace ChartService {

enum class ChartOutputFormat : std::uint8_t {
    PDF = 0,
    PNG = 1,
    SVG = 2,
    HTML = 3
};

enum class ChartJobStatus : std::uint8_t {
    Pending = 0,
    Running = 1,
    Succeeded = 2,
    Failed = 3
};

class ChartDataModel {
public:
    TemplateService::TemplateChartType chartType;
    std::vector<std::string> header;
    std::vector<std::vector<std::string>> rows;
};

class ChartMetadata {
public:
    std::string chartId;
    std::string userId;
    TemplateService::TemplateChartType chartType;
    std::string title;
    std::chrono::system_clock::time_point createdAt;
    ChartJobStatus status;
    std::map<ChartOutputFormat, std::string> artifactUris;
    std::string previewUri;
};

class ChartJob {
public:
    std::string jobId;
    std::string chartId;
    std::string userId;
    std::string csvFileId;
    TemplateService::TemplateChartType chartType;
    std::vector<ChartOutputFormat> requestedFormats;
    std::chrono::system_clock::time_point enqueuedAt;
    ChartJobStatus status;
    std::string failureReason;
};

class ChartJobQueue {
public:
    void enqueue(const ChartJob& job) const;
    std::optional<ChartJob> tryDequeue() const;
    void markRunning(const std::string& jobId) const;
    void markSucceeded(const std::string& jobId) const;
    void markFailed(const std::string& jobId, const std::string& reason) const;
};

class ChartRendererHighchartsAdapter {
public:
    std::string buildHighchartsOptionsJson(const ChartDataModel& model, const std::string& title) const;
    std::string renderHtml(const std::string& highchartsOptionsJson) const;
};

class ChartFormatExporter {
public:
    std::string exportPdfFromHtml(const std::string& html) const;
    std::string exportPngFromHtml(const std::string& html) const;
    std::string exportSvgFromHtml(const std::string& html) const;
};

class ChartPreviewGenerator {
public:
    std::string generatePreviewPng(const std::string& html) const;
};

class ChartStorage {
public:
    std::string createChartRecord(const ChartMetadata& meta) const;
    void updateChartStatus(const std::string& chartId, ChartJobStatus status, const std::string& failureReason) const;
    void storeArtifact(const std::string& chartId, ChartOutputFormat fmt, const std::string& bytes) const;
    void storePreview(const std::string& chartId, const std::string& bytes) const;
    std::optional<ChartMetadata> getChart(const std::string& chartId) const;
    std::vector<ChartMetadata> listChartsForUser(const std::string& userId, std::uint32_t limit, std::uint32_t offset) const;
    void deleteChart(const std::string& chartId) const;
    std::optional<std::string> loadArtifact(const std::string& chartId, ChartOutputFormat fmt) const;
};

class ChartQuotaClient {
public:
    bool consumeQuotaForChart(const std::string& userId, std::int64_t cost) const;
    std::int64_t getRemainingQuota(const std::string& userId) const;
};

class ChartCsvClient {
public:
    std::optional<std::string> loadCsvBytes(const std::string& csvFileId) const;
    CsvService::CsvValidationResult validateCsv(const std::string& csvFileId, TemplateService::TemplateChartType chartType) const;
};

class ChartEventPublisher {
public:
    void publishChartCreated(const std::string& chartId, const std::string& userId) const;
    void publishChartDeleted(const std::string& chartId, const std::string& userId) const;
};

class ChartGenerationController {
public:
    ChartGenerationController(ChartJobQueue* queue,
                              ChartStorage* storage,
                              ChartQuotaClient* quotaClient,
                              ChartCsvClient* csvClient,
                              ChartEventPublisher* publisher);

    std::string createChartFromCsv(const std::string& userId,
                                   const std::string& csvFileId,
                                   TemplateService::TemplateChartType chartType,
                                   const std::string& title,
                                   const std::vector<ChartOutputFormat>& formats) const;

    std::optional<ChartMetadata> getChart(const std::string& userId, const std::string& chartId) const;
    std::vector<ChartMetadata> listMyCharts(const std::string& userId, std::uint32_t limit, std::uint32_t offset) const;
    void deleteChart(const std::string& userId, const std::string& chartId) const;
    std::optional<std::string> downloadChartArtifact(const std::string& userId, const std::string& chartId, ChartOutputFormat fmt) const;

private:
    ChartJobQueue* queue_;
    ChartStorage* storage_;
    ChartQuotaClient* quotaClient_;
    ChartCsvClient* csvClient_;
    ChartEventPublisher* publisher_;
};

class ChartWorker {
public:
    ChartWorker(ChartJobQueue* queue,
                ChartStorage* storage,
                ChartRendererHighchartsAdapter* renderer,
                ChartFormatExporter* exporter,
                ChartPreviewGenerator* previewGen,
                ChartCsvClient* csvClient);

    void runOnce() const;

private:
    ChartJobQueue* queue_;
    ChartStorage* storage_;
    ChartRendererHighchartsAdapter* renderer_;
    ChartFormatExporter* exporter_;
    ChartPreviewGenerator* previewGen_;
    ChartCsvClient* csvClient_;
};

} // namespace ChartService

// ======================= DashboardService =======================
namespace DashboardService {

class DashboardChartHistoryItem {
public:
    std::string chartId;
    TemplateService::TemplateChartType chartType;
    std::string title;
    std::chrono::system_clock::time_point createdAt;
    ChartService::ChartJobStatus status;
    std::string previewUri;
};

class DashboardChartQueryClient {
public:
    std::vector<ChartService::ChartMetadata> listChartsForUser(const std::string& userId, std::uint32_t limit, std::uint32_t offset) const;
};

class DashboardUserProfileClient {
public:
    UserService::UserProfile getProfile(const std::string& userId) const;
    std::int64_t getRemainingQuota(const std::string& userId) const;
};

class DashboardServiceFacade {
public:
    DashboardServiceFacade(DashboardChartQueryClient* chartClient, DashboardUserProfileClient* userClient);

    std::vector<DashboardChartHistoryItem> getChartHistory(const std::string& userId, std::uint32_t limit, std::uint32_t offset) const;
    UserService::UserProfile getUserProfile(const std::string& userId) const;
    std::int64_t getRemainingQuota(const std::string& userId) const;

private:
    DashboardChartQueryClient* chartClient_;
    DashboardUserProfileClient* userClient_;
};

class DashboardController {
public:
    DashboardController(DashboardServiceFacade* facade);

    std::vector<DashboardChartHistoryItem> getMyDashboard(const std::string& userId, std::uint32_t limit, std::uint32_t offset) const;
    UserService::UserProfile getMyProfile(const std::string& userId) const;
    std::int64_t getMyRemainingQuota(const std::string& userId) const;

private:
    DashboardServiceFacade* facade_;
};

} // namespace DashboardService

// ======================= PaymentService =======================
namespace PaymentService {

enum class PaymentStatus : std::uint8_t {
    Created = 0,
    Authorized = 1,
    Captured = 2,
    Failed = 3,
    Refunded = 4
};

class PaymentQuotaPack {
public:
    std::string sku;
    std::string name;
    std::int64_t quotaAmount;
    std::int64_t priceCents;
    std::string currency;
};

class PaymentCatalog {
public:
    std::vector<PaymentQuotaPack> listQuotaPacks() const;
    std::optional<PaymentQuotaPack> findBySku(const std::string& sku) const;
};

class PaymentTransaction {
public:
    std::string transactionId;
    std::string userId;
    std::string sku;
    std::int64_t amountCents;
    std::string currency;
    PaymentStatus status;
    std::chrono::system_clock::time_point createdAt;
    std::chrono::system_clock::time_point updatedAt;
    std::string gatewayReference;
};

class PaymentReceipt {
public:
    std::string receiptId;
    std::string transactionId;
    std::string userId;
    std::string sku;
    std::int64_t quotaAmount;
    std::int64_t amountCents;
    std::string currency;
    std::chrono::system_clock::time_point issuedAt;
};

class PaymentGatewayClient {
public:
    std::string createCheckoutSession(const std::string& transactionId,
                                      std::int64_t amountCents,
                                      const std::string& currency,
                                      const std::string& successUrl,
                                      const std::string& cancelUrl) const;

    bool verifyWebhookSignature(const std::string& payload, const std::string& signatureHeader) const;
    PaymentStatus parseWebhookStatus(const std::string& payload) const;
    std::string parseGatewayReference(const std::string& payload) const;
};

class PaymentUserQuotaClient {
public:
    void addPurchasedQuota(const std::string& userId, std::int64_t amount) const;
};

class PaymentEventPublisher {
public:
    void publishPaymentCaptured(const std::string& transactionId, const std::string& userId, const std::string& sku) const;
    void publishPaymentFailed(const std::string& transactionId, const std::string& userId, const std::string& reason) const;
};

class PaymentTransactionRepository {
public:
    void create(const PaymentTransaction& tx) const;
    std::optional<PaymentTransaction> findById(const std::string& transactionId) const;
    void updateStatus(const std::string& transactionId, PaymentStatus status, const std::string& gatewayRef) const;
};

class PaymentReceiptRepository {
public:
    void create(const PaymentReceipt& receipt) const;
    std::vector<PaymentReceipt> listForUser(const std::string& userId, std::uint32_t limit, std::uint32_t offset) const;
};

class PaymentOrderService {
public:
    PaymentOrderService(PaymentCatalog* catalog,
                        PaymentGatewayClient* gateway,
                        PaymentTransactionRepository* txRepo,
                        PaymentReceiptRepository* receiptRepo,
                        PaymentUserQuotaClient* quotaClient,
                        PaymentEventPublisher* publisher);

    std::string createOrder(const std::string& userId,
                            const std::string& sku,
                            const std::string& successUrl,
                            const std::string& cancelUrl) const;

    void handleGatewayWebhook(const std::string& payload, const std::string& signatureHeader) const;

private:
    PaymentCatalog* catalog_;
    PaymentGatewayClient* gateway_;
    PaymentTransactionRepository* txRepo_;
    PaymentReceiptRepository* receiptRepo_;
    PaymentUserQuotaClient* quotaClient_;
    PaymentEventPublisher* publisher_;
};

class PaymentController {
public:
    PaymentController(PaymentOrderService* orderService, PaymentCatalog* catalog);

    std::vector<PaymentQuotaPack> listQuotaPacks() const;
    std::string buyQuotaPack(const std::string& userId,
                             const std::string& sku,
                             const std::string& successUrl,
                             const std::string& cancelUrl) const;

    void webhook(const std::string& payload, const std::string& signatureHeader) const;

private:
    PaymentOrderService* orderService_;
    PaymentCatalog* catalog_;
};

} // namespace PaymentService

// ======================= CommonGateway =======================
namespace CommonGateway {

class GatewayRequestContext {
public:
    std::string requestId;
    std::string ip;
    std::string userAgent;
    std::string accessToken;
    std::optional<std::string> userId;
};

class GatewaySslEnforcer {
public:
    bool isTlsRequired() const;
    bool validateTls(const GatewayRequestContext& ctx) const;
};

class GatewayRateLimiter {
public:
    bool allow(const std::string& key, std::uint32_t cost) const;
};

class GatewayAuthMiddleware {
public:
    GatewayAuthMiddleware(AuthService::AuthTokenService* tokenService);

    bool authenticate(GatewayRequestContext& ctx) const;

private:
    AuthService::AuthTokenService* tokenService_;
};

class GatewayServiceRegistryClient {
public:
    std::string resolveServiceBaseUrl(const std::string& serviceName) const;
};

class ApiGatewayRouter {
public:
    ApiGatewayRouter(GatewaySslEnforcer* ssl,
                     GatewayAuthMiddleware* auth,
                     GatewayRateLimiter* rateLimiter,
                     GatewayServiceRegistryClient* registry);

    std::string routeToAuthService(const std::string& path, const GatewayRequestContext& ctx) const;
    std::string routeToUserService(const std::string& path, const GatewayRequestContext& ctx) const;
    std::string routeToTemplateService(const std::string& path, const GatewayRequestContext& ctx) const;
    std::string routeToCsvService(const std::string& path, const GatewayRequestContext& ctx) const;
    std::string routeToChartService(const std::string& path, const GatewayRequestContext& ctx) const;
    std::string routeToDashboardService(const std::string& path, const GatewayRequestContext& ctx) const;
    std::string routeToPaymentService(const std::string& path, const GatewayRequestContext& ctx) const;

private:
    GatewaySslEnforcer* ssl_;
    GatewayAuthMiddleware* auth_;
    GatewayRateLimiter* rateLimiter_;
    GatewayServiceRegistryClient* registry_;
};

} // namespace CommonGateway