#ifndef MYCHARTS_MICROSERVICES_H
#define MYCHARTS_MICROSERVICES_H

#include <string>
#include <vector>
#include <cstdint>

// Forward declarations for cross-namespace dependencies
namespace AuthService { class UserCredentials; }
namespace AuthService { class AuthToken; }
namespace UserProfileService { class UserProfile; }
namespace QuotaService { class QuotaAccount; }
namespace ChartService { class ChartMetadata; }
namespace TemplateService { class ChartTemplate; }
namespace PaymentService { class PaymentTransaction; }
namespace StorageService { class StoredFile; }
namespace NotificationService { class EmailNotification; }
namespace APIGateway { class GatewayRequest; }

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

    class GatewayRequest {
    public:
        std::string requestId;
        std::string path;
        HttpMethod method;
        std::string authorizationHeader;
        std::string body;
        std::string queryParams;
        std::string sourceIp;
        uint64_t timestamp;
    };

    class GatewayResponse {
    public:
        std::string requestId;
        int statusCode;
        std::string body;
        std::string contentType;
        std::string headers;
    };

    class RouteDefinition {
    public:
        std::string pattern;
        HttpMethod method;
        std::string targetService;
        std::string targetEndpoint;
        bool requiresAuth;
    };

    class RateLimiter {
    public:
        int maxRequestsPerMinute;
        int currentWindowCount;
        uint64_t windowStartTime;

        bool isAllowed(const std::string& clientId);
        void recordRequest(const std::string& clientId);
        void resetWindow();
    };

    class LoadBalancer {
    public:
        std::vector<std::string> serviceInstances;
        std::string algorithm; // round-robin, least-connections

        std::string selectInstance(const std::string& serviceName);
        void registerInstance(const std::string& serviceName, const std::string& instanceUrl);
        void deregisterInstance(const std::string& serviceName, const std::string& instanceUrl);
        bool healthCheck(const std::string& instanceUrl);
    };

    class APIGatewayController {
    public:
        std::vector<RouteDefinition> routes;
        RateLimiter* rateLimiter;
        LoadBalancer* loadBalancer;

        GatewayResponse handleRequest(const GatewayRequest& request);
        bool authenticateRequest(const GatewayRequest& request);
        RouteDefinition resolveRoute(const std::string& path, HttpMethod method);
        GatewayResponse forwardToService(const RouteDefinition& route, const GatewayRequest& request);
        void registerRoute(const RouteDefinition& route);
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
        std::string authorizationEndpoint;
        std::string tokenEndpoint;
        std::string userInfoEndpoint;
        std::vector<std::string> scopes;
    };

    class UserCredentials {
    public:
        std::string userId;
        std::string googleId;
        std::string email;
        std::string name;
        std::string profilePictureUrl;
    };

    class AuthToken {
    public:
        std::string tokenId;
        std::string userId;
        std::string accessToken;
        std::string refreshToken;
        uint64_t issuedAt;
        uint64_t expiresAt;

        bool isExpired() const;
    };

    class AuthSession {
    public:
        std::string sessionId;
        std::string userId;
        uint64_t createdAt;
        uint64_t lastActivityAt;
        bool isActive;

        bool isValid() const;
        void invalidate();
    };

    class GoogleOAuthProvider {
    public:
        GoogleOAuthConfig* config;

        std::string generateAuthorizationUrl(const std::string& state);
        AuthToken exchangeCodeForToken(const std::string& authorizationCode);
        UserCredentials fetchUserInfo(const std::string& accessToken);
        AuthToken refreshAccessToken(const std::string& refreshToken);
        bool revokeToken(const std::string& token);
    };

    class AuthenticationController {
    public:
        GoogleOAuthProvider* oauthProvider;

        std::string initiateLogin();
        AuthSession handleOAuthCallback(const std::string& code, const std::string& state);
        bool validateToken(const std::string& token);
        AuthSession getSession(const std::string& sessionId);
        bool logout(const std::string& sessionId);
        UserCredentials getUserFromToken(const std::string& token);
    };

    class AuthTokenRepository {
    public:
        AuthToken findByTokenId(const std::string& tokenId);
        AuthToken findByUserId(const std::string& userId);
        void save(const AuthToken& token);
        void deleteByTokenId(const std::string& tokenId);
        void deleteExpiredTokens();
    };

    class AuthSessionRepository {
    public:
        AuthSession findBySessionId(const std::string& sessionId);
        std::vector<AuthSession> findByUserId(const std::string& userId);
        void save(const AuthSession& session);
        void deleteBySessionId(const std::string& sessionId);
        void deleteInactiveSessions(uint64_t olderThan);
    };

} // namespace AuthService

// ============================================================================
// Microservice 3: User Profile Service
// ============================================================================
namespace UserProfileService {

    class UserProfile {
    public:
        std::string userId;
        std::string name;
        std::string email;
        std::string profilePictureUrl;
        int remainingQuota;
        uint64_t accountCreationTimestamp;
        uint64_t lastLoginTimestamp;
    };

    class UserProfileDTO {
    public:
        std::string name;
        std::string email;
        std::string profilePictureUrl;
        int remainingQuota;
        std::string accountCreationDate;
        std::string lastLoginDate;
    };

    class UserProfileRepository {
    public:
        UserProfile findByUserId(const std::string& userId);
        UserProfile findByEmail(const std::string& email);
        void save(const UserProfile& profile);
        void update(const UserProfile& profile);
        void deleteByUserId(const std::string& userId);
        bool existsByUserId(const std::string& userId);
    };

    class UserProfileService {
    public:
        UserProfileRepository* profileRepository;

        UserProfile getProfile(const std::string& userId);
        UserProfile createProfile(const std::string& userId, const std::string& name,
                                  const std::string& email, const std::string& pictureUrl);
        void updateLastLogin(const std::string& userId, uint64_t timestamp);
        void updateQuota(const std::string& userId, int newQuota);
        UserProfileDTO getProfileDTO(const std::string& userId);
        bool profileExists(const std::string& userId);
    };

    class UserProfileController {
    public:
        UserProfileService* profileService;

        UserProfileDTO viewProfile(const std::string& userId);
        void onUserAuthenticated(const std::string& userId, const std::string& name,
                                 const std::string& email, const std::string& pictureUrl);
    };

} // namespace UserProfileService

// ============================================================================
// Microservice 4: Template Service
// ============================================================================
namespace TemplateService {

    enum class ChartTypeEnum {
        BASIC_LINE,
        LINE_WITH_ANNOTATIONS,
        BASIC_COLUMN
    };

    class ColumnDefinition {
    public:
        std::string headerName;
        std::string dataType; // numeric, string, date
        bool isMandatory;
        std::string description;
        std::string sampleValue;
    };

    class FormattingParameter {
    public:
        std::string parameterName;
        std::string defaultValue;
        std::string description;
        std::string validValues;
    };

    class ChartTemplate {
    public:
        std::string templateId;
        ChartTypeEnum chartType;
        std::string chartTypeName;
        std::string description;
        std::vector<ColumnDefinition> columns;
        std::vector<FormattingParameter> formattingParams;
        std::vector<std::string> sampleDataRows;
    };

    class CSVTemplateGenerator {
    public:
        std::string generateCSVContent(const ChartTemplate& templateDef);
        std::string generateHeaders(const std::vector<ColumnDefinition>& columns);
        std::string generateSampleRows(const ChartTemplate& templateDef);
        std::string generateFormattingSection(const std::vector<FormattingParameter>& params);
    };

    class TemplateRepository {
    public:
        ChartTemplate findByChartType(ChartTypeEnum chartType);
        std::vector<ChartTemplate> findAll();
        void save(const ChartTemplate& tmpl);
        bool existsByChartType(ChartTypeEnum chartType);
    };

    class TemplateServiceController {
    public:
        TemplateRepository* templateRepository;
        CSVTemplateGenerator* csvGenerator;

        std::vector<ChartTemplate> listAvailableChartTypes();
        std::string downloadTemplate(ChartTypeEnum chartType);
        ChartTemplate getTemplateDefinition(ChartTypeEnum chartType);
        bool isChartTypeSupported(ChartTypeEnum chartType);
    };

} // namespace TemplateService

// ============================================================================
// Microservice 5: Chart Service
// ============================================================================
namespace ChartService {

    enum class ChartExportFormat {
        PDF,
        PNG,
        SVG,
        HTML
    };

    class CSVData {
    public:
        std::vector<std::string> headers;
        std::vector<std::vector<std::string>> rows;
        std::string rawContent;
    };

    class CSVValidationResult {
    public:
        bool isValid;
        std::vector<std::string> errors;
        std::vector<std::string> warnings;
    };

    class CSVParser {
    public:
        CSVData parse(const std::string& csvContent);
        CSVValidationResult validate(const CSVData& data, const std::string& chartType);
        bool validateHeaders(const std::vector<std::string>& headers, const std::string& chartType);
        bool validateDataTypes(const std::vector<std::vector<std::string>>& rows, const std::string& chartType);
        bool validateMandatoryFields(const std::vector<std::vector<std::string>>& rows, const std::string& chartType);
    };

    class HighchartsConfig {
    public:
        std::string chartType;
        std::string title;
        std::string subtitle;
        std::string xAxisLabel;
        std::string yAxisLabel;
        std::string seriesData; // JSON string
        std::string additionalOptions; // JSON string

        std::string toJSON() const;
    };

    class ChartMetadata {
    public:
        std::string chartId;
        std::string userId;
        std::string chartType;
        std::string title;
        uint64_t creationDate;
        std::string highchartsJsonObject;
        std::string previewThumbnailPath;
        std::vector<std::string> availableFormats;
    };

    class ChartRenderer {
    public:
        HighchartsConfig buildConfig(const CSVData& data, const std::string& chartType);
        std::string renderPreview(const HighchartsConfig& config);
        std::string exportChart(const HighchartsConfig& config, ChartExportFormat format);
        std::string generateThumbnail(const HighchartsConfig& config);
    };

    class ChartMetadataRepository {
    public:
        ChartMetadata findByChartId(const std::string& chartId);
        std::vector<ChartMetadata> findByUserId(const std::string& userId);
        void save(const ChartMetadata& metadata);
        void deleteByChartId(const std::string& chartId);
        bool existsByChartId(const std::string& chartId);
        int countByUserId(const std::string& userId);
    };

    class ChartGenerationService {
    public:
        CSVParser* csvParser;
        ChartRenderer* chartRenderer;
        ChartMetadataRepository* metadataRepository;

        CSVValidationResult validateCSV(const std::string& csvContent, const std::string& chartType);
        std::string generatePreview(const std::string& csvContent, const std::string& chartType);
        ChartMetadata generateAndSaveChart(const std::string& userId, const std::string& csvContent,
                                           const std::string& chartType);
        std::vector<ChartMetadata> getUserCharts(const std::string& userId);
        ChartMetadata getChartDetails(const std::string& chartId);
        void deleteChart(const std::string& chartId, const std::string& userId);
        std::string downloadChart(const std::string& chartId, ChartExportFormat format);
    };

    class ChartController {
    public:
        ChartGenerationService* chartService;

        CSVValidationResult uploadAndValidate(const std::string& userId, const std::string& csvContent,
                                              const std::string& chartType);
        std::string previewChart(const std::string& userId, const std::string& csvContent,
                                 const std::string& chartType);
        ChartMetadata confirmAndGenerate(const std::string& userId, const std::string& csvContent,
                                         const std::string& chartType);
        std::vector<ChartMetadata> listUserCharts(const std::string& userId);
        std::string downloadChartFile(const std::string& userId, const std::string& chartId,
                                      ChartExportFormat format);
        void deleteUserChart(const std::string& userId, const std::string& chartId);
    };

} // namespace ChartService

// ============================================================================
// Microservice 6: Quota Service
// ============================================================================
namespace QuotaService {

    class QuotaAccount {
    public:
        std::string userId;
        int totalQuota;
        int usedQuota;
        int remainingQuota;
        uint64_t lastUpdated;
    };

    class QuotaPackage {
    public:
        std::string packageId;
        std::string packageName;
        int numberOfCharts;
        double priceInUSD;
        std::string description;
        bool isActive;
    };

    class QuotaTransactionRecord {
    public:
        std::string transactionId;
        std::string userId;
        std::string packageId;
        int quotaChange;
        std::string reason; // purchase, usage, refund
        uint64_t timestamp;
    };

    class QuotaAccountRepository {
    public:
        QuotaAccount findByUserId(const std::string& userId);
        void save(const QuotaAccount& account);
        void update(const QuotaAccount& account);
        bool existsByUserId(const std::string& userId);
    };

    class QuotaPackageRepository {
    public:
        QuotaPackage findByPackageId(const std::string& packageId);
        std::vector<QuotaPackage> findAllActive();
        void save(const QuotaPackage& package);
        void update(const QuotaPackage& package);
    };

    class QuotaTransactionRepository {
    public:
        std::vector<QuotaTransactionRecord> findByUserId(const std::string& userId);
        void save(const QuotaTransactionRecord& record);
        QuotaTransactionRecord findByTransactionId(const std::string& transactionId);
    };

    class QuotaManagementService {
    public:
        QuotaAccountRepository* accountRepository;
        QuotaPackageRepository* packageRepository;
        QuotaTransactionRepository* transactionRepository;

        QuotaAccount getQuotaAccount(const std::string& userId);
        QuotaAccount createQuotaAccount(const std::string& userId, int initialQuota);
        bool hasAvailableQuota(const std::string& userId);
        bool consumeQuota(const std::string& userId);
        void addQuota(const std::string& userId, int amount, const std::string& reason);
        std::vector<QuotaPackage> getAvailablePackages();
        int getRemainingQuota(const std::string& userId);
        void refundQuota(const std::string& userId, int amount);
    };

    class QuotaController {
    public:
        QuotaManagementService* quotaService;

        QuotaAccount viewQuota(const std::string& userId);
        bool checkQuotaAvailability(const std::string& userId);
        bool useQuota(const std::string& userId);
        std::vector<QuotaPackage> listPackages();
        void addPurchasedQuota(const std::string& userId, const std::string& packageId);
    };

} // namespace QuotaService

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

    class PaymentGatewayConfig {
    public:
        std::string gatewayName; // Stripe, PayPal
        std::string apiKey;
        std::string secretKey;
        std::string webhookSecret;
        std::string callbackUrl;
        bool isSandbox;
    };

    class PaymentRequest {
    public:
        std::string paymentRequestId;
        std::string userId;
        std::string packageId;
        double amount;
        std::string currency;
        std::string description;
        uint64_t createdAt;
    };

    class PaymentTransaction {
    public:
        std::string transactionId;
        std::string paymentRequestId;
        std::string userId;
        std::string packageId;
        double amount;
        std::string currency;
        PaymentStatus status;
        std::string gatewayTransactionId;
        std::string gatewayResponse;
        uint64_t createdAt;
        uint64_t completedAt;
        std::string receiptUrl;
    };

    class PaymentTransactionRepository {
    public:
        PaymentTransaction findByTransactionId(const std::string& transactionId);
        std::vector<PaymentTransaction> findByUserId(const std::string& userId);
        PaymentTransaction findByGatewayTransactionId(const std::string& gatewayTxnId);
        void save(const PaymentTransaction& transaction);
        void update(const PaymentTransaction& transaction);
    };

    class PaymentGatewayAdapter {
    public:
        PaymentGatewayConfig* config;

        std::string createCheckoutSession(const PaymentRequest& request);
        PaymentStatus verifyPayment(const std::string& gatewayTransactionId);
        bool processRefund(const std::string& gatewayTransactionId, double amount);
        bool validateWebhookSignature(const std::string& payload, const std::string& signature);
    };

    class PaymentProcessingService {
    public:
        PaymentGatewayAdapter* gatewayAdapter;
        PaymentTransactionRepository* transactionRepository;

        std::string initiatePayment(const std::string& userId, const std::string& packageId,
                                    double amount, const std::string& currency);
        PaymentTransaction handlePaymentCallback(const std::string& gatewayTransactionId,
                                                  const std::string& status);
        PaymentTransaction handleWebhook(const std::string& payload, const std::string& signature);
        PaymentTransaction getTransaction(const std::string& transactionId);
        std::vector<PaymentTransaction> getUserTransactions(const std::string& userId);
        bool processRefund(const std::string& transactionId);
    };

    class PaymentController {
    public:
        PaymentProcessingService* paymentService;

        std::string initiatePurchase(const std::string& userId, const std::string& packageId);
        PaymentTransaction paymentCallback(const std::string& gatewayTransactionId,
                                            const std::string& status);
        void webhookHandler(const std::string& payload, const std::string& signature);
        std::vector<PaymentTransaction> viewPaymentHistory(const std::string& userId);
    };

} // namespace PaymentService

// ============================================================================
// Microservice 8: Storage Service
// ============================================================================
namespace StorageService {

    enum class FileType {
        PDF,
        PNG,
        SVG,
        HTML,
        CSV,
        THUMBNAIL
    };

    class StoredFile {
    public:
        std::string fileId;
        std::string chartId;
        std::string userId;
        FileType fileType;
        std::string filePath;
        std::string fileName;
        std::string mimeType;
        uint64_t fileSizeBytes;
        uint64_t createdAt;
    };

    class StoredFileRepository {
    public:
        StoredFile findByFileId(const std::string& fileId);
        std::vector<StoredFile> findByChartId(const std::string& chartId);
        StoredFile findByChartIdAndType(const std::string& chartId, FileType type);
        std::vector<StoredFile> findByUserId(const std::string& userId);
        void save(const StoredFile& file);
        void deleteByFileId(const std::string& fileId);
        void deleteByChartId(const std::string& chartId);
    };

    class FileSystemAdapter {
    public:
        std::string basePath;

        std::string saveFile(const std::string& content, const std::string& directory,
                             const std::string& fileName);
        std::string readFile(const std::string& filePath);
        bool deleteFile(const std::string& filePath);
        bool fileExists(const std::string& filePath);
        uint64_t getFileSize(const std::string& filePath);
        std::string generateFilePath(const std::string& userId, const std::string& chartId,
                                     FileType type);
    };

    class FileStorageService {
    public:
        StoredFileRepository* fileRepository;
        FileSystemAdapter* fileSystemAdapter;

        StoredFile storeChartFile(const std::string& userId, const std::string& chartId,
                                  const std::string& content, FileType type);
        std::string retrieveFileContent(const std::string& fileId);
        std::string retrieveChartFile(const std::string& chartId, FileType type);
        void deleteChartFiles(const std::string& chartId);
        std::vector<StoredFile> getChartFiles(const std::string& chartId);
        StoredFile storeThumbnail(const std::string& userId, const std::string& chartId,
                                  const std::string& thumbnailContent);
    };

    class StorageController {
    public:
        FileStorageService* storageService;

        StoredFile uploadFile(const std::string& userId, const std::string& chartId,
                              const std::string& content, FileType type);
        std::string downloadFile(const std::string& userId, const std::string& fileId);
        std::string downloadChartInFormat(const std::string& userId, const std::string& chartId,
                                          FileType format);
        void removeChartFiles(const std::string& userId, const std::string& chartId);
    };

} // namespace StorageService

// ============================================================================
// Microservice 9: Notification Service
// ============================================================================
namespace NotificationService {

    enum class NotificationType {
        PAYMENT_CONFIRMATION,
        QUOTA_LOW_WARNING,
        CHART_GENERATED,
        WELCOME
    };

    class EmailConfig {
    public:
        std::string smtpHost;
        int smtpPort;
        std::string smtpUsername;
        std::string smtpPassword;
        std::string fromAddress;
        std::string fromName;
        bool useTLS;
    };

    class EmailNotification {
    public:
        std::string notificationId;
        std::string userId;
        std::string recipientEmail;
        std::string subject;
        std::string bodyHtml;
        std::string bodyText;
        NotificationType type;
        bool isSent;
        uint64_t createdAt;
        uint64_t sentAt;
    };

    class EmailTemplate {
    public:
        std::string templateId;
        NotificationType type;
        std::string subjectTemplate;
        std::string bodyHtmlTemplate;
        std::string bodyTextTemplate;

        std::string renderSubject(const std::vector<std::pair<std::string, std::string>>& variables);
        std::string renderBodyHtml(const std::vector<std::pair<std::string, std::string>>& variables);
        std::string renderBodyText(const std::vector<std::pair<std::string, std::string>>& variables);
    };

    class EmailNotificationRepository {
    public:
        EmailNotification findByNotificationId(const std::string& notificationId);
        std::vector<EmailNotification> findByUserId(const std::string& userId);
        void save(const EmailNotification& notification);
        void update(const EmailNotification& notification);
        std::vector<EmailNotification> findPendingNotifications();
    };

    class EmailSender {
    public:
        EmailConfig* config;

        bool sendEmail(const std::string& to, const std::string& subject,
                       const std::string& htmlBody, const std::string& textBody);
        bool verifyConnection();
    };

    class NotificationManagementService {
    public:
        EmailSender* emailSender;
        EmailNotificationRepository* notificationRepository;
        std::vector<EmailTemplate> templates;

        void sendPaymentConfirmation(const std::string& userId, const std::string& email,
                                     double amount, const std::string& receiptUrl);
        void sendWelcomeEmail(const std::string& userId, const std::string& email,
                              const std::string& name);
        void sendChartGeneratedNotification(const std::string& userId, const std::string& email,
                                            const std::string& chartTitle);
        void sendQuotaLowWarning(const std::string& userId, const std::string& email,
                                 int remainingQuota);
        void retryFailedNotifications();
    };

    class NotificationController {
    public:
        NotificationManagementService* notificationService;

        void onPaymentCompleted(const std::string& userId, const std::string& email,
                                double amount, const std::string& receiptUrl);
        void onUserRegistered(const std::string& userId, const std::string& email,
                              const std::string& name);
        void onChartGenerated(const std::string& userId, const std::string& email,
                              const std::string& chartTitle);
    };

} // namespace NotificationService

// ============================================================================
// Microservice 10: Frontend Service (React BFF - Backend for Frontend)
// ============================================================================
namespace FrontendService {

    class LandingPageData {
    public:
        std::string serviceDescription;
        std::vector<std::string> features;
        std::vector<std::string> sampleChartUrls;
        std::vector<std::pair<std::string, double>> pricingInfo;
    };

    class DashboardViewModel {
    public:
        std::string userName;
        std::string email;
        std::string profilePictureUrl;
        int remainingQuota;
        int totalQuota;
        std::string accountCreationDate;
        std::string lastLoginDate;
        int totalChartsCreated;
    };

    class ChartHistoryItem {
    public:
        std::string chartId;
        std::string chartType;
        std::string title;
        std::string creationDate;
        std::string thumbnailUrl;
        std::vector<std::string> availableFormats;
    };

    class ChartGeneratorViewModel {
    public:
        std::vector<std::string> supportedChartTypes;
        std::string selectedChartType;
        std::string uploadedFileName;
        std::string validationStatus;
        std::vector<std::string> validationErrors;
        std::string previewHtml;
        bool isPreviewReady;
    };

    class QuotaStoreViewModel {
    public:
        int currentQuota;
        std::vector<std::pair<std::string, double>> packages; // name, price
        std::string selectedPackageId;
        std::string paymentRedirectUrl;
    };

    class FrontendAPIClient {
    public:
        std::string gatewayBaseUrl;
        std::string authToken;

        LandingPageData fetchLandingPageData();
        DashboardViewModel fetchDashboard(const std::string& userId);
        std::vector<ChartHistoryItem> fetchChartHistory(const std::string& userId);
        ChartGeneratorViewModel initChartGenerator();
        std::string downloadTemplate(const std::string& chartType);
        std::string uploadCSVAndValidate(const std::string& csvContent, const std::string& chartType);
        std::string generateChartPreview(const std::string& csvContent, const std::string& chartType);
        std::string confirmChartGeneration(const std::string& csvContent, const std::string& chartType);
        std::string downloadChart(const std::string& chartId, const std::string& format);
        void deleteChart(const std::string& chartId);
        QuotaStoreViewModel fetchQuotaStore(const std::string& userId);
        std::string initiatePurchase(const std::string& packageId);
    };

    class FrontendController {
    public:
        FrontendAPIClient* apiClient;

        LandingPageData getLandingPage();
        DashboardViewModel getDashboard(const std::string& userId);
        std::vector<ChartHistoryItem> getChartHistory(const std::string& userId);
        ChartGeneratorViewModel getChartGenerator();
        QuotaStoreViewModel getQuotaStore(const std::string& userId);
    };

} // namespace FrontendService

#endif // MYCHARTS_MICROSERVICES_H