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

// ===========================================================================
// DATA TIER - Persistence, storage, and data access
// ===========================================================================
namespace Data {

    enum class ChartType {
        BASIC_LINE,
        LINE_WITH_ANNOTATIONS,
        BASIC_COLUMN
    };

    enum class ExportFormat {
        PDF,
        PNG,
        SVG,
        HTML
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
        UserEntity findByGoogleId(const std::string& googleAccountId);
        UserEntity findByEmail(const std::string& email);
        void save(const UserEntity& user);
        void update(const UserEntity& user);
        void deleteUser(const std::string& userId);
        void updateLastLogin(const std::string& userId, std::time_t timestamp);
        void updateQuota(const std::string& userId, int newQuota);
    };

    class ChartRepository {
    public:
        ChartEntity findById(const std::string& chartId);
        std::vector<ChartEntity> findByUserId(const std::string& userId);
        void save(const ChartEntity& chart);
        void deleteChart(const std::string& chartId);
        std::vector<ChartEntity> findByUserIdPaginated(const std::string& userId, int page, int pageSize);
        int countByUserId(const std::string& userId);
    };

    class QuotaRepository {
    public:
        int getRemainingQuota(const std::string& userId);
        void deductQuota(const std::string& userId, int amount);
        void addQuota(const std::string& userId, int amount);
        void setQuota(const std::string& userId, int quota);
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
        std::string saveFile(const std::string& directory, const std::string& filename, const std::vector<char>& data);
        std::vector<char> readFile(const std::string& filePath);
        bool deleteFile(const std::string& filePath);
        bool fileExists(const std::string& filePath);
        std::string saveCsvFile(const std::string& userId, const std::string& filename, const std::vector<char>& data);
        std::string saveChartFile(const std::string& chartId, ExportFormat format, const std::vector<char>& data);
        std::string getTemplatePath(ChartType chartType);
    };

    class DatabaseConnection {
    public:
        void connect(const std::string& connectionString);
        void disconnect();
        bool isConnected();
        void beginTransaction();
        void commitTransaction();
        void rollbackTransaction();
    };

} // namespace Data

// ===========================================================================
// BUSINESS TIER - Business logic, services, validation
// ===========================================================================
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

    struct ChartResult {
        std::string chartId;
        std::string pdfPath;
        std::string pngPath;
        std::string svgPath;
        std::string htmlPath;
        std::string previewUrl;
    };

    struct DashboardItem {
        std::string chartId;
        std::string title;
        Data::ChartType chartType;
        std::string previewUrl;
        std::time_t createdAt;
    };

    struct QuotaPackage {
        std::string packageId;
        int quotaAmount;
        double price;
        std::string description;
    };

    struct PaymentRequest {
        std::string userId;
        std::string packageId;
        double amount;
        int quotaAmount;
    };

    struct PaymentResult {
        bool success;
        std::string transactionId;
        std::string message;
        std::string redirectUrl;
    };

    class AuthenticationService {
    private:
        Data::UserRepository* userRepository;

    public:
        GoogleAuthToken authenticateWithGoogle(const std::string& authorizationCode);
        GoogleUserInfo fetchGoogleUserInfo(const std::string& accessToken);
        UserProfile loginOrRegister(const GoogleUserInfo& googleUserInfo);
        bool validateToken(const std::string& token);
        void logout(const std::string& userId);
        std::string generateSessionToken(const std::string& userId);
    };

    class CsvValidationService {
    private:
        Data::CsvTemplateRepository* csvTemplateRepository;

    public:
        CsvValidationResult validate(const std::string& csvFilePath, Data::ChartType chartType);
        bool validateStructure(const std::vector<std::string>& headers, Data::ChartType chartType);
        bool validateDataTypes(const std::vector<std::vector<std::string>>& rows, const std::vector<std::string>& expectedTypes);
        bool validateMandatoryFields(const std::vector<std::vector<std::string>>& rows, const std::vector<std::string>& requiredColumns);
        std::vector<std::vector<std::string>> parseCsv(const std::string& csvFilePath);
    };

    class ChartGenerationService {
    private:
        Data::ChartRepository* chartRepository;
        Data::FileStorageManager* fileStorageManager;
        CsvValidationService* csvValidationService;
        QuotaManagementService* quotaManagementService;

    public:
        ChartResult generateChart(const ChartGenerationRequest& request);
        std::string renderHighchart(Data::ChartType chartType, const std::vector<std::vector<std::string>>& data);
        std::vector<char> exportToPdf(const std::string& htmlContent);
        std::vector<char> exportToPng(const std::string& htmlContent);
        std::vector<char> exportToSvg(const std::string& htmlContent);
        std::vector<char> exportToHtml(const std::string& htmlContent);
        void saveAllFormats(const std::string& chartId, const std::string& htmlContent);
    };

    class ChartExportService {
    private:
        Data::ChartRepository* chartRepository;
        Data::FileStorageManager* fileStorageManager;

    public:
        std::vector<char> downloadChart(const std::string& chartId, Data::ExportFormat format);
        bool deleteChart(const std::string& chartId, const std::string& userId);
        std::string getChartPreviewUrl(const std::string& chartId);
    };

    class QuotaManagementService {
    private:
        Data::QuotaRepository* quotaRepository;

    public:
        int getRemainingQuota(const std::string& userId);
        bool hasEnoughQuota(const std::string& userId, int required);
        void deductQuota(const std::string& userId, int amount);
        void addQuota(const std::string& userId, int amount);
        std::vector<QuotaPackage> getAvailablePackages();
    };

    class UserProfileService {
    private:
        Data::UserRepository* userRepository;
        QuotaManagementService* quotaManagementService;

    public:
        UserProfile getUserProfile(const std::string& userId);
        void updateProfileFromGoogle(const std::string& userId, const GoogleUserInfo& info);
        void updateLastLogin(const std::string& userId);
    };

    class PaymentService {
    private:
        Data::PaymentRepository* paymentRepository;
        QuotaManagementService* quotaManagementService;

    public:
        PaymentResult initiatePayment(const PaymentRequest& request);
        bool processPaymentCallback(const std::string& transactionId, const std::string& status);
        void confirmAndGrantQuota(const std::string& paymentId);
        std::vector<Data::PaymentEntity> getPaymentHistory(const std::string& userId);
    };

    class DashboardService {
    private:
        Data::ChartRepository* chartRepository;
        ChartExportService* chartExportService;

    public:
        std::vector<DashboardItem> getUserDashboard(const std::string& userId);
        std::vector<DashboardItem> getUserDashboardPaginated(const std::string& userId, int page, int pageSize);
        int getTotalChartCount(const std::string& userId);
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

// ===========================================================================
// PRESENTATION TIER - Controllers, views, UI interaction
// ===========================================================================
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

    struct FileUpload {
        std::string filename;
        std::string contentType;
        std::vector<char> data;
    };

    struct ChartFormData {
        std::string title;
        Data::ChartType chartType;
        FileUpload csvFile;
    };

    struct DashboardViewModel {
        std::vector<Business::DashboardItem> charts;
        int currentPage;
        int totalPages;
        int totalCharts;
    };

    struct ProfileViewModel {
        std::string name;
        std::string email;
        std::string profilePictureUrl;
        int remainingQuota;
        std::string accountCreatedAt;
        std::string lastLoginAt;
    };

    struct PaymentViewModel {
        std::vector<Business::QuotaPackage> packages;
        std::string selectedPackageId;
        std::string paymentRedirectUrl;
    };

    class LoginController {
    private:
        Business::AuthenticationService* authenticationService;

    public:
        HttpResponse showLoginPage(const HttpRequest& request);
        HttpResponse handleGoogleCallback(const HttpRequest& request);
        HttpResponse handleLogout(const HttpRequest& request);
        HttpResponse redirectToGoogleAuth(const HttpRequest& request);
    };

    class DashboardController {
    private:
        Business::DashboardService* dashboardService;
        Business::AuthenticationService* authenticationService;

    public:
        HttpResponse showDashboard(const HttpRequest& request);
        HttpResponse showDashboardPage(const HttpRequest& request, int page);
        HttpResponse deleteChart(const HttpRequest& request, const std::string& chartId);
    };

    class ChartController {
    private:
        Business::ChartGenerationService* chartGenerationService;
        Business::ChartExportService* chartExportService;
        Business::CsvValidationService* csvValidationService;
        Business::AuthenticationService* authenticationService;

    public:
        HttpResponse showChartCreationForm(const HttpRequest& request);
        HttpResponse uploadCsvAndGenerateChart(const HttpRequest& request, const ChartFormData& formData);
        HttpResponse downloadChart(const HttpRequest& request, const std::string& chartId, Data::ExportFormat format);
        HttpResponse deleteChart(const HttpRequest& request, const std::string& chartId);
        HttpResponse showChartPreview(const HttpRequest& request, const std::string& chartId);
    };

    class ProfileController {
    private:
        Business::UserProfileService* userProfileService;
        Business::AuthenticationService* authenticationService;

    public:
        HttpResponse showProfile(const HttpRequest& request);
        HttpResponse getProfileData(const HttpRequest& request);
    };

    class PaymentController {
    private:
        Business::PaymentService* paymentService;
        Business::QuotaManagementService* quotaManagementService;
        Business::AuthenticationService* authenticationService;

    public:
        HttpResponse showPaymentPage(const HttpRequest& request);
        HttpResponse initiatePayment(const HttpRequest& request, const std::string& packageId);
        HttpResponse handlePaymentCallback(const HttpRequest& request);
        HttpResponse showPaymentSuccess(const HttpRequest& request);
        HttpResponse showPaymentFailure(const HttpRequest& request);
    };

    class TemplateDownloadController {
    private:
        Business::TemplateService* templateService;
        Business::AuthenticationService* authenticationService;

    public:
        HttpResponse listTemplates(const HttpRequest& request);
        HttpResponse downloadTemplate(const HttpRequest& request, Data::ChartType chartType);
    };

    class ViewRenderer {
    public:
        HttpResponse renderDashboard(const DashboardViewModel& viewModel);
        HttpResponse renderProfile(const ProfileViewModel& viewModel);
        HttpResponse renderPaymentPage(const PaymentViewModel& viewModel);
        HttpResponse renderChartCreationForm(const std::vector<Data::CsvTemplateEntity>& templates);
        HttpResponse renderLoginPage();
        HttpResponse renderError(int statusCode, const std::string& message);
        HttpResponse renderValidationErrors(const Business::CsvValidationResult& validationResult);
        std::string renderTooltip(const std::string& message);
        std::string renderValidationHint(const std::string& fieldName, const std::string& hint);
    };

    class SessionMiddleware {
    private:
        Business::AuthenticationService* authenticationService;

    public:
        bool isAuthenticated(const HttpRequest& request);
        std::string getUserIdFromSession(const HttpRequest& request);
        HttpResponse redirectToLogin();
    };

    class SslConfiguration {
    public:
        void enableSsl(const std::string& certPath, const std::string& keyPath);
        bool isSslEnabled();
        std::string getCertificatePath();
        std::string getPrivateKeyPath();
    };

} // namespace Presentation

#endif // CLASS_DIAGRAM_H