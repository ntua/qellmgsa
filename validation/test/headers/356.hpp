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
namespace TemplateService { class ChartTemplate; }
namespace PaymentService { class PaymentTransaction; }
namespace NotificationService { class EmailNotification; }
namespace APIGateway { class GatewayRouter; }

// ============================================================================
// Microservice 1: API Gateway
// ============================================================================
namespace APIGateway {

    enum class HttpMethod {
        GET,
        POST,
        PUT,
        DELETE
    };

    class IncomingRequest {
    public:
        std::string requestId;
        std::string path;
        HttpMethod method;
        std::string authToken;
        std::string body;
        std::string queryParams;
        std::string clientIp;
    };

    class GatewayResponse {
    public:
        int statusCode;
        std::string body;
        std::string contentType;
        std::string headers;
    };

    class RateLimiter {
    public:
        int maxRequestsPerMinute;
        int currentWindowCount;
        int64_t windowStartTimestamp;

        bool isAllowed(const std::string& clientIp);
        void recordRequest(const std::string& clientIp);
        void resetWindow();
    };

    class LoadBalancer {
    public:
        std::vector<std::string> serviceInstances;
        int currentIndex;

        std::string getNextInstance(const std::string& serviceName);
        void registerInstance(const std::string& serviceName, const std::string& instanceUrl);
        void deregisterInstance(const std::string& serviceName, const std::string& instanceUrl);
        bool healthCheck(const std::string& instanceUrl);
    };

    class AuthMiddleware {
    public:
        std::string authServiceUrl;

        bool validateToken(const std::string& token);
        std::string extractUserId(const std::string& token);
        GatewayResponse rejectUnauthorized();
    };

    class GatewayRouter {
    private:
        RateLimiter* rateLimiter;
        LoadBalancer* loadBalancer;
        AuthMiddleware* authMiddleware;
        std::vector<std::string> routeTable;

    public:
        GatewayResponse routeRequest(const IncomingRequest& request);
        std::string resolveServiceEndpoint(const std::string& path);
        GatewayResponse forwardToService(const std::string& serviceUrl, const IncomingRequest& request);
        void registerRoute(const std::string& pathPattern, const std::string& serviceName);
    };

} // namespace APIGateway

// ============================================================================
// Microservice 2: Authentication Service
// ============================================================================
namespace AuthService {

    class GoogleOAuthConfig {
    public:
        std::string clientId;
        std::string clientSecret;
        std::string redirectUri;
        std::string tokenEndpoint;
        std::string userInfoEndpoint;
        std::vector<std::string> scopes;
    };

    class GoogleUserInfo {
    public:
        std::string googleId;
        std::string name;
        std::string email;
        std::string profilePictureUrl;
    };

    class UserCredentials {
    public:
        std::string userId;
        std::string googleId;
        std::string email;
        std::string name;
        std::string profilePictureUrl;
        int64_t accountCreationTimestamp;
        int64_t lastLoginTimestamp;

        void updateLastLogin();
    };

    class UserSession {
    public:
        std::string sessionId;
        std::string userId;
        std::string accessToken;
        std::string refreshToken;
        int64_t createdAt;
        int64_t expiresAt;

        bool isExpired() const;
        void refresh(const std::string& newAccessToken, int64_t newExpiry);
    };

    class AuthSessionStore {
    public:
        void saveSession(const UserSession& session);
        UserSession* findSessionById(const std::string& sessionId);
        void deleteSession(const std::string& sessionId);
        void deleteExpiredSessions();
    };

    class UserCredentialRepository {
    public:
        void saveCredentials(const UserCredentials& credentials);
        UserCredentials* findByGoogleId(const std::string& googleId);
        UserCredentials* findByUserId(const std::string& userId);
        UserCredentials* findByEmail(const std::string& email);
        void updateCredentials(const UserCredentials& credentials);
    };

    class GoogleOAuthHandler {
    private:
        GoogleOAuthConfig* config;

    public:
        std::string buildAuthorizationUrl();
        std::string exchangeCodeForToken(const std::string& authorizationCode);
        GoogleUserInfo fetchUserInfo(const std::string& accessToken);
    };

    class AuthenticationController {
    private:
        GoogleOAuthHandler* oauthHandler;
        UserCredentialRepository* credentialRepository;
        AuthSessionStore* sessionStore;

    public:
        std::string initiateGoogleLogin();
        UserSession handleOAuthCallback(const std::string& authorizationCode);
        bool validateSession(const std::string& sessionToken);
        std::string getUserIdFromToken(const std::string& sessionToken);
        void logout(const std::string& sessionToken);
        UserCredentials registerOrUpdateUser(const GoogleUserInfo& userInfo);
    };

} // namespace AuthService

// ============================================================================
// Microservice 3: User Profile Service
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

    class ProfileStatistics {
    public:
        std::string userId;
        int totalChartsCreated;
        int totalQuotasPurchased;
        int64_t lastChartCreationDate;
    };

    class UserProfileRepository {
    public:
        void saveProfile(const UserProfileData& profile);
        UserProfileData* findByUserId(const std::string& userId);
        void updateProfile(const UserProfileData& profile);
        void deleteProfile(const std::string& userId);
        void updateQuota(const std::string& userId, int newQuota);
        void updateLastLogin(const std::string& userId, int64_t timestamp);
    };

    class ProfileController {
    private:
        UserProfileRepository* profileRepository;

    public:
        UserProfileData getProfile(const std::string& userId);
        void createProfile(const std::string& userId, const std::string& name,
                           const std::string& email, const std::string& pictureUrl);
        void updateProfileFromAuth(const std::string& userId, const std::string& name,
                                   const std::string& email, const std::string& pictureUrl);
        int getRemainingQuota(const std::string& userId);
        void setQuota(const std::string& userId, int quota);
        ProfileStatistics getStatistics(const std::string& userId);
    };

} // namespace UserProfileService

// ============================================================================
// Microservice 4: Quota Service
// ============================================================================
namespace QuotaService {

    class QuotaAccount {
    public:
        std::string userId;
        int totalQuota;
        int usedQuota;
        int remainingQuota;

        bool hasAvailableQuota() const;
        void decrementQuota();
        void incrementQuota(int amount);
    };

    class QuotaPackage {
    public:
        std::string packageId;
        std::string packageName;
        int quotaAmount;
        double priceUSD;
        std::string description;
        bool isActive;
    };

    class QuotaTransactionLog {
    public:
        std::string transactionId;
        std::string userId;
        std::string type; // "PURCHASE", "CONSUMPTION", "REFUND"
        int quotaChange;
        int quotaBefore;
        int quotaAfter;
        int64_t timestamp;
        std::string referenceId;
    };

    class QuotaAccountRepository {
    public:
        void saveAccount(const QuotaAccount& account);
        QuotaAccount* findByUserId(const std::string& userId);
        void updateAccount(const QuotaAccount& account);
    };

    class QuotaPackageRepository {
    public:
        std::vector<QuotaPackage> getAllActivePackages();
        QuotaPackage* findByPackageId(const std::string& packageId);
        void savePackage(const QuotaPackage& package);
    };

    class QuotaTransactionRepository {
    public:
        void saveTransaction(const QuotaTransactionLog& log);
        std::vector<QuotaTransactionLog> findByUserId(const std::string& userId);
        QuotaTransactionLog* findByTransactionId(const std::string& transactionId);
    };

    class QuotaController {
    private:
        QuotaAccountRepository* accountRepository;
        QuotaPackageRepository* packageRepository;
        QuotaTransactionRepository* transactionRepository;

    public:
        int getRemainingQuota(const std::string& userId);
        bool consumeQuota(const std::string& userId);
        void addQuota(const std::string& userId, int amount, const std::string& paymentRefId);
        void refundQuota(const std::string& userId, int amount, const std::string& reason);
        std::vector<QuotaPackage> getAvailablePackages();
        QuotaPackage getPackageDetails(const std::string& packageId);
        void initializeAccount(const std::string& userId, int initialQuota);
        std::vector<QuotaTransactionLog> getTransactionHistory(const std::string& userId);
    };

} // namespace QuotaService

// ============================================================================
// Microservice 5: Template Service
// ============================================================================
namespace TemplateService {

    enum class ChartType {
        BASIC_LINE,
        LINE_WITH_ANNOTATIONS,
        BASIC_COLUMN
    };

    class ColumnDefinition {
    public:
        std::string columnName;
        std::string dataType; // "string", "numeric", "date"
        bool isMandatory;
        std::string description;
        std::string sampleValue;
    };

    class ChartTemplate {
    public:
        std::string templateId;
        ChartType chartType;
        std::string chartTypeName;
        std::string description;
        std::vector<ColumnDefinition> columns;
        std::vector<std::string> formattingParameters;
        std::string sampleDataCSV;
    };

    class TemplateRepository {
    public:
        std::vector<ChartTemplate> getAllTemplates();
        ChartTemplate* findByChartType(ChartType type);
        ChartTemplate* findByTemplateId(const std::string& templateId);
    };

    class CSVTemplateGenerator {
    public:
        std::string generateCSVContent(const ChartTemplate& tmpl);
        std::string generateHeaderRow(const std::vector<ColumnDefinition>& columns);
        std::string generateSampleRows(const ChartTemplate& tmpl);
        std::string generateGuidelinesSection(const ChartTemplate& tmpl);
    };

    class TemplateController {
    private:
        TemplateRepository* templateRepository;
        CSVTemplateGenerator* csvGenerator;

    public:
        std::vector<ChartTemplate> getAvailableChartTypes();
        std::string downloadTemplate(ChartType chartType);
        ChartTemplate getTemplateDetails(ChartType chartType);
        std::vector<ColumnDefinition> getColumnDefinitions(ChartType chartType);
    };

} // namespace TemplateService

// ============================================================================
// Microservice 6: Chart Service
// ============================================================================
namespace ChartService {

    enum class ExportFormat {
        PDF,
        PNG,
        SVG,
        HTML
    };

    class CSVData {
    public:
        std::vector<std::string> headers;
        std::vector<std::vector<std::string>> rows;
        int rowCount;
        int columnCount;
    };

    class CSVValidationResult {
    public:
        bool isValid;
        std::vector<std::string> errors;
        std::vector<std::string> warnings;
        std::string matchedChartType;
    };

    class CSVParser {
    public:
        CSVData parse(const std::string& csvContent);
        CSVValidationResult validate(const CSVData& data, const std::string& expectedChartType,
                                     const std::vector<std::string>& expectedHeaders,
                                     const std::vector<std::string>& mandatoryColumns,
                                     const std::vector<std::string>& columnDataTypes);
        bool validateHeaders(const std::vector<std::string>& actual, const std::vector<std::string>& expected);
        bool validateDataTypes(const std::vector<std::vector<std::string>>& rows,
                               const std::vector<std::string>& dataTypes);
        bool validateMandatoryFields(const std::vector<std::vector<std::string>>& rows,
                                     const std::vector<std::string>& mandatoryColumns,
                                     const std::vector<std::string>& headers);
    };

    class HighchartsConfig {
    public:
        std::string chartType;
        std::string title;
        std::string subtitle;
        std::string xAxisTitle;
        std::string yAxisTitle;
        std::string seriesDataJson;
        std::string annotationsJson;
        std::string additionalOptionsJson;

        std::string toJson() const;
    };

    class ChartRenderer {
    public:
        std::string renderToJson(const HighchartsConfig& config);
        std::string renderPreview(const HighchartsConfig& config);
        std::vector<uint8_t> exportToPDF(const std::string& chartJson);
        std::vector<uint8_t> exportToPNG(const std::string& chartJson);
        std::string exportToSVG(const std::string& chartJson);
        std::string exportToHTML(const std::string& chartJson);
    };

    class ChartFile {
    public:
        std::string fileId;
        std::string chartId;
        ExportFormat format;
        std::string filePath;
        int64_t fileSizeBytes;
        int64_t createdAt;
    };

    class ChartRecord {
    public:
        std::string chartId;
        std::string userId;
        std::string chartType;
        std::string title;
        std::string highchartsJson;
        std::string previewThumbnailPath;
        std::vector<ChartFile> exportedFiles;
        int64_t creationTimestamp;
    };

    class ChartFileStorage {
    public:
        std::string saveFile(const std::string& chartId, ExportFormat format, const std::vector<uint8_t>& data);
        std::string saveFile(const std::string& chartId, ExportFormat format, const std::string& content);
        std::vector<uint8_t> loadFile(const std::string& filePath);
        void deleteFiles(const std::string& chartId);
        std::string generateFilePath(const std::string& chartId, ExportFormat format);
    };

    class ChartRecordRepository {
    public:
        void saveChart(const ChartRecord& chart);
        ChartRecord* findByChartId(const std::string& chartId);
        std::vector<ChartRecord> findByUserId(const std::string& userId);
        void deleteChart(const std::string& chartId);
        void updateChart(const ChartRecord& chart);
    };

    class ChartConfigBuilder {
    public:
        HighchartsConfig buildFromCSV(const CSVData& data, const std::string& chartType);
        HighchartsConfig buildBasicLineConfig(const CSVData& data);
        HighchartsConfig buildLineWithAnnotationsConfig(const CSVData& data);
        HighchartsConfig buildBasicColumnConfig(const CSVData& data);
    };

    class ChartController {
    private:
        CSVParser* csvParser;
        ChartRenderer* chartRenderer;
        ChartConfigBuilder* configBuilder;
        ChartRecordRepository* chartRepository;
        ChartFileStorage* fileStorage;

    public:
        CSVValidationResult validateCSV(const std::string& csvContent, const std::string& chartType);
        std::string generatePreview(const std::string& csvContent, const std::string& chartType);
        ChartRecord createChart(const std::string& userId, const std::string& csvContent,
                                const std::string& chartType);
        std::vector<ChartRecord> getUserCharts(const std::string& userId);
        ChartRecord getChartDetails(const std::string& chartId);
        std::vector<uint8_t> downloadChart(const std::string& chartId, ExportFormat format);
        void deleteChart(const std::string& userId, const std::string& chartId);
    };

} // namespace ChartService

// ============================================================================
// Microservice 7: Payment Service
// ============================================================================
namespace PaymentService {

    enum class PaymentStatus {
        PENDING,
        COMPLETED,
        FAILED,
        CANCELLED,
        REFUNDED
    };

    class PaymentRequest {
    public:
        std::string userId;
        std::string packageId;
        double amount;
        std::string currency;
        int quotaAmount;
        std::string returnUrl;
        std::string cancelUrl;
    };

    class PaymentGatewayConfig {
    public:
        std::string gatewayName; // "Stripe", "PayPal"
        std::string apiKey;
        std::string secretKey;
        std::string webhookSecret;
        std::string baseUrl;
    };

    class PaymentTransaction {
    public:
        std::string transactionId;
        std::string userId;
        std::string packageId;
        double amount;
        std::string currency;
        int quotaAmount;
        PaymentStatus status;
        std::string gatewayTransactionId;
        std::string gatewayName;
        int64_t createdAt;
        int64_t updatedAt;
        std::string receiptUrl;
    };

    class PaymentTransactionRepository {
    public:
        void saveTransaction(const PaymentTransaction& transaction);
        PaymentTransaction* findByTransactionId(const std::string& transactionId);
        PaymentTransaction* findByGatewayTransactionId(const std::string& gatewayTxId);
        std::vector<PaymentTransaction> findByUserId(const std::string& userId);
        void updateTransaction(const PaymentTransaction& transaction);
    };

    class PaymentGatewayClient {
    private:
        PaymentGatewayConfig* config;

    public:
        std::string createCheckoutSession(const PaymentRequest& request);
        PaymentStatus verifyPayment(const std::string& gatewayTransactionId);
        bool processRefund(const std::string& gatewayTransactionId, double amount);
        bool validateWebhookSignature(const std::string& payload, const std::string& signature);
    };

    class PaymentController {
    private:
        PaymentGatewayClient* gatewayClient;
        PaymentTransactionRepository* transactionRepository;

    public:
        std::string initiatePayment(const PaymentRequest& request);
        PaymentTransaction handlePaymentCallback(const std::string& gatewayTransactionId);
        void handleWebhook(const std::string& payload, const std::string& signature);
        PaymentTransaction getTransactionDetails(const std::string& transactionId);
        std::vector<PaymentTransaction> getUserTransactions(const std::string& userId);
        bool processRefund(const std::string& transactionId);
    };

} // namespace PaymentService

// ============================================================================
// Microservice 8: Notification Service
// ============================================================================
namespace NotificationService {

    enum class NotificationType {
        PAYMENT_CONFIRMATION,
        PAYMENT_FAILURE,
        QUOTA_LOW_WARNING,
        WELCOME_EMAIL
    };

    class EmailRecipient {
    public:
        std::string userId;
        std::string email;
        std::string name;
    };

    class EmailNotification {
    public:
        std::string notificationId;
        NotificationType type;
        EmailRecipient recipient;
        std::string subject;
        std::string bodyHtml;
        std::string bodyText;
        bool isSent;
        int64_t createdAt;
        int64_t sentAt;
    };

    class EmailTemplateRenderer {
    public:
        std::string renderPaymentConfirmation(const std::string& userName, double amount,
                                               int quotaAdded, const std::string& transactionId);
        std::string renderPaymentFailure(const std::string& userName, const std::string& reason);
        std::string renderQuotaLowWarning(const std::string& userName, int remainingQuota);
        std::string renderWelcomeEmail(const std::string& userName);
    };

    class EmailSender {
    public:
        std::string smtpHost;
        int smtpPort;
        std::string senderEmail;
        std::string senderName;

        bool sendEmail(const EmailNotification& notification);
        bool verifyConnection();
    };

    class NotificationRepository {
    public:
        void saveNotification(const EmailNotification& notification);
        EmailNotification* findById(const std::string& notificationId);
        std::vector<EmailNotification> findByUserId(const std::string& userId);
        void updateNotification(const EmailNotification& notification);
    };

    class NotificationController {
    private:
        EmailSender* emailSender;
        EmailTemplateRenderer* templateRenderer;
        NotificationRepository* notificationRepository;

    public:
        void sendPaymentConfirmation(const EmailRecipient& recipient, double amount,
                                     int quotaAdded, const std::string& transactionId);
        void sendPaymentFailureNotice(const EmailRecipient& recipient, const std::string& reason);
        void sendQuotaLowWarning(const EmailRecipient& recipient, int remainingQuota);
        void sendWelcomeEmail(const EmailRecipient& recipient);
        std::vector<EmailNotification> getNotificationHistory(const std::string& userId);
    };

} // namespace NotificationService

#endif // MYCHARTS_MICROSERVICES_H