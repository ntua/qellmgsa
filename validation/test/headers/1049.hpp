#include <string>
#include <vector>
#include <map>
#include <ctime>
#include <memory>

namespace Data {
    // Forward declarations
    class ChartTemplate;
    class User;

    class User {
    public:
        std::string userId;
        std::string name;
        std::string email;
        std::string profilePictureUrl;
        int remainingQuota;
        time_t accountCreationTimestamp;
        time_t lastLoginTimestamp;

        User();
        ~User();

        void incrementQuota(int amount);
        bool decrementQuota();
    };

    class Chart {
    public:
        std::string chartId;
        std::string userId;
        std::string chartType; // e.g., "Basic line", "Line with annotations", "Basic column"
        std::string csvData; // raw CSV content or reference
        std::string highchartsJson; // serialized Highcharts config
        time_t creationTimestamp;
        std::map<std::string, std::string> generatedFiles; // format -> file path/url

        Chart();
        ~Chart();

        void addGeneratedFile(const std::string& format, const std::string& filePath);
    };

    class QuotaTransaction {
    public:
        std::string transactionId;
        std::string userId;
        int quantity;
        time_t timestamp;
        bool successful;

        QuotaTransaction();
        ~QuotaTransaction();
    };

    class ChartTemplate {
    public:
        std::string chartType;
        std::vector<std::string> requiredHeaders;
        std::map<std::string, std::string> columnDataTypes; // header -> expected type
        std::vector<std::string> mandatoryHeaders;
        std::string sampleData;

        ChartTemplate();
        ~ChartTemplate();

        bool validateHeaders(const std::vector<std::string>& headers) const;
        bool validateDataTypes(const std::map<std::string, std::string>& row) const;
    };

    class ChartTemplateRepository {
    public:
        virtual ~ChartTemplateRepository() = default;
        virtual std::shared_ptr<ChartTemplate> getTemplate(const std::string& chartType) = 0;
        virtual std::vector<std::shared_ptr<ChartTemplate>> getAllTemplates() = 0;
    };

    class UserRepository {
    public:
        virtual ~UserRepository() = default;
        virtual std::shared_ptr<User> findById(const std::string& userId) = 0;
        virtual bool save(User& user) = 0;
    };

    class ChartRepository {
    public:
        virtual ~ChartRepository() = default;
        virtual std::shared_ptr<Chart> findById(const std::string& chartId) = 0;
        virtual std::vector<std::shared_ptr<Chart>> findByUserId(const std::string& userId) = 0;
        virtual bool save(Chart& chart) = 0;
    };

    class QuotaTransactionRepository {
    public:
        virtual ~QuotaTransactionRepository() = default;
        virtual bool save(const QuotaTransaction& transaction) = 0;
    };
}

namespace Business {
    // Forward declarations
    class ChartService;
    class UserService;

    class TemplateValidationService {
    public:
        virtual ~TemplateValidationService() = default;
        virtual bool validateCSVAgainstTemplate(const std::string& csvContent, 
                                                const Data::ChartTemplate& template) = 0;
    };

    class ChartGenerationService {
    public:
        virtual ~ChartGenerationService() = default;
        virtual std::string generateHighchartsJson(const std::string& csvContent, 
                                                   const std::string& chartType) = 0;
        virtual bool exportChart(const std::string& highchartsJson,
                                 const std::string& chartId) = 0;
    };

    class ChartService {
    public:
        virtual ~ChartService() = default;

        virtual std::shared_ptr<Data::Chart> createChart(const std::string& userId,
                                                        const std::string& csvContent,
                                                        const std::string& chartType) = 0;
        virtual std::vector<std::shared_ptr<Data::Chart>> getUserCharts(const std::string& userId) = 0;
        virtual bool deleteChart(const std::string& chartId, const std::string& userId) = 0;
    };

    class UserService {
    public:
        virtual ~UserService() = default;

        virtual std::shared_ptr<Data::User> getUserProfile(const std::string& userId) = 0;
        virtual bool updateLastLogin(const std::string& userId) = 0;
    };

    class QuotaService {
    public:
        virtual ~QuotaService() = default;

        virtual bool hasAvailableQuota(const std::string& userId) = 0;
        virtual bool decrementQuota(const std::string& userId) = 0;
        virtual int increaseQuota(const std::string& userId, int amount,
                                  const std::string& transactionId) = 0;
    };

    class PaymentGatewayService {
    public:
        virtual ~PaymentGatewayService() = default;

        virtual bool processPayment(const std::string& userId, int quotaAmount,
                                    double amount, const std::string& currency) = 0;
        virtual bool verifyPayment(const std::string& transactionId) = 0;
    };

    class TemplateService {
    public:
        virtual ~TemplateService() = default;

        virtual std::string getCSVTemplate(const std::string& chartType) = 0;
        virtual std::vector<std::string> getSupportedChartTypes() = 0;
    };
}

namespace Presentation {
    // Forward declarations
    class ChartController;
    class UserController;

    class GoogleOAuthClient {
    public:
        virtual ~GoogleOAuthClient() = default;
        virtual std::string getAccessToken(const std::string& idToken) = 0;
        virtual Data::User* getUserProfileFromToken(const std::string& accessToken) = 0;
    };

    class ChartController {
    public:
        virtual ~ChartController() = default;

        virtual void downloadTemplate(const std::string& chartType) = 0;
        virtual void uploadCSVAndGenerateChart(const std::string& userId,
                                               const std::string& csvContent,
                                               const std::string& chartType) = 0;
        virtual void viewChartHistory(const std::string& userId) = 0;
        virtual void downloadChart(const std::string& chartId,
                                   const std::string& userId,
                                   const std::string& format) = 0;
        virtual void deleteChart(const std::string& chartId, const std::string& userId) = 0;
    };

    class UserController {
    public:
        virtual ~UserController() = default;

        virtual void viewProfile(const std::string& userId) = 0;
        virtual void purchaseQuotas(const std::string& userId, int quotaAmount) = 0;
    };

    class DashboardView {
    public:
        virtual ~DashboardView() = default;

        virtual void displayUserProfile(const Data::User& user) = 0;
        virtual void displayChartHistory(const std::vector<std::shared_ptr<Data::Chart>>& charts) = 0;
        virtual void displayChartPreview(const std::shared_ptr<Data::Chart>& chart) = 0;
        virtual void displayQuotaPackages() = 0;
        virtual void showNotification(const std::string& message) = 0;
    };

    class ChartGeneratorView {
    public:
        virtual ~ChartGeneratorView() = default;

        virtual void displayTemplateDownloadOptions(const std::vector<std::string>& chartTypes) = 0;
        virtual void displayCSVUploadZone() = 0;
        virtual void displayValidationErrors(const std::vector<std::string>& errors) = 0;
        virtual void displayChartPreview(const std::shared_ptr<Data::Chart>& chart) = 0;
    };

    class QuotaStoreView {
    public:
        virtual ~QuotaStoreView() = default;

        virtual void displayAvailablePackages(const std::vector<std::pair<int, double>>& packages) = 0;
        virtual void showPaymentRedirect(const std::string& url) = 0;
    };
}