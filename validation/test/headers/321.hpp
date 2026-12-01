#ifndef MYCHARTS_CLASS_DIAGRAM_H
#define MYCHARTS_CLASS_DIAGRAM_H

#include <string>
#include <vector>
#include <ctime>

// Forward declarations for cross-namespace dependencies
namespace Data {
    class UserRepository;
    class ChartRepository;
    class TransactionRepository;
    class TemplateRepository;
    class QuotaRepository;
    class UserRecord;
    class ChartRecord;
    class TransactionRecord;
    class TemplateRecord;
}

namespace Business {
    class AuthenticationService;
    class ChartGenerationService;
    class CsvValidationService;
    class QuotaManagementService;
    class UserProfileService;
    class ChartHistoryService;
    class PaymentGatewayService;
    class TemplateService;
    class ChartExportService;
    class EmailNotificationService;
    class UserProfileModel;
    class ChartModel;
    class TransactionModel;
    class QuotaPackageModel;
    class CsvValidationResult;
}

namespace Presentation {
    class LandingPageController;
    class AuthenticationController;
    class ProfileDashboardController;
    class ChartGeneratorController;
    class ChartHistoryController;
    class QuotaStoreController;
    class ApiResponseFormatter;
    class CsvTemplateDownloadHandler;
    class FileUploadHandler;
    class ChartPreviewPresenter;
}

// =============================================================================
// DATA TIER - Database access, repositories, and data records
// =============================================================================
namespace Data {

    // Represents a user record as stored in the database
    class UserRecord {
    public:
        std::string userId;
        std::string googleId;
        std::string name;
        std::string email;
        std::string profilePictureUrl;
        int remainingQuota;
        std::time_t accountCreationTimestamp;
        std::time_t lastLoginTimestamp;
    };

    // Represents a chart record as stored in the database
    class ChartRecord {
    public:
        std::string chartId;
        std::string userId;
        std::string chartType;
        std::time_t creationDate;
        std::string highchartsJsonObject;
        std::string pdfFilePath;
        std::string pngFilePath;
        std::string svgFilePath;
        std::string htmlFilePath;
    };

    // Represents a transaction record as stored in the database
    class TransactionRecord {
    public:
        std::string transactionId;
        std::string userId;
        int quotasPurchased;
        double amountPaid;
        std::string currency;
        std::string paymentGatewayReference;
        std::string status; // "success", "failed", "cancelled"
        std::time_t transactionTimestamp;
    };

    // Represents a CSV template record as stored in the database or filesystem
    class TemplateRecord {
    public:
        std::string templateId;
        std::string chartType;
        std::string csvHeaders;
        std::string sampleDataRows;
        std::string formattingParameters;
        std::string filePath;
    };

    // Database connection management
    class DatabaseConnection {
    public:
        void connect(const std::string& connectionString);
        void disconnect();
        bool isConnected() const;
        void beginTransaction();
        void commitTransaction();
        void rollbackTransaction();

    private:
        std::string connectionString_;
        bool connected_;
    };

    // Repository for user data persistence
    class UserRepository {
    public:
        UserRecord findByGoogleId(const std::string& googleId) const;
        UserRecord findByUserId(const std::string& userId) const;
        UserRecord findByEmail(const std::string& email) const;
        void save(const UserRecord& user);
        void update(const UserRecord& user);
        void updateQuota(const std::string& userId, int newQuota);
        void updateLastLogin(const std::string& userId, std::time_t timestamp);
        bool exists(const std::string& googleId) const;

    private:
        DatabaseConnection* dbConnection_;
    };

    // Repository for chart data persistence
    class ChartRepository {
    public:
        ChartRecord findById(const std::string& chartId) const;
        std::vector<ChartRecord> findByUserId(const std::string& userId) const;
        void save(const ChartRecord& chart);
        void deleteById(const std::string& chartId);
        int countByUserId(const std::string& userId) const;

    private:
        DatabaseConnection* dbConnection_;
    };

    // Repository for transaction data persistence
    class TransactionRepository {
    public:
        TransactionRecord findById(const std::string& transactionId) const;
        std::vector<TransactionRecord> findByUserId(const std::string& userId) const;
        void save(const TransactionRecord& transaction);
        void updateStatus(const std::string& transactionId, const std::string& status);

    private:
        DatabaseConnection* dbConnection_;
    };

    // Repository for CSV template data
    class TemplateRepository {
    public:
        TemplateRecord findByChartType(const std::string& chartType) const;
        std::vector<TemplateRecord> findAll() const;
        void save(const TemplateRecord& templateRecord);
        bool existsForChartType(const std::string& chartType) const;

    private:
        DatabaseConnection* dbConnection_;
    };

    // Repository for quota package definitions
    class QuotaRepository {
    public:
        struct QuotaPackageRecord {
            std::string packageId;
            std::string packageName;
            int quotaCount;
            double price;
            std::string currency;
        };

        std::vector<QuotaPackageRecord> findAllPackages() const;
        QuotaPackageRecord findPackageById(const std::string& packageId) const;
        void savePackage(const QuotaPackageRecord& package);

    private:
        DatabaseConnection* dbConnection_;
    };

    // File storage for chart files (PDF, PNG, SVG, HTML) and CSV templates
    class FileStorageManager {
    public:
        void saveFile(const std::string& filePath, const std::vector<unsigned char>& data);
        std::vector<unsigned char> loadFile(const std::string& filePath) const;
        void deleteFile(const std::string& filePath);
        bool fileExists(const std::string& filePath) const;
        std::string generateFilePath(const std::string& userId, const std::string& chartId, const std::string& format);

    private:
        std::string baseStoragePath_;
    };

} // namespace Data

// =============================================================================
// BUSINESS TIER - Business logic, services, and domain models
// =============================================================================
namespace Business {

    // Domain model representing a user profile
    class UserProfileModel {
    public:
        std::string userId;
        std::string googleId;
        std::string name;
        std::string email;
        std::string profilePictureUrl;
        int remainingQuota;
        std::time_t accountCreationTimestamp;
        std::time_t lastLoginTimestamp;
    };

    // Domain model representing a chart
    class ChartModel {
    public:
        std::string chartId;
        std::string userId;
        std::string chartType;
        std::time_t creationDate;
        std::string highchartsJsonObject;
        std::string pdfFilePath;
        std::string pngFilePath;
        std::string svgFilePath;
        std::string htmlFilePath;
    };

    // Domain model representing a transaction
    class TransactionModel {
    public:
        std::string transactionId;
        std::string userId;
        int quotasPurchased;
        double amountPaid;
        std::string currency;
        std::string paymentGatewayReference;
        std::string status;
        std::time_t transactionTimestamp;
    };

    // Domain model representing a quota package available for purchase
    class QuotaPackageModel {
    public:
        std::string packageId;
        std::string packageName;
        int quotaCount;
        double price;
        std::string currency;
    };

    // Result of CSV validation
    class CsvValidationResult {
    public:
        bool isValid;
        std::vector<std::string> errors;
        std::vector<std::string> warnings;
        std::string chartType;
        std::string parsedData; // JSON representation of parsed CSV data
    };

    // Handles Google OAuth authentication and session management
    class AuthenticationService {
    public:
        UserProfileModel authenticateWithGoogle(const std::string& oauthToken);
        bool validateSession(const std::string& sessionToken) const;
        std::string createSession(const UserProfileModel& user);
        void invalidateSession(const std::string& sessionToken);
        UserProfileModel getAuthenticatedUser(const std::string& sessionToken) const;

    private:
        Data::UserRepository* userRepository_;
    };

    // Manages user profile retrieval and updates
    class UserProfileService {
    public:
        UserProfileModel getProfile(const std::string& userId) const;
        void updateLastLogin(const std::string& userId);
        UserProfileModel createOrUpdateFromGoogle(const std::string& googleId, const std::string& name,
                                                   const std::string& email, const std::string& pictureUrl);
        int getRemainingQuota(const std::string& userId) const;

    private:
        Data::UserRepository* userRepository_;
    };

    // Validates uploaded CSV files against template structure
    class CsvValidationService {
    public:
        CsvValidationResult validate(const std::string& csvContent, const std::string& chartType) const;
        bool validateHeaders(const std::vector<std::string>& headers, const std::string& chartType) const;
        bool validateDataTypes(const std::vector<std::vector<std::string>>& rows, const std::string& chartType) const;
        bool validateMandatoryFields(const std::vector<std::vector<std::string>>& rows, const std::string& chartType) const;

    private:
        Data::TemplateRepository* templateRepository_;
    };

    // Manages CSV template generation and retrieval
    class TemplateService {
    public:
        std::vector<std::string> getSupportedChartTypes() const;
        std::string getTemplateCsvContent(const std::string& chartType) const;
        bool isChartTypeSupported(const std::string& chartType) const;

    private:
        Data::TemplateRepository* templateRepository_;
    };

    // Core chart generation using Highcharts
    class ChartGenerationService {
    public:
        ChartModel generateChart(const std::string& userId, const std::string& chartType,
                                  const std::string& parsedCsvData);
        std::string renderHighchartsJson(const std::string& chartType, const std::string& parsedCsvData) const;
        std::string generatePreview(const std::string& chartType, const std::string& parsedCsvData) const;

    private:
        Data::ChartRepository* chartRepository_;
        Data::UserRepository* userRepository_;
        ChartExportService* chartExportService_;
        QuotaManagementService* quotaManagementService_;
    };

    // Handles exporting charts to various formats (PDF, PNG, SVG, HTML)
    class ChartExportService {
    public:
        std::vector<unsigned char> exportToPdf(const std::string& highchartsJson) const;
        std::vector<unsigned char> exportToPng(const std::string& highchartsJson) const;
        std::vector<unsigned char> exportToSvg(const std::string& highchartsJson) const;
        std::vector<unsigned char> exportToHtml(const std::string& highchartsJson) const;
        void saveAllFormats(const std::string& chartId, const std::string& userId,
                            const std::string& highchartsJson);

    private:
        Data::FileStorageManager* fileStorageManager_;
    };

    // Manages chart history retrieval, download, and deletion
    class ChartHistoryService {
    public:
        std::vector<ChartModel> getChartsByUser(const std::string& userId) const;
        ChartModel getChartById(const std::string& chartId) const;
        std::vector<unsigned char> downloadChart(const std::string& chartId, const std::string& format) const;
        void deleteChart(const std::string& chartId, const std::string& userId);
        bool userOwnsChart(const std::string& userId, const std::string& chartId) const;

    private:
        Data::ChartRepository* chartRepository_;
        Data::FileStorageManager* fileStorageManager_;
    };

    // Manages quota checking, decrementing, and incrementing
    class QuotaManagementService {
    public:
        bool hasAvailableQuota(const std::string& userId) const;
        void decrementQuota(const std::string& userId);
        void incrementQuota(const std::string& userId, int amount);
        int getQuotaBalance(const std::string& userId) const;
        std::vector<QuotaPackageModel> getAvailablePackages() const;
        QuotaPackageModel getPackageById(const std::string& packageId) const;

    private:
        Data::UserRepository* userRepository_;
        Data::QuotaRepository* quotaRepository_;
    };

    // Integrates with external payment gateway (Stripe/PayPal)
    class PaymentGatewayService {
    public:
        std::string initiatePayment(const std::string& userId, const QuotaPackageModel& package);
        TransactionModel processPaymentCallback(const std::string& paymentReference,
                                                 const std::string& gatewayResponse);
        bool validatePayment(const std::string& paymentReference) const;
        void handlePaymentFailure(const std::string& userId, const std::string& paymentReference);

    private:
        Data::TransactionRepository* transactionRepository_;
        QuotaManagementService* quotaManagementService_;
        EmailNotificationService* emailNotificationService_;
    };

    // Sends email notifications (e.g., purchase confirmation receipts)
    class EmailNotificationService {
    public:
        void sendPurchaseConfirmation(const std::string& email, const TransactionModel& transaction);
        void sendPaymentFailureNotification(const std::string& email, const std::string& reason);

    private:
        std::string smtpServer_;
        int smtpPort_;
    };

} // namespace Business

// =============================================================================
// PRESENTATION TIER - Controllers, request/response handling, UI-facing API
// =============================================================================
namespace Presentation {

    // Represents an HTTP request from the client
    class HttpRequestContext {
    public:
        std::string method;
        std::string path;
        std::string body;
        std::string sessionToken;
        std::string contentType;
        std::vector<std::pair<std::string, std::string>> headers;
        std::vector<std::pair<std::string, std::string>> queryParams;

        std::string getHeader(const std::string& name) const;
        std::string getQueryParam(const std::string& name) const;
    };

    // Represents an HTTP response to the client
    class HttpResponseResult {
    public:
        int statusCode;
        std::string body;
        std::string contentType;
        std::vector<std::pair<std::string, std::string>> headers;

        void setJsonBody(const std::string& json);
        void setFileBody(const std::vector<unsigned char>& fileData, const std::string& mimeType,
                         const std::string& fileName);
    };

    // Formats API responses into consistent JSON structure
    class ApiResponseFormatter {
    public:
        static HttpResponseResult success(const std::string& data);
        static HttpResponseResult error(int statusCode, const std::string& message);
        static HttpResponseResult fileDownload(const std::vector<unsigned char>& data,
                                                const std::string& mimeType,
                                                const std::string& fileName);
    };

    // Handles landing page requests (service description, sample gallery, pricing)
    class LandingPageController {
    public:
        HttpResponseResult getServiceDescription(const HttpRequestContext& request);
        HttpResponseResult getSampleChartGallery(const HttpRequestContext& request);
        HttpResponseResult getPricingInformation(const HttpRequestContext& request);

    private:
        Business::QuotaManagementService* quotaManagementService_;
    };

    // Handles authentication endpoints (Google OAuth login/logout)
    class AuthenticationController {
    public:
        HttpResponseResult handleGoogleLogin(const HttpRequestContext& request);
        HttpResponseResult handleLogout(const HttpRequestContext& request);
        HttpResponseResult validateSessionEndpoint(const HttpRequestContext& request);

    private:
        Business::AuthenticationService* authenticationService_;
        Business::UserProfileService* userProfileService_;
    };

    // Handles user profile display endpoints
    class ProfileDashboardController {
    public:
        HttpResponseResult getProfile(const HttpRequestContext& request);
        HttpResponseResult getQuotaStatus(const HttpRequestContext& request);
        HttpResponseResult getAccountStatistics(const HttpRequestContext& request);

    private:
        Business::UserProfileService* userProfileService_;
        Business::AuthenticationService* authenticationService_;
        Business::QuotaManagementService* quotaManagementService_;
    };

    // Handles CSV template download
    class CsvTemplateDownloadHandler {
    public:
        HttpResponseResult getSupportedChartTypes(const HttpRequestContext& request);
        HttpResponseResult downloadTemplate(const HttpRequestContext& request);

    private:
        Business::TemplateService* templateService_;
        Business::AuthenticationService* authenticationService_;
    };

    // Handles CSV file upload and validation
    class FileUploadHandler {
    public:
        HttpResponseResult uploadAndValidateCsv(const HttpRequestContext& request);
        std::string extractFileContent(const HttpRequestContext& request) const;
        std::string extractChartType(const HttpRequestContext& request) const;

    private:
        Business::CsvValidationService* csvValidationService_;
        Business::AuthenticationService* authenticationService_;
    };

    // Handles chart generation and preview endpoints
    class ChartGeneratorController {
    public:
        HttpResponseResult generatePreview(const HttpRequestContext& request);
        HttpResponseResult confirmAndGenerateChart(const HttpRequestContext& request);

    private:
        Business::ChartGenerationService* chartGenerationService_;
        Business::CsvValidationService* csvValidationService_;
        Business::QuotaManagementService* quotaManagementService_;
        Business::AuthenticationService* authenticationService_;
    };

    // Presents chart preview data to the frontend
    class ChartPreviewPresenter {
    public:
        HttpResponseResult renderPreviewResponse(const std::string& highchartsJson,
                                                  const std::string& chartType);
        HttpResponseResult renderChartThumbnail(const std::string& chartId);

    private:
        Business::ChartHistoryService* chartHistoryService_;
    };

    // Handles chart history viewing, downloading, and deletion
    class ChartHistoryController {
    public:
        HttpResponseResult getChartHistory(const HttpRequestContext& request);
        HttpResponseResult getChartDetail(const HttpRequestContext& request);
        HttpResponseResult downloadChart(const HttpRequestContext& request);
        HttpResponseResult deleteChart(const HttpRequestContext& request);

    private:
        Business::ChartHistoryService* chartHistoryService_;
        Business::AuthenticationService* authenticationService_;
    };

    // Handles quota purchase and payment flow endpoints
    class QuotaStoreController {
    public:
        HttpResponseResult getAvailablePackages(const HttpRequestContext& request);
        HttpResponseResult initiateQuotaPurchase(const HttpRequestContext& request);
        HttpResponseResult handlePaymentCallback(const HttpRequestContext& request);
        HttpResponseResult getTransactionHistory(const HttpRequestContext& request);

    private:
        Business::QuotaManagementService* quotaManagementService_;
        Business::PaymentGatewayService* paymentGatewayService_;
        Business::AuthenticationService* authenticationService_;
    };

    // Central REST API router that dispatches requests to appropriate controllers
    class ApiRouter {
    public:
        void registerRoutes();
        HttpResponseResult routeRequest(const HttpRequestContext& request);

    private:
        LandingPageController* landingPageController_;
        AuthenticationController* authenticationController_;
        ProfileDashboardController* profileDashboardController_;
        CsvTemplateDownloadHandler* csvTemplateDownloadHandler_;
        FileUploadHandler* fileUploadHandler_;
        ChartGeneratorController* chartGeneratorController_;
        ChartHistoryController* chartHistoryController_;
        QuotaStoreController* quotaStoreController_;
        ChartPreviewPresenter* chartPreviewPresenter_;
    };

} // namespace Presentation

#endif // MYCHARTS_CLASS_DIAGRAM_H