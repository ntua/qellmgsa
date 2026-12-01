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
        std::time_t accountCreatedAt;
        std::time_t lastLoginAt;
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
        std::time_t paymentDate;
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
        void updateQuota(const std::string& userId, int newQuota);
    };

    class CsvTemplateRepository {
    public:
        CsvTemplateEntity findByChartType(ChartType chartType);
        std::vector<CsvTemplateEntity> findAll();
        void save(const CsvTemplateEntity& templateEntity);
    };

    class PaymentRepository {
    public:
        PaymentEntity findById(const std::string& paymentId);
        std::vector<PaymentEntity> findByUserId(const std::string& userId);
        void save(const PaymentEntity& payment);
        void updateStatus(const std::string& paymentId, const std::string& status);
    };

    class FileStorageManager {
    public:
        std::string saveFile(const std::string& filePath, const std::vector<char>& data);
        std::vector<char> readFile(const std::string& filePath);
        void deleteFile(const std::string& filePath);
        bool fileExists(const std::string& filePath);
        std::string generateStoragePath(const std::string& userId, const std::string& filename);
    };

    class DatabaseConnectionPool {
    public:
        void initialize(int poolSize);
        void* acquireConnection();
        void releaseConnection(void* connection);
        void shutdown();

    private:
        int maxPoolSize;
        int activeConnections;
        std::string connectionString;
    };

} // namespace Data

// =============================================================================
// BUSINESS TIER - Business logic, services, validation
// =============================================================================
namespace Business {

    struct GoogleAuthToken {
        std::string accessToken;
        std::string refreshToken;
        std::string idToken;
        std::time_t expiresAt;
    };

    struct GoogleUserInfo {
        std::string googleId;
        std::string name;
        std::string email;
        std::string pictureUrl;
    };

    struct UserProfile {
        std::string userId;
        std::string name;
        std::string email;
        std::string profilePictureUrl;
        int remainingQuota;
        std::time_t accountCreatedAt;
        std::time_t lastLoginAt;
    };

    struct CsvValidationResult {
        bool isValid;
        std::vector<std::string> errors;
        std::vector<std::string> warnings;
    };

    struct ChartGenerationRequest {
        std::string userId;
        Data::ChartType chartType;
        std::string csvFilePath;
        std::string title;
    };

    struct ChartGenerationResult {
        bool success;
        std::string chartId;
        std::string errorMessage;
        std::string previewUrl;
    };

    struct ChartDownloadResult {
        bool success;
        std::vector<char> fileData;
        std::string mimeType;
        std::string filename;
    };

    struct DashboardItem {
        std::string chartId;
        std::string title;
        Data::ChartType chartType;
        std::string previewUrl;
        std::time_t createdAt;
    };

    struct PaymentRequest {
        std::string userId;
        int quotaAmount;
        double totalPrice;
        std::string paymentMethodToken;
    };

    struct PaymentResult {
        bool success;
        std::string transactionId;
        std::string errorMessage;
        int quotasAdded;
    };

    class AuthenticationService {
    public:
        GoogleAuthToken authenticateWithGoogle(const std::string& authorizationCode);
        GoogleUserInfo fetchGoogleUserInfo(const std::string& accessToken);
        UserProfile loginOrRegister(const std::string& authorizationCode);
        bool validateSession(const std::string& sessionToken);
        void logout(const std::string& sessionToken);
        std::string createSession(const std::string& userId);

    private:
        Data::UserRepository* userRepository;
        std::string googleClientId;
        std::string googleClientSecret;
        std::string redirectUri;
    };

    class CsvValidationService {
    public:
        CsvValidationResult validate(const std::string& csvFilePath, Data::ChartType chartType);
        bool validateStructure(const std::vector<std::string>& headers, Data::ChartType chartType);
        bool validateDataTypes(const std::vector<std::vector<std::string>>& rows, const std::vector<std::string>& expectedTypes);
        bool validateMandatoryData(const std::vector<std::vector<std::string>>& rows);
        std::vector<std::vector<std::string>> parseCsv(const std::string& csvFilePath);

    private:
        Data::CsvTemplateRepository* csvTemplateRepository;
        Data::FileStorageManager* fileStorageManager;
    };

    class ChartGenerationService {
    public:
        ChartGenerationResult generateChart(const ChartGenerationRequest& request);
        std::string renderChartWithHighcharts(Data::ChartType chartType, const std::vector<std::vector<std::string>>& data);
        std::vector<char> exportToPdf(const std::string& chartHtml);
        std::vector<char> exportToPng(const std::string& chartHtml);
        std::vector<char> exportToSvg(const std::string& chartHtml);
        std::vector<char> exportToHtml(const std::string& chartHtml);
        std::string generatePreviewImage(const std::string& chartHtml);

    private:
        Data::ChartRepository* chartRepository;
        Data::FileStorageManager* fileStorageManager;
        CsvValidationService* csvValidationService;
        QuotaManagementService* quotaManagementService;
    };

    class ChartExportService {
    public:
        ChartDownloadResult downloadChart(const std::string& chartId, Data::ChartFormat format);
        bool deleteChart(const std::string& chartId, const std::string& userId);
        std::vector<char> getChartFile(const std::string& chartId, Data::ChartFormat format);

    private:
        Data::ChartRepository* chartRepository;
        Data::FileStorageManager* fileStorageManager;
    };

    class QuotaManagementService {
    public:
        bool hasAvailableQuota(const std::string& userId);
        int getRemainingQuota(const std::string& userId);
        bool deductQuota(const std::string& userId);
        void addQuota(const std::string& userId, int amount);
        double calculatePrice(int quotaAmount);

    private:
        Data::QuotaRepository* quotaRepository;
        double pricePerQuota;
    };

    class UserProfileService {
    public:
        UserProfile getProfile(const std::string& userId);
        void updateLastLogin(const std::string& userId);
        void updateProfileFromGoogle(const std::string& userId, const GoogleUserInfo& googleInfo);
        int getUserQuota(const std::string& userId);

    private:
        Data::UserRepository* userRepository;
        Data::QuotaRepository* quotaRepository;
    };

    class PaymentService {
    public:
        PaymentResult processPayment(const PaymentRequest& request);
        PaymentResult initiatePaymentGateway(const std::string& userId, int quotaAmount);
        bool verifyPaymentCallback(const std::string& transactionId, const std::string& signature);
        std::vector<Data::PaymentEntity> getPaymentHistory(const std::string& userId);

    private:
        Data::PaymentRepository* paymentRepository;
        QuotaManagementService* quotaManagementService;
        std::string paymentGatewayApiKey;
        std::string paymentGatewayUrl;
    };

    class DashboardService {
    public:
        std::vector<DashboardItem> getUserDashboard(const std::string& userId);
        DashboardItem getChartDetails(const std::string& chartId);
        int getTotalChartsCount(const std::string& userId);

    private:
        Data::ChartRepository* chartRepository;
        Data::FileStorageManager* fileStorageManager;
    };

    class TemplateService {
    public:
        std::vector<char> downloadTemplate(Data::ChartType chartType);
        std::vector<Data::CsvTemplateEntity> getAvailableTemplates();
        std::string getTemplateName(Data::ChartType chartType);

    private:
        Data::CsvTemplateRepository* csvTemplateRepository;
        Data::FileStorageManager* fileStorageManager;
    };

} // namespace Business

// =============================================================================
// PRESENTATION TIER - Controllers, views, UI interaction
// =============================================================================
namespace Presentation {

    struct HttpRequest {
        std::string method;
        std::string path;
        std::vector<std::pair<std::string, std::string>> headers;
        std::vector<std::pair<std::string, std::string>> queryParams;
        std::vector<char> body;
        std::string sessionToken;
    };

    struct HttpResponse {
        int statusCode;
        std::vector<std::pair<std::string, std::string>> headers;
        std::vector<char> body;
        std::string contentType;
    };

    struct UploadedFile {
        std::string originalFilename;
        std::string tempFilePath;
        std::string contentType;
        long fileSize;
    };

    class SessionManager {
    public:
        std::string createSession(const std::string& userId);
        std::string getUserIdFromSession(const std::string& sessionToken);
        bool isSessionValid(const std::string& sessionToken);
        void invalidateSession(const std::string& sessionToken);

    private:
        int sessionTimeoutSeconds;
    };

    class SslMiddleware {
    public:
        bool enforceHttps(const HttpRequest& request);
        HttpResponse redirectToHttps(const HttpRequest& request);
    };

    class AuthenticationMiddleware {
    public:
        bool isAuthenticated(const HttpRequest& request);
        HttpResponse redirectToLogin(const HttpRequest& request);
        std::string extractUserId(const HttpRequest& request);

    private:
        SessionManager* sessionManager;
    };

    class ViewRenderer {
    public:
        HttpResponse renderLoginPage();
        HttpResponse renderDashboardPage(const std::vector<Business::DashboardItem>& items, const Business::UserProfile& profile);
        HttpResponse renderProfilePage(const Business::UserProfile& profile);
        HttpResponse renderChartUploadPage(const std::vector<Data::CsvTemplateEntity>& templates);
        HttpResponse renderPaymentPage(int currentQuota, double pricePerQuota);
        HttpResponse renderErrorPage(const std::string& errorMessage);
        HttpResponse renderValidationErrorPage(const Business::CsvValidationResult& validationResult);
    };

    class LoginController {
    public:
        HttpResponse showLoginPage(const HttpRequest& request);
        HttpResponse handleGoogleCallback(const HttpRequest& request);
        HttpResponse handleLogout(const HttpRequest& request);

    private:
        Business::AuthenticationService* authenticationService;
        SessionManager* sessionManager;
        ViewRenderer* viewRenderer;
    };

    class DashboardController {
    public:
        HttpResponse showDashboard(const HttpRequest& request);
        HttpResponse getChartPreview(const HttpRequest& request);

    private:
        Business::DashboardService* dashboardService;
        Business::UserProfileService* userProfileService;
        AuthenticationMiddleware* authMiddleware;
        ViewRenderer* viewRenderer;
    };

    class ChartController {
    public:
        HttpResponse showUploadForm(const HttpRequest& request);
        HttpResponse handleCsvUpload(const HttpRequest& request, const UploadedFile& file);
        HttpResponse generateChart(const HttpRequest& request);
        HttpResponse downloadChart(const HttpRequest& request);
        HttpResponse deleteChart(const HttpRequest& request);

    private:
        Business::ChartGenerationService* chartGenerationService;
        Business::CsvValidationService* csvValidationService;
        Business::ChartExportService* chartExportService;
        Business::QuotaManagementService* quotaManagementService;
        AuthenticationMiddleware* authMiddleware;
        ViewRenderer* viewRenderer;
    };

    class TemplateDownloadController {
    public:
        HttpResponse listTemplates(const HttpRequest& request);
        HttpResponse downloadTemplate(const HttpRequest& request);

    private:
        Business::TemplateService* templateService;
        AuthenticationMiddleware* authMiddleware;
        ViewRenderer* viewRenderer;
    };

    class ProfileController {
    public:
        HttpResponse showProfile(const HttpRequest& request);
        HttpResponse getQuotaInfo(const HttpRequest& request);

    private:
        Business::UserProfileService* userProfileService;
        AuthenticationMiddleware* authMiddleware;
        ViewRenderer* viewRenderer;
    };

    class PaymentController {
    public:
        HttpResponse showPaymentPage(const HttpRequest& request);
        HttpResponse initiatePayment(const HttpRequest& request);
        HttpResponse handlePaymentCallback(const HttpRequest& request);
        HttpResponse getPaymentHistory(const HttpRequest& request);

    private:
        Business::PaymentService* paymentService;
        Business::QuotaManagementService* quotaManagementService;
        AuthenticationMiddleware* authMiddleware;
        ViewRenderer* viewRenderer;
    };

    class ApplicationRouter {
    public:
        HttpResponse routeRequest(const HttpRequest& request);
        void registerRoute(const std::string& method, const std::string& path, const std::string& controllerAction);

    private:
        LoginController* loginController;
        DashboardController* dashboardController;
        ChartController* chartController;
        TemplateDownloadController* templateDownloadController;
        ProfileController* profileController;
        PaymentController* paymentController;
        SslMiddleware* sslMiddleware;
        AuthenticationMiddleware* authMiddleware;
    };

} // namespace Presentation

#endif // CLASS_DIAGRAM_H