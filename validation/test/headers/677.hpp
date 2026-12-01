#include <string>
#include <vector>

namespace Data {

class DatabaseConnection {
public:
    DatabaseConnection();
    ~DatabaseConnection();
    bool connect(const std::string& connectionString);
    void executeQuery(const std::string& query);
};

class FileStorage {
public:
    FileStorage();
    void saveFile(const std::string& path, const std::string& content);
    std::string getFile(const std::string& path);
    void deleteFile(const std::string& path);
};

class UserEntity {
private:
    std::string email;
    std::string name;
    std::string profilePicture;
    int remainingQuota;
    std::string creationTimestamp;
    std::string lastLoginTimestamp;
public:
    std::string getEmail() const;
    void setEmail(const std::string& e);
    std::string getName() const;
    void setName(const std::string& n);
    std::string getProfilePicture() const;
    void setProfilePicture(const std::string& p);
    int getRemainingQuota() const;
    void setRemainingQuota(int q);
    std::string getCreationTimestamp() const;
    void setCreationTimestamp(const std::string& t);
    std::string getLastLoginTimestamp() const;
    void setLastLoginTimestamp(const std::string& t);
};

class ChartEntity {
private:
    std::string chartId;
    std::string type;
    std::string creationDate;
    std::string highchartsJson;
    std::string pdfPath;
    std::string pngPath;
    std::string svgPath;
    std::string htmlPath;
    std::string userEmail;
public:
    std::string getChartId() const;
    void setChartId(const std::string& id);
    std::string getType() const;
    void setType(const std::string& t);
    std::string getCreationDate() const;
    void setCreationDate(const std::string& d);
    std::string getHighchartsJson() const;
    void setHighchartsJson(const std::string& j);
    std::string getPdfPath() const;
    void setPdfPath(const std::string& p);
    std::string getPngPath() const;
    void setPngPath(const std::string& p);
    std::string getSvgPath() const;
    void setSvgPath(const std::string& p);
    std::string getHtmlPath() const;
    void setHtmlPath(const std::string& p);
    std::string getUserEmail() const;
    void setUserEmail(const std::string& e);
};

class QuotaTransactionEntity {
private:
    std::string transactionId;
    std::string userEmail;
    int quotasPurchased;
    double amount;
    std::string timestamp;
    bool success;
public:
    std::string getTransactionId() const;
    void setTransactionId(const std::string& id);
    std::string getUserEmail() const;
    void setUserEmail(const std::string& e);
    int getQuotasPurchased() const;
    void setQuotasPurchased(int q);
    double getAmount() const;
    void setAmount(double a);
    std::string getTimestamp() const;
    void setTimestamp(const std::string& t);
    bool isSuccess() const;
    void setSuccess(bool s);
};

class UserRepository {
private:
    DatabaseConnection* dbConn;
public:
    UserRepository(DatabaseConnection* conn);
    void createUser(const UserEntity& user);
    UserEntity getUserByEmail(const std::string& email);
    void updateUser(const UserEntity& user);
    void updateQuota(const std::string& email, int newQuota);
    void updateLastLogin(const std::string& email, const std::string& timestamp);
};

class ChartRepository {
private:
    DatabaseConnection* dbConn;
public:
    ChartRepository(DatabaseConnection* conn);
    void saveChart(const ChartEntity& chart);
    std::vector<ChartEntity> getChartsByUser(const std::string& userEmail);
    void deleteChart(const std::string& chartId);
    ChartEntity getChartById(const std::string& chartId);
};

class QuotaTransactionRepository {
private:
    DatabaseConnection* dbConn;
public:
    QuotaTransactionRepository(DatabaseConnection* conn);
    void saveTransaction(const QuotaTransactionEntity& transaction);
    std::vector<QuotaTransactionEntity> getTransactionsByUser(const std::string& userEmail);
};

} // namespace Data

namespace Business {

class CsvValidator {
public:
    bool validate(const std::string& csvContent, const std::string& chartType, std::string& errorMessage);
};

class TemplateProvider {
public:
    std::string getTemplateForType(const std::string& chartType);
};

class ChartGenerator {
private:
    Data::FileStorage* fileStorage;
public:
    ChartGenerator(Data::FileStorage* storage);
    std::string generateHighchartsJson(const std::string& csvContent, const std::string& chartType);
    void saveInFormats(const std::string& json, const std::string& chartId, const std::string& type);
};

class PaymentProcessor {
public:
    bool processPayment(const std::string& userEmail, double amount, const std::string& paymentDetails);
};

class UserService {
private:
    Data::UserRepository* userRepo;
public:
    UserService(Data::UserRepository* repo);
    bool authenticate(const std::string& googleToken, std::string& email);
    Data::UserEntity getProfile(const std::string& email);
    void createUser(const std::string& email, const std::string& name, const std::string& profilePicture);
    void updateLastLogin(const std::string& email, const std::string& timestamp);
};

class QuotaService {
private:
    Data::UserRepository* userRepo;
    Data::QuotaTransactionRepository* transRepo;
    PaymentProcessor* paymentProc;
public:
    QuotaService(Data::UserRepository* uRepo, Data::QuotaTransactionRepository* tRepo, PaymentProcessor* proc);
    int getRemainingQuota(const std::string& email);
    void decrementQuota(const std::string& email);
    bool purchaseQuota(const std::string& email, int quotas, double amount, const std::string& paymentDetails);
};

class ChartService {
private:
    Data::ChartRepository* chartRepo;
    QuotaService* quotaService;
    CsvValidator* csvValidator;
    TemplateProvider* templateProvider;
    ChartGenerator* chartGenerator;
public:
    ChartService(Data::ChartRepository* cRepo, QuotaService* qService, CsvValidator* validator, TemplateProvider* provider, ChartGenerator* generator);
    std::string downloadTemplate(const std::string& chartType);
    bool validateCsv(const std::string& csvContent, const std::string& chartType, std::string& error);
    void generateChart(const std::string& csvContent, const std::string& chartType, const std::string& userEmail);
    std::vector<Data::ChartEntity> getChartHistory(const std::string& userEmail);
    std::string downloadChart(const std::string& chartId, const std::string& format);
    void deleteChart(const std::string& chartId);
};

} // namespace Business

namespace Presentation {

class AuthenticationController {
private:
    Business::UserService* userService;
public:
    AuthenticationController(Business::UserService* service);
    void handleLoginRequest(const std::string& googleToken);
};

class ProfileController {
private:
    Business::UserService* userService;
public:
    ProfileController(Business::UserService* service);
    void handleGetProfileRequest(const std::string& email);
};

class ChartTemplateController {
private:
    Business::ChartService* chartService;
public:
    ChartTemplateController(Business::ChartService* service);
    void handleDownloadTemplateRequest(const std::string& chartType);
};

class ChartGenerationController {
private:
    Business::ChartService* chartService;
public:
    ChartGenerationController(Business::ChartService* service);
    void handleUploadAndGenerateRequest(const std::string& csvContent, const std::string& chartType, const std::string& userEmail);
};

class ChartHistoryController {
private:
    Business::ChartService* chartService;
public:
    ChartHistoryController(Business::ChartService* service);
    void handleGetHistoryRequest(const std::string& userEmail);
    void handleDownloadRequest(const std::string& chartId, const std::string& format);
    void handleDeleteRequest(const std::string& chartId);
};

class QuotaController {
private:
    Business::QuotaService* quotaService;
public:
    QuotaController(Business::QuotaService* service);
    void handleGetQuotaRequest(const std::string& email);
    void handlePurchaseRequest(const std::string& email, int quotas, double amount, const std::string& paymentDetails);
};

} // namespace Presentation