#ifndef MYCHARTS_MICROSERVICES_H
#define MYCHARTS_MICROSERVICES_H

#include <string>
#include <vector>
#include <cstdint>

// Forward declarations for cross-namespace dependencies
namespace AuthService { class UserCredentials; }
namespace AuthService { class UserSession; }
namespace UserProfileService { class UserProfileData; }
namespace QuotaService { class QuotaAccount; }
namespace ChartService { class ChartRecord; }
namespace ChartService { class ChartMetadata; }
namespace TemplateService { class ChartTemplate; }
namespace PaymentService { class PaymentTransaction; }
namespace APIGateway { class GatewayRouter; }

// ============================================================================
// Microservice 1: AuthService
// Handles Google OAuth authentication, session management
// ============================================================================
namespace AuthService {

    enum class AuthStatus {
        SUCCESS,
        FAILURE,
        TOKEN_EXPIRED,
        INVALID_TOKEN
    };

    class GoogleOAuthConfig {
    public:
        std::string clientId;
        std::string clientSecret;
        std::string redirectUri;
        std::string authEndpoint;
        std::string tokenEndpoint;

        std::string getAuthorizationUrl() const;
    };

    class UserCredentials {
    public:
        std::string userId;
        std::string email;
        std::string name;
        std::string profilePictureUrl;
        std::string googleAccessToken;
        std::string googleRefreshToken;
        int64_t tokenExpiryTimestamp;

        bool isTokenExpired() const;
    };

    class UserSession {
    public:
        std::string sessionId;
        std::string userId;
        int64_t createdAt;
        int64_t expiresAt;
        bool isActive;

        bool isValid() const;
        void invalidate();
    };

    class AuthController {
    public:
        AuthStatus initiateGoogleLogin(const std::string& authorizationCode);
        AuthStatus validateSession(const std::string& sessionId);
        void logout(const std::string& sessionId);
        UserSession createSession(const UserCredentials& credentials);
        UserCredentials refreshToken(const UserCredentials& credentials);
    };

    class AuthRepository {
    public:
        void saveCredentials(const UserCredentials& credentials);
        UserCredentials findCredentialsByUserId(const std::string& userId);
        UserCredentials findCredentialsByEmail(const std::string& email);
        void saveSession(const UserSession& session);
        UserSession findSessionById(const std::string& sessionId);
        void deleteSession(const std::string& sessionId);
        void deleteExpiredSessions();
    };

    class GoogleOAuthClient {
    public:
        GoogleOAuthClient(const GoogleOAuthConfig& config);

        UserCredentials exchangeCodeForCredentials(const std::string& authorizationCode);
        UserCredentials refreshAccessToken(const std::string& refreshToken);
        bool revokeToken(const std::string& accessToken);

    private:
        GoogleOAuthConfig config_;
    };

} // namespace AuthService

// ============================================================================
// Microservice 2: UserProfileService
// Manages user profiles, account info, timestamps
// ============================================================================
namespace UserProfileService {

    class UserProfileData {
    public:
        std::string userId;
        std::string name;
        std::string email;
        std::string profilePictureUrl;
        int remainingQuota;
        int64_t accountCreationTimestamp;
        int64_t lastLoginTimestamp;
    };

    class ProfileSummary {
    public:
        std::string name;
        std::string email;
        std::string profilePictureUrl;
        int remainingQuota;
        int totalQuota;
        std::string accountCreationDate;
        std::string lastLoginDate;
    };

    class ProfileController {
    public:
        UserProfileData getProfile(const std::string& userId);
        ProfileSummary getProfileSummary(const std::string& userId);
        void createProfile(const std::string& userId, const std::string& name,
                           const std::string& email, const std::string& profilePictureUrl);
        void updateLastLogin(const std::string& userId, int64_t timestamp);
        void updateQuota(const std::string& userId, int newQuota);
        void deleteProfile(const std::string& userId);
    };

    class ProfileRepository {
    public:
        void save(const UserProfileData& profile);
        UserProfileData findByUserId(const std::string& userId);
        UserProfileData findByEmail(const std::string& email);
        void update(const UserProfileData& profile);
        void remove(const std::string& userId);
        bool exists(const std::string& userId);
    };

    class ProfileService {
    public:
        UserProfileData createNewProfile(const std::string& userId, const std::string& name,
                                         const std::string& email, const std::string& pictureUrl);
        ProfileSummary buildProfileSummary(const UserProfileData& profile);
        void recordLogin(const std::string& userId);
        int getRemainingQuota(const std::string& userId);
        void setRemainingQuota(const std::string& userId, int quota);

    private:
        ProfileRepository repository_;
    };

} // namespace UserProfileService

// ============================================================================
// Microservice 3: TemplateService
// Manages CSV templates for supported chart types
// ============================================================================
namespace TemplateService {

    enum class SupportedChartType {
        BASIC_LINE,
        LINE_WITH_ANNOTATIONS,
        BASIC_COLUMN
    };

    class ChartTemplate {
    public:
        std::string templateId;
        SupportedChartType chartType;
        std::string chartTypeName;
        std::vector<std::string> columnHeaders;
        std::vector<std::vector<std::string>> sampleDataRows;
        std::vector<std::string> formattingParameters;
        std::string description;
    };

    class TemplateFileContent {
    public:
        std::string fileName;
        std::string csvContent;
        std::string mimeType;
        size_t fileSizeBytes;
    };

    class TemplateController {
    public:
        std::vector<std::string> listAvailableChartTypes();
        TemplateFileContent downloadTemplate(SupportedChartType chartType);
        ChartTemplate getTemplateDetails(SupportedChartType chartType);
    };

    class TemplateRepository {
    public:
        ChartTemplate findByChartType(SupportedChartType chartType);
        std::vector<ChartTemplate> findAll();
        void save(const ChartTemplate& tmpl);
        bool templateExists(SupportedChartType chartType);
    };

    class TemplateGenerator {
    public:
        TemplateFileContent generateCsvFile(const ChartTemplate& tmpl);
        std::string buildCsvHeaders(const std::vector<std::string>& headers);
        std::string buildSampleRows(const std::vector<std::vector<std::string>>& rows);
        std::string buildFormattingSection(const std::vector<std::string>& params);

    private:
        TemplateRepository repository_;
    };

} // namespace TemplateService

// ============================================================================
// Microservice 4: ChartService
// Handles CSV validation, chart generation, storage, and retrieval
// ============================================================================
namespace ChartService {

    enum class ChartExportFormat {
        PDF,
        PNG,
        SVG,
        HTML
    };

    enum class ValidationErrorType {
        HEADER_MISMATCH,
        INVALID_DATA_TYPE,
        MISSING_MANDATORY_FIELD,
        EMPTY_FILE,
        MALFORMED_CSV
    };

    class CsvValidationError {
    public:
        ValidationErrorType errorType;
        std::string fieldName;
        int rowNumber;
        std::string errorMessage;
    };

    class CsvValidationResult {
    public:
        bool isValid;
        std::vector<CsvValidationError> errors;
        std::string detectedChartType;
    };

    class ParsedCsvData {
    public:
        std::vector<std::string> headers;
        std::vector<std::vector<std::string>> dataRows;
        std::vector<std::string> formattingParams;
        std::string chartTypeName;
    };

    class ChartMetadata {
    public:
        std::string chartId;
        std::string userId;
        std::string chartType;
        int64_t creationTimestamp;
        std::string title;
        std::string highchartsJsonConfig;
    };

    class ChartRecord {
    public:
        std::string chartId;
        std::string userId;
        ChartMetadata metadata;
        std::string pdfFilePath;
        std::string pngFilePath;
        std::string svgFilePath;
        std::string htmlFilePath;
        std::string previewThumbnailPath;
        int64_t createdAt;
    };

    class ChartFileOutput {
    public:
        std::string fileName;
        std::vector<uint8_t> fileData;
        std::string mimeType;
        ChartExportFormat format;
        size_t fileSizeBytes;
    };

    class ChartHistoryEntry {
    public:
        std::string chartId;
        std::string chartType;
        std::string title;
        std::string previewThumbnailUrl;
        int64_t creationTimestamp;
    };

    class CsvValidator {
    public:
        CsvValidationResult validate(const std::string& csvContent,
                                     const std::string& expectedChartType);
        bool checkHeaders(const std::vector<std::string>& actual,
                          const std::vector<std::string>& expected);
        bool checkDataTypes(const std::vector<std::vector<std::string>>& rows,
                            const std::vector<std::string>& expectedTypes);
        bool checkMandatoryFields(const std::vector<std::vector<std::string>>& rows,
                                  const std::vector<int>& mandatoryColumnIndices);
    };

    class CsvParser {
    public:
        ParsedCsvData parse(const std::string& csvContent);
        std::vector<std::string> splitLine(const std::string& line, char delimiter);
        std::string trimWhitespace(const std::string& value);
    };

    class HighchartsConfigBuilder {
    public:
        std::string buildConfig(const ParsedCsvData& data, const std::string& chartType);
        std::string buildBasicLineConfig(const ParsedCsvData& data);
        std::string buildLineWithAnnotationsConfig(const ParsedCsvData& data);
        std::string buildBasicColumnConfig(const ParsedCsvData& data);
    };

    class ChartRenderer {
    public:
        ChartFileOutput renderToPdf(const std::string& highchartsJson);
        ChartFileOutput renderToPng(const std::string& highchartsJson);
        ChartFileOutput renderToSvg(const std::string& highchartsJson);
        ChartFileOutput renderToHtml(const std::string& highchartsJson);
        ChartFileOutput renderPreviewThumbnail(const std::string& highchartsJson);
    };

    class ChartStorageManager {
    public:
        std::string saveFile(const ChartFileOutput& output, const std::string& chartId);
        ChartFileOutput loadFile(const std::string& filePath);
        void deleteFiles(const std::string& chartId);
        std::string getStoragePath(const std::string& chartId, ChartExportFormat format);
    };

    class ChartRepository {
    public:
        void save(const ChartRecord& record);
        ChartRecord findById(const std::string& chartId);
        std::vector<ChartRecord> findByUserId(const std::string& userId);
        void deleteById(const std::string& chartId);
        bool exists(const std::string& chartId);
        int countByUserId(const std::string& userId);
    };

    class ChartController {
    public:
        CsvValidationResult validateCsv(const std::string& csvContent,
                                        const std::string& chartType);
        std::string generateChart(const std::string& userId, const std::string& csvContent,
                                  const std::string& chartType);
        std::string getChartPreview(const std::string& chartId);
        ChartFileOutput downloadChart(const std::string& chartId, ChartExportFormat format);
        std::vector<ChartHistoryEntry> getChartHistory(const std::string& userId);
        void deleteChart(const std::string& userId, const std::string& chartId);

    private:
        CsvValidator validator_;
        CsvParser parser_;
        HighchartsConfigBuilder configBuilder_;
        ChartRenderer renderer_;
        ChartStorageManager storageManager_;
        ChartRepository repository_;
    };

} // namespace ChartService

// ============================================================================
// Microservice 5: QuotaService
// Manages user quotas for chart creation
// ============================================================================
namespace QuotaService {

    class QuotaAccount {
    public:
        std::string userId;
        int remainingQuota;
        int totalQuotaPurchased;
        int totalQuotaUsed;
        int64_t lastUpdatedTimestamp;
    };

    class QuotaDeductionResult {
    public:
        bool success;
        int remainingQuota;
        std::string errorMessage;
    };

    class QuotaPackage {
    public:
        std::string packageId;
        std::string packageName;
        int quotaAmount;
        double priceInCents;
        std::string description;
        bool isActive;
    };

    class QuotaTransactionRecord {
    public:
        std::string transactionId;
        std::string userId;
        std::string packageId;
        int quotaAdded;
        std::string paymentTransactionId;
        int64_t timestamp;
    };

    class QuotaController {
    public:
        int getRemainingQuota(const std::string& userId);
        QuotaDeductionResult deductQuota(const std::string& userId, int amount);
        void addQuota(const std::string& userId, int amount, const std::string& paymentTransactionId);
        std::vector<QuotaPackage> getAvailablePackages();
        QuotaAccount getQuotaAccount(const std::string& userId);
        void initializeQuotaAccount(const std::string& userId, int initialQuota);
    };

    class QuotaRepository {
    public:
        void save(const QuotaAccount& account);
        QuotaAccount findByUserId(const std::string& userId);
        void update(const QuotaAccount& account);
        bool exists(const std::string& userId);
    };

    class QuotaPackageRepository {
    public:
        std::vector<QuotaPackage> findAllActive();
        QuotaPackage findById(const std::string& packageId);
        void save(const QuotaPackage& package);
    };

    class QuotaTransactionRepository {
    public:
        void save(const QuotaTransactionRecord& record);
        std::vector<QuotaTransactionRecord> findByUserId(const std::string& userId);
        QuotaTransactionRecord findByTransactionId(const std::string& transactionId);
    };

    class QuotaManagementService {
    public:
        QuotaDeductionResult tryDeduct(const std::string& userId, int amount);
        void creditQuota(const std::string& userId, int amount, const std::string& paymentTxId);
        bool hasEnoughQuota(const std::string& userId, int required);
        QuotaAccount ensureAccountExists(const std::string& userId);

    private:
        QuotaRepository accountRepo_;
        QuotaTransactionRepository transactionRepo_;
    };

} // namespace QuotaService

// ============================================================================
// Microservice 6: PaymentService
// Handles payment processing, payment gateway integration
// ============================================================================
namespace PaymentService {

    enum class PaymentStatus {
        PENDING,
        SUCCESS,
        FAILED,
        CANCELLED,
        REFUNDED
    };

    class PaymentRequest {
    public:
        std::string userId;
        std::string quotaPackageId;
        int quotaAmount;
        double amountInCents;
        std::string currency;
        std::string returnUrl;
        std::string cancelUrl;
    };

    class PaymentTransaction {
    public:
        std::string transactionId;
        std::string userId;
        std::string quotaPackageId;
        int quotaAmount;
        double amountInCents;
        std::string currency;
        PaymentStatus status;
        std::string gatewayTransactionId;
        std::string gatewayName;
        int64_t createdTimestamp;
        int64_t completedTimestamp;
        std::string receiptUrl;
    };

    class PaymentGatewayResponse {
    public:
        bool success;
        std::string gatewayTransactionId;
        std::string redirectUrl;
        std::string errorMessage;
        std::string errorCode;
    };

    class PaymentReceipt {
    public:
        std::string receiptId;
        std::string transactionId;
        std::string userId;
        double amountPaid;
        std::string currency;
        int quotaPurchased;
        int64_t paymentDate;
        std::string receiptContent;
    };

    class PaymentGatewayClient {
    public:
        PaymentGatewayResponse initiatePayment(const PaymentRequest& request);
        PaymentGatewayResponse verifyPayment(const std::string& gatewayTransactionId);
        PaymentGatewayResponse refundPayment(const std::string& gatewayTransactionId);
    };

    class PaymentTransactionRepository {
    public:
        void save(const PaymentTransaction& transaction);
        PaymentTransaction findById(const std::string& transactionId);
        std::vector<PaymentTransaction> findByUserId(const std::string& userId);
        void updateStatus(const std::string& transactionId, PaymentStatus status);
    };

    class PaymentReceiptGenerator {
    public:
        PaymentReceipt generateReceipt(const PaymentTransaction& transaction);
        std::string formatReceiptContent(const PaymentReceipt& receipt);
    };

    class PaymentController {
    public:
        std::string initiateCheckout(const std::string& userId, const std::string& packageId);
        PaymentTransaction handlePaymentCallback(const std::string& gatewayTransactionId);
        PaymentTransaction getTransactionDetails(const std::string& transactionId);
        std::vector<PaymentTransaction> getTransactionHistory(const std::string& userId);
        PaymentReceipt getReceipt(const std::string& transactionId);

    private:
        PaymentGatewayClient gatewayClient_;
        PaymentTransactionRepository transactionRepo_;
        PaymentReceiptGenerator receiptGenerator_;
    };

    class PaymentNotificationService {
    public:
        void sendConfirmationEmail(const std::string& userId, const PaymentReceipt& receipt);
        void sendPaymentFailureNotification(const std::string& userId,
                                            const std::string& errorMessage);
    };

} // namespace PaymentService

// ============================================================================
// Microservice 7: NotificationService
// Handles email notifications, confirmations
// ============================================================================
namespace NotificationService {

    enum class NotificationType {
        PAYMENT_CONFIRMATION,
        PAYMENT_FAILURE,
        QUOTA_LOW_WARNING,
        WELCOME_EMAIL
    };

    class EmailMessage {
    public:
        std::string recipientEmail;
        std::string recipientName;
        std::string subject;
        std::string bodyHtml;
        std::string bodyText;
        NotificationType type;
        int64_t createdTimestamp;
        bool sent;
    };

    class EmailTemplate {
    public:
        std::string templateId;
        NotificationType type;
        std::string subjectTemplate;
        std::string bodyHtmlTemplate;
        std::string bodyTextTemplate;

        std::string renderSubject(const std::vector<std::pair<std::string, std::string>>& vars) const;
        std::string renderBody(const std::vector<std::pair<std::string, std::string>>& vars) const;
    };

    class NotificationController {
    public:
        void sendPaymentConfirmation(const std::string& email, const std::string& name,
                                     const std::string& receiptContent);
        void sendPaymentFailure(const std::string& email, const std::string& name,
                                const std::string& reason);
        void sendWelcomeEmail(const std::string& email, const std::string& name);
        void sendQuotaWarning(const std::string& email, const std::string& name,
                              int remainingQuota);
    };

    class EmailSender {
    public:
        bool send(const EmailMessage& message);
        bool validateEmailAddress(const std::string& email);

    private:
        std::string smtpHost_;
        int smtpPort_;
        std::string smtpUsername_;
        std::string smtpPassword_;
    };

    class NotificationRepository {
    public:
        void saveNotification(const EmailMessage& message);
        std::vector<EmailMessage> findByRecipient(const std::string& email);
        std::vector<EmailMessage> findUnsentNotifications();
        void markAsSent(const std::string& notificationId);
    };

} // namespace NotificationService

// ============================================================================
// Microservice 8: APIGateway
// Routes requests, handles load balancing, authentication middleware
// ============================================================================
namespace APIGateway {

    enum class HttpMethod {
        GET,
        POST,
        PUT,
        DELETE_METHOD,
        PATCH
    };

    class GatewayRequest {
    public:
        std::string requestId;
        HttpMethod method;
        std::string path;
        std::vector<std::pair<std::string, std::string>> headers;
        std::vector<std::pair<std::string, std::string>> queryParams;
        std::string body;
        std::string clientIp;
        int64_t timestamp;
    };

    class GatewayResponse {
    public:
        int statusCode;
        std::vector<std::pair<std::string, std::string>> headers;
        std::string body;
        std::string contentType;
    };

    class RouteDefinition {
    public:
        std::string routePattern;
        HttpMethod method;
        std::string targetServiceName;
        std::string targetEndpoint;
        bool requiresAuthentication;
    };

    class GatewayRouter {
    public:
        void registerRoute(const RouteDefinition& route);
        RouteDefinition resolveRoute(const std::string& path, HttpMethod method);
        std::vector<RouteDefinition> getAllRoutes();

    private:
        std::vector<RouteDefinition> routes_;
    };

    class AuthenticationMiddleware {
    public:
        bool authenticate(const GatewayRequest& request);
        std::string extractSessionToken(const GatewayRequest& request);
        std::string extractUserId(const std::string& sessionToken);
    };

    class RateLimiter {
    public:
        bool isAllowed(const std::string& clientIp);
        void recordRequest(const std::string& clientIp);
        void setMaxRequestsPerMinute(int maxRequests);

    private:
        int maxRequestsPerMinute_;
    };

    class LoadBalancer {
    public:
        std::string selectServiceInstance(const std::string& serviceName);
        void registerServiceInstance(const std::string& serviceName,
                                    const std::string& instanceUrl);
        void deregisterServiceInstance(const std::string& serviceName,
                                      const std::string& instanceUrl);
        void healthCheck();

    private:
        std::vector<std::pair<std::string, std::vector<std::string>>> serviceRegistry_;
    };

    class GatewayController {
    public:
        GatewayResponse handleRequest(const GatewayRequest& request);
        GatewayResponse forwardToService(const std::string& serviceUrl,
                                         const GatewayRequest& request);

    private:
        GatewayRouter router_;
        AuthenticationMiddleware authMiddleware_;
        RateLimiter rateLimiter_;
        LoadBalancer loadBalancer_;
    };

    class CorsHandler {
    public:
        void addCorsHeaders(GatewayResponse& response);
        bool isOriginAllowed(const std::string& origin);

    private:
        std::vector<std::string> allowedOrigins_;
    };

    class RequestLogger {
    public:
        void logRequest(const GatewayRequest& request);
        void logResponse(const GatewayRequest& request, const GatewayResponse& response,
                         int64_t durationMs);
    };

} // namespace APIGateway

#endif // MYCHARTS_MICROSERVICES_H