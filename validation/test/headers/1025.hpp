#include <string>
#include <vector>
#include <map>
#include <memory>
#include <chrono>
#include <functional>

namespace Data {
    class UserEntity;
    class ChartTemplateEntity;
    class UploadedCSVDataEntity;
    class GeneratedChartEntity;
    class QuotaTransactionEntity;
    class ChartHistoryEntryEntity;

    // User profile data stored in database
    class UserEntity {
    public:
        std::string userId;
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

    // Chart template definitions (Basic line, Line with annotations, Basic column)
    class ChartTemplateEntity {
    public:
        int templateId;
        std::string name; // e.g., "Basic line", "Line with annotations", "Basic column"
        std::string csvHeaderPattern;
        std::map<std::string, std::string> columnTypeMap; // column name -> expected data type
        std::vector<std::string> mandatoryColumns;

        ChartTemplateEntity();
        virtual ~ChartTemplateEntity();
    };

    // Raw data parsed from uploaded CSV
    class UploadedCSVDataEntity {
    public:
        std::string userId;
        int templateId;
        std::vector<std::map<std::string, std::string>> rows; // each row is a map of column->value
        bool isValid;
        std::string validationError;

        UploadedCSVDataEntity();
        virtual ~UploadedCSVDataEntity();
    };

    // Persisted chart record
    class GeneratedChartEntity {
    public:
        int chartId;
        std::string userId;
        std::string title;
        std::string description;
        int templateId;
        std::string csvDataHash; // for deduplication
        std::map<std::string, std::string> outputFiles; // format -> file path (pdf, png, svg, html)
        std::chrono::system_clock::time_point creationTime;

        GeneratedChartEntity();
        virtual ~GeneratedChartEntity();
    };

    // Quota transaction log
    class QuotaTransactionEntity {
    public:
        int transactionId;
        std::string userId;
        int quotaChange; // positive for purchase, negative for chart creation
        std::string reason;
        std::chrono::system_clock::time_point timestamp;

        QuotaTransactionEntity();
        virtual ~QuotaTransactionEntity();
    };

    // Chart history view model (aggregation of GeneratedChartEntity + preview info)
    class ChartHistoryEntryEntity {
    public:
        int chartId;
        std::string userId;
        std::string title;
        std::string description;
        int templateId;
        std::chrono::system_clock::time_point creationTime;
        bool hasPreview; // whether preview image exists
        std::string previewPath;

        ChartHistoryEntryEntity();
        virtual ~ChartHistoryEntryEntity();
    };
}

namespace Business {
    class UserService;
    class ChartTemplateService;
    class CSVValidatorService;
    class ChartGeneratorService;
    class QuotaManagerService;
    class ChartStorageService;
    class PaymentGatewayService;
    class UserSessionService;

    // Handles user authentication, profile management
    class UserService {
    public:
        virtual bool authenticateWithGoogle(const std::string& googleToken) = 0;
        virtual Data::UserEntity* getUserByGoogleId(const std::string& googleId) = 0;
        virtual Data::UserEntity* getUserById(const std::string& userId) = 0;
        virtual void updateUserProfile(const Data::UserEntity& user) = 0;
        virtual int getRemainingQuota(const std::string& userId) = 0;
        virtual void recordLogin(const std::string& userId) = 0;

        virtual ~UserService();
    };

    // Manages chart templates
    class ChartTemplateService {
    public:
        virtual std::vector<Data::ChartTemplateEntity> getSupportedTemplates() = 0;
        virtual Data::ChartTemplateEntity* getTemplateById(int templateId) = 0;
        virtual bool validateCSVAgainstTemplate(const Data::UploadedCSVDataEntity& csvData, int templateId) = 0;

        virtual ~ChartTemplateService();
    };

    // Validates uploaded CSV files
    class CSVValidatorService {
    public:
        virtual Data::UploadedCSVDataEntity* parseCSV(const std::string& csvContent) = 0;
        virtual bool validateStructure(const Data::UploadedCSVDataEntity* csvData, int templateId) = 0;
        virtual bool validateDataTypes(const Data::UploadedCSVDataEntity* csvData, int templateId) = 0;
        virtual bool validateMandatoryFields(const Data::UploadedCSVDataEntity* csvData, int templateId) = 0;
        virtual std::string getValidationErrors() = 0;

        virtual ~CSVValidatorService();
    };

    // Generates charts using Highcharts backend
    class ChartGeneratorService {
    public:
        virtual bool generateChart(const Data::UploadedCSVDataEntity& csvData, int templateId) = 0;
        virtual bool exportChart(const std::string& chartId, const std::string& format) = 0;
        virtual bool saveChartToServer(const Data::GeneratedChartEntity& chart) = 0;

        virtual ~ChartGeneratorService();
    };

    // Manages user quotas and purchases
    class QuotaManagerService {
    public:
        virtual bool chargeQuota(const std::string& userId) = 0;
        virtual void refundQuota(const std::string& userId, int amount) = 0;
        virtual bool canCreateChart(const std::string& userId) = 0;
        virtual void recordQuotaTransaction(int transactionId, const std::string& userId, int quotaChange, const std::string& reason) = 0;
        virtual void updateRemainingQuota(const std::string& userId, int newQuota) = 0;

        virtual ~QuotaManagerService();
    };

    // Handles chart file storage (PDF, PNG, SVG, HTML)
    class ChartStorageService {
    public:
        virtual bool storeChartFile(const std::string& chartId, const std::string& format, const std::string& content) = 0;
        virtual bool retrieveChartFile(const std::string& chartId, const std::string& format, std::string& content) = 0;
        virtual bool deleteChart(const std::string& chartId) = 0;

        virtual ~ChartStorageService();
    };

    // Integrates with external payment gateway
    class PaymentGatewayService {
    public:
        virtual bool initiatePayment(const std::string& userId, int quotaAmount) = 0;
        virtual bool confirmPayment(const std::string& transactionId, const std::string& paymentProviderRef) = 0;
        virtual void creditQuotaOnPayment(const std::string& userId, int quotaAmount) = 0;

        virtual ~PaymentGatewayService();
    };

    // Manages user session state
    class UserSessionService {
    public:
        virtual bool createSession(const std::string& userId) = 0;
        virtual bool validateSession(const std::string& sessionId) = 0;
        virtual void endSession(const std::string& sessionId) = 0;

        virtual ~UserSessionService();
    };
}

namespace Presentation {
    class DashboardController;
    class ChartUploadView;
    class ChartPreviewView;
    class ProfileView;
    class QuotaPurchaseView;

    // Main dashboard controller
    class DashboardController {
    public:
        virtual void onChartUpload(const std::string& csvContent) = 0;
        virtual void onSelectTemplate(int templateId) = 0;
        virtual void onChartGenerationSuccess(const std::string& chartId) = 0;
        virtual void onDeleteChart(int chartId) = 0;
        virtual void onDownloadChart(int chartId, const std::string& format) = 0;
        virtual void onQuotaPurchaseRequest() = 0;
        virtual std::vector<Data::ChartHistoryEntryEntity> getChartHistory() = 0;

        virtual ~DashboardController();
    };

    // UI view for CSV upload
    class ChartUploadView {
    public:
        virtual void showTemplateDownloadLink(int templateId) = 0;
        virtual void showValidationErrors(const std::string& errors) = 0;
        virtual void enableUploadButton(bool enabled) = 0;

        virtual ~ChartUploadView();
    };

    // UI view for chart preview
    class ChartPreviewView {
    public:
        virtual void showChart(const std::string& chartId) = 0;
        virtual void showPreviewImage(const std::string& previewPath) = 0;
        virtual void enableDownloadButtons(bool enabled) = 0;

        virtual ~ChartPreviewView();
    };

    // UI view for user profile
    class ProfileView {
    public:
        virtual void displayUserProfile(const Data::UserEntity& user) = 0;
        virtual void updateQuotaDisplay(int remainingQuota) = 0;

        virtual ~ProfileView();
    };

    // UI view for quota purchase
    class QuotaPurchaseView {
    public:
        virtual void showPaymentOptions() = 0;
        virtual void displaySuccessMessage(const std::string& message) = 0;
        virtual void displayErrorMessage(const std::string& error) = 0;

        virtual ~QuotaPurchaseView();
    };
}