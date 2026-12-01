#ifndef CHART_GENERATOR_SYSTEM_H
#define CHART_GENERATOR_SYSTEM_H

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

    class DataChart {
    public:
        int chartId;
        std::string userEmail;
        std::string chartType;
        std::string csvData;
        std::time_t creationTimestamp;
        std::unordered_map<std::string, std::string> filePaths; // format -> path

        DataChart();
        void addFilePath(const std::string& format, const std::string& path);
    };

    class DataCsvTemplate {
    public:
        std::string chartType;
        std::string templateContent;
        std::vector<std::string> requiredColumns;
        std::vector<std::string> dataTypeRules;

        DataCsvTemplate();
        bool validateStructure(const std::string& csvData) const;
        bool validateDataTypes(const std::string& csvData) const;
    };

    class DataQuotaTransaction {
    public:
        int transactionId;
        std::string userEmail;
        int quotaChange;
        std::string paymentReference;
        std::time_t transactionTimestamp;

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

        DataPayment();
    };

    class DataChartRepository {
    public:
        virtual ~DataChartRepository() = default;
        virtual void saveChart(const DataChart& chart) = 0;
        virtual std::vector<DataChart> getUserCharts(const std::string& email) = 0;
        virtual void deleteChart(int chartId) = 0;
        virtual DataChart getChartById(int chartId) = 0;
    };

    class DataUserRepository {
    public:
        virtual ~DataUserRepository() = default;
        virtual void saveUserProfile(const DataUserProfile& profile) = 0;
        virtual DataUserProfile getUserProfile(const std::string& email) = 0;
        virtual void updateUserProfile(const DataUserProfile& profile) = 0;
    };

    class DataTemplateRepository {
    public:
        virtual ~DataTemplateRepository() = default;
        virtual DataCsvTemplate getTemplateByType(const std::string& chartType) = 0;
    };

    class DataQuotaRepository {
    public:
        virtual ~DataQuotaRepository() = default;
        virtual void recordQuotaTransaction(const DataQuotaTransaction& transaction) = 0;
        virtual int getRemainingQuota(const std::string& email) = 0;
    };

    class DataPaymentRepository {
    public:
        virtual ~DataPaymentRepository() = default;
        virtual void recordPayment(const DataPayment& payment) = 0;
        virtual DataPayment getPaymentById(const std::string& paymentId) = 0;
    };

}

namespace Business {

    class BusinessAuthenticationService {
    public:
        virtual ~BusinessAuthenticationService() = default;
        virtual std::string authenticateWithGoogle(const std::string& googleToken) = 0;
        virtual Data::DataUserProfile getOrCreateUserProfile(const std::string& email) = 0;
    };

    class BusinessChartTemplateService {
    public:
        BusinessChartTemplateService(std::shared_ptr<Data::DataTemplateRepository> templateRepo);
        std::string getTemplateContent(const std::string& chartType);
        bool validateCsvAgainstTemplate(const std::string& chartType, const std::string& csvData);

    private:
        std::shared_ptr<Data::DataTemplateRepository> templateRepository;
    };

    class BusinessChartGenerationService {
    public:
        BusinessChartGenerationService(
            std::shared_ptr<Data::DataChartRepository> chartRepo,
            std::shared_ptr<Data::DataUserRepository> userRepo,
            std::shared_ptr<Data::DataQuotaRepository> quotaRepo
        );

        std::unordered_map<std::string, std::string> generateChart(
            const std::string& userEmail,
            const std::string& chartType,
            const std::string& csvData
        );

        bool checkQuota(const std::string& userEmail);
        void deductQuota(const std::string& userEmail);

    private:
        std::shared_ptr<Data::DataChartRepository> chartRepository;
        std::shared_ptr<Data::DataUserRepository> userRepository;
        std::shared_ptr<Data::DataQuotaRepository> quotaRepository;
    };

    class BusinessUserProfileService {
    public:
        BusinessUserProfileService(
            std::shared_ptr<Data::DataUserRepository> userRepo,
            std::shared_ptr<Data::DataQuotaRepository> quotaRepo
        );

        Data::DataUserProfile getUserProfile(const std::string& email);
        void updateUserProfile(const Data::DataUserProfile& profile);
        int getRemainingQuota(const std::string& email);

    private:
        std::shared_ptr<Data::DataUserRepository> userRepository;
        std::shared_ptr<Data::DataQuotaRepository> quotaRepository;
    };

    class BusinessQuotaService {
    public:
        BusinessQuotaService(
            std::shared_ptr<Data::DataQuotaRepository> quotaRepo,
            std::shared_ptr<Data::DataPaymentRepository> paymentRepo
        );

        bool purchaseQuota(const std::string& userEmail, int quotaAmount, const std::string& paymentId);
        int getRemainingQuota(const std::string& userEmail);

    private:
        std::shared_ptr<Data::DataQuotaRepository> quotaRepository;
        std::shared_ptr<Data::DataPaymentRepository> paymentRepository;
    };

    class BusinessPaymentService {
    public:
        virtual ~BusinessPaymentService() = default;
        virtual std::string processPayment(const std::string& userEmail, double amount, const std::string& currency) = 0;
        virtual bool verifyPayment(const std::string& paymentId) = 0;
    };

    class BusinessChartHistoryService {
    public:
        BusinessChartHistoryService(std::shared_ptr<Data::DataChartRepository> chartRepo);
        std::vector<Data::DataChart> getUserChartHistory(const std::string& email);
        void deleteChart(int chartId, const std::string& userEmail);

    private:
        std::shared_ptr<Data::DataChartRepository> chartRepository;
    };

}

namespace Presentation {

    class PresentationUserController {
    public:
        PresentationUserController(
            std::shared_ptr<Business::BusinessAuthenticationService> authService,
            std::shared_ptr<Business::BusinessUserProfileService> profileService
        );

        std::string loginWithGoogle(const std::string& googleToken);
        Data::DataUserProfile getUserProfile(const std::string& email);
        int getRemainingQuota(const std::string& email);

    private:
        std::shared_ptr<Business::BusinessAuthenticationService> authenticationService;
        std::shared_ptr<Business::BusinessUserProfileService> userProfileService;
    };

    class PresentationChartController {
    public:
        PresentationChartController(
            std::shared_ptr<Business::BusinessChartTemplateService> templateService,
            std::shared_ptr<Business::BusinessChartGenerationService> generationService,
            std::shared_ptr<Business::BusinessChartHistoryService> historyService
        );

        std::string getTemplate(const std::string& chartType);
        std::unordered_map<std::string, std::string> generateChart(
            const std::string& userEmail,
            const std::string& chartType,
            const std::string& csvData
        );
        std::vector<Data::DataChart> getChartHistory(const std::string& email);
        void deleteChart(int chartId, const std::string& email);

    private:
        std::shared_ptr<Business::BusinessChartTemplateService> templateService;
        std::shared_ptr<Business::BusinessChartGenerationService> generationService;
        std::shared_ptr<Business::BusinessChartHistoryService> historyService;
    };

    class PresentationQuotaController {
    public:
        PresentationQuotaController(
            std::shared_ptr<Business::BusinessQuotaService> quotaService,
            std::shared_ptr<Business::BusinessPaymentService> paymentService
        );

        bool purchaseQuota(const std::string& userEmail, int quotaAmount, double amount, const std::string& currency);
        int getRemainingQuota(const std::string& email);

    private:
        std::shared_ptr<Business::BusinessQuotaService> quotaService;
        std::shared_ptr<Business::BusinessPaymentService> paymentService;
    };

    class PresentationDashboardView {
    public:
        void displayUserProfile(const Data::DataUserProfile& profile);
        void displayChartHistory(const std::vector<Data::DataChart>& charts);
        void displayChartPreview(const Data::DataChart& chart);
        void displayQuotaStatus(int remainingQuota);
        void displayError(const std::string& message);
    };

}

#endif // CHART_GENERATOR_SYSTEM_H