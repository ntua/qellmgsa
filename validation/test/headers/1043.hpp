#include <string>
#include <vector>
#include <map>
#include <ctime>
#include <memory>

namespace Data {
    class UserEntity;
    class ChartEntity;
    class TemplateEntity;
    class QuotaTransactionEntity;
}

namespace Business {
    class UserService;
    class ChartService;
    class TemplateService;
    class QuotaService;
    class PaymentGatewayAdapter;
}

namespace Presentation {
    class UserController;
    class ChartController;
    class TemplateController;
    class QuotaController;
    class ProfileViewController;
    class ChartHistoryViewController;
    class ChartGeneratorViewController;
}

// Forward declarations for cross-namespace dependencies
namespace Data {
    class UserEntity {
    private:
        std::string userId;
        std::string name;
        std::string email;
        std::string profilePictureUrl;
        int remainingQuota;
        time_t accountCreationTimestamp;
        time_t lastLoginTimestamp;

    public:
        UserEntity();
        ~UserEntity();

        // Getters
        const std::string& getUserId() const;
        const std::string& getName() const;
        const std::string& getEmail() const;
        const std::string& getProfilePictureUrl() const;
        int getRemainingQuota() const;
        time_t getAccountCreationTimestamp() const;
        time_t getLastLoginTimestamp() const;

        // Setters
        void setUserId(const std::string& id);
        void setName(const std::string& n);
        void setEmail(const std::string& e);
        void setProfilePictureUrl(const std::string& url);
        void setRemainingQuota(int quota);
        void setAccountCreationTimestamp(time_t ts);
        void setLastLoginTimestamp(time_t ts);

        // Utility
        bool decrementQuota();
    };

    class ChartEntity {
    private:
        std::string chartId;
        std::string userId;
        std::string chartType; // e.g., "Basic line", "Line with annotations", "Basic column"
        std::string csvData; // raw CSV content or reference
        std::string highchartsJson;
        time_t creationTimestamp;
        std::map<std::string, std::string> exportedFormats; // format -> file path/URL

    public:
        ChartEntity();
        ~ChartEntity();

        // Getters
        const std::string& getChartId() const;
        const std::string& getUserId() const;
        const std::string& getChartType() const;
        const std::string& getCsvData() const;
        const std::string& getHighchartsJson() const;
        time_t getCreationTimestamp() const;
        const std::map<std::string, std::string>& getExportedFormats() const;

        // Setters
        void setChartId(const std::string& id);
        void setUserId(const std::string& uid);
        void setChartType(const std::string& type);
        void setCsvData(const std::string& csv);
        void setHighchartsJson(const std::string& json);
        void setCreationTimestamp(time_t ts);
        void addExportedFormat(const std::string& format, const std::string& path);

        // Utility
        bool deleteChart();
    };

    class TemplateEntity {
    private:
        std::string chartType;
        std::string csvHeaders;
        std::string sampleData;
        std::string formattingGuidelines;

    public:
        TemplateEntity();
        ~TemplateEntity();

        // Getters
        const std::string& getChartType() const;
        const std::string& getCsvHeaders() const;
        const std::string& getSampleData() const;
        const std::string& getFormattingGuidelines() const;

        // Setters
        void setChartType(const std::string& type);
        void setCsvHeaders(const std::string& headers);
        void setSampleData(const std::string& data);
        void setFormattingGuidelines(const std::string& guidelines);
    };

    class QuotaTransactionEntity {
    private:
        std::string transactionId;
        std::string userId;
        int quotaChange;
        time_t timestamp;
        std::string paymentReference; // e.g., Stripe transaction ID
        bool successful;

    public:
        QuotaTransactionEntity();
        ~QuotaTransactionEntity();

        // Getters
        const std::string& getTransactionId() const;
        const std::string& getUserId() const;
        int getQuotaChange() const;
        time_t getTimestamp() const;
        const std::string& getPaymentReference() const;
        bool isSuccessful() const;

        // Setters
        void setTransactionId(const std::string& id);
        void setUserId(const std::string& uid);
        void setQuotaChange(int change);
        void setTimestamp(time_t ts);
        void setPaymentReference(const std::string& ref);
        void setSuccessful(bool success);
    };
}

namespace Business {
    class UserService {
    private:
        std::map<std::string, Data::UserEntity> userCache;

    public:
        UserService();
        ~UserService();

        // CRUD operations
        bool registerUser(const Data::UserEntity& user);
        Data::UserEntity* getUserById(const std::string& userId);
        bool updateUser(const Data::UserEntity& user);
        bool deleteUser(const std::string& userId);

        // Utility
        bool updateLastLoginTimestamp(const std::string& userId);
        int getRemainingQuota(const std::string& userId);
    };

    class ChartService {
    private:
        std::map<std::string, Data::ChartEntity> chartCache;

    public:
        ChartService();
        ~ChartService();

        // CRUD operations
        bool createChart(const Data::ChartEntity& chart);
        Data::ChartEntity* getChartById(const std::string& chartId);
        bool updateChart(const Data::ChartEntity& chart);
        bool deleteChart(const std::string& chartId);

        // Query operations
        std::vector<Data::ChartEntity> getUserCharts(const std::string& userId);
    };

    class TemplateService {
    private:
        std::map<std::string, Data::TemplateEntity> templateCache;

    public:
        TemplateService();
        ~TemplateService();

        // CRUD operations
        bool addTemplate(const Data::TemplateEntity& templateData);
        Data::TemplateEntity* getTemplateByChartType(const std::string& chartType);
        bool updateTemplate(const Data::TemplateEntity& templateData);

        // Utility
        std::vector<std::string> getSupportedChartTypes() const;
    };

    class QuotaService {
    private:
        std::unique_ptr<UserService> userService;

    public:
        QuotaService();
        ~QuotaService();

        // Core operations
        bool verifyAndDecrementQuota(const std::string& userId);
        bool increaseQuota(const std::string& userId, int amount);

        // Transaction logging
        bool logQuotaTransaction(const std::string& userId, int amount, const std::string& paymentRef, bool success);
    };

    class PaymentGatewayAdapter {
    public:
        PaymentGatewayAdapter();
        ~PaymentGatewayAdapter();

        // Interface to external payment gateway (e.g., Stripe)
        virtual std::string initiatePayment(double amount, const std::string& userId) = 0;
        virtual bool verifyPayment(const std::string& transactionRef) = 0;

        // Utility
        static double getQuotaPrice(int quotaCount);
    };

    class ChartGeneratorAdapter {
    public:
        ChartGeneratorAdapter();
        ~ChartGeneratorAdapter();

        // Highcharts integration
        virtual std::string generateHighchartsJson(const std::string& csvData, const std::string& chartType) = 0;
        virtual bool exportChart(const std::string& highchartsJson, const std::string& format, const std::string& outputPath) = 0;
    };
}

namespace Presentation {
    class UserController {
    private:
        std::unique_ptr<Business::UserService> userService;

    public:
        UserController();
        ~UserController();

        // UI event handlers
        void onUserProfileRequest(const std::string& userId);
        void onUpdateProfilePictureUrl(const std::string& userId, const std::string& url);
    };

    class ChartController {
    private:
        std::unique_ptr<Business::ChartService> chartService;
        std::unique_ptr<Business::TemplateService> templateService;
        std::unique_ptr<Business::QuotaService> quotaService;
        std::unique_ptr<Business::ChartGeneratorAdapter> chartGenAdapter;

    public:
        ChartController();
        ~ChartController();

        // UI event handlers
        void onUploadCsvAndGenerate(const std::string& userId, const std::string& csvData, const std::string& chartType);
        void onViewChartHistory(const std::string& userId);
        void onDownloadChart(const std::string& chartId, const std::string& format);
    };

    class TemplateController {
    private:
        std::unique_ptr<Business::TemplateService> templateService;

    public:
        TemplateController();
        ~TemplateController();

        // UI event handlers
        void onDownloadTemplate(const std::string& chartType);
    };

    class QuotaController {
    private:
        std::unique_ptr<Business::QuotaService> quotaService;
        std::unique_ptr<Business::PaymentGatewayAdapter> paymentGateway;

    public:
        QuotaController();
        ~QuotaController();

        // UI event handlers
        void onPurchaseQuotas(const std::string& userId, int quotaCount);
    };

    class ProfileViewController {
    private:
        std::unique_ptr<Business::UserService> userService;

    public:
        ProfileViewController();
        ~ProfileViewController();

        // UI event handlers
        void onRenderProfile(const std::string& userId);
    };

    class ChartHistoryViewController {
    private:
        std::unique_ptr<Business::ChartService> chartService;

    public:
        ChartHistoryViewController();
        ~ChartHistoryViewController();

        // UI event handlers
        void onRenderChartList(const std::string& userId);
    };

    class ChartGeneratorViewController {
    private:
        std::unique_ptr<Business::ChartService> chartService;
        std::unique_ptr<Business::TemplateService> templateService;

    public:
        ChartGeneratorViewController();
        ~ChartGeneratorViewController();

        // UI event handlers
        void onRenderChartTypeSelector(std::vector<std::string>& chartTypes);
        void onValidateCsv(const std::string& csvData, const std::string& chartType);
        void onRenderChartPreview(const std::string& csvData, const std::string& chartType);
    };
}