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
    class UserRecord;
    class ChartRecord;
    class TransactionRecord;
    class TemplateRecord;
    class DatabaseConnection;
    class FileStorageManager;
}

namespace Business {
    class AuthenticationService;
    class UserProfileService;
    class ChartGenerationService;
    class TemplateService;
    class QuotaService;
    class PaymentService;
    class CsvValidator;
    class ChartExporter;
    class HighchartsRenderer;
    class UserProfileModel;
    class ChartModel;
    class QuotaPackageModel;
    class TransactionModel;
    class CsvTemplateModel;
    class ValidationResult;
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
// DATA TIER - Persistence, repositories, and data access objects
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

    class FileStorageManager {
    public:
        FileStorageManager();
        ~FileStorageManager();

        bool saveFile(const std::string& path, const std::vector<unsigned char>& data);
        std::vector<unsigned char> loadFile(const std::string& path) const;
        bool deleteFile(const std::string& path);
        bool fileExists(const std::string& path) const;
        std::string generateStoragePath(const std::string& userId, const std::string& chartId, const std::string& format);

    private:
        std::string baseStoragePath_;
    };

    class UserRecord {
    public:
        UserRecord();
        ~UserRecord();

        std::string getUserId() const;
        void setUserId(const std::string& userId);
        std::string getName() const;
        void setName(const std::string& name);
        std::string getEmail() const;
        void setEmail(const std::string& email);
        std::string getProfilePictureUrl() const;
        void setProfilePictureUrl(const std::string& url);
        int getRemainingQuota() const;
        void setRemainingQuota(int quota);
        std::time_t getAccountCreationTimestamp() const;
        void setAccountCreationTimestamp(std::time_t timestamp);
        std::time_t getLastLoginTimestamp() const;
        void setLastLoginTimestamp(std::time_t timestamp);
        std::string getGoogleOAuthToken() const;
        void setGoogleOAuthToken(const std::string& token);

    private:
        std::string userId_;
        std::string name_;
        std::string email_;
        std::string profilePictureUrl_;
        int remainingQuota_;
        std::time_t accountCreationTimestamp_;
        std::time_t lastLoginTimestamp_;
        std::string googleOAuthToken_;
    };

    class ChartRecord {
    public:
        ChartRecord();
        ~ChartRecord();

        std::string getChartId() const;
        void setChartId(const std::string& chartId);
        std::string getUserId() const;
        void setUserId(const std::string& userId);
        std::string getChartType() const;
        void setChartType(const std::string& chartType);
        std::time_t getCreationDate() const;
        void setCreationDate(std::time_t date);
        std::string getHighchartsJsonObject() const;
        void setHighchartsJsonObject(const std::string& json);
        std::string getPdfFilePath() const;
        void setPdfFilePath(const std::string& path);
        std::string getPngFilePath() const;
        void setPngFilePath(const std::string& path);
        std::string getSvgFilePath() const;
        void setSvgFilePath(const std::string& path);
        std::string getHtmlFilePath() const;
        void setHtmlFilePath(const std::string& path);
        std::string getPreviewThumbnailPath() const;
        void setPreviewThumbnailPath(const std::string& path);

    private:
        std::string chartId_;
        std::string userId_;
        std::string chartType_;
        std::time_t creationDate_;
        std::string highchartsJsonObject_;
        std::string pdfFilePath_;
        std::string pngFilePath_;
        std::string svgFilePath_;
        std::string htmlFilePath_;
        std::string previewThumbnailPath_;
    };

    class TransactionRecord {
    public:
        TransactionRecord();
        ~TransactionRecord();

        std::string getTransactionId() const;
        void setTransactionId(const std::string& transactionId);
        std::string getUserId() const;
        void setUserId(const std::string& userId);
        int getQuotasPurchased() const;
        void setQuotasPurchased(int quotas);
        double getAmountPaid() const;
        void setAmountPaid(double amount);
        std::string getCurrency() const;
        void setCurrency(const std::string& currency);
        std::string getPaymentGatewayReference() const;
        void setPaymentGatewayReference(const std::string& reference);
        std::string getStatus() const;
        void setStatus(const std::string& status);
        std::time_t getTransactionTimestamp() const;
        void setTransactionTimestamp(std::time_t timestamp);

    private:
        std::string transactionId_;
        std::string userId_;
        int quotasPurchased_;
        double amountPaid_;
        std::string currency_;
        std::string paymentGatewayReference_;
        std::string status_;
        std::time_t transactionTimestamp_;
    };

    class TemplateRecord {
    public:
        TemplateRecord();
        ~TemplateRecord();

        std::string getTemplateId() const;
        void setTemplateId(const std::string& templateId);
        std::string getChartType() const;
        void setChartType(const std::string& chartType);
        std::string getCsvContent() const;
        void setCsvContent(const std::string& content);
        std::vector<std::string> getRequiredHeaders() const;
        void setRequiredHeaders(const std::vector<std::string>& headers);
        std::string getDescription() const;
        void setDescription(const std::string& description);

    private:
        std::string templateId_;
        std::string chartType_;
        std::string csvContent_;
        std::vector<std::string> requiredHeaders_;
        std::string description_;
    };

    class UserRepository {
    public:
        UserRepository();
        ~UserRepository();

        UserRecord findById(const std::string& userId) const;
        UserRecord findByEmail(const std::string& email) const;
        UserRecord findByGoogleId(const std::string& googleId) const;
        bool save(const UserRecord& user);
        bool update(const UserRecord& user);
        bool updateQuota(const std::string& userId, int newQuota);
        bool updateLastLogin(const std::string& userId, std::time_t timestamp);
        bool deleteUser(const std::string& userId);
        bool exists(const std::string& userId) const;

    private:
        DatabaseConnection* dbConnection_;
    };

    class ChartRepository {
    public:
        ChartRepository();
        ~ChartRepository();

        ChartRecord findById(const std::string& chartId) const;
        std::vector<ChartRecord> findByUserId(const std::string& userId) const;
        bool save(const ChartRecord& chart);
        bool update(const ChartRecord& chart);
        bool deleteChart(const std::string& chartId);
        int countByUserId(const std::string& userId) const;

    private:
        DatabaseConnection* dbConnection_;
        FileStorageManager* fileStorage_;
    };

    class TransactionRepository {
    public:
        TransactionRepository();
        ~TransactionRepository();

        TransactionRecord findById(const std::string& transactionId) const;
        std::vector<TransactionRecord> findByUserId(const std::string& userId) const;
        bool save(const TransactionRecord& transaction);
        bool update(const TransactionRecord& transaction);

    private:
        DatabaseConnection* dbConnection_;
    };

    class TemplateRepository {
    public:
        TemplateRepository();
        ~TemplateRepository();

        TemplateRecord findByChartType(const std::string& chartType) const;
        std::vector<TemplateRecord> findAll() const;
        bool save(const TemplateRecord& templateRecord);
        bool exists(const std::string& chartType) const;

    private:
        DatabaseConnection* dbConnection_;
    };

} // namespace Data

// =============================================================================
// BUSINESS TIER - Business logic, services, and domain models
// =============================================================================
namespace Business {

    class ValidationResult {
    public:
        ValidationResult();
        ~ValidationResult();

        bool isValid() const;
        void setValid(bool valid);
        std::vector<std::string> getErrors() const;
        void addError(const std::string& error);
        void clearErrors();

    private:
        bool valid_;
        std::vector<std::string> errors_;
    };

    class UserProfileModel {
    public:
        UserProfileModel();
        ~UserProfileModel();

        std::string getUserId() const;
        void setUserId(const std::string& userId);
        std::string getName() const;
        void setName(const std::string& name);
        std::string getEmail() const;
        void setEmail(const std::string& email);
        std::string getProfilePictureUrl() const;
        void setProfilePictureUrl(const std::string& url);
        int getRemainingQuota() const;
        void setRemainingQuota(int quota);
        std::time_t getAccountCreationTimestamp() const;
        void setAccountCreationTimestamp(std::time_t timestamp);
        std::time_t getLastLoginTimestamp() const;
        void setLastLoginTimestamp(std::time_t timestamp);

    private:
        std::string userId_;
        std::string name_;
        std::string email_;
        std::string profilePictureUrl_;
        int remainingQuota_;
        std::time_t accountCreationTimestamp_;
        std::time_t lastLoginTimestamp_;
    };

    class ChartModel {
    public:
        ChartModel();
        ~ChartModel();

        std::string getChartId() const;
        void setChartId(const std::string& chartId);
        std::string getUserId() const;
        void setUserId(const std::string& userId);
        std::string getChartType() const;
        void setChartType(const std::string& chartType);
        std::time_t getCreationDate() const;
        void setCreationDate(std::time_t date);
        std::string getHighchartsJson() const;
        void setHighchartsJson(const std::string& json);
        std::string getPreviewThumbnailUrl() const;
        void setPreviewThumbnailUrl(const std::string& url);
        std::vector<std::string> getAvailableFormats() const;
        void setAvailableFormats(const std::vector<std::string>& formats);

    private:
        std::string chartId_;
        std::string userId_;
        std::string chartType_;
        std::time_t creationDate_;
        std::string highchartsJson_;
        std::string previewThumbnailUrl_;
        std::vector<std::string> availableFormats_;
    };

    class QuotaPackageModel {
    public:
        QuotaPackageModel();
        ~QuotaPackageModel();

        std::string getPackageId() const;
        void setPackageId(const std::string& packageId);
        int getQuotaCount() const;
        void setQuotaCount(int count);
        double getPrice() const;
        void setPrice(double price);
        std::string getCurrency() const;
        void setCurrency(const std::string& currency);
        std::string getDescription() const;
        void setDescription(const std::string& description);

    private:
        std::string packageId_;
        int quotaCount_;
        double price_;
        std::string currency_;
        std::string description_;
    };

    class TransactionModel {
    public:
        TransactionModel();
        ~TransactionModel();

        std::string getTransactionId() const;
        void setTransactionId(const std::string& transactionId);
        std::string getUserId() const;
        void setUserId(const std::string& userId);
        int getQuotasPurchased() const;
        void setQuotasPurchased(int quotas);
        double getAmountPaid() const;
        void setAmountPaid(double amount);
        std::string getStatus() const;
        void setStatus(const std::string& status);
        std::time_t getTimestamp() const;
        void setTimestamp(std::time_t timestamp);
        std::string getPaymentGatewayReference() const;
        void setPaymentGatewayReference(const std::string& reference);

    private:
        std::string transactionId_;
        std::string userId_;
        int quotasPurchased_;
        double amountPaid_;
        std::string status_;
        std::time_t timestamp_;
        std::string paymentGatewayReference_;
    };

    class CsvTemplateModel {
    public:
        CsvTemplateModel();
        ~CsvTemplateModel();

        std::string getChartType() const;
        void setChartType(const std::string& chartType);
        std::string getCsvContent() const;
        void setCsvContent(const std::string& content);
        std::vector<std::string> getHeaders() const;
        void setHeaders(const std::vector<std::string>& headers);
        std::string getDescription() const;
        void setDescription(const std::string& description);

    private:
        std::string chartType_;
        std::string csvContent_;
        std::vector<std::string> headers_;
        std::string description_;
    };

    class AuthenticationService {
    public:
        AuthenticationService();
        ~AuthenticationService();

        UserProfileModel authenticateWithGoogle(const std::string& oauthCode);
        bool validateSession(const std::string& sessionToken);
        std::string createSession(const std::string& userId);
        void invalidateSession(const std::string& sessionToken);
        UserProfileModel getOrCreateUser(const std::string& googleId, const std::string& name,
                                         const std::string& email, const std::string& pictureUrl);

    private:
        Data::UserRepository* userRepository_;
        std::string googleClientId_;
        std::string googleClientSecret_;
    };

    class UserProfileService {
    public:
        UserProfileService();
        ~UserProfileService();

        UserProfileModel getProfile(const std::string& userId);
        bool updateLastLogin(const std::string& userId);
        int getRemainingQuota(const std::string& userId);
        bool hasAvailableQuota(const std::string& userId);
        bool decrementQuota(const std::string& userId);
        bool incrementQuota(const std::string& userId, int amount);

    private:
        Data::UserRepository* userRepository_;
    };

    class CsvValidator {
    public:
        CsvValidator();
        ~CsvValidator();

        ValidationResult validate(const std::string& csvContent, const std::string& chartType);
        bool validateHeaders(const std::vector<std::string>& headers, const std::string& chartType);
        bool validateDataTypes(const std::vector<std::vector<std::string>>& rows, const std::string& chartType);
        bool validateMandatoryFields(const std::vector<std::vector<std::string>>& rows, const std::string& chartType);
        std::vector<std::vector<std::string>> parseCsv(const std::string& csvContent);

    private:
        Data::TemplateRepository* templateRepository_;
    };

    class HighchartsRenderer {
    public:
        HighchartsRenderer();
        ~HighchartsRenderer();

        std::string generateChartJson(const std::string& chartType,
                                      const std::vector<std::vector<std::string>>& data);
        std::string renderPreview(const std::string& highchartsJson);
        std::string buildBasicLineConfig(const std::vector<std::vector<std::string>>& data);
        std::string buildLineWithAnnotationsConfig(const std::vector<std::vector<std::string>>& data);
        std::string buildBasicColumnConfig(const std::vector<std::vector<std::string>>& data);

    private:
        std::string highchartsLibraryPath_;
    };

    class ChartExporter {
    public:
        ChartExporter();
        ~ChartExporter();

        std::vector<unsigned char> exportToPdf(const std::string& highchartsJson);
        std::vector<unsigned char> exportToPng(const std::string& highchartsJson);
        std::vector<unsigned char> exportToSvg(const std::string& highchartsJson);
        std::vector<unsigned char> exportToHtml(const std::string& highchartsJson);
        std::vector<unsigned char> generateThumbnail(const std::string& highchartsJson);

    private:
        std::string exportServerUrl_;
    };

    class ChartGenerationService {
    public:
        ChartGenerationService();
        ~ChartGenerationService();

        ChartModel generateChart(const std::string& userId, const std::string& chartType,
                                 const std::string& csvContent);
        ValidationResult validateCsvForChart(const std::string& csvContent, const std::string& chartType);
        std::string renderChartPreview(const std::string& chartType, const std::string& csvContent);
        bool saveChartAllFormats(const std::string& chartId, const std::string& userId,
                                const std::string& highchartsJson);
        std::vector<ChartModel> getUserCharts(const std::string& userId);
        ChartModel getChartById(const std::string& chartId);
        std::vector<unsigned char> downloadChart(const std::string& chartId, const std::string& format);
        bool deleteChart(const std::string& chartId, const std::string& userId);

    private:
        Data::ChartRepository* chartRepository_;
        Data::FileStorageManager* fileStorage_;
        CsvValidator* csvValidator_;
        HighchartsRenderer* highchartsRenderer_;
        ChartExporter* chartExporter_;
        UserProfileService* userProfileService_;
    };

    class TemplateService {
    public:
        TemplateService();
        ~TemplateService();

        std::vector<std::string> getSupportedChartTypes();
        CsvTemplateModel getTemplate(const std::string& chartType);
        std::string generateCsvTemplateContent(const std::string& chartType);
        bool isChartTypeSupported(const std::string& chartType);

    private:
        Data::TemplateRepository* templateRepository_;
    };

    class QuotaService {
    public:
        QuotaService();
        ~QuotaService();

        std::vector<QuotaPackageModel> getAvailablePackages();
        bool checkQuotaAvailability(const std::string& userId);
        int getUserQuota(const std::string& userId);

    private:
        UserProfileService* userProfileService_;
    };

    class PaymentService {
    public:
        PaymentService();
        ~PaymentService();

        std::string initiatePayment(const std::string& userId, const std::string& packageId);
        TransactionModel processPaymentCallback(const std::string& paymentGatewayReference,
                                                const std::string& status);
        bool validatePayment(const std::string& transactionId);
        bool refundPayment(const std::string& transactionId);
        std::vector<TransactionModel> getUserTransactions(const std::string& userId);
        bool sendConfirmationEmail(const std::string& userId, const TransactionModel& transaction);

    private:
        Data::TransactionRepository* transactionRepository_;
        UserProfileService* userProfileService_;
        QuotaService* quotaService_;
        std::string paymentGatewayApiKey_;
        std::string paymentGatewayUrl_;
    };

} // namespace Business

// =============================================================================
// PRESENTATION TIER - Controllers, routing, request/response handling
// =============================================================================
namespace Presentation {

    class SessionManager {
    public:
        SessionManager();
        ~SessionManager();

        std::string createSession(const std::string& userId);
        std::string getUserIdFromSession(const std::string& sessionToken) const;
        bool isSessionValid(const std::string& sessionToken) const;
        void destroySession(const std::string& sessionToken);
        void refreshSession(const std::string& sessionToken);

    private:
        Business::AuthenticationService* authService_;
    };

    class RequestValidator {
    public:
        RequestValidator();
        ~RequestValidator();

        bool validateFileUpload(const std::string& fileName, size_t fileSize);
        bool validateChartType(const std::string& chartType);
        bool validateDownloadFormat(const std::string& format);
        bool validatePackageId(const std::string& packageId);
        bool validateSessionToken(const std::string& token);

    private:
        size_t maxFileSize_;
        std::vector<std::string> allowedFormats_;
        std::vector<std::string> allowedChartTypes_;
    };

    class ResponseFormatter {
    public:
        ResponseFormatter();
        ~ResponseFormatter();

        std::string formatJsonSuccess(const std::string& data);
        std::string formatJsonError(const std::string& errorMessage, int errorCode);
        std::string formatProfileResponse(const Business::UserProfileModel& profile);
        std::string formatChartListResponse(const std::vector<Business::ChartModel>& charts);
        std::string formatChartDetailResponse(const Business::ChartModel& chart);
        std::string formatQuotaPackagesResponse(const std::vector<Business::QuotaPackageModel>& packages);
        std::string formatTransactionResponse(const Business::TransactionModel& transaction);
        std::string formatValidationErrorResponse(const Business::ValidationResult& result);
        std::string formatTemplateListResponse(const std::vector<std::string>& chartTypes);

    private:
        std::string contentType_;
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
        AuthenticationController();
        ~AuthenticationController();

        std::string handleGoogleLogin(const std::string& oauthCode);
        std::string handleLogout(const std::string& sessionToken);
        std::string handleOAuthCallback(const std::string& code, const std::string& state);

    private:
        Business::AuthenticationService* authService_;
        SessionManager* sessionManager_;
        ResponseFormatter* responseFormatter_;
        RequestValidator* requestValidator_;
    };

    class ProfileDashboardController {
    public:
        ProfileDashboardController();
        ~ProfileDashboardController();

        std::string getProfile(const std::string& sessionToken);
        std::string getQuotaStatus(const std::string& sessionToken);
        std::string getAccountStatistics(const std::string& sessionToken);

    private:
        Business::UserProfileService* userProfileService_;
        Business::QuotaService* quotaService_;
        SessionManager* sessionManager_;
        ResponseFormatter* responseFormatter_;
        RequestValidator* requestValidator_;
    };

    class ChartManagementController {
    public:
        ChartManagementController();
        ~ChartManagementController();

        std::string getChartHistory(const std::string& sessionToken);
        std::string getChartDetail(const std::string& sessionToken, const std::string& chartId);
        std::string downloadChart(const std::string& sessionToken, const std::string& chartId,
                                  const std::string& format);
        std::string deleteChart(const std::string& sessionToken, const std::string& chartId);

    private:
        Business::ChartGenerationService* chartGenerationService_;
        SessionManager* sessionManager_;
        ResponseFormatter* responseFormatter_;
        RequestValidator* requestValidator_;
    };

    class ChartGeneratorController {
    public:
        ChartGeneratorController();
        ~ChartGeneratorController();

        std::string getSupportedChartTypes(const std::string& sessionToken);
        std::string downloadCsvTemplate(const std::string& sessionToken, const std::string& chartType);
        std::string uploadCsvAndValidate(const std::string& sessionToken, const std::string& chartType,
                                         const std::string& csvContent);
        std::string generateChartPreview(const std::string& sessionToken, const std::string& chartType,
                                         const std::string& csvContent);
        std::string confirmAndGenerateChart(const std::string& sessionToken, const std::string& chartType,
                                            const std::string& csvContent);

    private:
        Business::ChartGenerationService* chartGenerationService_;
        Business::TemplateService* templateService_;
        Business::QuotaService* quotaService_;
        SessionManager* sessionManager_;
        ResponseFormatter* responseFormatter_;
        RequestValidator* requestValidator_;
    };

    class QuotaStoreController {
    public:
        QuotaStoreController();
        ~QuotaStoreController();

        std::string getAvailablePackages(const std::string& sessionToken);
        std::string initiatePurchase(const std::string& sessionToken, const std::string& packageId);
        std::string handlePaymentCallback(const std::string& paymentReference, const std::string& status);
        std::string getTransactionHistory(const std::string& sessionToken);

    private:
        Business::PaymentService* paymentService_;
        Business::QuotaService* quotaService_;
        SessionManager* sessionManager_;
        ResponseFormatter* responseFormatter_;
        RequestValidator* requestValidator_;
    };

    class ApiRouter {
    public:
        ApiRouter();
        ~ApiRouter();

        void registerRoutes();
        std::string routeRequest(const std::string& method, const std::string& path,
                                 const std::string& body, const std::string& sessionToken);

    private:
        LandingPageController* landingPageController_;
        AuthenticationController* authController_;
        ProfileDashboardController* profileController_;
        ChartManagementController* chartManagementController_;
        ChartGeneratorController* chartGeneratorController_;
        QuotaStoreController* quotaStoreController_;
        SessionManager* sessionManager_;
    };

} // namespace Presentation

#endif // MYCHARTS_CLASS_DIAGRAM_H