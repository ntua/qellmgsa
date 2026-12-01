#ifndef CHART_GENERATOR_H
#define CHART_GENERATOR_H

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
        time_t accountCreationTimestamp;
        time_t lastLoginTimestamp;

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
        std::string pdfPath;
        std::string pngPath;
        std::string svgPath;
        std::string htmlPath;
        time_t creationTimestamp;

        DataChart();
        void setPaths(const std::string& pdf, const std::string& png, const std::string& svg, const std::string& html);
    };

    class DataCSVTemplate {
    public:
        std::string chartType;
        std::string templateStructure;
        std::vector<std::string> mandatoryFields;
        std::unordered_map<std::string, std::string> dataTypeRequirements;

        DataCSVTemplate();
        bool validateCSVStructure(const std::string& csvData) const;
    };

    class DataQuotaTransaction {
    public:
        int transactionId;
        std::string userEmail;
        int quotaChange;
        std::string paymentReference;
        time_t transactionTimestamp;

        DataQuotaTransaction();
    };

    class DataPayment {
    public:
        std::string paymentId;
        std::string userEmail;
        double amount;
        std::string status;
        time_t paymentTimestamp;

        DataPayment();
    };

    class DataChartRepository {
    public:
        virtual ~DataChartRepository() = default;
        virtual void saveChart(const DataChart& chart) = 0;
        virtual std::vector<DataChart> getUserCharts(const std::string& userEmail) = 0;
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

    class DataQuotaRepository {
    public:
        virtual ~DataQuotaRepository() = default;
        virtual void recordQuotaTransaction(const DataQuotaTransaction& transaction) = 0;
        virtual int getRemainingQuota(const std::string& userEmail) = 0;
    };

    class DataPaymentRepository {
    public:
        virtual ~DataPaymentRepository() = default;
        virtual void savePayment(const DataPayment& payment) = 0;
        virtual DataPayment getPayment(const std::string& paymentId) = 0;
    };

    class DataTemplateRepository {
    public:
        virtual ~DataTemplateRepository() = default;
        virtual DataCSVTemplate getTemplate(const std::string& chartType) = 0;
        virtual std::vector<std::string> getAvailableChartTypes() = 0;
    };
}

namespace Business {

    class BusinessAuthenticationService {
    public:
        virtual ~BusinessAuthenticationService() = default;
        virtual std::unique_ptr<Data::DataUserProfile> authenticateWithGoogle(const std::string& googleToken) = 0;
    };

    class BusinessChartService {
    public:
        virtual ~BusinessChartService() = default;
        virtual std::string generateCSVTemplate(const std::string& chartType) = 0;
        virtual bool validateCSVData(const std::string& csvData, const std::string& chartType) = 0;
        virtual std::unique_ptr<Data::DataChart> generateChart(const std::string& userEmail, const std::string& chartType, const std::string& csvData) = 0;
        virtual void saveChartFormats(int chartId, const std::string& pdf, const std::string& png, const std::string& svg, const std::string& html) = 0;
    };

    class BusinessQuotaService {
    public:
        virtual ~BusinessQuotaService() = default;
        virtual bool checkQuota(const std::string& userEmail) = 0;
        virtual void deductQuota(const std::string& userEmail) = 0;
        virtual void addQuota(const std::string& userEmail, int amount) = 0;
        virtual int getRemainingQuota(const std::string& userEmail) = 0;
    };

    class BusinessPaymentService {
    public:
        virtual ~BusinessPaymentService() = default;
        virtual std::string initiatePayment(const std::string& userEmail, double amount) = 0;
        virtual bool completePayment(const std::string& paymentId) = 0;
    };

    class BusinessUserProfileService {
    public:
        virtual ~BusinessUserProfileService() = default;
        virtual std::unique_ptr<Data::DataUserProfile> getUserProfile(const std::string& userEmail) = 0;
        virtual void updateUserProfile(const Data::DataUserProfile& profile) = 0;
    };

    class BusinessChartHistoryService {
    public:
        virtual ~BusinessChartHistoryService() = default;
        virtual std::vector<Data::DataChart> getUserChartHistory(const std::string& userEmail) = 0;
        virtual void deleteChart(int chartId) = 0;
    };

    class BusinessHighchartsGenerator {
    public:
        virtual ~BusinessHighchartsGenerator() = default;
        virtual std::string generateChartHTML(const std::string& chartType, const std::string& csvData) = 0;
        virtual std::string generateChartPDF(const std::string& htmlContent) = 0;
        virtual std::string generateChartPNG(const std::string& htmlContent) = 0;
        virtual std::string generateChartSVG(const std::string& htmlContent) = 0;
    };

    class BusinessCSVValidator {
    public:
        virtual ~BusinessCSVValidator() = default;
        virtual bool validateAgainstTemplate(const std::string& csvData, const Data::DataCSVTemplate& templateData) = 0;
    };
}

namespace Presentation {

    class PresentationUserController {
    public:
        virtual ~PresentationUserController() = default;
        virtual std::string authenticateUser(const std::string& googleToken) = 0;
        virtual std::string getUserProfile(const std::string& userEmail) = 0;
        virtual std::string updateUserProfile(const std::string& userEmail, const std::string& profileData) = 0;
    };

    class PresentationChartController {
    public:
        virtual ~PresentationChartController() = default;
        virtual std::string getCSVTemplate(const std::string& chartType) = 0;
        virtual std::string uploadCSVData(const std::string& userEmail, const std::string& chartType, const std::string& csvData) = 0;
        virtual std::string getChartHistory(const std::string& userEmail) = 0;
        virtual std::string downloadChart(int chartId, const std::string& format) = 0;
        virtual std::string deleteChart(int chartId) = 0;
    };

    class PresentationQuotaController {
    public:
        virtual ~PresentationQuotaController() = default;
        virtual std::string getRemainingQuota(const std::string& userEmail) = 0;
        virtual std::string purchaseQuota(const std::string& userEmail, int amount) = 0;
    };

    class PresentationDashboardView {
    public:
        virtual ~PresentationDashboardView() = default;
        virtual std::string renderDashboard(const std::string& userEmail) = 0;
        virtual std::string renderChartPreview(const Data::DataChart& chart) = 0;
    };

    class PresentationAuthenticationView {
    public:
        virtual ~PresentationAuthenticationView() = default;
        virtual std::string renderLoginPage() = 0;
        virtual std::string renderAuthSuccess(const std::string& userEmail) = 0;
    };

    class PresentationChartGenerationView {
    public:
        virtual ~PresentationChartGenerationView() = default;
        virtual std::string renderTemplateDownloadPage(const std::vector<std::string>& chartTypes) = 0;
        virtual std::string renderCSVUploadPage(const std::string& chartType) = 0;
        virtual std::string renderChartGenerationResult(const Data::DataChart& chart) = 0;
        virtual std::string renderValidationError(const std::string& errorMessage) = 0;
    };

    class PresentationProfileView {
    public:
        virtual ~PresentationProfileView() = default;
        virtual std::string renderProfilePage(const Data::DataUserProfile& profile) = 0;
    };

    class PresentationQuotaView {
    public:
        virtual ~PresentationQuotaView() = default;
        virtual std::string renderQuotaPage(int remainingQuota) = 0;
        virtual std::string renderPurchaseQuotaPage() = 0;
        virtual std::string renderPurchaseSuccess(const std::string& paymentReference) = 0;
    };
}

#endif // CHART_GENERATOR_H