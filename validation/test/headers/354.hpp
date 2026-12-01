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
namespace ChartService { class ChartFile; }
namespace TemplateService { class CSVTemplate; }
namespace PaymentService { class PaymentTransaction; }
namespace APIGateway { class GatewayRequest; }
namespace APIGateway { class GatewayResponse; }

// ============================================================================
// Namespace: AuthService
// Handles Google OAuth authentication, token management, session management
// ============================================================================
namespace AuthService {

    class GoogleOAuthConfig {
    public:
        std::string getClientId() const;
        std::string getClientSecret() const;
        std::string getRedirectUri() const;
        std::string getAuthEndpoint() const;
        std::string getTokenEndpoint() const;
    private:
        std::string clientId;
        std::string clientSecret;
        std::string redirectUri;
        std::string authEndpoint;
        std::string tokenEndpoint;
    };

    class UserCredentials {
    public:
        std::string getUserId() const;
        std::string getEmail() const;
        std::string getName() const;
        std::string getProfilePictureUrl() const;
        std::string getGoogleSubjectId() const;
    private:
        std::string userId;
        std::string email;
        std::string name;
        std::string profilePictureUrl;
        std::string googleSubjectId;
    };

    class AuthToken {
    public:
        std::string getAccessToken() const;
        std::string getRefreshToken() const;
        uint64_t getExpiresAt() const;
        bool isExpired() const;
        std::string getUserId() const;
    private:
        std::string accessToken;
        std::string refreshToken;
        uint64_t expiresAt;
        std::string userId;
    };

    class AuthSession {
    public:
        std::string getSessionId() const;
        std::string getUserId() const;
        uint64_t getCreatedAt() const;
        uint64_t getLastActivityAt() const;
        bool isActive() const;
        void invalidate();
    private:
        std::string sessionId;
        std::string userId;
        uint64_t createdAt;
        uint64_t lastActivityAt;
        bool active;
    };

    class AuthenticationController {
    public:
        std::string initiateGoogleLogin() const;
        AuthToken handleOAuthCallback(const std::string& authorizationCode) const;
        void logout(const std::string& sessionId);
        bool validateToken(const std::string& accessToken) const;
    };

    class AuthServiceManager {
    public:
        UserCredentials authenticateWithGoogle(const std::string& authorizationCode);
        AuthToken issueToken(const UserCredentials& credentials);
        AuthToken refreshToken(const std::string& refreshToken);
        bool revokeToken(const std::string& accessToken);
        AuthSession createSession(const std::string& userId);
        AuthSession getSession(const std::string& sessionId) const;
        void destroySession(const std::string& sessionId);
    private:
        GoogleOAuthConfig oauthConfig;
    };

    class AuthRepository {
    public:
        void saveCredentials(const UserCredentials& credentials);
        UserCredentials findCredentialsByGoogleId(const std::string& googleSubjectId) const;
        UserCredentials findCredentialsByUserId(const std::string& userId) const;
        void saveToken(const AuthToken& token);
        AuthToken findTokenByUserId(const std::string& userId) const;
        void deleteToken(const std::string& accessToken);
        void saveSession(const AuthSession& session);
        AuthSession findSession(const std::string& sessionId) const;
        void deleteSession(const std::string& sessionId);
    };

} // namespace AuthService

// ============================================================================
// Namespace: UserProfileService
// Manages user profiles, profile data retrieval and updates
// ============================================================================
namespace UserProfileService {

    class UserProfile {
    public:
        std::string getUserId() const;
        std::string getName() const;
        std::string getEmail() const;
        std::string getProfilePictureUrl() const;
        int getRemainingQuota() const;
        uint64_t getAccountCreationTimestamp() const;
        uint64_t getLastLoginTimestamp() const;
        void setRemainingQuota(int quota);
        void setLastLoginTimestamp(uint64_t timestamp);
    private:
        std::string userId;
        std::string name;
        std::string email;
        std::string profilePictureUrl;
        int remainingQuota;
        uint64_t accountCreationTimestamp;
        uint64_t lastLoginTimestamp;
    };

    class ProfileController {
    public:
        UserProfile getProfile(const std::string& userId) const;
        UserProfile updateProfile(const std::string& userId, const UserProfile& updatedData);
        void updateLastLogin(const std::string& userId);
    };

    class ProfileServiceManager {
    public:
        UserProfile createProfile(const std::string& userId, const std::string& name,
                                  const std::string& email, const std::string& profilePictureUrl);
        UserProfile getProfileByUserId(const std::string& userId) const;
        void updateQuota(const std::string& userId, int newQuota);
        void recordLogin(const std::string& userId);
        bool profileExists(const std::string& userId) const;
    };

    class ProfileRepository {
    public:
        void saveProfile(const UserProfile& profile);
        UserProfile findByUserId(const std::string& userId) const;
        void updateProfile(const UserProfile& profile);
        void deleteProfile(const std::string& userId);
        bool exists(const std::string& userId) const;
    };

} // namespace UserProfileService

// ============================================================================
// Namespace: TemplateService
// Manages CSV template generation and download for supported chart types
// ============================================================================
namespace TemplateService {

    enum class SupportedChartType {
        BASIC_LINE,
        LINE_WITH_ANNOTATIONS,
        BASIC_COLUMN
    };

    class ChartTypeDefinition {
    public:
        SupportedChartType getChartType() const;
        std::string getChartTypeName() const;
        std::vector<std::string> getRequiredColumns() const;
        std::vector<std::string> getOptionalColumns() const;
        std::vector<std::string> getColumnDataTypes() const;
        std::vector<std::string> getMandatoryColumns() const;
    private:
        SupportedChartType chartType;
        std::string chartTypeName;
        std::vector<std::string> requiredColumns;
        std::vector<std::string> optionalColumns;
        std::vector<std::string> columnDataTypes;
        std::vector<std::string> mandatoryColumns;
    };

    class CSVTemplate {
    public:
        std::string getTemplateId() const;
        SupportedChartType getChartType() const;
        std::string getHeaders() const;
        std::vector<std::string> getSampleDataRows() const;
        std::string getFormattingParameters() const;
        std::string generateCSVContent() const;
    private:
        std::string templateId;
        SupportedChartType chartType;
        std::string headers;
        std::vector<std::string> sampleDataRows;
        std::string formattingParameters;
    };

    class TemplateController {
    public:
        std::vector<std::string> listAvailableChartTypes() const;
        CSVTemplate downloadTemplate(SupportedChartType chartType) const;
    };

    class TemplateServiceManager {
    public:
        std::vector<ChartTypeDefinition> getSupportedChartTypes() const;
        CSVTemplate generateTemplate(SupportedChartType chartType) const;
        ChartTypeDefinition getChartTypeDefinition(SupportedChartType chartType) const;
        bool isChartTypeAvailable(SupportedChartType chartType) const;
    };

    class TemplateRepository {
    public:
        void saveChartTypeDefinition(const ChartTypeDefinition& definition);
        ChartTypeDefinition findByChartType(SupportedChartType chartType) const;
        std::vector<ChartTypeDefinition> findAllChartTypes() const;
    };

} // namespace TemplateService

// ============================================================================
// Namespace: ChartService
// Handles CSV validation, chart generation via Highcharts, chart storage,
// chart history, and chart download/delete operations
// ============================================================================
namespace ChartService {

    enum class ChartExportFormat {
        PDF,
        PNG,
        SVG,
        HTML
    };

    class CSVUploadData {
    public:
        std::string getFileName() const;
        std::string getRawContent() const;
        std::vector<std::string> getHeaders() const;
        std::vector<std::vector<std::string>> getRows() const;
        std::string getChartTypeName() const;
    private:
        std::string fileName;
        std::string rawContent;
        std::vector<std::string> headers;
        std::vector<std::vector<std::string>> rows;
        std::string chartTypeName;
    };

    class CSVValidationResult {
    public:
        bool isValid() const;
        std::vector<std::string> getErrors() const;
        void addError(const std::string& error);
        bool hasHeaderMismatch() const;
        bool hasInvalidDataTypes() const;
        bool hasMissingMandatoryFields() const;
    private:
        bool valid;
        std::vector<std::string> errors;
        bool headerMismatch;
        bool invalidDataTypes;
        bool missingMandatoryFields;
    };

    class CSVValidator {
    public:
        CSVValidationResult validate(const CSVUploadData& uploadData,
                                     const std::string& expectedChartType) const;
        bool validateHeaders(const std::vector<std::string>& headers,
                             const std::vector<std::string>& expectedHeaders) const;
        bool validateDataTypes(const std::vector<std::vector<std::string>>& rows,
                               const std::vector<std::string>& expectedTypes) const;
        bool validateMandatoryFields(const std::vector<std::vector<std::string>>& rows,
                                     const std::vector<std::string>& mandatoryColumns) const;
    };

    class HighchartsConfig {
    public:
        std::string getChartJsonObject() const;
        void setChartType(const std::string& chartType);
        void setSeriesData(const std::vector<std::vector<std::string>>& data);
        void setTitle(const std::string& title);
        void setAxisLabels(const std::string& xLabel, const std::string& yLabel);
        void setAnnotations(const std::vector<std::string>& annotations);
    private:
        std::string chartJsonObject;
        std::string chartType;
        std::string title;
        std::string xAxisLabel;
        std::string yAxisLabel;
        std::vector<std::string> annotations;
    };

    class ChartMetadata {
    public:
        std::string getChartId() const;
        std::string getUserId() const;
        std::string getChartType() const;
        uint64_t getCreationDate() const;
        std::string getHighchartsJsonObject() const;
        std::string getPreviewThumbnailPath() const;
    private:
        std::string chartId;
        std::string userId;
        std::string chartType;
        uint64_t creationDate;
        std::string highchartsJsonObject;
        std::string previewThumbnailPath;
    };

    class ChartFile {
    public:
        std::string getFileId() const;
        std::string getChartId() const;
        ChartExportFormat getFormat() const;
        std::string getFilePath() const;
        uint64_t getFileSizeBytes() const;
    private:
        std::string fileId;
        std::string chartId;
        ChartExportFormat format;
        std::string filePath;
        uint64_t fileSizeBytes;
    };

    class ChartPreview {
    public:
        std::string getChartId() const;
        std::string getPreviewHtml() const;
        std::string getHighchartsJson() const;
        bool isConfirmed() const;
        void confirm();
    private:
        std::string chartId;
        std::string previewHtml;
        std::string highchartsJson;
        bool confirmed;
    };

    class ChartGenerationController {
    public:
        CSVValidationResult uploadAndValidateCSV(const std::string& userId,
                                                  const CSVUploadData& csvData);
        ChartPreview generatePreview(const std::string& userId,
                                     const CSVUploadData& csvData);
        ChartMetadata confirmAndSaveChart(const std::string& userId,
                                          const std::string& previewId);
    };

    class ChartHistoryController {
    public:
        std::vector<ChartMetadata> getChartHistory(const std::string& userId) const;
        ChartMetadata getChartDetails(const std::string& userId,
                                      const std::string& chartId) const;
        std::vector<ChartExportFormat> getAvailableFormats(const std::string& chartId) const;
        ChartFile downloadChart(const std::string& userId,
                                const std::string& chartId,
                                ChartExportFormat format) const;
        void deleteChart(const std::string& userId, const std::string& chartId);
    };

    class ChartServiceManager {
    public:
        CSVValidationResult validateCSV(const CSVUploadData& csvData);
        HighchartsConfig buildHighchartsConfig(const CSVUploadData& csvData);
        ChartPreview renderPreview(const HighchartsConfig& config);
        ChartMetadata saveChart(const std::string& userId,
                                const HighchartsConfig& config);
        void exportChartToAllFormats(const std::string& chartId,
                                     const HighchartsConfig& config);
        ChartFile exportChart(const std::string& chartId, ChartExportFormat format);
        std::vector<ChartMetadata> getUserCharts(const std::string& userId) const;
        ChartMetadata getChart(const std::string& chartId) const;
        void removeChart(const std::string& chartId);
    private:
        CSVValidator csvValidator;
    };

    class ChartRepository {
    public:
        void saveChartMetadata(const ChartMetadata& metadata);
        ChartMetadata findChartById(const std::string& chartId) const;
        std::vector<ChartMetadata> findChartsByUserId(const std::string& userId) const;
        void deleteChartMetadata(const std::string& chartId);
        void saveChartFile(const ChartFile& file);
        ChartFile findChartFile(const std::string& chartId, ChartExportFormat format) const;
        std::vector<ChartFile> findAllChartFiles(const std::string& chartId) const;
        void deleteChartFiles(const std::string& chartId);
    };

    class ChartFileStorage {
    public:
        std::string storeFile(const std::string& chartId,
                              ChartExportFormat format,
                              const std::vector<uint8_t>& fileData);
        std::vector<uint8_t> retrieveFile(const std::string& filePath) const;
        void deleteFile(const std::string& filePath);
        bool fileExists(const std::string& filePath) const;
    };

} // namespace ChartService

// ============================================================================
// Namespace: QuotaService
// Manages user quotas, quota checking, decrementing, and incrementing
// ============================================================================
namespace QuotaService {

    class QuotaAccount {
    public:
        std::string getUserId() const;
        int getTotalQuota() const;
        int getUsedQuota() const;
        int getRemainingQuota() const;
        void setTotalQuota(int total);
        void incrementUsed();
        void addQuota(int amount);
    private:
        std::string userId;
        int totalQuota;
        int usedQuota;
    };

    class QuotaController {
    public:
        int getRemainingQuota(const std::string& userId) const;
        bool checkQuotaAvailability(const std::string& userId) const;
        void consumeQuota(const std::string& userId);
        void addQuota(const std::string& userId, int amount);
    };

    class QuotaServiceManager {
    public:
        QuotaAccount createQuotaAccount(const std::string& userId, int initialQuota);
        QuotaAccount getQuotaAccount(const std::string& userId) const;
        bool hasAvailableQuota(const std::string& userId) const;
        void decrementQuota(const std::string& userId);
        void incrementQuota(const std::string& userId, int amount);
        int getRemainingQuota(const std::string& userId) const;
    };

    class QuotaRepository {
    public:
        void saveQuotaAccount(const QuotaAccount& account);
        QuotaAccount findByUserId(const std::string& userId) const;
        void updateQuotaAccount(const QuotaAccount& account);
        bool exists(const std::string& userId) const;
    };

} // namespace QuotaService

// ============================================================================
// Namespace: PaymentService
// Handles quota purchasing, payment gateway integration, transaction records
// ============================================================================
namespace PaymentService {

    enum class PaymentStatus {
        PENDING,
        COMPLETED,
        FAILED,
        CANCELLED,
        REFUNDED
    };

    class QuotaPackage {
    public:
        std::string getPackageId() const;
        std::string getPackageName() const;
        int getQuotaAmount() const;
        double getPrice() const;
        std::string getCurrency() const;
    private:
        std::string packageId;
        std::string packageName;
        int quotaAmount;
        double price;
        std::string currency;
    };

    class PaymentTransaction {
    public:
        std::string getTransactionId() const;
        std::string getUserId() const;
        std::string getPackageId() const;
        double getAmount() const;
        std::string getCurrency() const;
        PaymentStatus getStatus() const;
        uint64_t getCreatedAt() const;
        uint64_t getCompletedAt() const;
        std::string getGatewayTransactionId() const;
        void setStatus(PaymentStatus status);
        void setCompletedAt(uint64_t timestamp);
        void setGatewayTransactionId(const std::string& gatewayTxId);
    private:
        std::string transactionId;
        std::string userId;
        std::string packageId;
        double amount;
        std::string currency;
        PaymentStatus status;
        uint64_t createdAt;
        uint64_t completedAt;
        std::string gatewayTransactionId;
    };

    class PaymentGatewayConfig {
    public:
        std::string getGatewayName() const;
        std::string getApiKey() const;
        std::string getSecretKey() const;
        std::string getWebhookUrl() const;
        std::string getCheckoutEndpoint() const;
    private:
        std::string gatewayName;
        std::string apiKey;
        std::string secretKey;
        std::string webhookUrl;
        std::string checkoutEndpoint;
    };

    class PaymentGatewayClient {
    public:
        std::string createCheckoutSession(const std::string& userId,
                                           const QuotaPackage& package) const;
        PaymentStatus verifyPayment(const std::string& gatewayTransactionId) const;
        bool processRefund(const std::string& gatewayTransactionId) const;
    private:
        PaymentGatewayConfig config;
    };

    class PaymentReceipt {
    public:
        std::string getReceiptId() const;
        std::string getTransactionId() const;
        std::string getUserEmail() const;
        double getAmount() const;
        std::string getDescription() const;
        uint64_t getIssuedAt() const;
    private:
        std::string receiptId;
        std::string transactionId;
        std::string userEmail;
        double amount;
        std::string description;
        uint64_t issuedAt;
    };

    class PaymentController {
    public:
        std::vector<QuotaPackage> getAvailablePackages() const;
        std::string initiatePurchase(const std::string& userId,
                                      const std::string& packageId);
        void handlePaymentWebhook(const std::string& webhookPayload);
        std::vector<PaymentTransaction> getTransactionHistory(const std::string& userId) const;
    };

    class PaymentServiceManager {
    public:
        std::vector<QuotaPackage> listQuotaPackages() const;
        PaymentTransaction createTransaction(const std::string& userId,
                                              const std::string& packageId);
        std::string redirectToPaymentGateway(const PaymentTransaction& transaction);
        void processPaymentCallback(const std::string& gatewayTransactionId,
                                     PaymentStatus status);
        void sendConfirmationEmail(const std::string& userId,
                                    const PaymentTransaction& transaction);
        std::vector<PaymentTransaction> getUserTransactions(const std::string& userId) const;
    private:
        PaymentGatewayClient gatewayClient;
    };

    class PaymentRepository {
    public:
        void saveTransaction(const PaymentTransaction& transaction);
        PaymentTransaction findTransactionById(const std::string& transactionId) const;
        PaymentTransaction findByGatewayTransactionId(const std::string& gatewayTxId) const;
        std::vector<PaymentTransaction> findTransactionsByUserId(const std::string& userId) const;
        void updateTransaction(const PaymentTransaction& transaction);
        void saveQuotaPackage(const QuotaPackage& package);
        std::vector<QuotaPackage> findAllPackages() const;
        QuotaPackage findPackageById(const std::string& packageId) const;
    };

    class EmailNotificationClient {
    public:
        void sendPaymentConfirmation(const std::string& recipientEmail,
                                      const PaymentReceipt& receipt);
        void sendPaymentFailureNotification(const std::string& recipientEmail,
                                             const std::string& transactionId);
    };

} // namespace PaymentService

// ============================================================================
// Namespace: APIGateway
// API Gateway / Load Balancer - routes requests, handles cross-cutting concerns
// ============================================================================
namespace APIGateway {

    class GatewayRequest {
    public:
        std::string getMethod() const;
        std::string getPath() const;
        std::string getBody() const;
        std::string getHeader(const std::string& headerName) const;
        std::string getQueryParam(const std::string& paramName) const;
        std::string getAuthToken() const;
    private:
        std::string method;
        std::string path;
        std::string body;
        std::vector<std::pair<std::string, std::string>> headers;
        std::vector<std::pair<std::string, std::string>> queryParams;
    };

    class GatewayResponse {
    public:
        int getStatusCode() const;
        std::string getBody() const;
        std::string getContentType() const;
        void setStatusCode(int code);
        void setBody(const std::string& body);
        void setContentType(const std::string& contentType);
        void addHeader(const std::string& name, const std::string& value);
    private:
        int statusCode;
        std::string body;
        std::string contentType;
        std::vector<std::pair<std::string, std::string>> headers;
    };

    class RouteDefinition {
    public:
        std::string getPathPattern() const;
        std::string getMethod() const;
        std::string getTargetServiceName() const;
        std::string getTargetEndpoint() const;
        bool requiresAuthentication() const;
    private:
        std::string pathPattern;
        std::string method;
        std::string targetServiceName;
        std::string targetEndpoint;
        bool authRequired;
    };

    class ServiceRegistryEntry {
    public:
        std::string getServiceName() const;
        std::string getServiceUrl() const;
        int getPort() const;
        bool isHealthy() const;
        void setHealthy(bool healthy);
    private:
        std::string serviceName;
        std::string serviceUrl;
        int port;
        bool healthy;
    };

    class GatewayServiceRegistry {
    public:
        void registerService(const ServiceRegistryEntry& entry);
        void deregisterService(const std::string& serviceName);
        ServiceRegistryEntry getService(const std::string& serviceName) const;
        std::vector<ServiceRegistryEntry> getAllServices() const;
        bool isServiceAvailable(const std::string& serviceName) const;
    private:
        std::vector<ServiceRegistryEntry> services;
    };

    class GatewayAuthMiddleware {
    public:
        bool authenticate(const GatewayRequest& request) const;
        std::string extractUserId(const GatewayRequest& request) const;
        bool isPublicRoute(const std::string& path) const;
    };

    class RateLimiter {
    public:
        bool isAllowed(const std::string& clientId) const;
        void recordRequest(const std::string& clientId);
        int getRemainingRequests(const std::string& clientId) const;
    private:
        int maxRequestsPerMinute;
    };

    class GatewayLoadBalancer {
    public:
        std::string selectServiceInstance(const std::string& serviceName) const;
        void updateHealthStatus(const std::string& serviceName,
                                 const std::string& instanceUrl, bool healthy);
    private:
        GatewayServiceRegistry serviceRegistry;
    };

    class GatewayRouter {
    public:
        GatewayResponse routeRequest(const GatewayRequest& request);
        void addRoute(const RouteDefinition& route);
        RouteDefinition matchRoute(const std::string& method,
                                    const std::string& path) const;
    private:
        std::vector<RouteDefinition> routes;
        GatewayAuthMiddleware authMiddleware;
        RateLimiter rateLimiter;
        GatewayLoadBalancer loadBalancer;
    };

    class SSLTerminator {
    public:
        GatewayRequest decryptRequest(const GatewayRequest& encryptedRequest) const;
        GatewayResponse encryptResponse(const GatewayResponse& plainResponse) const;
    private:
        std::string certificatePath;
        std::string privateKeyPath;
    };

    class APIGatewayApplication {
    public:
        void start(int port);
        void stop();
        GatewayResponse handleRequest(const GatewayRequest& request);
        void configureRoutes();
        void configureServices();
    private:
        GatewayRouter router;
        SSLTerminator sslTerminator;
        GatewayServiceRegistry serviceRegistry;
    };

} // namespace APIGateway

#endif // MYCHARTS_MICROSERVICES_H