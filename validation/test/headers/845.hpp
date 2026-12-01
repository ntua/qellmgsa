#ifndef CHART_GENERATION_SYSTEM_H
#define CHART_GENERATION_SYSTEM_H

#include <string>
#include <vector>
#include <memory>
#include <ctime>
#include <unordered_map>

namespace Data {

    class DataUserProfile {
    public:
        std::string name;
        std::string profilePictureUrl;
        std::string email;
        int remainingQuota;
        std::time_t accountCreationTimestamp;
        std::time_t lastLoginTimestamp;

        DataUserProfile();
        void updateLastLogin();
        void updateQuota(int delta);
    };

    class DataChartHistory {
    public:
        int chartId;
        std::string userEmail;
        std::string chartType;
        std::string previewUrl;
        std::time_t creationTimestamp;
        std::vector<std::string> fileFormats;

        DataChartHistory();
    };

    class DataCSVTemplate {
    public:
        std::string chartType;
        std::vector<std::string> requiredColumns;
        std::unordered_map<std::string, std::string> columnDataTypes;

        DataCSVTemplate();
        bool validateTemplateStructure(const std::vector<std::string>& columns) const;
    };

    class DataUploadedCSV {
    public:
        std::string fileId;
        std::string userEmail;
        std::string filePath;
        std::string chartType;
        std::time_t uploadTimestamp;
        bool isValidated;
        std::vector<std::string> validationErrors;

        DataUploadedCSV();
        void markAsValidated(bool isValid, const std::vector<std::string>& errors);
    };

    class DataChartStorage {
    public:
        int chartId;
        std::string userEmail;
        std::string chartType;
        std::string dataJson;
        std::string pdfPath;
        std::string pngPath;
        std::string svgPath;
        std::string htmlPath;
        std::time_t creationTimestamp;

        DataChartStorage();
    };

    class DataQuotaTransaction {
    public:
        int transactionId;
        std::string userEmail;
        int quotaChange;
        std::string transactionType;
        std::time_t transactionTimestamp;
        std::string paymentReference;

        DataQuotaTransaction();
    };

    class DataPayment {
    public:
        std::string paymentId;
        std::string userEmail;
        double amount;
        std::string currency;
        std::string status;
        std::time_t paymentTimestamp;
        std::string gatewayReference;

        DataPayment();
    };

    class DataRepository {
    public:
        virtual ~DataRepository() = default;
        virtual std::unique_ptr<DataUserProfile> getUserProfile(const std::string& email) = 0;
        virtual void saveUserProfile(const DataUserProfile& profile) = 0;
        virtual std::vector<DataChartHistory> getUserChartHistory(const std::string& email) = 0;
        virtual void saveChartHistory(const DataChartHistory& history) = 0;
        virtual std::unique_ptr<DataUploadedCSV> getUploadedCSV(const std::string& fileId) = 0;
        virtual void saveUploadedCSV(const DataUploadedCSV& csv) = 0;
        virtual std::unique_ptr<DataChartStorage> getChartStorage(int chartId) = 0;
        virtual void saveChartStorage(const DataChartStorage& chart) = 0;
        virtual void saveQuotaTransaction(const DataQuotaTransaction& transaction) = 0;
        virtual void savePayment(const DataPayment& payment) = 0;
        virtual std::vector<DataCSVTemplate> getAllTemplates() = 0;
    };

}

namespace Business {

    class BusinessAuthenticationService {
    public:
        virtual ~BusinessAuthenticationService() = default;
        virtual std::unique_ptr<Data::DataUserProfile> authenticateWithGoogle(const std::string& googleToken) = 0;
    };

    class BusinessCSVTemplateManager {
    public:
        BusinessCSVTemplateManager(std::shared_ptr<Data::DataRepository> repo);
        std::vector<std::string> getAvailableChartTypes() const;
        std::string generateCSVTemplate(const std::string& chartType) const;
        bool validateCSVStructure(const std::string& filePath, const std::string& chartType) const;

    private:
        std::shared_ptr<Data::DataRepository> repository;
    };

    class BusinessCSVProcessor {
    public:
        BusinessCSVProcessor(std::shared_ptr<Data::DataRepository> repo);
        std::string processUploadedCSV(const std::string& filePath, const std::string& userEmail, const std::string& chartType);
        bool validateCSVData(const std::string& fileId) const;

    private:
        std::shared_ptr<Data::DataRepository> repository;
    };

    class BusinessChartGenerator {
    public:
        BusinessChartGenerator(std::shared_ptr<Data::DataRepository> repo);
        std::string generateChartJson(const std::string& fileId);
        bool saveChartToFormats(int chartId, const std::string& jsonData);
        std::string getChartPreviewUrl(int chartId) const;

    private:
        std::shared_ptr<Data::DataRepository> repository;
    };

    class BusinessQuotaManager {
    public:
        BusinessQuotaManager(std::shared_ptr<Data::DataRepository> repo);
        bool checkQuota(const std::string& userEmail) const;
        bool deductQuota(const std::string& userEmail, int amount);
        void addQuota(const std::string& userEmail, int amount);
        int getRemainingQuota(const std::string& userEmail) const;

    private:
        std::shared_ptr<Data::DataRepository> repository;
    };

    class BusinessPaymentService {
    public:
        BusinessPaymentService(std::shared_ptr<Data::DataRepository> repo);
        std::string initiatePayment(const std::string& userEmail, double amount, const std::string& currency);
        bool completePayment(const std::string& paymentId, const std::string& gatewayReference);
        bool refundPayment(const std::string& paymentId);

    private:
        std::shared_ptr<Data::DataRepository> repository;
    };

    class BusinessChartHistoryManager {
    public:
        BusinessChartHistoryManager(std::shared_ptr<Data::DataRepository> repo);
        std::vector<Data::DataChartHistory> getUserChartHistory(const std::string& userEmail) const;
        void addChartToHistory(const std::string& userEmail, const std::string& chartType, const std::vector<std::string>& formats);
        bool deleteChartFromHistory(int chartId, const std::string& userEmail);

    private:
        std::shared_ptr<Data::DataRepository> repository;
    };

    class BusinessUserProfileManager {
    public:
        BusinessUserProfileManager(std::shared_ptr<Data::DataRepository> repo);
        std::unique_ptr<Data::DataUserProfile> getUserProfile(const std::string& userEmail) const;
        void updateUserProfile(const Data::DataUserProfile& profile);

    private:
        std::shared_ptr<Data::DataRepository> repository;
    };

}

namespace Presentation {

    class PresentationDashboardController {
    public:
        PresentationDashboardController(
            std::shared_ptr<Business::BusinessChartHistoryManager> historyManager,
            std::shared_ptr<Business::BusinessUserProfileManager> profileManager
        );
        std::string renderDashboard(const std::string& userEmail);
        std::string getChartPreview(int chartId) const;

    private:
        std::shared_ptr<Business::BusinessChartHistoryManager> historyManager;
        std::shared_ptr<Business::BusinessUserProfileManager> profileManager;
    };

    class PresentationChartGenerationController {
    public:
        PresentationChartGenerationController(
            std::shared_ptr<Business::BusinessCSVProcessor> csvProcessor,
            std::shared_ptr<Business::BusinessChartGenerator> chartGenerator,
            std::shared_ptr<Business::BusinessQuotaManager> quotaManager,
            std::shared_ptr<Business::BusinessCSVTemplateManager> templateManager
        );
        std::string handleCSVUpload(const std::string& filePath, const std::string& userEmail, const std::string& chartType);
        std::string generateChart(const std::string& fileId, const std::string& userEmail);
        std::string downloadChart(int chartId, const std::string& format, const std::string& userEmail);
        std::string getCSVTemplate(const std::string& chartType);

    private:
        std::shared_ptr<Business::BusinessCSVProcessor> csvProcessor;
        std::shared_ptr<Business::BusinessChartGenerator> chartGenerator;
        std::shared_ptr<Business::BusinessQuotaManager> quotaManager;
        std::shared_ptr<Business::BusinessCSVTemplateManager> templateManager;
    };

    class PresentationUserProfileController {
    public:
        PresentationUserProfileController(
            std::shared_ptr<Business::BusinessUserProfileManager> profileManager,
            std::shared_ptr<Business::BusinessQuotaManager> quotaManager,
            std::shared_ptr<Business::BusinessPaymentService> paymentService
        );
        std::string renderProfilePage(const std::string& userEmail);
        std::string initiateQuotaPurchase(const std::string& userEmail, int quotaAmount, double price);
        std::string getRemainingQuota(const std::string& userEmail);

    private:
        std::shared_ptr<Business::BusinessUserProfileManager> profileManager;
        std::shared_ptr<Business::BusinessQuotaManager> quotaManager;
        std::shared_ptr<Business::BusinessPaymentService> paymentService;
    };

    class PresentationAuthenticationController {
    public:
        PresentationAuthenticationController(std::shared_ptr<Business::BusinessAuthenticationService> authService);
        std::string handleGoogleAuthentication(const std::string& googleToken);
        std::string getCurrentUserEmail() const;

    private:
        std::shared_ptr<Business::BusinessAuthenticationService> authService;
        std::string currentUserEmail;
    };

    class PresentationMainController {
    public:
        PresentationMainController(
            std::shared_ptr<PresentationAuthenticationController> authController,
            std::shared_ptr<PresentationDashboardController> dashboardController,
            std::shared_ptr<PresentationChartGenerationController> chartController,
            std::shared_ptr<PresentationUserProfileController> profileController
        );
        std::string handleRequest(const std::string& requestType, const std::unordered_map<std::string, std::string>& params);

    private:
        std::shared_ptr<PresentationAuthenticationController> authController;
        std::shared_ptr<PresentationDashboardController> dashboardController;
        std::shared_ptr<PresentationChartGenerationController> chartController;
        std::shared_ptr<PresentationUserProfileController> profileController;
    };

}

#endif // CHART_GENERATION_SYSTEM_H