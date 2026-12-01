#include <string>
#include <vector>

namespace Data {

class UserEntity {
private:
    std::string name;
    std::string profilePicture;
    std::string email;
    int remainingQuota;
    std::string creationTimestamp;
    std::string lastLoginTimestamp;
public:
    UserEntity();
    std::string getName() const;
    void setName(const std::string& name);
    std::string getProfilePicture() const;
    void setProfilePicture(const std::string& profilePicture);
    std::string getEmail() const;
    void setEmail(const std::string& email);
    int getRemainingQuota() const;
    void setRemainingQuota(int quota);
    std::string getCreationTimestamp() const;
    void setCreationTimestamp(const std::string& timestamp);
    std::string getLastLoginTimestamp() const;
    void setLastLoginTimestamp(const std::string& timestamp);
};

class ChartEntity {
private:
    std::string id;
    std::string userId;
    std::string type;
    std::string creationDate;
    std::string highchartsJson;
public:
    ChartEntity();
    std::string getId() const;
    void setId(const std::string& id);
    std::string getUserId() const;
    void setUserId(const std::string& userId);
    std::string getType() const;
    void setType(const std::string& type);
    std::string getCreationDate() const;
    void setCreationDate(const std::string& date);
    std::string getHighchartsJson() const;
    void setHighchartsJson(const std::string& json);
};

class TransactionEntity {
private:
    std::string id;
    std::string userId;
    int quotasPurchased;
    double amount;
    std::string date;
public:
    TransactionEntity();
    std::string getId() const;
    void setId(const std::string& id);
    std::string getUserId() const;
    void setUserId(const std::string& userId);
    int getQuotasPurchased() const;
    void setQuotasPurchased(int quotas);
    double getAmount() const;
    void setAmount(double amount);
    std::string getDate() const;
    void setDate(const std::string& date);
};

class UserRepository {
public:
    void save(const UserEntity& user);
    UserEntity findByEmail(const std::string& email);
    void updateQuota(const std::string& email, int newQuota);
    void updateLastLogin(const std::string& email, const std::string& timestamp);
};

class ChartRepository {
public:
    void save(const ChartEntity& chart);
    std::vector<ChartEntity> findByUserId(const std::string& userId);
    void deleteById(const std::string& chartId);
    ChartEntity findById(const std::string& chartId);
};

class TransactionRepository {
public:
    void save(const TransactionEntity& transaction);
    std::vector<TransactionEntity> findByUserId(const std::string& userId);
};

} // namespace Data

namespace Business {

enum class ChartType { BasicLine, LineWithAnnotations, BasicColumn };

class AuthenticationService {
private:
    Data::UserRepository* userRepository;
public:
    AuthenticationService(Data::UserRepository* repo);
    bool authenticateWithGoogle(const std::string& token, std::string& emailOut);
    void registerUser(const Data::UserEntity& user);
};

class UserService {
private:
    Data::UserRepository* userRepository;
public:
    UserService(Data::UserRepository* repo);
    Data::UserEntity getProfile(const std::string& email);
    void updateQuota(const std::string& email, int delta);
};

class ChartService {
private:
    Data::ChartRepository* chartRepository;
    Data::UserRepository* userRepository;
public:
    ChartService(Data::ChartRepository* chartRepo, Data::UserRepository* userRepo);
    std::string generateTemplate(ChartType type);
    bool validateCsv(const std::string& csvContent, ChartType type);
    std::string generatePreview(const std::string& csvContent, ChartType type);
    void createAndSaveChart(const std::string& userEmail, ChartType type, const std::string& csvContent);
    std::vector<Data::ChartEntity> getHistory(const std::string& userEmail);
    void deleteChart(const std::string& chartId);
    std::string exportChart(const std::string& chartId, const std::string& format);
};

class PaymentService {
private:
    Data::TransactionRepository* transactionRepository;
    Data::UserRepository* userRepository;
public:
    PaymentService(Data::TransactionRepository* transRepo, Data::UserRepository* userRepo);
    bool processPurchase(const std::string& userEmail, int quotas, double amount);
    void confirmPayment(const std::string& transactionId, bool success);
};

} // namespace Business

namespace Presentation {

class HomeController {
public:
    void displayLandingPage();
    void displayPricing();
};

class AuthenticationController {
private:
    Business::AuthenticationService* authService;
public:
    AuthenticationController(Business::AuthenticationService* service);
    void handleGoogleLogin(const std::string& token);
};

class ProfileController {
private:
    Business::UserService* userService;
public:
    ProfileController(Business::UserService* service);
    void displayProfile(const std::string& userEmail);
};

class ChartController {
private:
    Business::ChartService* chartService;
    Business::UserService* userService;
public:
    ChartController(Business::ChartService* chartSvc, Business::UserService* userSvc);
    void handleTemplateDownload(Business::ChartType type);
    void handleCsvUpload(const std::string& csvFile, const std::string& userEmail, Business::ChartType type);
    void handleHistoryView(const std::string& userEmail);
    void handleChartDownload(const std::string& chartId, const std::string& format);
    void handleChartDelete(const std::string& chartId);
};

class QuotaController {
private:
    Business::PaymentService* paymentService;
    Business::UserService* userService;
public:
    QuotaController(Business::PaymentService* paySvc, Business::UserService* userSvc);
    void displayQuotaStore(const std::string& userEmail);
    void handlePurchase(const std::string& userEmail, int quotas);
};

} // namespace Presentation