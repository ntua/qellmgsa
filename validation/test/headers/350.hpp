#ifndef MYCHARTS_MICROSERVICES_H
#define MYCHARTS_MICROSERVICES_H

#include <string>
#include <vector>
#include <cstdint>

// ============================================================================
// Forward declarations for cross-namespace dependencies
// ============================================================================

namespace AuthService {
    class AuthenticatedUser;
    class GoogleOAuthHandler;
}

namespace UserProfileService {
    class UserProfile;
    class ProfileManager;
}

namespace TemplateService {
    class ChartTemplate;
    class TemplateManager;
}

namespace ChartGenerationService {
    class ChartGenerationRequest;
    class ChartRenderer;
    class GeneratedChart;
    class ChartFormatExporter;
    class CSVValidator;
}

namespace ChartStorageService {
    class StoredChart;
    class ChartStorageManager;
    class ChartMetadata;
}

namespace QuotaService {
    class UserQuota;
    class QuotaManager;
    class QuotaPackage;
}

namespace PaymentService {
    class PaymentTransaction;
    class PaymentGatewayHandler;
    class PaymentReceipt;
}

namespace NotificationService {
    class EmailNotifier;
    class NotificationMessage;
}

namespace APIGatewayService {
    class APIRouter;
    class APIRequestContext;
    class RateLimiter;
    class LoadBalancer;
}

// ============================================================================
// Namespace: AuthService
// Handles Google OAuth authentication and session management
// ============================================================================
namespace AuthService {

    class GoogleOAuthCredentials {
    public:
        std::string clientId;
        std::string clientSecret;
        std::string redirectUri;
        std::string authorizationEndpoint;
        std::string tokenEndpoint;

        std::string buildAuthorizationUrl() const;
        std::string exchangeCodeForToken(const std::string& authorizationCode) const;
    };

    class AuthToken {
    public:
        std::string accessToken;
        std::string refreshToken;
        std::string idToken;
        uint64_t expiresAt;

        bool isExpired() const;
        void refresh(const GoogleOAuthCredentials& credentials);
    };

    class GoogleOAuthHandler {
    public:
        GoogleOAuthCredentials credentials;

        AuthToken authenticate(const std::string& authorizationCode);
        AuthenticatedUser* extractUserInfo(const AuthToken& token);
        bool validateToken(const AuthToken& token);
        AuthToken refreshToken(const AuthToken& token);
    };

    class AuthenticatedUser {
    public:
        std::string googleId;
        std::string name;
        std::string email;
        std::string profilePictureUrl;
        AuthToken token;

        std::string getUserId() const;
        bool isAuthenticated() const;
    };

    class SessionManager {
    public:
        std::string createSession(const AuthenticatedUser& user);
        AuthenticatedUser* getSession(const std::string& sessionId);
        void invalidateSession(const std::string& sessionId);
        bool isSessionValid(const std::string& sessionId) const;
    };

    class AuthServiceController {
    private:
        GoogleOAuthHandler* oauthHandler;
        SessionManager* sessionManager;

    public:
        AuthenticatedUser* login(const std::string& authorizationCode);
        void logout(const std::string& sessionId);
        AuthenticatedUser* validateSession(const std::string& sessionId);
    };

} // namespace AuthService

// ============================================================================
// Namespace: UserProfileService
// Manages user profiles, account data, and profile retrieval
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

        void updateLastLogin(uint64_t timestamp);
        void setQuota(int quota);
        int getQuota() const;
    };

    class ProfileRepository {
    public:
        UserProfile* findByUserId(const std::string& userId);
        UserProfile* findByEmail(const std::string& email);
        void save(const UserProfile& profile);
        void update(const UserProfile& profile);
        void deleteProfile(const std::string& userId);
    };

    class ProfileManager {
    public:
        ProfileRepository* repository;

        UserProfile* getProfile(const std::string& userId);
        UserProfile* createProfile(const std::string& userId, const std::string& name,
                                   const std::string& email, const std::string& pictureUrl);
        void updateProfile(const UserProfile& profile);
        void updateQuota(const std::string& userId, int newQuota);
        void recordLogin(const std::string& userId, uint64_t timestamp);
    };

    class ProfileServiceController {
    private:
        ProfileManager* profileManager;

    public:
        UserProfile* viewProfile(const std::string& userId);
        void onUserAuthenticated(const std::string& userId, const std::string& name,
                                 const std::string& email, const std::string& pictureUrl);
    };

} // namespace UserProfileService

// ============================================================================
// Namespace: TemplateService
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
        SupportedChartType chartType;
        std::string templateName;
        std::vector<std::string> columnHeaders;
        std::vector<std::string> sampleDataRows;
        std::string formattingParameters;

        std::string getCSVContent() const;
    };

    class TemplateRepository {
    public:
        ChartTemplate* findByChartType(SupportedChartType type);
        std::vector<ChartTemplate*> findAll();
        void save(const ChartTemplate& tmpl);
    };

    class TemplateManager {
    public:
        TemplateRepository* repository;

        ChartTemplate* getTemplate(SupportedChartType chartType);
        std::vector<SupportedChartType> getAvailableChartTypes();
        std::string generateCSVTemplate(SupportedChartType chartType);
        bool isChartTypeAvailable(SupportedChartType chartType) const;
    };

    class TemplateServiceController {
    private:
        TemplateManager* templateManager;

    public:
        std::vector<SupportedChartType> listChartTypes();
        std::string downloadTemplate(SupportedChartType chartType);
    };

} // namespace TemplateService

// ============================================================================
// Namespace: ChartGenerationService
// Handles CSV validation, chart rendering via Highcharts, and format export
// ============================================================================
namespace ChartGenerationService {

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

        int getRowCount() const;
        int getColumnCount() const;
    };

    class CSVParser {
    public:
        CSVData parse(const std::string& csvContent);
        CSVData parseFromFile(const std::string& filePath);
    };

    class ValidationError {
    public:
        std::string field;
        std::string errorMessage;
        int rowIndex;
        int columnIndex;
    };

    class CSVValidator {
    public:
        std::vector<ValidationError> validate(const CSVData& data,
                                               TemplateService::SupportedChartType chartType);
        bool validateHeaders(const CSVData& data,
                             TemplateService::SupportedChartType chartType);
        bool validateDataTypes(const CSVData& data);
        bool validateMandatoryFields(const CSVData& data);
    };

    class HighchartsConfiguration {
    public:
        std::string chartType;
        std::string title;
        std::string subtitle;
        std::string xAxisLabel;
        std::string yAxisLabel;
        std::string seriesDataJson;
        std::string annotationsJson;
        std::string fullOptionsJson;

        std::string toJson() const;
    };

    class ChartRenderer {
    public:
        HighchartsConfiguration buildConfiguration(const CSVData& data,
                                                    TemplateService::SupportedChartType chartType);
        std::string renderPreview(const HighchartsConfiguration& config);
        std::string renderToFormat(const HighchartsConfiguration& config, ChartExportFormat format);
    };

    class ChartFormatExporter {
    public:
        std::string exportToPDF(const HighchartsConfiguration& config);
        std::string exportToPNG(const HighchartsConfiguration& config);
        std::string exportToSVG(const HighchartsConfiguration& config);
        std::string exportToHTML(const HighchartsConfiguration& config);
        std::vector<std::string> exportAllFormats(const HighchartsConfiguration& config);
    };

    class ChartGenerationRequest {
    public:
        std::string userId;
        std::string csvContent;
        TemplateService::SupportedChartType chartType;
        uint64_t requestTimestamp;
    };

    class ChartGenerationResult {
    public:
        std::string chartId;
        bool success;
        std::vector<ValidationError> errors;
        std::string previewHtml;
        HighchartsConfiguration configuration;
    };

    class GeneratedChart {
    public:
        std::string chartId;
        std::string userId;
        TemplateService::SupportedChartType chartType;
        HighchartsConfiguration configuration;
        std::string pdfFilePath;
        std::string pngFilePath;
        std::string svgFilePath;
        std::string htmlFilePath;
        uint64_t creationTimestamp;
    };

    class ChartGenerationServiceController {
    private:
        CSVParser* csvParser;
        CSVValidator* csvValidator;
        ChartRenderer* chartRenderer;
        ChartFormatExporter* formatExporter;

    public:
        ChartGenerationResult validateAndPreview(const ChartGenerationRequest& request);
        GeneratedChart* confirmAndGenerate(const std::string& userId,
                                           const HighchartsConfiguration& config,
                                           TemplateService::SupportedChartType chartType);
    };

} // namespace ChartGenerationService

// ============================================================================
// Namespace: ChartStorageService
// Persists generated charts and provides retrieval/deletion
// ============================================================================
namespace ChartStorageService {

    class ChartMetadata {
    public:
        std::string chartId;
        std::string userId;
        std::string chartType;
        uint64_t creationDate;
        std::string highchartsJsonObject;
        std::string previewThumbnailPath;
    };

    class ChartFileStorage {
    public:
        std::string storeFile(const std::string& chartId, const std::string& format,
                              const std::string& fileContent);
        std::string retrieveFile(const std::string& chartId, const std::string& format);
        void deleteFiles(const std::string& chartId);
        bool fileExists(const std::string& chartId, const std::string& format) const;
    };

    class ChartMetadataRepository {
    public:
        ChartMetadata* findById(const std::string& chartId);
        std::vector<ChartMetadata*> findByUserId(const std::string& userId);
        void save(const ChartMetadata& metadata);
        void deleteById(const std::string& chartId);
        int countByUserId(const std::string& userId);
    };

    class StoredChart {
    public:
        ChartMetadata metadata;
        std::string pdfPath;
        std::string pngPath;
        std::string svgPath;
        std::string htmlPath;

        std::string getFilePath(const std::string& format) const;
    };

    class ChartStorageManager {
    public:
        ChartMetadataRepository* metadataRepository;
        ChartFileStorage* fileStorage;

        StoredChart* saveChart(const std::string& userId, const std::string& chartType,
                               const std::string& highchartsJson,
                               const std::vector<std::pair<std::string, std::string>>& files);
        std::vector<StoredChart*> getUserCharts(const std::string& userId);
        StoredChart* getChart(const std::string& chartId);
        std::string downloadChart(const std::string& chartId, const std::string& format);
        void deleteChart(const std::string& chartId);
    };

    class ChartStorageServiceController {
    private:
        ChartStorageManager* storageManager;

    public:
        StoredChart* store(const std::string& userId, const std::string& chartType,
                           const std::string& highchartsJson,
                           const std::vector<std::pair<std::string, std::string>>& files);
        std::vector<StoredChart*> listUserCharts(const std::string& userId);
        std::string download(const std::string& chartId, const std::string& format);
        void remove(const std::string& chartId);
    };

} // namespace ChartStorageService

// ============================================================================
// Namespace: QuotaService
// Manages user quotas, checks availability, and adjusts balances
// ============================================================================
namespace QuotaService {

    class UserQuota {
    public:
        std::string userId;
        int totalQuota;
        int usedQuota;
        int remainingQuota;

        bool hasAvailableQuota() const;
        void decrementQuota();
        void addQuota(int amount);
    };

    class QuotaPackage {
    public:
        std::string packageId;
        std::string packageName;
        int quotaAmount;
        double priceUSD;
        std::string description;
    };

    class QuotaRepository {
    public:
        UserQuota* findByUserId(const std::string& userId);
        void save(const UserQuota& quota);
        void update(const UserQuota& quota);
    };

    class QuotaPackageRepository {
    public:
        QuotaPackage* findById(const std::string& packageId);
        std::vector<QuotaPackage*> findAll();
        void save(const QuotaPackage& package);
    };

    class QuotaManager {
    public:
        QuotaRepository* quotaRepository;
        QuotaPackageRepository* packageRepository;

        bool checkQuotaAvailability(const std::string& userId);
        void decrementUserQuota(const std::string& userId);
        void addUserQuota(const std::string& userId, int amount);
        UserQuota* getUserQuota(const std::string& userId);
        UserQuota* initializeQuota(const std::string& userId, int initialQuota);
        std::vector<QuotaPackage*> getAvailablePackages();
        QuotaPackage* getPackage(const std::string& packageId);
    };

    class QuotaServiceController {
    private:
        QuotaManager* quotaManager;

    public:
        bool checkQuota(const std::string& userId);
        void consumeQuota(const std::string& userId);
        void addQuota(const std::string& userId, int amount);
        UserQuota* getQuotaStatus(const std::string& userId);
        std::vector<QuotaPackage*> listPackages();
    };

} // namespace QuotaService

// ============================================================================
// Namespace: PaymentService
// Handles payment processing via external gateways (Stripe/PayPal)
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
        uint64_t createdAt;
        uint64_t completedAt;
        std::string gatewayTransactionId;
        std::string gatewayName;

        bool isSuccessful() const;
    };

    class PaymentReceipt {
    public:
        std::string receiptId;
        std::string transactionId;
        std::string userId;
        double amount;
        std::string currency;
        int quotaPurchased;
        uint64_t receiptDate;
        std::string receiptContent;

        std::string generateReceiptText() const;
    };

    class PaymentTransactionRepository {
    public:
        PaymentTransaction* findById(const std::string& transactionId);
        std::vector<PaymentTransaction*> findByUserId(const std::string& userId);
        void save(const PaymentTransaction& transaction);
        void update(const PaymentTransaction& transaction);
    };

    class PaymentGatewayHandler {
    public:
        std::string gatewayName;
        std::string apiKey;
        std::string apiSecret;

        std::string initiatePayment(const PaymentRequest& request);
        PaymentStatus checkPaymentStatus(const std::string& gatewayTransactionId);
        bool processCallback(const std::string& callbackPayload);
        std::string getPaymentRedirectUrl(const PaymentRequest& request);
    };

    class PaymentServiceController {
    private:
        PaymentGatewayHandler* gatewayHandler;
        PaymentTransactionRepository* transactionRepository;

    public:
        std::string initiateQuotaPurchase(const PaymentRequest& request);
        PaymentTransaction* handlePaymentCallback(const std::string& callbackPayload);
        PaymentReceipt* generateReceipt(const std::string& transactionId);
        std::vector<PaymentTransaction*> getTransactionHistory(const std::string& userId);
    };

} // namespace PaymentService

// ============================================================================
// Namespace: NotificationService
// Sends email notifications (e.g., payment confirmations)
// ============================================================================
namespace NotificationService {

    enum class NotificationChannel {
        EMAIL
    };

    class NotificationMessage {
    public:
        std::string recipientEmail;
        std::string recipientName;
        std::string subject;
        std::string body;
        std::string htmlBody;
        NotificationChannel channel;
        uint64_t timestamp;
    };

    class EmailConfiguration {
    public:
        std::string smtpHost;
        int smtpPort;
        std::string smtpUsername;
        std::string smtpPassword;
        std::string senderEmail;
        std::string senderName;
        bool useTLS;
    };

    class EmailNotifier {
    private:
        EmailConfiguration* config;

    public:
        bool sendEmail(const NotificationMessage& message);
        bool sendPaymentConfirmation(const std::string& recipientEmail,
                                     const std::string& recipientName,
                                     const std::string& receiptContent);
        bool sendWelcomeEmail(const std::string& recipientEmail,
                              const std::string& recipientName);
    };

    class NotificationServiceController {
    private:
        EmailNotifier* emailNotifier;

    public:
        void notifyPaymentSuccess(const std::string& email, const std::string& name,
                                  const std::string& receiptContent);
        void notifyWelcome(const std::string& email, const std::string& name);
    };

} // namespace NotificationService

// ============================================================================
// Namespace: APIGatewayService
// API Gateway, routing, rate limiting, load balancing, and SSL termination
// ============================================================================
namespace APIGatewayService {

    class APIRequestContext {
    public:
        std::string requestId;
        std::string httpMethod;
        std::string path;
        std::string sessionId;
        std::string userId;
        std::string body;
        std::vector<std::pair<std::string, std::string>> headers;
        std::vector<std::pair<std::string, std::string>> queryParams;
        uint64_t timestamp;

        std::string getHeader(const std::string& name) const;
        std::string getQueryParam(const std::string& name) const;
    };

    class APIResponse {
    public:
        int statusCode;
        std::string body;
        std::vector<std::pair<std::string, std::string>> headers;
        std::string contentType;

        void setJsonBody(const std::string& json);
        void setFileBody(const std::string& filePath, const std::string& mimeType);
    };

    class RouteDefinition {
    public:
        std::string method;
        std::string pathPattern;
        std::string targetService;
        bool requiresAuth;
    };

    class APIRouter {
    private:
        std::vector<RouteDefinition> routes;

    public:
        void registerRoute(const RouteDefinition& route);
        RouteDefinition* matchRoute(const std::string& method, const std::string& path);
        APIResponse routeRequest(const APIRequestContext& context);
    };

    class RateLimiter {
    public:
        int maxRequestsPerMinute;
        int maxRequestsPerHour;

        bool isAllowed(const std::string& userId);
        void recordRequest(const std::string& userId);
        void reset(const std::string& userId);
    };

    class LoadBalancer {
    public:
        std::vector<std::string> serviceInstances;

        std::string selectInstance(const std::string& serviceName);
        void registerInstance(const std::string& serviceName, const std::string& instanceUrl);
        void deregisterInstance(const std::string& serviceName, const std::string& instanceUrl);
        void healthCheck();
    };

    class SSLTerminator {
    public:
        std::string certificatePath;
        std::string privateKeyPath;

        bool terminateSSL(const APIRequestContext& context);
        bool isCertificateValid() const;
    };

    class GatewayServiceController {
    private:
        APIRouter* router;
        RateLimiter* rateLimiter;
        LoadBalancer* loadBalancer;
        SSLTerminator* sslTerminator;

    public:
        APIResponse handleRequest(const APIRequestContext& context);
        bool authenticateRequest(const APIRequestContext& context);
        void initialize();
    };

} // namespace APIGatewayService

#endif // MYCHARTS_MICROSERVICES_H