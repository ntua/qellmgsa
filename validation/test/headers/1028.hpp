#include <string>
#include <vector>
#include <map>
#include <memory>
#include <chrono>
#include <functional>

namespace Data {
    class UserEntity;
    class ChartEntity;
    class QuotaEntity;
    class TemplateEntity;
    class PaymentTransactionEntity;

    // User profile data stored in database
    class UserEntity {
    public:
        std::string googleId;
        std::string name;
        std::string email;
        std::string profilePictureUrl;
        int remainingQuota;
        std::chrono::system_clock::time_point accountCreationTime;
        std::chrono::system_clock::time_point lastLoginTime;

        UserEntity();
        virtual ~UserEntity();
    };

    // Chart record stored in database
    class ChartEntity {
    public:
        int id;
        std::string userId;
        std::string chartTitle;
        std::string chartType; // "Basic line", "Line with annotations", "Basic column"
        std::string csvDataPath;
        std::map<std::string, std::string> generatedFiles; // format -> file path
        std::chrono::system_clock::time_point creationTime;

        ChartEntity();
        virtual ~ChartEntity();
    };

    // Quota purchase/usage record
    class QuotaEntity {
    public:
        int id;
        std::string userId;
        int amount;
        bool isPurchase; // true if purchase, false if usage
        std::chrono::system_clock::time_point timestamp;

        QuotaEntity();
        virtual ~QuotaEntity();
    };

    // Chart template definition
    class TemplateEntity {
    public:
        std::string chartType;
        std::string csvHeader;
        std::map<std::string, std::string> columnTypes; // column name -> type
        std::vector<std::string> mandatoryColumns;

        TemplateEntity();
        virtual ~TemplateEntity();
    };

    // Payment transaction record
    class PaymentTransactionEntity {
    public:
        int id;
        std::string userId;
        double amount;
        std::string paymentGatewayId;
        std::chrono::system_clock::time_point timestamp;

        PaymentTransactionEntity();
        virtual ~PaymentTransactionEntity();
    };
}

namespace Business {
    class UserService;
    class ChartService;
    class QuotaService;
    class TemplateValidationService;
    class ChartGenerationService;
    class FileStorageService;
    class PaymentService;

    // Handles user authentication and profile management
    class UserService {
    public:
        virtual bool authenticateGoogleUser(const std::string& googleToken) = 0;
        virtual Data::UserEntity* getUserProfile(const std::string& userId) = 0;
        virtual void updateUserProfile(Data::UserEntity* user) = 0;
        virtual bool recordLogin(const std::string& userId) = 0;

        virtual ~UserService();
    };

    // Manages chart lifecycle operations
    class ChartService {
    public:
        virtual Data::ChartEntity* createChart(const std::string& userId, const std::string& chartTitle, 
                                               const std::string& chartType) = 0;
        virtual Data::ChartEntity* getChart(const std::string& chartId) = 0;
        virtual std::vector<Data::ChartEntity*> getUserCharts(const std::string& userId) = 0;
        virtual bool deleteChart(const std::string& chartId) = 0;

        virtual ~ChartService();
    };

    // Handles quota management and charging
    class QuotaService {
    public:
        virtual int getRemainingQuota(const std::string& userId) = 0;
        virtual bool chargeQuota(const std::string& userId) = 0;
        virtual void addQuota(const std::string& userId, int amount) = 0;
        virtual bool hasSufficientQuota(const std::string& userId, int required) = 0;

        virtual ~QuotaService();
    };

    // Validates CSV against templates
    class TemplateValidationService {
    public:
        virtual bool validateCSVAgainstTemplate(const std::string& csvContent, 
                                                const std::string& chartType) = 0;
        virtual std::vector<std::string> getValidationErrors(const std::string& csvContent,
                                                              const std::string& chartType) = 0;
        virtual Data::TemplateEntity* getTemplate(const std::string& chartType) = 0;

        virtual ~TemplateValidationService();
    };

    // Generates charts using Highcharts backend
    class ChartGenerationService {
    public:
        virtual bool generateChart(const std::string& csvDataPath, 
                                   const std::string& chartType,
                                   const std::string& outputDirectory) = 0;
        virtual bool generatePDF(const std::string& chartId, const std::string& outputPath) = 0;
        virtual bool generatePNG(const std::string& chartId, const std::string& outputPath) = 0;
        virtual bool generateSVG(const std::string& chartId, const std::string& outputPath) = 0;
        virtual bool generateHTML(const std::string& chartId, const std::string& outputPath) = 0;

        virtual ~ChartGenerationService();
    };

    // Handles file storage operations
    class FileStorageService {
    public:
        virtual std::string saveFile(const std::string& content, const std::string& extension) = 0;
        virtual std::string saveCSV(const std::string& csvContent, const std::string& userId) = 0;
        virtual std::string readFile(const std::string& filePath) = 0;
        virtual bool deleteFile(const std::string& filePath) = 0;

        virtual ~FileStorageService();
    };

    // Handles payment processing
    class PaymentService {
    public:
        virtual bool processPayment(double amount, const std::string& userId) = 0;
        virtual Data::PaymentTransactionEntity* recordTransaction(double amount, 
                                                                   const std::string& userId,
                                                                   const std::string& gatewayId) = 0;
        virtual bool verifyPayment(const std::string& transactionId) = 0;

        virtual ~PaymentService();
    };
}

namespace Presentation {
    class UserAuthController;
    class ChartUploadController;
    class ChartGenerationController;
    class DashboardViewController;
    class QuotaManagementView;
    class ProfileViewController;

    // Handles user authentication UI flow
    class UserAuthController {
    public:
        virtual void initiateGoogleLogin() = 0;
        virtual void handleGoogleCallback(const std::string& token) = 0;
        virtual void displayUserProfile() = 0;

        virtual ~UserAuthController();
    };

    // Manages CSV upload and template download UI
    class ChartUploadController {
    public:
        virtual void requestTemplateDownload(const std::string& chartType) = 0;
        virtual void handleCSVUpload(const std::string& csvFilePath) = 0;
        virtual void validateAndProcessCSV(const std::string& csvContent, 
                                           const std::string& chartType) = 0;

        virtual ~ChartUploadController();
    };

    // Handles chart generation UI flow
    class ChartGenerationController {
    public:
        virtual void initiateChartGeneration(const std::string& csvDataPath, 
                                             const std::string& chartType) = 0;
        virtual void displayChartPreview(const std::string& chartId) = 0;
        virtual void downloadChart(const std::string& chartId, const std::string& format) = 0;

        virtual ~ChartGenerationController();
    };

    // Renders dashboard with chart history
    class DashboardViewController {
    public:
        virtual void loadUserCharts(const std::string& userId) = 0;
        virtual void displayChartList() = 0;
        virtual void handleChartSelection(const std::string& chartId) = 0;

        virtual ~DashboardViewController();
    };

    // Manages quota display and purchase UI
    class QuotaManagementView {
    public:
        virtual void updateQuotaDisplay(int remaining) = 0;
        virtual void initiateQuotaPurchase() = 0;
        virtual void displayPaymentOptions(double amount) = 0;

        virtual ~QuotaManagementView();
    };

    // Displays user profile information
    class ProfileViewController {
    public:
        virtual void loadUserProfile(const std::string& userId) = 0;
        virtual void displayProfileInfo() = 0;

        virtual ~ProfileViewController();
    };
}