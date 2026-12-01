#ifndef CHART_GENERATOR_SYSTEM_H
#define CHART_GENERATOR_SYSTEM_H

#include <string>
#include <vector>
#include <memory>
#include <ctime>
#include <unordered_map>

namespace Data {

    class DataUserProfile;
    class DataChart;
    class DataCSVTemplate;
    class DataPaymentTransaction;
    class DataQuota;

    class DataUserProfile {
    public:
        DataUserProfile();
        ~DataUserProfile();

        std::string getName() const;
        void setName(const std::string& name);

        std::string getProfilePicture() const;
        void setProfilePicture(const std::string& picture);

        std::string getEmail() const;
        void setEmail(const std::string& email);

        int getRemainingQuota() const;
        void setRemainingQuota(int quota);

        time_t getAccountCreationTimestamp() const;
        void setAccountCreationTimestamp(time_t timestamp);

        time_t getLastLoginTimestamp() const;
        void setLastLoginTimestamp(time_t timestamp);

    private:
        std::string name;
        std::string profilePicture;
        std::string email;
        int remainingQuota;
        time_t accountCreationTimestamp;
        time_t lastLoginTimestamp;
    };

    class DataChart {
    public:
        enum class ChartType { BASIC_LINE, LINE_WITH_ANNOTATIONS, BASIC_COLUMN };

        DataChart();
        ~DataChart();

        int getId() const;
        void setId(int id);

        std::string getUserEmail() const;
        void setUserEmail(const std::string& email);

        ChartType getType() const;
        void setType(ChartType type);

        std::string getCSVData() const;
        void setCSVData(const std::string& data);

        std::string getPDFPath() const;
        void setPDFPath(const std::string& path);

        std::string getPNGPath() const;
        void setPNGPath(const std::string& path);

        std::string getSVGPath() const;
        void setSVGPath(const std::string& path);

        std::string getHTMLPath() const;
        void setHTMLPath(const std::string& path);

        time_t getCreationTimestamp() const;
        void setCreationTimestamp(time_t timestamp);

    private:
        int id;
        std::string userEmail;
        ChartType type;
        std::string csvData;
        std::string pdfPath;
        std::string pngPath;
        std::string svgPath;
        std::string htmlPath;
        time_t creationTimestamp;
    };

    class DataCSVTemplate {
    public:
        DataCSVTemplate();
        ~DataCSVTemplate();

        DataChart::ChartType getChartType() const;
        void setChartType(DataChart::ChartType type);

        std::string getTemplateContent() const;
        void setTemplateContent(const std::string& content);

        std::vector<std::string> getMandatoryColumns() const;
        void setMandatoryColumns(const std::vector<std::string>& columns);

        std::unordered_map<std::string, std::string> getDataTypeRules() const;
        void setDataTypeRules(const std::unordered_map<std::string, std::string>& rules);

    private:
        DataChart::ChartType chartType;
        std::string templateContent;
        std::vector<std::string> mandatoryColumns;
        std::unordered_map<std::string, std::string> dataTypeRules;
    };

    class DataPaymentTransaction {
    public:
        DataPaymentTransaction();
        ~DataPaymentTransaction();

        int getId() const;
        void setId(int id);

        std::string getUserEmail() const;
        void setUserEmail(const std::string& email);

        int getQuotaAmount() const;
        void setQuotaAmount(int amount);

        double getAmountPaid() const;
        void setAmountPaid(double amount);

        time_t getTransactionTimestamp() const;
        void setTransactionTimestamp(time_t timestamp);

        std::string getTransactionStatus() const;
        void setTransactionStatus(const std::string& status);

    private:
        int id;
        std::string userEmail;
        int quotaAmount;
        double amountPaid;
        time_t transactionTimestamp;
        std::string transactionStatus;
    };

    class DataQuota {
    public:
        DataQuota();
        ~DataQuota();

        int getId() const;
        void setId(int id);

        std::string getUserEmail() const;
        void setUserEmail(const std::string& email);

        int getQuotaAmount() const;
        void setQuotaAmount(int amount);

        time_t getExpirationDate() const;
        void setExpirationDate(time_t date);

    private:
        int id;
        std::string userEmail;
        int quotaAmount;
        time_t expirationDate;
    };

    class DataUserRepository {
    public:
        DataUserRepository();
        ~DataUserRepository();

        std::unique_ptr<DataUserProfile> findUserByEmail(const std::string& email);
        void saveUser(DataUserProfile& user);
        void updateUser(DataUserProfile& user);
    };

    class DataChartRepository {
    public:
        DataChartRepository();
        ~DataChartRepository();

        std::unique_ptr<DataChart> findChartById(int id);
        std::vector<std::unique_ptr<DataChart>> findChartsByUserEmail(const std::string& email);
        void saveChart(DataChart& chart);
        void deleteChart(int id);
    };

    class DataCSVTemplateRepository {
    public:
        DataCSVTemplateRepository();
        ~DataCSVTemplateRepository();

        std::unique_ptr<DataCSVTemplate> findTemplateByType(DataChart::ChartType type);
    };

    class DataPaymentRepository {
    public:
        DataPaymentRepository();
        ~DataPaymentRepository();

        std::unique_ptr<DataPaymentTransaction> findTransactionById(int id);
        void saveTransaction(DataPaymentTransaction& transaction);
    };

    class DataQuotaRepository {
    public:
        DataQuotaRepository();
        ~DataQuotaRepository();

        std::vector<std::unique_ptr<DataQuota>> findQuotasByUserEmail(const std::string& email);
        void saveQuota(DataQuota& quota);
    };
}

namespace Business {

    class BusinessUserService;
    class BusinessChartService;
    class BusinessCSVService;
    class BusinessQuotaService;
    class BusinessPaymentService;
    class BusinessAuthenticationService;

    class BusinessUserService {
    public:
        BusinessUserService(Data::DataUserRepository& userRepo);
        ~BusinessUserService();

        void updateUserProfile(const std::string& email, const std::string& name,
                              const std::string& profilePicture);
        std::unique_ptr<Data::DataUserProfile> getUserProfile(const std::string& email);
        void updateLastLoginTimestamp(const std::string& email);

    private:
        Data::DataUserRepository& userRepository;
    };

    class BusinessChartService {
    public:
        BusinessChartService(Data::DataChartRepository& chartRepo,
                            Data::DataCSVTemplateRepository& templateRepo,
                            BusinessQuotaService& quotaService);
        ~BusinessChartService();

        std::unique_ptr<Data::DataChart> generateChart(const std::string& userEmail,
                                                      Data::DataChart::ChartType type,
                                                      const std::string& csvData);
        std::vector<std::unique_ptr<Data::DataChart>> getUserCharts(const std::string& userEmail);
        void deleteChart(int chartId, const std::string& userEmail);
        std::string getChartPreview(int chartId, const std::string& format);

    private:
        Data::DataChartRepository& chartRepository;
        Data::DataCSVTemplateRepository& templateRepository;
        BusinessQuotaService& quotaService;
    };

    class BusinessCSVService {
    public:
        BusinessCSVService(Data::DataCSVTemplateRepository& templateRepo);
        ~BusinessCSVService();

        std::string getCSVTemplate(Data::DataChart::ChartType type);
        bool validateCSVData(Data::DataChart::ChartType type, const std::string& csvData);

    private:
        Data::DataCSVTemplateRepository& templateRepository;
    };

    class BusinessQuotaService {
    public:
        BusinessQuotaService(Data::DataUserRepository& userRepo,
                            Data::DataQuotaRepository& quotaRepo);
        ~BusinessQuotaService();

        bool checkQuota(const std::string& userEmail);
        void deductQuota(const std::string& userEmail);
        void addQuota(const std::string& userEmail, int amount);
        int getRemainingQuota(const std::string& userEmail);

    private:
        Data::DataUserRepository& userRepository;
        Data::DataQuotaRepository& quotaRepository;
    };

    class BusinessPaymentService {
    public:
        BusinessPaymentService(Data::DataPaymentRepository& paymentRepo,
                              BusinessQuotaService& quotaService);
        ~BusinessPaymentService();

        bool processPayment(const std::string& userEmail, int quotaAmount, double amount);
        std::vector<std::unique_ptr<Data::DataPaymentTransaction>> getUserTransactions(
            const std::string& userEmail);

    private:
        Data::DataPaymentRepository& paymentRepository;
        BusinessQuotaService& quotaService;
    };

    class BusinessAuthenticationService {
    public:
        BusinessAuthenticationService(BusinessUserService& userService);
        ~BusinessAuthenticationService();

        std::string authenticateWithGoogle(const std::string& googleToken);
        bool validateSession(const std::string& sessionToken);

    private:
        BusinessUserService& userService;
    };
}

namespace Presentation {

    class PresentationUserController;
    class PresentationChartController;
    class PresentationCSVController;
    class PresentationQuotaController;
    class PresentationPaymentController;
    class PresentationDashboardController;

    class PresentationUserController {
    public:
        PresentationUserController(Business::BusinessUserService& userService,
                                  Business::BusinessAuthenticationService& authService);
        ~PresentationUserController();

        std::string login(const std::string& googleToken);
        std::unordered_map<std::string, std::string> getProfileInfo(const std::string& sessionToken);

    private:
        Business::BusinessUserService& userService;
        Business::BusinessAuthenticationService& authService;
    };

    class PresentationChartController {
    public:
        PresentationChartController(Business::BusinessChartService& chartService);
        ~PresentationChartController();

        std::string generateChart(const std::string& sessionToken,
                                 const std::string& chartType,
                                 const std::string& csvData);
        std::vector<std::unordered_map<std::string, std::string>> getChartHistory(
            const std::string& sessionToken);
        bool deleteChart(const std::string& sessionToken, int chartId);
        std::string downloadChart(const std::string& sessionToken, int chartId,
                                 const std::string& format);

    private:
        Business::BusinessChartService& chartService;
    };

    class PresentationCSVController {
    public:
        PresentationCSVController(Business::BusinessCSVService& csvService);
        ~PresentationCSVController();

        std::string getCSVTemplate(const std::string& chartType);

    private:
        Business::BusinessCSVService& csvService;
    };

    class PresentationQuotaController {
    public:
        PresentationQuotaController(Business::BusinessQuotaService& quotaService);
        ~PresentationQuotaController();

        int getRemainingQuota(const std::string& sessionToken);

    private:
        Business::BusinessQuotaService& quotaService;
    };

    class PresentationPaymentController {
    public:
        PresentationPaymentController(Business::BusinessPaymentService& paymentService);
        ~PresentationPaymentController();

        bool purchaseQuota(const std::string& sessionToken, int quotaAmount, double amount);

    private:
        Business::BusinessPaymentService& paymentService;
    };

    class PresentationDashboardController {
    public:
        PresentationDashboardController(Business::BusinessChartService& chartService,
                                      Business::BusinessUserService& userService);
        ~PresentationDashboardController();

        std::unordered_map<std::string, std::string> getDashboardData(
            const std::string& sessionToken);

    private:
        Business::BusinessChartService& chartService;
        Business::BusinessUserService& userService;
    };
}

#endif // CHART_GENERATOR_SYSTEM_H