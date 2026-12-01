#ifndef MYCHARTS_ARCHITECTURE_H
#define MYCHARTS_ARCHITECTURE_H

#include <string>
#include <vector>
#include <map>
#include <ctime>
#include <cstdint>

namespace Data {

class ChartEntity;
class QuotaTransactionEntity;

class UserEntity {
private:
    std::string name;
    std::string profilePic;
    std::string email;
    int remainingQuota;
    std::time_t creationTimestamp;
    std::time_t lastLoginTimestamp;
    std::vector<ChartEntity*> charts;
    std::vector<QuotaTransactionEntity*> transactions;
public:
    UserEntity();
    ~UserEntity();
    std::string getName() const;
    void setName(const std::string& n);
    std::string getProfilePic() const;
    void setProfilePic(const std::string& p);
    std::string getEmail() const;
    void setEmail(const std::string& e);
    int getRemainingQuota() const;
    void setRemainingQuota(int q);
    std::time_t getCreationTimestamp() const;
    void setCreationTimestamp(std::time_t t);
    std::time_t getLastLoginTimestamp() const;
    void setLastLoginTimestamp(std::time_t t);
    std::vector<ChartEntity*> getCharts() const;
    void addChart(ChartEntity* c);
    std::vector<QuotaTransactionEntity*> getTransactions() const;
    void addTransaction(QuotaTransactionEntity* t);
};

class ChartEntity {
private:
    std::string chartID;
    std::string type;
    std::time_t creationDate;
    std::string jsonObject;
    UserEntity* owner;
    std::map<std::string, std::string> filePaths;
public:
    ChartEntity();
    ~ChartEntity();
    std::string getChartID() const;
    void setChartID(const std::string& id);
    std::string getType() const;
    void setType(const std::string& t);
    std::time_t getCreationDate() const;
    void setCreationDate(std::time_t d);
    std::string getJsonObject() const;
    void setJsonObject(const std::string& j);
    UserEntity* getOwner() const;
    void setOwner(UserEntity* o);
    std::map<std::string, std::string> getFilePaths() const;
    void addFilePath(const std::string& format, const std::string& path);
};

class QuotaTransactionEntity {
private:
    std::string transactionID;
    UserEntity* user;
    int quotaAmount;
    std::time_t date;
    std::string paymentStatus;
public:
    QuotaTransactionEntity();
    ~QuotaTransactionEntity();
    std::string getTransactionID() const;
    void setTransactionID(const std::string& id);
    UserEntity* getUser() const;
    void setUser(UserEntity* u);
    int getQuotaAmount() const;
    void setQuotaAmount(int a);
    std::time_t getDate() const;
    void setDate(std::time_t d);
    std::string getPaymentStatus() const;
    void setPaymentStatus(const std::string& s);
};

class UserRepository {
public:
    UserEntity* getUserByEmail(const std::string& email);
    void saveUser(UserEntity* user);
    void updateQuota(const std::string& email, int delta);
    void updateLastLogin(const std::string& email, std::time_t timestamp);
};

class ChartRepository {
public:
    void saveChart(ChartEntity* chart);
    std::vector<ChartEntity*> getChartsForUser(const std::string& email);
    void deleteChart(const std::string& chartID);
    ChartEntity* getChartById(const std::string& chartID);
};

class QuotaTransactionRepository {
public:
    void saveTransaction(QuotaTransactionEntity* transaction);
    std::vector<QuotaTransactionEntity*> getTransactionsForUser(const std::string& email);
};

class FileRepository {
public:
    void saveFile(const std::string& path, const std::vector<std::uint8_t>& content);
    std::vector<std::uint8_t> getFile(const std::string& path);
};

} // namespace Data

namespace Business {

enum class ChartType { BasicLine, LineWithAnnotations, BasicColumn };

class GoogleAuthIntegrator {
public:
    bool validateGoogleToken(const std::string& token);
    std::map<std::string, std::string> getGoogleUserInfo(const std::string& token);
};

class PaymentGatewayIntegrator {
public:
    bool processPayment(double amount, const std::string& paymentDetails);
};

class CSVValidator {
public:
    bool validateCSV(const std::string& csvContent, ChartType type, std::string& errorMessage);
};

class ChartGenerator {
public:
    std::string generateHighchartsJson(const std::string& csvContent, ChartType type);
};

class ChartExporter {
private:
    Data::FileRepository* fileRepo;
public:
    void exportChartToFormats(const std::string& json, std::map<std::string, std::string>& outputFilePaths);
};

class AuthenticationService {
private:
    Data::UserRepository* userRepo;
    GoogleAuthIntegrator* authIntegrator;
public:
    Data::UserEntity* authenticateAndGetUser(const std::string& token);
    void updateLastLogin(const std::string& email);
};

class ChartService {
private:
    Data::ChartRepository* chartRepo;
    Data::UserRepository* userRepo;
    Data::FileRepository* fileRepo;
    CSVValidator* validator;
    ChartGenerator* generator;
    ChartExporter* exporter;
public:
    void downloadTemplate(ChartType type, std::string& templateContent);
    std::string createChart(const std::string& csvContent, ChartType type, const std::string& userEmail);
    std::vector<Data::ChartEntity*> getUserCharts(const std::string& userEmail);
    void downloadChart(const std::string& chartID, const std::string& format, std::vector<std::uint8_t>& content);
    void deleteChart(const std::string& chartID);
};

class QuotaService {
private:
    Data::UserRepository* userRepo;
    Data::QuotaTransactionRepository* transactionRepo;
    PaymentGatewayIntegrator* paymentIntegrator;
public:
    void purchaseQuota(const std::string& userEmail, int quotaToAdd, const std::string& paymentDetails);
    int getRemainingQuota(const std::string& userEmail);
};

class ProfileService {
private:
    Data::UserRepository* userRepo;
public:
    Data::UserEntity* getUserProfile(const std::string& email);
};

} // namespace Business

namespace Presentation {

class AuthenticationController {
private:
    Business::AuthenticationService* authService;
public:
    void handleGoogleLogin(const std::string& token);
};

class TemplateController {
private:
    Business::ChartService* chartService;
public:
    void handleTemplateDownload(Business::ChartType type);
};

class ChartGenerationController {
private:
    Business::ChartService* chartService;
public:
    void handleCSVUpload(const std::string& csvContent, Business::ChartType type, const std::string& userEmail);
};

class HistoryController {
private:
    Business::ChartService* chartService;
public:
    void displayChartHistory(const std::string& userEmail);
    void handleChartDownload(const std::string& chartID, const std::string& format);
    void handleChartDelete(const std::string& chartID);
};

class QuotaController {
private:
    Business::QuotaService* quotaService;
public:
    void handleQuotaPurchase(const std::string& userEmail, int amount, const std::string& paymentDetails);
    void displayQuotaStatus(const std::string& userEmail);
};

class ProfileController {
private:
    Business::ProfileService* profileService;
    Business::QuotaService* quotaService;
public:
    void displayProfile(const std::string& userEmail);
};

} // namespace Presentation

#endif // MYCHARTS_ARCHITECTURE_H