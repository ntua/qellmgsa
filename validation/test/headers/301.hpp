#ifndef CLASS_DIAGRAM_H
#define CLASS_DIAGRAM_H

#include <string>
#include <vector>
#include <ctime>

// Forward declarations for cross-namespace dependencies
namespace Data {
    class UserRepository;
    class ChartRepository;
    class QuotaRepository;
    class CsvTemplateRepository;
    class PaymentRepository;
    class FileStorageManager;
}

namespace Business {
    class AuthenticationService;
    class ChartGenerationService;
    class CsvValidationService;
    class QuotaManagementService;
    class UserProfileService;
    class PaymentService;
    class DashboardService;
    class TemplateService;
    class ChartExportService;
}

namespace Presentation {
    class LoginController;
    class DashboardController;
    class ChartController;
    class ProfileController;
    class PaymentController;
    class TemplateDownloadController;
    class ViewRenderer;
}

// =============================================================================
// DATA TIER - Persistence, storage, and data access
// =============================================================================
namespace Data {

    enum class ChartFormat {
        PDF,
        PNG,
        SVG,
        HTML
    };

    enum class ChartType {
        BASIC_LINE,
        LINE_WITH_ANNOTATIONS,
        BASIC_COLUMN
    };

    class UserEntity {
    public:
        std::string userId;
        std::string name;
        std::string email;
        std::string profilePictureUrl;
        std::string googleAccountId;
        int remainingQuota;
        std::time_t accountCreationTimestamp;
        std::time_t lastLoginTimestamp;
    };

    class ChartEntity {
    public:
        std::string chartId;
        std::string userId;
        std::string title;
        ChartType chartType;
        std::string csvDataPath;
        std::string pdfPath;
        std::string pngPath;
        std::string svgPath;
        std::string htmlPath;
        std::string previewImagePath;
        std::time_t createdAt;
    };

    class PaymentEntity {
    public:
        std::string paymentId;
        std::string userId;
        double amount;
        int quotasPurchased;
        std::string transactionReference;
        std::string status;
        std::time_t paymentTimestamp;
    };

    class CsvTemplateEntity {
    public:
        std::string templateId;
        ChartType chartType;
        std::string templateFilePath;
        std::string templateName;
        std::vector<std::string> requiredColumns;
        std::vector<std::string> columnDataTypes;
    };

    class UserRepository {
    public:
        UserEntity findById(const std::string& userId);
        UserEntity findByGoogleAccountId(const std::string& googleId);
        UserEntity findByEmail(const std::string& email);
        void save(const UserEntity& user);
        void update(const UserEntity& user);
        void deleteUser(const std::string& userId);
        bool exists(const std::string& googleAccountId);
        void updateLastLogin(const std::string& userId, std::time_t timestamp);
        void updateQuota(const std::string& userId, int newQuota);
    };

    class ChartRepository {
    public:
        ChartEntity findById(const std::string& chartId);
        std::vector<ChartEntity> findByUserId(const std::string& userId);
        void save(const ChartEntity& chart);
        void update(const ChartEntity& chart);
        void deleteChart(const std::string& chartId);
        int countByUserId(const std::string& userId);
    };

    class QuotaRepository {
    public:
        int getRemainingQuota(const std::string& userId);
        void deductQuota(const std::string& userId, int amount);
        void addQuota(const std::string& userId, int amount);
        void setQuota(const std::string& userId, int quota);
    };

    class PaymentRepository {
    public:
        PaymentEntity findById(const std::string& paymentId);
        std::vector<PaymentEntity> findByUserId(const std::string& userId);
        void save(const PaymentEntity& payment);
        void updateStatus(const std::string& paymentId, const std::string& status);
    };

    class CsvTemplateRepository {
    public:
        CsvTemplateEntity findByChartType(ChartType chartType);
        std::vector<CsvTemplateEntity> findAll();
        void save(const CsvTemplateEntity& templateEntity);
    };

    class FileStorageManager {
    public:
        std::string saveFile(const std::string& directory, const std::string& filename, const std::vector<char>& data);
        std::vector<char> readFile(const std::string& filePath);
        bool deleteFile(const std::string& filePath);
        bool fileExists(const std::string& filePath);
        std::string generateFilePath(const std::string& userId, const std::string& chartId, ChartFormat format);
        std::string saveCsvUpload(const std::string& userId, const std::string& filename, const std::vector<char>& data);
    };

    class DatabaseConnectionPool {
    public:
        void initialize(const std::string& connectionString, int poolSize);
        void* acquireConnection();
        void releaseConnection(void* connection);
        void shutdown();
        int getActiveConnections();
        int getAvailableConnections();
    };

} // namespace Data

// =============================================================================
// BUSINESS TIER - Business logic, services, and processing
// =============================================================================
namespace Business {

    class GoogleAuthCredentials {
    public:
        std::string accessToken;
        std::string refreshToken;
        std::string googleUserId;
        std::string userName;
        std::string userEmail;
        std::string profilePictureUrl;
        std::time_t tokenExpiry;
    };

    class UserProfile {
    public:
        std::string userId;
        std::string name;
        std::string email;
        std::string profilePictureUrl;
        int remainingQuota;
        std::time_t accountCreationTimestamp;
        std::time_t lastLoginTimestamp;
    };

    class CsvValidationResult {
    public:
        bool isValid;
        std::vector<std::string> errors;
        std::vector<std::string> warnings;
        int rowCount;
        int columnCount;
    };

    class ChartGenerationRequest {
    public:
        std::string userId;
        Data::ChartType chartType;
        std::string csvFilePath;
        std::string chartTitle;
    };

    class GeneratedChartResult {
    public:
        std::string chartId;
        std::string pdfPath;
        std::string pngPath;
        std::string svgPath;
        std::string htmlPath;
        std::string previewPath;
        bool success;
        std::string errorMessage;
    };

    class ChartHistoryItem {
    public:
        std::string chartId;
        std::string title;
        Data::ChartType chartType;
        std::string previewImagePath;
        std::time_t createdAt;
    };

    class QuotaPurchaseRequest {
    public:
        std::string userId;
        int quotaAmount;
        double paymentAmount;
        std::string paymentMethodToken;
    };

    class PaymentResult {
    public:
        bool success;
        std::string transactionId;
        std::string errorMessage;
        int quotasAdded;
    };

    class AuthenticationService {
    private:
        Data::UserRepository* userRepository;

    public:
        GoogleAuthCredentials authenticateWithGoogle(const std::string& authorizationCode);
        UserProfile loginOrRegister(const GoogleAuthCredentials& credentials);
        bool validateSession(const std::string& sessionToken);
        void logout(const std::string& sessionToken);
        std::string createSessionToken(const std::string& userId);
        bool refreshGoogleToken(const std::string& refreshToken);
    };

    class CsvValidationService {
    private:
        Data::CsvTemplateRepository* csvTemplateRepository;

    public:
        CsvValidationResult validateCsvFile(const std::string& csvFilePath, Data::ChartType chartType);
        bool validateStructure(const std::vector<std::string>& headers, Data::ChartType chartType);
        bool validateDataTypes(const std::vector<std::vector<std::string>>& rows, const std::vector<std::string>& expectedTypes);
        bool validateMandatoryData(const std::vector<std::vector<std::string>>& rows, const std::vector<std::string>& requiredColumns);
        std::vector<std::vector<std::string>> parseCsvFile(const std::string& csvFilePath);
    };

    class ChartGenerationService {
    private:
        Data::ChartRepository* chartRepository;
        Data::FileStorageManager* fileStorageManager;
        CsvValidationService* csvValidationService;
        QuotaManagementService* quotaManagementService;

    public:
        GeneratedChartResult generateChart(const ChartGenerationRequest& request);
        std::string renderHighchart(Data::ChartType chartType, const std::vector<std::vector<std::string>>& data);
        std::string exportToPdf(const std::string& htmlContent);
        std::string exportToPng(const std::string& htmlContent);
        std::string exportToSvg(const std::string& htmlContent);
        std::string exportToHtml(const std::string& htmlContent);
        std::string generatePreviewImage(const std::string& htmlContent);
    };

    class ChartExportService {
    private:
        Data::ChartRepository* chartRepository;
        Data::FileStorageManager* fileStorageManager;

    public:
        std::vector<char> downloadChart(const std::string& chartId, Data::ChartFormat format);
        bool deleteChart(const std::string& chartId, const std::string& userId);
        std::string getChartFilePath(const std::string& chartId, Data::ChartFormat format);
    };

    class QuotaManagementService {
    private:
        Data::QuotaRepository* quotaRepository;

    public:
        int getRemainingQuota(const std::string& userId);
        bool hasEnoughQuota(const std::string& userId, int required);
        void deductQuota(const std::string& userId, int amount);
        void addQuota(const std::string& userId, int amount);
        double calculatePrice(int quotaAmount);
    };

    class PaymentService {
    private:
        Data::PaymentRepository* paymentRepository;
        QuotaManagementService* quotaManagementService;

    public:
        PaymentResult processPayment(const QuotaPurchaseRequest& request);
        bool verifyPaymentGatewayCallback(const std::string& transactionId, const std::string& signature);
        PaymentResult initiatePayment(const std::string& userId, int quotaAmount, const std::string& paymentToken);
        std::vector<Data::PaymentEntity> getPaymentHistory(const std::string& userId);
        void handlePaymentWebhook(const std::string& payload);
    };

    class UserProfileService {
    private:
        Data::UserRepository* userRepository;
        QuotaManagementService* quotaManagementService;

    public:
        UserProfile getUserProfile(const std::string& userId);
        void updateProfileFromGoogle(const std::string& userId, const GoogleAuthCredentials& credentials);
        void updateLastLogin(const std::string& userId);
        int getUserQuota(const std::string& userId);
    };

    class DashboardService {
    private:
        Data::ChartRepository* chartRepository;

    public:
        std::vector<ChartHistoryItem> getChartHistory(const std::string& userId);
        ChartHistoryItem getChartDetails(const std::string& chartId);
        int getTotalChartsCount(const std::string& userId);
    };

    class TemplateService {
    private:
        Data::CsvTemplateRepository* csvTemplateRepository;
        Data::FileStorageManager* fileStorageManager;

    public:
        std::vector<char> downloadTemplate(Data::ChartType chartType);
        std::vector<Data::CsvTemplateEntity> getAvailableTemplates();
        std::string getTemplateName(Data::ChartType chartType);
    };

} // namespace Business

// =============================================================================
// PRESENTATION TIER - Controllers, views, and UI interaction
// =============================================================================
namespace Presentation {

    class HttpRequest {
    public:
        std::string method;
        std::string path;
        std::string body;
        std::vector<std::pair<std::string, std::string>> headers;
        std::vector<std::pair<std::string, std::string>> queryParams;
        std::string sessionToken;
        std::string getHeader(const std::string& name);
        std::string getParam(const std::string& name);
    };

    class HttpResponse {
    public:
        int statusCode;
        std::string body;
        std::string contentType;
        std::vector<std::pair<std::string, std::string>> headers;
        void setHeader(const std::string& name, const std::string& value);
        void setJsonBody(const std::string& json);
        void setFileBody(const std::vector<char>& fileData, const std::string& mimeType, const std::string& filename);
        void redirect(const std::string& url);
    };

    class SessionContext {
    public:
        std::string sessionId;
        std::string userId;
        std::string userName;
        std::string userEmail;
        bool isAuthenticated;
        std::time_t sessionCreated;
        std::time_t sessionExpiry;
    };

    class ViewRenderer {
    public:
        std::string renderLoginPage();
        std::string renderDashboardPage(const std::vector<Business::ChartHistoryItem>& charts, const Business::UserProfile& profile);
        std::string renderProfilePage(const Business::UserProfile& profile);
        std::string renderChartUploadPage(const std::vector<Data::CsvTemplateEntity>& templates);
        std::string renderChartPreviewPage(const Business::GeneratedChartResult& chart);
        std::string renderPaymentPage(int currentQuota, double pricePerQuota);
        std::string renderErrorPage(const std::string& errorMessage);
        std::string renderValidationErrorsPage(const Business::CsvValidationResult& validationResult);
    };

    class LoginController {
    private:
        Business::AuthenticationService* authenticationService;
        Business::UserProfileService* userProfileService;
        ViewRenderer* viewRenderer;

    public:
        HttpResponse showLoginPage(const HttpRequest& request);
        HttpResponse handleGoogleCallback(const HttpRequest& request);
        HttpResponse handleLogout(const HttpRequest& request);
        SessionContext createSession(const Business::UserProfile& profile);
    };

    class DashboardController {
    private:
        Business::DashboardService* dashboardService;
        Business::UserProfileService* userProfileService;
        ViewRenderer* viewRenderer;

    public:
        HttpResponse showDashboard(const HttpRequest& request);
        HttpResponse getChartHistory(const HttpRequest& request);
    };

    class ChartController {
    private:
        Business::ChartGenerationService* chartGenerationService;
        Business::CsvValidationService* csvValidationService;
        Business::ChartExportService* chartExportService;
        Business::QuotaManagementService* quotaManagementService;
        ViewRenderer* viewRenderer;

    public:
        HttpResponse showUploadPage(const HttpRequest& request);
        HttpResponse uploadCsvFile(const HttpRequest& request);
        HttpResponse generateChart(const HttpRequest& request);
        HttpResponse downloadChart(const HttpRequest& request);
        HttpResponse deleteChart(const HttpRequest& request);
        HttpResponse previewChart(const HttpRequest& request);
    };

    class ProfileController {
    private:
        Business::UserProfileService* userProfileService;
        ViewRenderer* viewRenderer;

    public:
        HttpResponse showProfile(const HttpRequest& request);
        HttpResponse getQuotaInfo(const HttpRequest& request);
    };

    class PaymentController {
    private:
        Business::PaymentService* paymentService;
        Business::QuotaManagementService* quotaManagementService;
        ViewRenderer* viewRenderer;

    public:
        HttpResponse showPaymentPage(const HttpRequest& request);
        HttpResponse initiateQuotaPurchase(const HttpRequest& request);
        HttpResponse handlePaymentCallback(const HttpRequest& request);
        HttpResponse handlePaymentWebhook(const HttpRequest& request);
        HttpResponse getPaymentHistory(const HttpRequest& request);
    };

    class TemplateDownloadController {
    private:
        Business::TemplateService* templateService;
        ViewRenderer* viewRenderer;

    public:
        HttpResponse downloadCsvTemplate(const HttpRequest& request);
        HttpResponse listAvailableTemplates(const HttpRequest& request);
    };

    class AuthenticationMiddleware {
    private:
        Business::AuthenticationService* authenticationService;

    public:
        bool authenticate(const HttpRequest& request, SessionContext& context);
        bool isPublicRoute(const std::string& path);
        HttpResponse redirectToLogin();
    };

    class SslConfiguration {
    public:
        std::string certificatePath;
        std::string privateKeyPath;
        std::string cipherSuites;
        bool enforceHttps;

        void initialize(const std::string& certPath, const std::string& keyPath);
        bool validateCertificate();
    };

} // namespace Presentation

#endif // CLASS_DIAGRAM_H