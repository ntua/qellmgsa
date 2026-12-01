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
namespace APIGateway { class GatewayRouter; }

// =============================================================================
// Namespace: AuthService
// Handles Google OAuth authentication, token management, session management
// =============================================================================
namespace AuthService {

    class GoogleOAuthConfig {
    public:
        std::string clientId;
        std::string clientSecret;
        std::string redirectUri;
        std::string authEndpoint;
        std::string tokenEndpoint;

        std::string buildAuthorizationUrl() const;
        AuthToken exchangeCodeForToken(const std::string& authorizationCode) const;
    };

    class AuthToken {
    public:
        std::string accessToken;
        std::string refreshToken;
        std::string idToken;
        std::string tokenType;
        int64_t expiresAt;

        bool isExpired() const;
        std::string getUserEmail() const;
        std::string getUserName() const;
        std::string getUserPictureUrl() const;
    };

    class UserCredentials {
    public:
        std::string email;
        std::string name;
        std::string profilePictureUrl;
        std::string googleSubjectId;

        bool isValid() const;
    };

    class AuthSession {
    public:
        std::string sessionId;
        std::string userId;
        AuthToken token;
        int64_t createdAt;
        int64_t lastActivityAt;
        bool isActive;

        bool validate() const;
        void refresh();
        void invalidate();
    };

    class AuthenticationController {
    public:
        AuthSession initiateGoogleLogin(const std::string& redirectUrl);
        AuthSession handleOAuthCallback(const std::string& authorizationCode);
        void logout(const std::string& sessionId);
        AuthSession validateSession(const std::string& sessionId);
        UserCredentials extractUserCredentials(const AuthToken& token);

    private:
        GoogleOAuthConfig oauthConfig;
    };

    class AuthSessionRepository {
    public:
        void save(const AuthSession& session);
        AuthSession findBySessionId(const std::string& sessionId);
        void deleteBySessionId(const std::string& sessionId);
        void deleteExpiredSessions();
    };

} // namespace AuthService

// =============================================================================
// Namespace: UserProfileService
// Manages user profiles, account info, and profile display
// =============================================================================
namespace UserProfileService {

    class UserProfile {
    public:
        std::string userId;
        std::string name;
        std::string email;
        std::string profilePictureUrl;
        int remainingQuota;
        int64_t accountCreationTimestamp;
        int64_t lastLoginTimestamp;

        bool isValid() const;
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

    class ProfileController {
    public:
        UserProfileDTO getProfile(const std::string& userId);
        UserProfileDTO createProfile(const std::string& email, const std::string& name, const std::string& pictureUrl);
        void updateLastLogin(const std::string& userId);
        void updateQuota(const std::string& userId, int newQuota);
    };

    class ProfileService {
    public:
        UserProfile getProfileByUserId(const std::string& userId);
        UserProfile getProfileByEmail(const std::string& email);
        UserProfile createNewProfile(const std::string& email, const std::string& name, const std::string& pictureUrl);
        void updateProfile(const UserProfile& profile);
        void recordLogin(const std::string& userId);
        void setQuota(const std::string& userId, int quota);
        int getRemainingQuota(const std::string& userId);
    };

    class ProfileRepository {
    public:
        void save(const UserProfile& profile);
        UserProfile findByUserId(const std::string& userId);
        UserProfile findByEmail(const std::string& email);
        void update(const UserProfile& profile);
        void deleteByUserId(const std::string& userId);
        bool existsByEmail(const std::string& email);
    };

} // namespace UserProfileService

// =============================================================================
// Namespace: TemplateService
// Manages CSV template generation and download for supported chart types
// =============================================================================
namespace TemplateService {

    enum class SupportedChartType {
        BASIC_LINE,
        LINE_WITH_ANNOTATIONS,
        BASIC_COLUMN
    };

    class ChartTypeDefinition {
    public:
        SupportedChartType chartType;
        std::string displayName;
        std::string description;
        std::vector<std::string> requiredColumns;
        std::vector<std::string> optionalColumns;
        std::vector<std::string> formattingParameters;

        std::string getTypeName() const;
    };

    class CSVTemplate {
    public:
        std::string templateId;
        SupportedChartType chartType;
        std::vector<std::string> columnHeaders;
        std::vector<std::vector<std::string>> sampleDataRows;
        std::vector<std::string> guidelines;
        std::string formattingSection;

        std::string toCsvString() const;
    };

    class TemplateController {
    public:
        std::vector<ChartTypeDefinition> listAvailableChartTypes();
        CSVTemplate getTemplate(SupportedChartType chartType);
        std::string downloadTemplate(SupportedChartType chartType);
    };

    class TemplateGenerator {
    public:
        CSVTemplate generateTemplate(const ChartTypeDefinition& chartTypeDef);
        std::string serializeToCsv(const CSVTemplate& tmpl);

    private:
        std::vector<std::vector<std::string>> generateSampleData(SupportedChartType chartType);
        std::vector<std::string> generateGuidelines(SupportedChartType chartType);
    };

    class ChartTypeRegistry {
    public:
        void registerChartType(const ChartTypeDefinition& definition);
        ChartTypeDefinition getDefinition(SupportedChartType chartType) const;
        std::vector<ChartTypeDefinition> getAllDefinitions() const;
        bool isSupported(SupportedChartType chartType) const;

    private:
        std::vector<ChartTypeDefinition> definitions;
    };

} // namespace TemplateService

// =============================================================================
// Namespace: ChartService
// Handles CSV upload, validation, chart generation, storage, and management
// =============================================================================
namespace ChartService {

    enum class ChartExportFormat {
        PDF,
        PNG,
        SVG,
        HTML
    };

    class CSVValidationError {
    public:
        int lineNumber;
        std::string columnName;
        std::string errorMessage;
        std::string errorType; // HEADER_MISMATCH, INVALID_DATA_TYPE, MISSING_MANDATORY
    };

    class CSVValidationResult {
    public:
        bool isValid;
        std::vector<CSVValidationError> errors;
        std::vector<std::string> warnings;

        bool hasErrors() const;
        std::string getSummary() const;
    };

    class ParsedCSVData {
    public:
        std::vector<std::string> headers;
        std::vector<std::vector<std::string>> rows;
        std::string chartTypeName;
        std::vector<std::pair<std::string, std::string>> formattingParams;

        int getRowCount() const;
        int getColumnCount() const;
    };

    class CSVValidator {
    public:
        CSVValidationResult validate(const ParsedCSVData& data, const std::string& expectedChartType);

    private:
        bool validateHeaders(const std::vector<std::string>& headers, const std::string& chartType);
        bool validateDataTypes(const std::vector<std::vector<std::string>>& rows, const std::string& chartType);
        bool validateMandatoryFields(const std::vector<std::vector<std::string>>& rows, const std::string& chartType);
    };

    class CSVParser {
    public:
        ParsedCSVData parse(const std::string& csvContent);
        ParsedCSVData parseFromFile(const std::string& filePath);

    private:
        std::vector<std::string> splitLine(const std::string& line, char delimiter);
    };

    class HighchartsConfigBuilder {
    public:
        std::string buildChartConfig(const ParsedCSVData& data, const std::string& chartType);
        std::string buildBasicLineConfig(const ParsedCSVData& data);
        std::string buildLineWithAnnotationsConfig(const ParsedCSVData& data);
        std::string buildBasicColumnConfig(const ParsedCSVData& data);
    };

    class ChartRenderer {
    public:
        std::string renderToJson(const std::string& highchartsConfig);
        std::vector<uint8_t> renderToPdf(const std::string& highchartsConfig);
        std::vector<uint8_t> renderToPng(const std::string& highchartsConfig);
        std::string renderToSvg(const std::string& highchartsConfig);
        std::string renderToHtml(const std::string& highchartsConfig);
    };

    class ChartMetadata {
    public:
        std::string chartId;
        std::string userId;
        std::string chartType;
        int64_t creationDate;
        std::string highchartsJsonConfig;
        std::string previewThumbnailPath;
        bool isDeleted;

        bool isValid() const;
    };

    class ChartFile {
    public:
        std::string fileId;
        std::string chartId;
        ChartExportFormat format;
        std::string filePath;
        int64_t fileSize;
        int64_t createdAt;

        std::string getFormatExtension() const;
    };

    class ChartStorageManager {
    public:
        void saveChartFiles(const std::string& chartId, const std::string& highchartsConfig);
        std::vector<uint8_t> getChartFile(const std::string& chartId, ChartExportFormat format);
        void deleteChartFiles(const std::string& chartId);
        std::string getPreviewThumbnail(const std::string& chartId);

    private:
        ChartRenderer renderer;
    };

    class ChartController {
    public:
        CSVValidationResult uploadAndValidateCSV(const std::string& userId, const std::string& csvContent, const std::string& chartType);
        std::string generateChartPreview(const std::string& userId, const std::string& csvContent, const std::string& chartType);
        ChartMetadata confirmAndSaveChart(const std::string& userId, const std::string& csvContent, const std::string& chartType);
        std::vector<ChartMetadata> getUserChartHistory(const std::string& userId);
        std::vector<uint8_t> downloadChart(const std::string& userId, const std::string& chartId, ChartExportFormat format);
        void deleteChart(const std::string& userId, const std::string& chartId);
    };

    class ChartGenerationService {
    public:
        CSVValidationResult validateUpload(const std::string& csvContent, const std::string& chartType);
        std::string generatePreview(const ParsedCSVData& data, const std::string& chartType);
        ChartMetadata createAndSaveChart(const std::string& userId, const ParsedCSVData& data, const std::string& chartType);
        std::vector<ChartMetadata> getChartsByUser(const std::string& userId);
        void removeChart(const std::string& chartId);

    private:
        CSVParser parser;
        CSVValidator validator;
        HighchartsConfigBuilder configBuilder;
        ChartStorageManager storageManager;
    };

    class ChartMetadataRepository {
    public:
        void save(const ChartMetadata& metadata);
        ChartMetadata findByChartId(const std::string& chartId);
        std::vector<ChartMetadata> findByUserId(const std::string& userId);
        void update(const ChartMetadata& metadata);
        void deleteByChartId(const std::string& chartId);
    };

    class ChartFileRepository {
    public:
        void save(const ChartFile& file);
        ChartFile findByChartIdAndFormat(const std::string& chartId, ChartExportFormat format);
        std::vector<ChartFile> findByChartId(const std::string& chartId);
        void deleteByChartId(const std::string& chartId);
    };

} // namespace ChartService

// =============================================================================
// Namespace: QuotaService
// Manages user quotas, quota checks, and quota modifications
// =============================================================================
namespace QuotaService {

    class QuotaAccount {
    public:
        std::string quotaAccountId;
        std::string userId;
        int totalQuota;
        int usedQuota;
        int remainingQuota;
        int64_t lastUpdated;

        bool hasAvailableQuota() const;
        int getAvailableQuota() const;
    };

    class QuotaChangeRecord {
    public:
        std::string recordId;
        std::string userId;
        int changeAmount; // positive for additions, negative for usage
        std::string reason; // "CHART_CREATION", "PURCHASE", "ADMIN_ADJUSTMENT"
        std::string referenceId; // chartId or transactionId
        int64_t timestamp;
    };

    class QuotaController {
    public:
        int getRemainingQuota(const std::string& userId);
        bool checkQuotaAvailability(const std::string& userId);
        void decrementQuota(const std::string& userId, const std::string& chartId);
        void addQuota(const std::string& userId, int amount, const std::string& transactionId);
    };

    class QuotaManagementService {
    public:
        QuotaAccount getQuotaAccount(const std::string& userId);
        QuotaAccount createQuotaAccount(const std::string& userId, int initialQuota);
        bool hasQuota(const std::string& userId);
        void consumeQuota(const std::string& userId, const std::string& chartId);
        void creditQuota(const std::string& userId, int amount, const std::string& transactionId);
        void rollbackQuotaConsumption(const std::string& userId, const std::string& chartId);

    private:
        void recordChange(const std::string& userId, int amount, const std::string& reason, const std::string& referenceId);
    };

    class QuotaAccountRepository {
    public:
        void save(const QuotaAccount& account);
        QuotaAccount findByUserId(const std::string& userId);
        void update(const QuotaAccount& account);
        bool existsByUserId(const std::string& userId);
    };

    class QuotaChangeRepository {
    public:
        void save(const QuotaChangeRecord& record);
        std::vector<QuotaChangeRecord> findByUserId(const std::string& userId);
        QuotaChangeRecord findByRecordId(const std::string& recordId);
    };

} // namespace QuotaService

// =============================================================================
// Namespace: PaymentService
// Handles quota purchases, payment gateway integration, transaction records
// =============================================================================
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
        std::string packageId;
        std::string packageName;
        int quotaAmount;
        double priceUsd;
        std::string description;
        bool isActive;
    };

    class PaymentRequest {
    public:
        std::string requestId;
        std::string userId;
        std::string packageId;
        double amount;
        std::string currency;
        int64_t createdAt;

        bool isValid() const;
    };

    class PaymentGatewayResponse {
    public:
        std::string gatewayTransactionId;
        PaymentStatus status;
        std::string message;
        std::string redirectUrl;
        int64_t processedAt;
    };

    class PaymentTransaction {
    public:
        std::string transactionId;
        std::string userId;
        std::string packageId;
        int quotaAmount;
        double amountPaid;
        std::string currency;
        PaymentStatus status;
        std::string gatewayTransactionId;
        int64_t createdAt;
        int64_t completedAt;
        std::string receiptUrl;
    };

    class PaymentGatewayAdapter {
    public:
        PaymentGatewayResponse initiatePayment(const PaymentRequest& request);
        PaymentGatewayResponse verifyPayment(const std::string& gatewayTransactionId);
        PaymentGatewayResponse refundPayment(const std::string& gatewayTransactionId);

    private:
        std::string gatewayApiKey;
        std::string gatewayEndpoint;
    };

    class PaymentController {
    public:
        std::vector<QuotaPackage> listQuotaPackages();
        PaymentGatewayResponse initiatePurchase(const std::string& userId, const std::string& packageId);
        PaymentTransaction handlePaymentCallback(const std::string& gatewayTransactionId, const std::string& status);
        std::vector<PaymentTransaction> getTransactionHistory(const std::string& userId);
    };

    class PaymentProcessingService {
    public:
        std::vector<QuotaPackage> getAvailablePackages();
        PaymentGatewayResponse createPayment(const std::string& userId, const std::string& packageId);
        PaymentTransaction processPaymentResult(const std::string& gatewayTransactionId, PaymentStatus status);
        void sendConfirmationEmail(const std::string& userId, const PaymentTransaction& transaction);
        std::vector<PaymentTransaction> getUserTransactions(const std::string& userId);

    private:
        PaymentGatewayAdapter gatewayAdapter;
    };

    class QuotaPackageRepository {
    public:
        void save(const QuotaPackage& package);
        QuotaPackage findByPackageId(const std::string& packageId);
        std::vector<QuotaPackage> findAllActive();
        void update(const QuotaPackage& package);
    };

    class PaymentTransactionRepository {
    public:
        void save(const PaymentTransaction& transaction);
        PaymentTransaction findByTransactionId(const std::string& transactionId);
        PaymentTransaction findByGatewayTransactionId(const std::string& gatewayTransactionId);
        std::vector<PaymentTransaction> findByUserId(const std::string& userId);
        void update(const PaymentTransaction& transaction);
    };

    class EmailNotificationClient {
    public:
        void sendPaymentConfirmation(const std::string& recipientEmail, const PaymentTransaction& transaction);
        void sendPaymentFailureNotice(const std::string& recipientEmail, const std::string& reason);
    };

} // namespace PaymentService

// =============================================================================
// Namespace: NotificationService
// Handles email notifications and system notifications
// =============================================================================
namespace NotificationService {

    enum class NotificationType {
        PAYMENT_CONFIRMATION,
        PAYMENT_FAILURE,
        QUOTA_LOW_WARNING,
        WELCOME
    };

    class EmailMessage {
    public:
        std::string messageId;
        std::string recipientEmail;
        std::string subject;
        std::string bodyHtml;
        std::string bodyText;
        NotificationType type;
        int64_t sentAt;
        bool isSent;
    };

    class NotificationController {
    public:
        void sendNotification(const std::string& userId, NotificationType type, const std::string& payload);
    };

    class NotificationDispatcher {
    public:
        void dispatch(const EmailMessage& message);
        EmailMessage buildPaymentConfirmationEmail(const std::string& email, const std::string& transactionDetails);
        EmailMessage buildPaymentFailureEmail(const std::string& email, const std::string& reason);
        EmailMessage buildWelcomeEmail(const std::string& email, const std::string& userName);
    };

    class EmailDeliveryClient {
    public:
        bool send(const EmailMessage& message);

    private:
        std::string smtpHost;
        int smtpPort;
        std::string smtpUser;
        std::string smtpPassword;
    };

    class NotificationLogRepository {
    public:
        void save(const EmailMessage& message);
        std::vector<EmailMessage> findByRecipient(const std::string& email);
    };

} // namespace NotificationService

// =============================================================================
// Namespace: APIGateway
// API Gateway, routing, load balancing, request/response handling
// =============================================================================
namespace APIGateway {

    class IncomingRequest {
    public:
        std::string requestId;
        std::string httpMethod;
        std::string path;
        std::vector<std::pair<std::string, std::string>> headers;
        std::vector<std::pair<std::string, std::string>> queryParams;
        std::string body;
        std::string clientIp;
        int64_t timestamp;

        std::string getHeader(const std::string& name) const;
        std::string getQueryParam(const std::string& name) const;
    };

    class OutgoingResponse {
    public:
        int statusCode;
        std::vector<std::pair<std::string, std::string>> headers;
        std::string body;
        std::string contentType;

        void setHeader(const std::string& name, const std::string& value);
    };

    class ServiceRoute {
    public:
        std::string routePattern;
        std::string targetServiceName;
        std::string targetServiceUrl;
        std::string httpMethod;
        bool requiresAuthentication;
    };

    class GatewayRouter {
    public:
        OutgoingResponse routeRequest(const IncomingRequest& request);
        void registerRoute(const ServiceRoute& route);
        ServiceRoute resolveRoute(const std::string& path, const std::string& method) const;

    private:
        std::vector<ServiceRoute> routes;
    };

    class AuthenticationMiddleware {
    public:
        bool authenticate(const IncomingRequest& request);
        std::string extractUserId(const IncomingRequest& request);
        std::string extractSessionToken(const IncomingRequest& request);
    };

    class RateLimiter {
    public:
        bool isAllowed(const std::string& clientIp);
        void recordRequest(const std::string& clientIp);

    private:
        int maxRequestsPerMinute;
    };

    class LoadBalancer {
    public:
        std::string selectServiceInstance(const std::string& serviceName);
        void registerInstance(const std::string& serviceName, const std::string& instanceUrl);
        void deregisterInstance(const std::string& serviceName, const std::string& instanceUrl);
        void healthCheck();

    private:
        std::vector<std::pair<std::string, std::vector<std::string>>> serviceInstances;
    };

    class SSLTerminator {
    public:
        IncomingRequest decryptRequest(const IncomingRequest& encryptedRequest);
        OutgoingResponse encryptResponse(const OutgoingResponse& response);

    private:
        std::string certificatePath;
        std::string privateKeyPath;
    };

    class GatewayApplication {
    public:
        void initialize();
        void start(int port);
        void stop();
        OutgoingResponse handleRequest(const IncomingRequest& request);

    private:
        GatewayRouter router;
        AuthenticationMiddleware authMiddleware;
        RateLimiter rateLimiter;
        LoadBalancer loadBalancer;
        SSLTerminator sslTerminator;
    };

} // namespace APIGateway

#endif // MYCHARTS_MICROSERVICES_H