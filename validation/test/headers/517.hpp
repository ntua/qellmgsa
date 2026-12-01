#ifndef MICROSERVICES_CLASS_DIAGRAM_HPP
#define MICROSERVICES_CLASS_DIAGRAM_HPP

#include <string>
#include <vector>
#include <map>
#include <ctime> // For std::time_t

// Forward declarations for cross-namespace dependencies
// AuthService depends on UserProfileService
namespace UserProfileService {
    class UserProfileServiceFacade;
}

// UserProfileService depends on QuotaService
namespace QuotaService {
    class QuotaServiceFacade;
}

// PaymentService depends on QuotaService
// (QuotaServiceFacade already forward declared)

// TemplateService has no external dependencies for its facade

// ChartGenerationService depends on TemplateService, QuotaService, ChartStorageService, DashboardService
namespace TemplateService {
    class TemplateServiceFacade;
    class TemplateChartTypeModel; // Needed for ChartGenValidator
}
// (QuotaServiceFacade already forward declared)
namespace ChartStorageService {
    class ChartStorageServiceFacade;
}
namespace DashboardService {
    class DashboardServiceFacade;
}

// ChartStorageService has no external dependencies for its facade (it's a leaf service for storage)

// DashboardService depends on ChartStorageService
// (ChartStorageServiceFacade already forward declared)


// --- Microservice: AuthService ---
namespace AuthService {

    class AuthGoogleAuthenticator {
    public:
        std::string googleClientId;
        std::string googleClientSecret;

        std::string authenticate(const std::string& authCode); // Returns access token
        std::map<std::string, std::string> getGoogleUserInfo(const std::string& accessToken);
    };

    class AuthUserSessionManager {
    public:
        std::map<std::string, std::string> activeSessions; // sessionId -> userId

        std::string createSession(const std::string& userId); // Returns sessionId
        bool validateSession(const std::string& sessionId);
        void invalidateSession(const std::string& sessionId);
    };

    class AuthServiceFacade {
    public:
        AuthGoogleAuthenticator googleAuthenticator;
        AuthUserSessionManager sessionManager;
        UserProfileService::UserProfileServiceFacade* userProfileService; // Association: AuthService uses UserProfileService

        std::string loginWithGoogle(const std::string& authCode); // Returns sessionId
        void logout(const std::string& sessionId);
        std::string getCurrentUserId(const std::string& sessionId);
    };

} // namespace AuthService


// --- Microservice: UserProfileService ---
namespace UserProfileService {

    class UserProfileDataModel {
    public:
        std::string userId;
        std::string name;
        std::string email;
        std::string profilePictureUrl;
        std::time_t accountCreationTimestamp;
        std::time_t lastLoginTimestamp;
        int remainingQuota; // This might be retrieved from QuotaService
    };

    class UserProfileRepository {
    public:
        UserProfileDataModel findUserById(const std::string& userId);
        void saveUser(const UserProfileDataModel& userProfile);
        void updateUser(const UserProfileDataModel& userProfile);
    };

    class UserProfileServiceFacade {
    public:
        UserProfileRepository repository;
        QuotaService::QuotaServiceFacade* quotaService; // Association: UserProfileService uses QuotaService

        UserProfileDataModel createUserProfile(const std::string& userId, const std::string& name, const std::string& email, const std::string& profilePictureUrl);
        UserProfileDataModel getUserProfile(const std::string& userId);
        void updateLastLogin(const std::string& userId);
        void updateRemainingQuota(const std::string& userId, int newQuota);
    };

} // namespace UserProfileService


// --- Microservice: QuotaService ---
namespace QuotaService {

    class QuotaTransactionModel {
    public:
        std::string transactionId;
        std::string userId;
        int quotaChange;
        std::time_t timestamp;
        std::string type; // e.g., "CHARGE", "PURCHASE"
    };

    class QuotaRepository {
    public:
        int getRemainingQuota(const std::string& userId);
        void recordQuotaTransaction(const QuotaTransactionModel& transaction);
        void updateUserQuota(const std::string& userId, int newQuota); // Direct update for simplicity, could be derived from transactions
    };

    class QuotaServiceFacade {
    public:
        QuotaRepository repository;

        bool chargeQuota(const std::string& userId, int amount); // Returns true if successful, false if insufficient quota
        void addQuota(const std::string& userId, int amount);
        int getRemainingQuota(const std::string& userId);
    };

} // namespace QuotaService


// --- Microservice: PaymentService ---
namespace PaymentService {

    class PaymentTransactionModel {
    public:
        std::string transactionId;
        std::string userId;
        double amount;
        std::string currency;
        std::time_t timestamp;
        std::string status; // e.g., "PENDING", "COMPLETED", "FAILED"
        std::string paymentGatewayRef;
    };

    class PaymentGatewayIntegrator {
    public:
        std::string processPayment(const std::string& userId, double amount, const std::string& currency, const std::string& paymentToken); // Returns gateway reference
        bool verifyPayment(const std::string& paymentGatewayRef);
    };

    class PaymentRepository {
    public:
        void savePaymentTransaction(const PaymentTransactionModel& transaction);
        void updatePaymentTransactionStatus(const std::string& transactionId, const std::string& status);
        PaymentTransactionModel findTransactionById(const std::string& transactionId);
    };

    class PaymentServiceFacade {
    public:
        PaymentGatewayIntegrator gatewayIntegrator;
        PaymentRepository repository;
        QuotaService::QuotaServiceFacade* quotaService; // Association: PaymentService uses QuotaService

        std::string initiateQuotaPurchase(const std::string& userId, int quotaAmount, double price, const std::string& currency); // Returns transactionId
        bool completePayment(const std::string& transactionId, const std::string& paymentToken);
    };

} // namespace PaymentService


// --- Microservice: TemplateService ---
namespace TemplateService {

    class TemplateChartTypeModel {
    public:
        std::string typeId;
        std::string name;
        std::vector<std::string> requiredColumns;
        std::map<std::string, std::string> columnDataTypes; // column name -> data type (e.g., "string", "number")
    };

    class TemplateCSVGenerator {
    public:
        std::string generateCSVTemplate(const TemplateChartTypeModel& chartType);
    };

    class TemplateRepository {
    public:
        TemplateChartTypeModel getChartTypeTemplate(const std::string& typeId);
        std::vector<TemplateChartTypeModel> getAllChartTypes();
    };

    class TemplateServiceFacade {
    public:
        TemplateRepository repository;
        TemplateCSVGenerator csvGenerator;

        std::vector<TemplateChartTypeModel> getAvailableChartTemplates();
        std::string downloadCSVTemplate(const std::string& chartTypeId);
    };

} // namespace TemplateService


// --- Microservice: ChartGenerationService ---
namespace ChartGenerationService {

    class ChartGenChartDataModel {
    public:
        std::string chartId;
        std::string userId;
        std::string chartType;
        std::string chartTitle;
        std::map<std::string, std::vector<std::string>> data; // column name -> vector of values
    };

    class ChartGenCSVParser {
    public:
        std::map<std::string, std::vector<std::string>> parseCSV(const std::string& csvContent);
    };

    class ChartGenValidator {
    public:
        bool validateData(const std::map<std::string, std::vector<std::string>>& parsedData, const TemplateService::TemplateChartTypeModel& templateDef);
    };

    class ChartGenHighchartsRenderer {
    public:
        std::string renderChart(const ChartGenChartDataModel& chartData); // Returns Highcharts JSON config
    };

    class ChartGenerationServiceFacade {
    public:
        ChartGenCSVParser csvParser;
        ChartGenValidator validator;
        ChartGenHighchartsRenderer highchartsRenderer;
        TemplateService::TemplateServiceFacade* templateService; // Association: ChartGenerationService uses TemplateService
        QuotaService::QuotaServiceFacade* quotaService; // Association: ChartGenerationService uses QuotaService
        ChartStorageService::ChartStorageServiceFacade* chartStorageService; // Association: ChartGenerationService uses ChartStorageService
        DashboardService::DashboardServiceFacade* dashboardService; // Association: ChartGenerationService uses DashboardService

        std::string uploadAndGenerateChart(const std::string& userId, const std::string& chartType, const std::string& csvContent, const std::string& chartTitle); // Returns chartId
    };

} // namespace ChartGenerationService


// --- Microservice: ChartStorageService ---
namespace ChartStorageService {

    class ChartStorageFileModel {
    public:
        std::string fileId;
        std::string chartId;
        std::string format; // e.g., "PDF", "PNG", "SVG", "HTML"
        std::string filePath; // Path on server
        std::time_t creationTimestamp;
    };

    class ChartStorageRepository {
    public:
        void saveChartFile(const ChartStorageFileModel& fileMetadata, const std::string& fileContent);
        std::string getChartFileContent(const std::string& fileId);
        std::vector<ChartStorageFileModel> getChartFilesByChartId(const std::string& chartId);
        void deleteChartFile(const std::string& fileId);
        void deleteChartFilesByChartId(const std::string& chartId);
    };

    class ChartStorageFormatConverter {
    public:
        std::string convertToPdf(const std::string& highchartsJsonConfig);
        std::string convertToPng(const std::string& highchartsJsonConfig);
        std::string convertToSvg(const std::string& highchartsJsonConfig);
        std::string convertToHtml(const std::string& highchartsJsonConfig);
    };

    class ChartStorageServiceFacade {
    public:
        ChartStorageRepository repository;
        ChartStorageFormatConverter formatConverter;

        void saveChart(const std::string& chartId, const std::string& highchartsJsonConfig);
        std::string getChartFileContent(const std::string& chartId, const std::string& format);
        void deleteChart(const std::string& chartId);
        std::string getChartPreviewContent(const std::string& chartId); // Returns content of a default preview format (e.g., SVG)
    };

} // namespace ChartStorageService


// --- Microservice: DashboardService ---
namespace DashboardService {

    class DashboardChartHistoryModel {
    public:
        std::string chartId;
        std::string userId;
        std::string chartTitle;
        std::string chartType;
        std::time_t generationTimestamp;
        std::string previewImageUrl; // URL or base64 encoded image data
    };

    class DashboardChartHistoryRepository {
    public:
        void addChartToHistory(const DashboardChartHistoryModel& historyEntry);
        std::vector<DashboardChartHistoryModel> getChartHistory(const std::string& userId);
        void removeChartFromHistory(const std::string& chartId);
    };

    class DashboardChartPreviewGenerator {
    public:
        std::string generatePreview(const std::string& highchartsJsonConfig); // Returns image data (e.g., base64 PNG or SVG)
    };

    class DashboardServiceFacade {
    public:
        DashboardChartHistoryRepository historyRepository;
        DashboardChartPreviewGenerator previewGenerator;
        ChartStorageService::ChartStorageServiceFacade* chartStorageService; // Association: DashboardService uses ChartStorageService

        std::vector<DashboardChartHistoryModel> getUserChartHistory(const std::string& userId);
        std::string downloadChart(const std::string& userId, const std::string& chartId, const std::string& format);
        void deleteChart(const std::string& userId, const std::string& chartId);
        void addChartToHistory(const std::string& chartId, const std::string& userId, const std::string& chartTitle, const std::string& chartType, const std::string& highchartsJsonConfig);
    };

} // namespace DashboardService

#endif // MICROSERVICES_CLASS_DIAGRAM_HPP