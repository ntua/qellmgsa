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
    class DatabaseConnection;
}

namespace Business {
    class AuthenticationService;
    class ChartGenerationService;
    class TemplateService;
    class QuotaManagementService;
    class UserProfileService;
    class ChartHistoryService;
    class CsvValidationService;
    class PaymentGatewayService;
    class ChartExportService;
    class EmailNotificationService;
    class UserProfileModel;
    class ChartModel;
    class QuotaPackageModel;
    class TransactionModel;
    class CsvValidationResult;
}

namespace Presentation {
    class LandingPageController;
    class AuthenticationController;
    class ProfileDashboardController;
    class ChartManagementController;
    class ChartGeneratorController;
    class QuotaStoreController;
    class ApiRouter;
    class RequestValidator;
    class ResponseFormatter;
    class SessionManager;
}

// =============================================================================
// DATA TIER - Database access, repositories, and data records
// =============================================================================
namespace Data {

    class DatabaseConnection {
    public:
        DatabaseConnection();
        ~DatabaseConnection();

        bool connect(const std::string& connectionString);
        void disconnect();
        bool isConnected() const;
        bool executeQuery(const std::string& query);
        bool beginTransaction();
        bool commitTransaction();
        bool rollbackTransaction();

    private:
        std::string connectionString_;
        bool connected_;
    };

    class UserRecord {
    public:
        std::string userId;
        std::string name;
        std::string email;
        std::string profilePictureUrl;
        int remainingQuota;
        std::time_t accountCreationTimestamp;
        std::time_t lastLoginTimestamp;
        std::string googleOAuthToken;
    };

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

    class TransactionRecord {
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

    class TemplateRecord {
    public:
        std::string templateId;
        std::string chartType;
        std::string csvHeaders;
        std::string sampleDataRows;
        std::string formattingParameters;
        std::string description;
    };

    class UserRepository {
    public:
        UserRepository(DatabaseConnection* dbConnection);
        ~UserRepository();

        UserRecord* findByUserId(const std::string& userId);
        UserRecord* findByEmail(const std::string& email);
        bool create(const UserRecord& user);
        bool update(const UserRecord& user);
        bool deleteByUserId(const std::string& userId);
        bool updateLastLogin(const std::string& userId, std::time_t timestamp);
        bool updateQuota(const std::string& userId, int newQuota);
        int getQuota(const std::string& userId);

    private:
        DatabaseConnection* dbConnection_;
    };

    class ChartRepository {
    public:
        ChartRepository(DatabaseConnection* dbConnection);
        ~ChartRepository();

        ChartRecord* findByChartId(const std::string& chartId);
        std::vector<ChartRecord*> findByUserId(const std::string& userId);
        bool create(const ChartRecord& chart);
        bool update(const ChartRecord& chart);
        bool deleteByChartId(const std::string& chartId);
        int countByUserId(const std::string& userId);

    private:
        DatabaseConnection* dbConnection_;
    };

    class TransactionRepository {
    public:
        TransactionRepository(DatabaseConnection* dbConnection);
        ~TransactionRepository();

        TransactionRecord* findByTransactionId(const std::string& transactionId);
        std::vector<TransactionRecord*> findByUserId(const std::string& userId);
        bool create(const TransactionRecord& transaction);
        bool updateStatus(const std::string& transactionId, const std::string& status);

    private:
        DatabaseConnection* dbConnection_;
    };

    class TemplateRepository {
    public:
        TemplateRepository(DatabaseConnection* dbConnection);
        ~TemplateRepository();

        TemplateRecord* findByChartType(const std::string& chartType);
        std::vector<TemplateRecord*> findAll();
        bool create(const TemplateRecord& templateRecord);
        bool update(const TemplateRecord& templateRecord);

    private:
        DatabaseConnection* dbConnection_;
    };

    class QuotaRepository {
    public:
        QuotaRepository(DatabaseConnection* dbConnection);
        ~QuotaRepository();

        bool decrementQuota(const std::string& userId);
        bool incrementQuota(const std::string& userId, int amount);
        int getRemainingQuota(const std::string& userId);

    private:
        DatabaseConnection* dbConnection_;
    };

    class FileStorageManager {
    public:
        FileStorageManager();
        ~FileStorageManager();

        bool saveFile(const std::string& filePath, const std::vector<unsigned char>& data);
        std::vector<unsigned char> loadFile(const std::string& filePath);
        bool deleteFile(const std::string& filePath);
        bool fileExists(const std::string& filePath);
        std::string generateFilePath(const std::string& userId, const std::string& chartId, const std::string& format);

    private:
        std::string baseStoragePath_;
    };

} // namespace Data

// =============================================================================
// BUSINESS TIER - Business logic, services, and domain models
// =============================================================================
namespace Business {

    class UserProfileModel {
    public:
        std::string userId;
        std::string name;
        std::string email;
        std::string profilePictureUrl;
        int remainingQuota;
        std::time_t accountCreationTimestamp;
        std::time_t lastLoginTimestamp;
    };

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

    class QuotaPackageModel {
    public:
        std::string packageId;
        std::string packageName;
        int quotaCount;
        double price;
        std::string currency;
        std::string description;
    };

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

    class CsvValidationResult {
    public:
        bool isValid;
        std::vector<std::string> errors;
        std::vector<std::string> warnings;
        std::string chartType;
        std::string parsedData;
    };

    class AuthenticationService {
    public:
        AuthenticationService(Data::UserRepository* userRepository);
        ~AuthenticationService();

        UserProfileModel* authenticateWithGoogle(const std::string& oauthToken);
        bool validateSession(const std::string& sessionToken);
        std::string createSession(const std::string& userId);
        bool invalidateSession(const std::string& sessionToken);
        UserProfileModel* getOrCreateUser(const std::string& googleId, const std::string& name,
                                          const std::string& email, const std::string& pictureUrl);

    private:
        Data::UserRepository* userRepository_;
        bool verifyGoogleToken(const std::string& oauthToken);
    };

    class CsvValidationService {
    public:
        CsvValidationService(Data::TemplateRepository* templateRepository);
        ~CsvValidationService();

        CsvValidationResult* validate(const std::string& csvContent, const std::string& chartType);
        bool validateHeaders(const std::vector<std::string>& headers, const std::string& chartType);
        bool validateDataTypes(const std::vector<std::vector<std::string>>& rows, const std::string& chartType);
        bool validateMandatoryFields(const std::vector<std::vector<std::string>>& rows, const std::string& chartType);
        std::vector<std::vector<std::string>> parseCsv(const std::string& csvContent);

    private:
        Data::TemplateRepository* templateRepository_;
    };

    class ChartGenerationService {
    public:
        ChartGenerationService(Data::ChartRepository* chartRepository,
                               Data::QuotaRepository* quotaRepository,
                               CsvValidationService* csvValidationService,
                               ChartExportService* chartExportService);
        ~ChartGenerationService();

        ChartModel* generateChart(const std::string& userId, const std::string& csvContent,
                                  const std::string& chartType);
        std::string renderPreview(const std::string& csvContent, const std::string& chartType);
        ChartModel* confirmAndSaveChart(const std::string& userId, const std::string& highchartsJson,
                                        const std::string& chartType);
        bool hasAvailableQuota(const std::string& userId);

    private:
        Data::ChartRepository* chartRepository_;
        Data::QuotaRepository* quotaRepository_;
        CsvValidationService* csvValidationService_;
        ChartExportService* chartExportService_;

        std::string buildHighchartsJson(const std::string& parsedData, const std::string& chartType);
    };

    class TemplateService {
    public:
        TemplateService(Data::TemplateRepository* templateRepository);
        ~TemplateService();

        std::vector<std::string> getSupportedChartTypes();
        std::string generateCsvTemplate(const std::string& chartType);
        bool isChartTypeSupported(const std::string& chartType);

    private:
        Data::TemplateRepository* templateRepository_;
    };

    class ChartExportService {
    public:
        ChartExportService(Data::FileStorageManager* fileStorageManager);
        ~ChartExportService();

        std::string exportToPdf(const std::string& highchartsJson, const std::string& userId, const std::string& chartId);
        std::string exportToPng(const std::string& highchartsJson, const std::string& userId, const std::string& chartId);
        std::string exportToSvg(const std::string& highchartsJson, const std::string& userId, const std::string& chartId);
        std::string exportToHtml(const std::string& highchartsJson, const std::string& userId, const std::string& chartId);
        bool exportAllFormats(const std::string& highchartsJson, const std::string& userId,
                              const std::string& chartId, ChartModel* chartModel);

    private:
        Data::FileStorageManager* fileStorageManager_;
    };

    class ChartHistoryService {
    public:
        ChartHistoryService(Data::ChartRepository* chartRepository,
                            Data::FileStorageManager* fileStorageManager);
        ~ChartHistoryService();

        std::vector<ChartModel*> getUserCharts(const std::string& userId);
        ChartModel* getChartDetails(const std::string& chartId, const std::string& userId);
        std::vector<unsigned char> downloadChart(const std::string& chartId, const std::string& format,
                                                  const std::string& userId);
        bool deleteChart(const std::string& chartId, const std::string& userId);

    private:
        Data::ChartRepository* chartRepository_;
        Data::FileStorageManager* fileStorageManager_;
    };

    class QuotaManagementService {
    public:
        QuotaManagementService(Data::QuotaRepository* quotaRepository,
                               Data::TransactionRepository* transactionRepository,
                               PaymentGatewayService* paymentGatewayService,
                               EmailNotificationService* emailNotificationService);
        ~QuotaManagementService();

        std::vector<QuotaPackageModel*> getAvailablePackages();
        TransactionModel* initiatePurchase(const std::string& userId, const std::string& packageId);
        bool completePurchase(const std::string& transactionId, const std::string& paymentReference);
        bool handlePaymentFailure(const std::string& transactionId);
        int getRemainingQuota(const std::string& userId);

    private:
        Data::QuotaRepository* quotaRepository_;
        Data::TransactionRepository* transactionRepository_;
        PaymentGatewayService* paymentGatewayService_;
        EmailNotificationService* emailNotificationService_;
    };

    class PaymentGatewayService {
    public:
        PaymentGatewayService();
        ~PaymentGatewayService();

        std::string createPaymentSession(double amount, const std::string& currency,
                                         const std::string& description);
        bool verifyPayment(const std::string& paymentReference);
        bool refundPayment(const std::string& paymentReference);
        std::string getPaymentRedirectUrl(const std::string& sessionId);

    private:
        std::string gatewayApiKey_;
        std::string gatewayBaseUrl_;
    };

    class EmailNotificationService {
    public:
        EmailNotificationService();
        ~EmailNotificationService();

        bool sendPurchaseConfirmation(const std::string& email, const TransactionModel& transaction);
        bool sendPaymentFailureNotification(const std::string& email, const std::string& transactionId);
        bool sendWelcomeEmail(const std::string& email, const std::string& userName);

    private:
        std::string smtpServer_;
        std::string senderEmail_;
    };

    class UserProfileService {
    public:
        UserProfileService(Data::UserRepository* userRepository,
                           Data::QuotaRepository* quotaRepository);
        ~UserProfileService();

        UserProfileModel* getProfile(const std::string& userId);
        bool updateLastLogin(const std::string& userId);

    private:
        Data::UserRepository* userRepository_;
        Data::QuotaRepository* quotaRepository_;
    };

} // namespace Business

// =============================================================================
// PRESENTATION TIER - Controllers, routing, request/response handling
// =============================================================================
namespace Presentation {

    class ApiRouter {
    public:
        ApiRouter();
        ~ApiRouter();

        void registerRoute(const std::string& method, const std::string& path, const std::string& handlerName);
        std::string routeRequest(const std::string& method, const std::string& path);
        void initialize(LandingPageController* landingCtrl,
                        AuthenticationController* authCtrl,
                        ProfileDashboardController* profileCtrl,
                        ChartManagementController* chartMgmtCtrl,
                        ChartGeneratorController* chartGenCtrl,
                        QuotaStoreController* quotaCtrl);

    private:
        std::vector<std::string> routes_;
    };

    class SessionManager {
    public:
        SessionManager(Business::AuthenticationService* authService);
        ~SessionManager();

        std::string createSession(const std::string& userId);
        bool validateSession(const std::string& sessionToken);
        std::string getUserIdFromSession(const std::string& sessionToken);
        bool destroySession(const std::string& sessionToken);

    private:
        Business::AuthenticationService* authService_;
    };

    class RequestValidator {
    public:
        RequestValidator();
        ~RequestValidator();

        bool validateFileUpload(const std::string& fileName, size_t fileSize);
        bool validateChartType(const std::string& chartType);
        bool validateExportFormat(const std::string& format);
        bool validatePackageId(const std::string& packageId);
        bool validateRequiredFields(const std::vector<std::string>& fields);

    private:
        size_t maxFileSize_;
        std::vector<std::string> allowedFormats_;
        std::vector<std::string> allowedChartTypes_;
    };

    class ResponseFormatter {
    public:
        ResponseFormatter();
        ~ResponseFormatter();

        std::string formatSuccess(const std::string& data);
        std::string formatError(int errorCode, const std::string& message);
        std::string formatProfileResponse(const Business::UserProfileModel& profile);
        std::string formatChartListResponse(const std::vector<Business::ChartModel*>& charts);
        std::string formatChartDetailResponse(const Business::ChartModel& chart);
        std::string formatQuotaPackagesResponse(const std::vector<Business::QuotaPackageModel*>& packages);
        std::string formatValidationErrorResponse(const Business::CsvValidationResult& result);

    private:
        std::string toJson(const std::string& key, const std::string& value);
    };

    class LandingPageController {
    public:
        LandingPageController();
        ~LandingPageController();

        std::string getServiceDescription();
        std::string getSampleChartGallery();
        std::string getPricingInformation();

    private:
        ResponseFormatter* responseFormatter_;
    };

    class AuthenticationController {
    public:
        AuthenticationController(Business::AuthenticationService* authService,
                                 SessionManager* sessionManager,
                                 ResponseFormatter* responseFormatter);
        ~AuthenticationController();

        std::string handleGoogleLogin(const std::string& oauthToken);
        std::string handleLogout(const std::string& sessionToken);
        std::string handleSessionValidation(const std::string& sessionToken);

    private:
        Business::AuthenticationService* authService_;
        SessionManager* sessionManager_;
        ResponseFormatter* responseFormatter_;
    };

    class ProfileDashboardController {
    public:
        ProfileDashboardController(Business::UserProfileService* userProfileService,
                                   SessionManager* sessionManager,
                                   ResponseFormatter* responseFormatter);
        ~ProfileDashboardController();

        std::string getProfile(const std::string& sessionToken);

    private:
        Business::UserProfileService* userProfileService_;
        SessionManager* sessionManager_;
        ResponseFormatter* responseFormatter_;
    };

    class ChartManagementController {
    public:
        ChartManagementController(Business::ChartHistoryService* chartHistoryService,
                                  SessionManager* sessionManager,
                                  RequestValidator* requestValidator,
                                  ResponseFormatter* responseFormatter);
        ~ChartManagementController();

        std::string getUserCharts(const std::string& sessionToken);
        std::string getChartDetails(const std::string& sessionToken, const std::string& chartId);
        std::string downloadChart(const std::string& sessionToken, const std::string& chartId,
                                  const std::string& format);
        std::string deleteChart(const std::string& sessionToken, const std::string& chartId);

    private:
        Business::ChartHistoryService* chartHistoryService_;
        SessionManager* sessionManager_;
        RequestValidator* requestValidator_;
        ResponseFormatter* responseFormatter_;
    };

    class ChartGeneratorController {
    public:
        ChartGeneratorController(Business::ChartGenerationService* chartGenerationService,
                                 Business::TemplateService* templateService,
                                 SessionManager* sessionManager,
                                 RequestValidator* requestValidator,
                                 ResponseFormatter* responseFormatter);
        ~ChartGeneratorController();

        std::string getSupportedChartTypes(const std::string& sessionToken);
        std::string downloadTemplate(const std::string& sessionToken, const std::string& chartType);
        std::string uploadCsvAndPreview(const std::string& sessionToken, const std::string& csvContent,
                                        const std::string& chartType);
        std::string confirmChartGeneration(const std::string& sessionToken, const std::string& highchartsJson,
                                           const std::string& chartType);

    private:
        Business::ChartGenerationService* chartGenerationService_;
        Business::TemplateService* templateService_;
        SessionManager* sessionManager_;
        RequestValidator* requestValidator_;
        ResponseFormatter* responseFormatter_;
    };

    class QuotaStoreController {
    public:
        QuotaStoreController(Business::QuotaManagementService* quotaManagementService,
                             SessionManager* sessionManager,
                             RequestValidator* requestValidator,
                             ResponseFormatter* responseFormatter);
        ~QuotaStoreController();

        std::string getAvailablePackages(const std::string& sessionToken);
        std::string initiatePurchase(const std::string& sessionToken, const std::string& packageId);
        std::string handlePaymentCallback(const std::string& transactionId, const std::string& paymentReference,
                                          bool success);
        std::string getRemainingQuota(const std::string& sessionToken);

    private:
        Business::QuotaManagementService* quotaManagementService_;
        SessionManager* sessionManager_;
        RequestValidator* requestValidator_;
        ResponseFormatter* responseFormatter_;
    };

} // namespace Presentation

#endif // MYCHARTS_CLASS_DIAGRAM_H