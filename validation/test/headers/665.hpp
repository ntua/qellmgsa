#include <string>
#include <vector>
#include <map>
#include <ctime>

namespace Data {

class UserEntity {
private:
    std::string name;
    std::string profilePicture;
    std::string email;
    int remainingQuota;
    std::time_t creationTimestamp;
    std::time_t lastLoginTimestamp;
public:
    UserEntity();
    UserEntity(const std::string& e, const std::string& n, const std::string& p, int q, std::time_t ct, std::time_t lt);
    const std::string& getName() const;
    const std::string& getProfilePicture() const;
    const std::string& getEmail() const;
    int getRemainingQuota() const;
    std::time_t getCreationTimestamp() const;
    std::time_t getLastLoginTimestamp() const;
    void setName(const std::string& n);
    void setProfilePicture(const std::string& p);
    void setRemainingQuota(int q);
    void setLastLoginTimestamp(std::time_t t);
};

class ChartEntity {
private:
    int id;
    std::string userEmail;
    std::string chartType;
    std::string csvPath;
    std::map<std::string, std::string> outputFiles;
    std::string previewPath;
    std::time_t creationTime;
public:
    ChartEntity();
    int getId() const;
    const std::string& getUserEmail() const;
    const std::string& getChartType() const;
    const std::string& getCsvPath() const;
    const std::map<std::string, std::string>& getOutputFiles() const;
    const std::string& getPreviewPath() const;
    std::time_t getCreationTime() const;
    void setId(int i);
    void setUserEmail(const std::string& e);
    void setChartType(const std::string& t);
    void setCsvPath(const std::string& p);
    void setOutputFiles(const std::map<std::string, std::string>& f);
    void setPreviewPath(const std::string& p);
    void setCreationTime(std::time_t t);
};

class TransactionEntity {
private:
    int id;
    std::string userEmail;
    int quotaAmount;
    double paymentAmount;
    std::string paymentStatus;
    std::time_t timestamp;
public:
    TransactionEntity();
    int getId() const;
    const std::string& getUserEmail() const;
    int getQuotaAmount() const;
    double getPaymentAmount() const;
    const std::string& getPaymentStatus() const;
    std::time_t getTimestamp() const;
    void setId(int i);
    void setUserEmail(const std::string& e);
    void setQuotaAmount(int q);
    void setPaymentAmount(double p);
    void setPaymentStatus(const std::string& s);
    void setTimestamp(std::time_t t);
};

class TemplateEntity {
private:
    std::string chartType;
    std::string templateContent;
public:
    TemplateEntity();
    const std::string& getChartType() const;
    const std::string& getTemplateContent() const;
    void setChartType(const std::string& t);
    void setTemplateContent(const std::string& c);
};

class UserRepository {
public:
    void saveUser(const UserEntity& user);
    UserEntity getUserByEmail(const std::string& email);
    void updateUser(const UserEntity& user);
};

class ChartRepository {
public:
    void saveChart(const ChartEntity& chart);
    std::vector<ChartEntity> getChartsByUser(const std::string& email);
    void deleteChart(int id);
    ChartEntity getChartById(int id);
};

class TransactionRepository {
public:
    void saveTransaction(const TransactionEntity& trans);
    std::vector<TransactionEntity> getTransactionsByUser(const std::string& email);
};

class TemplateRepository {
public:
    TemplateEntity getTemplateByType(const std::string& type);
};

} // namespace Data

namespace Business {

class UserDTO {
private:
    std::string name;
    std::string profilePicture;
    std::string email;
    int remainingQuota;
    std::time_t creationTimestamp;
    std::time_t lastLoginTimestamp;
public:
    UserDTO();
    const std::string& getName() const;
    const std::string& getProfilePicture() const;
    const std::string& getEmail() const;
    int getRemainingQuota() const;
    std::time_t getCreationTimestamp() const;
    std::time_t getLastLoginTimestamp() const;
};

class ChartDTO {
private:
    int id;
    std::string chartType;
    std::string previewPath;
    std::time_t creationTime;
public:
    ChartDTO();
    int getId() const;
    const std::string& getChartType() const;
    const std::string& getPreviewPath() const;
    std::time_t getCreationTime() const;
};

class AuthenticationService {
private:
    Data::UserRepository* userRepo;
public:
    AuthenticationService(Data::UserRepository* repo);
    UserDTO authenticateWithGoogle(const std::string& token);
    void updateLastLogin(const std::string& email);
};

class TemplateService {
private:
    Data::TemplateRepository* templateRepo;
public:
    TemplateService(Data::TemplateRepository* repo);
    std::string getTemplateContent(const std::string& type);
};

class CsvValidationService {
private:
    Data::TemplateRepository* templateRepo;
public:
    CsvValidationService(Data::TemplateRepository* repo);
    bool validateCsv(const std::string& csvContent, const std::string& type, std::string& errorMsg);
};

class QuotaManagementService {
private:
    Data::UserRepository* userRepo;
public:
    QuotaManagementService(Data::UserRepository* repo);
    bool hasSufficientQuota(const std::string& email, int required);
    void deductQuota(const std::string& email, int amount);
    void addQuota(const std::string& email, int amount);
    int getRemainingQuota(const std::string& email);
};

class PaymentProcessingService {
private:
    Data::TransactionRepository* transRepo;
    QuotaManagementService* quotaService;
public:
    PaymentProcessingService(Data::TransactionRepository* t, QuotaManagementService* q);
    bool processPayment(const std::string& email, int quotaAmount, const std::string& paymentDetails);
};

class HighchartsExporter {
public:
    bool generateChartFiles(const std::string& config, std::map<std::string, std::string>& outputPaths, std::string& previewPath);
};

class CsvToHighchartsConverter {
public:
    std::string convertToHighchartsConfig(const std::string& csv, const std::string& type);
};

class ChartGenerationService {
private:
    CsvValidationService* validator;
    QuotaManagementService* quotaManager;
    CsvToHighchartsConverter* converter;
    HighchartsExporter* exporter;
    Data::ChartRepository* chartRepo;
public:
    ChartGenerationService(CsvValidationService* v, QuotaManagementService* q, CsvToHighchartsConverter* c, HighchartsExporter* e, Data::ChartRepository* r);
    ChartDTO generateChart(const std::string& email, const std::string& csvContent, const std::string& type);
};

class ChartHistoryService {
private:
    Data::ChartRepository* chartRepo;
public:
    ChartHistoryService(Data::ChartRepository* r);
    std::vector<ChartDTO> getUserCharts(const std::string& email);
};

class ProfileManagementService {
private:
    Data::UserRepository* userRepo;
public:
    ProfileManagementService(Data::UserRepository* r);
    UserDTO getProfile(const std::string& email);
};

class ChartManagementService {
private:
    Data::ChartRepository* repo;
public:
    ChartManagementService(Data::ChartRepository* r);
    void deleteChart(int id, const std::string& email);
    std::string getChartFilePath(int id, const std::string& format, const std::string& email);
    ChartDTO getChart(int id, const std::string& email);
};

} // namespace Business

namespace Presentation {

class AuthenticationController {
private:
    Business::AuthenticationService* authService;
public:
    AuthenticationController(Business::AuthenticationService* s);
    void handleGoogleAuth(const std::string& token);
};

class TemplateDownloadController {
private:
    Business::TemplateService* templateService;
public:
    TemplateDownloadController(Business::TemplateService* s);
    void downloadTemplate(const std::string& type);
};

class CsvUploadController {
private:
    Business::ChartGenerationService* genService;
public:
    CsvUploadController(Business::ChartGenerationService* g);
    void uploadAndGenerate(const std::string& email, const std::string& csvContent, const std::string& type);
};

class DashboardController {
private:
    Business::ChartHistoryService* historyService;
public:
    DashboardController(Business::ChartHistoryService* h);
    std::vector<Business::ChartDTO> getDashboardData(const std::string& email);
};

class ProfileController {
private:
    Business::ProfileManagementService* profileService;
public:
    ProfileController(Business::ProfileManagementService* p);
    Business::UserDTO getProfileData(const std::string& email);
};

class ChartDownloadController {
private:
    Business::ChartManagementService* managementService;
public:
    ChartDownloadController(Business::ChartManagementService* m);
    void downloadChart(int chartId, const std::string& format, const std::string& email);
};

class ChartDeleteController {
private:
    Business::ChartManagementService* managementService;
public:
    ChartDeleteController(Business::ChartManagementService* m);
    void deleteChart(int chartId, const std::string& email);
};

class QuotaPurchaseController {
private:
    Business::PaymentProcessingService* paymentService;
public:
    QuotaPurchaseController(Business::PaymentProcessingService* p);
    void purchaseQuota(const std::string& email, int amount, const std::string& paymentInfo);
};

} // namespace Presentation