#include <string>
#include <vector>
#include <map>
#include <ctime>

namespace Data {

class DataUser {
private:
    std::string name;
    std::string profilePicture;
    std::string email;
    int remainingQuota;
    std::time_t creationTimestamp;
    std::time_t lastLoginTimestamp;
public:
    DataUser();
    DataUser(std::string n, std::string p, std::string e, int q, std::time_t c, std::time_t l);
    std::string getName() const;
    std::string getProfilePicture() const;
    std::string getEmail() const;
    int getRemainingQuota() const;
    std::time_t getCreationTimestamp() const;
    std::time_t getLastLoginTimestamp() const;
    void setName(const std::string& n);
    void setProfilePicture(const std::string& p);
    void setEmail(const std::string& e);
    void setRemainingQuota(int q);
    void setCreationTimestamp(std::time_t c);
    void setLastLoginTimestamp(std::time_t l);
};

class DataChart {
private:
    std::string id;
    std::string userEmail;
    std::string chartType;
    std::string csvPath;
    std::map<std::string, std::string> outputFiles;
    std::string previewPath;
public:
    DataChart();
    std::string getId() const;
    std::string getUserEmail() const;
    std::string getChartType() const;
    std::string getCsvPath() const;
    std::map<std::string, std::string> getOutputFiles() const;
    std::string getPreviewPath() const;
    void setId(const std::string& i);
    void setUserEmail(const std::string& u);
    void setChartType(const std::string& t);
    void setCsvPath(const std::string& c);
    void setOutputFiles(const std::map<std::string, std::string>& o);
    void setPreviewPath(const std::string& p);
};

class DataTemplate {
private:
    std::string chartType;
    std::string templateContent;
public:
    DataTemplate();
    std::string getChartType() const;
    std::string getTemplateContent() const;
    void setChartType(const std::string& t);
    void setTemplateContent(const std::string& c);
};

class DataPayment {
private:
    std::string id;
    std::string userEmail;
    int quotaAdded;
    double amountPaid;
    std::time_t timestamp;
    std::string status;
public:
    DataPayment();
    std::string getId() const;
    std::string getUserEmail() const;
    int getQuotaAdded() const;
    double getAmountPaid() const;
    std::time_t getTimestamp() const;
    std::string getStatus() const;
    void setId(const std::string& i);
    void setUserEmail(const std::string& u);
    void setQuotaAdded(int q);
    void setAmountPaid(double a);
    void setTimestamp(std::time_t t);
    void setStatus(const std::string& s);
};

class DataUserRepository {
public:
    DataUserRepository();
    void saveUser(const DataUser& user);
    DataUser getUserByEmail(const std::string& email);
    void updateUser(const DataUser& user);
    void updateQuota(const std::string& email, int newQuota);
    void updateLastLogin(const std::string& email, std::time_t time);
};

class DataChartRepository {
public:
    DataChartRepository();
    void saveChart(const DataChart& chart);
    std::vector<DataChart> getChartsByUser(const std::string& userEmail);
    void deleteChart(const std::string& id);
    DataChart getChartById(const std::string& id);
};

class DataTemplateRepository {
public:
    DataTemplateRepository();
    DataTemplate getTemplateByType(const std::string& type);
};

class DataPaymentRepository {
public:
    DataPaymentRepository();
    void savePayment(const DataPayment& payment);
    std::vector<DataPayment> getPaymentsByUser(const std::string& userEmail);
};

} // namespace Data

namespace Business {

class BusinessHighchartsAdapter {
public:
    BusinessHighchartsAdapter();
    std::string generateChartJson(const std::string& type, const std::string& data);
    std::string generatePreview(const std::string& json);
};

class BusinessChartExporter {
public:
    BusinessChartExporter();
    void exportToPdf(const std::string& json, const std::string& path);
    void exportToPng(const std::string& json, const std::string& path);
    void exportToSvg(const std::string& json, const std::string& path);
    void exportToHtml(const std::string& json, const std::string& path);
};

class BusinessCsvValidator {
private:
    std::string validationErrors;
public:
    BusinessCsvValidator();
    bool validate(const std::string& csvContent, const std::string& templateContent);
    std::string getValidationErrors() const;
};

class BusinessPaymentGateway {
public:
    BusinessPaymentGateway();
    bool processPayment(double amount, const std::string& userEmail, const std::string& paymentDetails);
};

class BusinessUserService {
private:
    Data::DataUserRepository* userRepo;
public:
    BusinessUserService(Data::DataUserRepository* repo);
    bool authenticateWithGoogle(const std::string& googleToken);
    void updateLastLogin(const std::string& email);
    Data::DataUser getUserProfile(const std::string& email);
    int getRemainingQuota(const std::string& email);
    void addQuota(const std::string& email, int amount);
    void deductQuota(const std::string& email, int amount);
};

class BusinessChartService {
private:
    Data::DataTemplateRepository* templateRepo;
    Data::DataChartRepository* chartRepo;
    BusinessCsvValidator* validator;
    BusinessHighchartsAdapter* highcharts;
    BusinessChartExporter* exporter;
    BusinessUserService* userService;
public:
    BusinessChartService(Data::DataTemplateRepository* tr, Data::DataChartRepository* cr, BusinessCsvValidator* v, BusinessHighchartsAdapter* h, BusinessChartExporter* e, BusinessUserService* us);
    std::string getTemplateContent(const std::string& type);
    bool validateCsv(const std::string& csv, const std::string& type, std::string& error);
    std::string generateAndSaveChart(const std::string& userEmail, const std::string& type, const std::string& csv);
};

class BusinessDashboardService {
private:
    Data::DataChartRepository* chartRepo;
    BusinessChartExporter* exporter;
public:
    BusinessDashboardService(Data::DataChartRepository* cr, BusinessChartExporter* e);
    std::vector<Data::DataChart> getChartHistory(const std::string& userEmail);
    void deleteChart(const std::string& chartId);
    std::string getChartFile(const std::string& chartId, const std::string& format);
    std::string getPreview(const std::string& chartId);
};

class BusinessPaymentService {
private:
    BusinessPaymentGateway* gateway;
    Data::DataPaymentRepository* paymentRepo;
    BusinessUserService* userService;
public:
    BusinessPaymentService(BusinessPaymentGateway* g, Data::DataPaymentRepository* pr, BusinessUserService* us);
    bool purchaseQuota(const std::string& userEmail, int quota, double amount, const std::string& paymentDetails);
};

} // namespace Business

namespace Presentation {

class PresentationAuthenticationController {
private:
    Business::BusinessUserService* userService;
public:
    PresentationAuthenticationController(Business::BusinessUserService* us);
    void handleGoogleLogin(const std::string& token);
};

class PresentationProfileController {
private:
    Business::BusinessUserService* userService;
public:
    PresentationProfileController(Business::BusinessUserService* us);
    void displayProfile(const std::string& userEmail);
};

class PresentationUploadController {
private:
    Business::BusinessChartService* chartService;
public:
    PresentationUploadController(Business::BusinessChartService* cs);
    void handleTemplateDownload(const std::string& type);
    void handleCsvUpload(const std::string& userEmail, const std::string& type, const std::string& csvContent);
};

class PresentationDashboardController {
private:
    Business::BusinessDashboardService* dashboardService;
    Business::BusinessUserService* userService;
public:
    PresentationDashboardController(Business::BusinessDashboardService* ds, Business::BusinessUserService* us);
    void displayDashboard(const std::string& userEmail);
    void handleDeleteRequest(const std::string& chartId);
    void handleDownloadRequest(const std::string& chartId, const std::string& format);
};

class PresentationPaymentController {
private:
    Business::BusinessPaymentService* paymentService;
public:
    PresentationPaymentController(Business::BusinessPaymentService* ps);
    void handleQuotaPurchase(const std::string& userEmail, int quota, const std::string& paymentInfo);
};

} // namespace Presentation