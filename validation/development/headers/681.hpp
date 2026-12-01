#include <string>
#include <vector>
#include <map>

namespace Data {

struct UserEntity {
    std::string name;
    std::string profilePic;
    std::string email;
    int remainingQuota;
    std::string creationTimestamp;
    std::string lastLoginTimestamp;
};

struct ChartEntity {
    std::string id;
    std::string type;
    std::string creationDate;
    std::string highchartsJson;
    std::string pdfPath;
    std::string pngPath;
    std::string svgPath;
    std::string htmlPath;
};

struct TransactionEntity {
    std::string id;
    std::string userEmail;
    int quotasPurchased;
    std::string timestamp;
    std::string paymentStatus;
};

class UserRepository {
public:
    UserEntity getUser(const std::string& email);
    void saveUser(const UserEntity& user);
    void updateQuota(const std::string& email, int delta);
    void updateLastLogin(const std::string& email, const std::string& timestamp);
};

class ChartRepository {
public:
    void saveChart(const ChartEntity& chart, const std::string& userEmail);
    std::vector<ChartEntity> getChartsForUser(const std::string& userEmail);
    ChartEntity getChartById(const std::string& id);
    void deleteChart(const std::string& id);
};

class TransactionRepository {
public:
    void saveTransaction(const TransactionEntity& transaction);
    std::vector<TransactionEntity> getTransactionsForUser(const std::string& userEmail);
};

} // namespace Data

namespace Business {

enum class ChartType {
    BasicLine,
    LineWithAnnotations,
    BasicColumn
};

class CsvParser {
public:
    std::map<std::string, std::vector<std::string>> parseCsv(const std::string& csvContent);
};

class ChartRenderer {
public:
    std::string generateJson(const std::map<std::string, std::vector<std::string>>& data, ChartType type);
    void exportToFormats(const std::string& json, const std::string& id, ChartEntity& entity);
};

class AuthenticationService {
private:
    Data::UserRepository* userRepository;
public:
    AuthenticationService(Data::UserRepository* repo);
    bool authenticate(const std::string& googleToken, std::string& outEmail);
    void registerNewUser(const std::string& email, const std::string& name, const std::string& profilePic, const std::string& creationTimestamp);
    void updateLastLogin(const std::string& email, const std::string& timestamp);
};

class TemplateService {
public:
    std::string getCsvTemplate(ChartType type);
};

class ValidationService {
private:
    CsvParser* csvParser;
public:
    ValidationService(CsvParser* parser);
    std::vector<std::string> validateCsv(const std::string& csvContent, ChartType type);
};

class ChartGenerationService {
private:
    Data::ChartRepository* chartRepository;
    ChartRenderer* renderer;
    CsvParser* csvParser;
public:
    ChartGenerationService(Data::ChartRepository* repo, ChartRenderer* rend, CsvParser* pars);
    Data::ChartEntity generateAndSaveChart(const std::string& csvContent, ChartType type, const std::string& userEmail);
};

class QuotaService {
private:
    Data::UserRepository* userRepository;
public:
    QuotaService(Data::UserRepository* repo);
    bool hasAvailableQuota(const std::string& email);
    void decrementQuota(const std::string& email);
    void addQuotas(const std::string& email, int amount);
};

class PaymentService {
private:
    QuotaService* quotaService;
    Data::TransactionRepository* transactionRepository;
public:
    PaymentService(QuotaService* qs, Data::TransactionRepository* tr);
    bool processPayment(const std::string& email, int quotasToBuy, const std::string& paymentDetails);
};

class ProfileService {
private:
    Data::UserRepository* userRepository;
public:
    ProfileService(Data::UserRepository* repo);
    Data::UserEntity getProfile(const std::string& email);
};

class HistoryService {
private:
    Data::ChartRepository* chartRepository;
public:
    HistoryService(Data::ChartRepository* repo);
    std::vector<Data::ChartEntity> getUserCharts(const std::string& email);
    std::string getChartFilePath(const std::string& chartId, const std::string& format);
    void deleteUserChart(const std::string& chartId);
};

} // namespace Business

namespace Presentation {

class AuthController {
private:
    Business::AuthenticationService* authService;
public:
    AuthController(Business::AuthenticationService* service);
    void handleGoogleLogin(const std::string& token);
};

class TemplateController {
private:
    Business::TemplateService* templateService;
public:
    TemplateController(Business::TemplateService* service);
    void handleDownloadTemplate(const std::string& chartTypeStr);
};

class UploadController {
private:
    Business::ValidationService* validationService;
    Business::QuotaService* quotaService;
    Business::ChartGenerationService* chartGenService;
public:
    UploadController(Business::ValidationService* vs, Business::QuotaService* qs, Business::ChartGenerationService* cgs);
    void handleCsvUpload(const std::string& csvContent, const std::string& chartTypeStr, const std::string& userEmail);
    void handleChartConfirmation(const std::string& previewId);
};

class HistoryController {
private:
    Business::HistoryService* historyService;
public:
    HistoryController(Business::HistoryService* service);
    void handleViewHistory(const std::string& userEmail);
    void handleDownloadChart(const std::string& chartId, const std::string& format);
    void handleDeleteChart(const std::string& chartId);
};

class QuotaController {
private:
    Business::PaymentService* paymentService;
    Business::QuotaService* quotaService;
public:
    QuotaController(Business::PaymentService* ps, Business::QuotaService* qs);
    void handlePurchaseQuotas(const std::string& userEmail, int quotas, const std::string& paymentDetails);
};

class ProfileController {
private:
    Business::ProfileService* profileService;
public:
    ProfileController(Business::ProfileService* service);
    void handleViewProfile(const std::string& userEmail);
};

} // namespace Presentation