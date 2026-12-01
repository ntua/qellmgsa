#ifndef MYCHARTS_ARCHITECTURE_H
#define MYCHARTS_ARCHITECTURE_H

#include <string>
#include <vector>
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
    std::string getName() const;
    void setName(const std::string& n);
    std::string getProfilePicture() const;
    void setProfilePicture(const std::string& p);
    std::string getEmail() const;
    void setEmail(const std::string& e);
    int getRemainingQuota() const;
    void setRemainingQuota(int q);
    std::time_t getCreationTimestamp() const;
    void setCreationTimestamp(std::time_t t);
    std::time_t getLastLoginTimestamp() const;
    void setLastLoginTimestamp(std::time_t t);
};

class ChartEntity {
private:
    std::string id;
    std::string type;
    std::time_t creationDate;
    std::string highchartsJson;
    std::string pdfPath;
    std::string pngPath;
    std::string svgPath;
    std::string htmlPath;
public:
    ChartEntity();
    std::string getId() const;
    void setId(const std::string& i);
    std::string getType() const;
    void setType(const std::string& t);
    std::time_t getCreationDate() const;
    void setCreationDate(std::time_t d);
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
};

class TransactionEntity {
private:
    std::string id;
    std::string userEmail;
    int quotasAdded;
    double amount;
    std::time_t timestamp;
    std::string status;
public:
    TransactionEntity();
    std::string getId() const;
    void setId(const std::string& i);
    std::string getUserEmail() const;
    void setUserEmail(const std::string& e);
    int getQuotasAdded() const;
    void setQuotasAdded(int q);
    double getAmount() const;
    void setAmount(double a);
    std::time_t getTimestamp() const;
    void setTimestamp(std::time_t t);
    std::string getStatus() const;
    void setStatus(const std::string& s);
};

class UserRepository {
public:
    void createUser(const UserEntity& user);
    UserEntity getUser(const std::string& email);
    void updateUser(const UserEntity& user);
};

class ChartRepository {
public:
    void createChart(const ChartEntity& chart, const std::string& userEmail);
    std::vector<ChartEntity> getUserCharts(const std::string& userEmail);
    ChartEntity getChart(const std::string& chartId);
    void deleteChart(const std::string& chartId);
};

class TransactionRepository {
public:
    void createTransaction(const TransactionEntity& trans);
    std::vector<TransactionEntity> getUserTransactions(const std::string& userEmail);
};

} // namespace Data

namespace Business {

class AuthenticationService {
private:
    Data::UserRepository* userRepository;
public:
    AuthenticationService(Data::UserRepository* repo);
    void registerUser(const std::string& name, const std::string& picture, const std::string& email);
    Data::UserEntity loginUser(const std::string& email);
};

class ProfileService {
private:
    Data::UserRepository* userRepository;
public:
    ProfileService(Data::UserRepository* repo);
    Data::UserEntity getProfile(const std::string& email);
};

class TemplateService {
public:
    std::string generateTemplate(const std::string& chartType);
};

class ChartValidationService {
public:
    bool isValidCSV(const std::string& csvData, const std::string& chartType, std::vector<std::string>& errors);
};

class ChartGenerationService {
public:
    std::string createHighchartsJson(const std::string& csvData, const std::string& chartType);
};

class ChartStorageService {
private:
    Data::ChartRepository* chartRepository;
    Data::UserRepository* userRepository;
    ChartValidationService* validationService;
    ChartGenerationService* generationService;
public:
    ChartStorageService(Data::ChartRepository* cr, Data::UserRepository* ur, ChartValidationService* vs, ChartGenerationService* gs);
    std::string storeChart(const std::string& csvData, const std::string& chartType, const std::string& userEmail);
    void exportChartToFormats(const std::string& chartId, const std::string& highchartsJson);
};

class HistoryService {
private:
    Data::ChartRepository* chartRepository;
public:
    HistoryService(Data::ChartRepository* cr);
    std::vector<Data::ChartEntity> getHistory(const std::string& userEmail);
    std::string getChartForDownload(const std::string& chartId, const std::string& format);
    void deleteChart(const std::string& chartId);
};

class QuotaManagementService {
private:
    Data::UserRepository* userRepository;
    Data::TransactionRepository* transactionRepository;
public:
    QuotaManagementService(Data::UserRepository* ur, Data::TransactionRepository* tr);
    int getRemainingQuota(const std::string& email);
    void addQuotas(const std::string& email, int quotas, double amount);
};

class PaymentService {
public:
    bool processPayment(double amount, const std::string& paymentDetails);
};

} // namespace Business

namespace Presentation {

class AuthenticationController {
private:
    Business::AuthenticationService* authService;
public:
    AuthenticationController(Business::AuthenticationService* as);
    void handleGoogleLogin(const std::string& token);
};

class ProfileController {
private:
    Business::ProfileService* profileService;
public:
    ProfileController(Business::ProfileService* ps);
    void displayProfile(const std::string& email);
};

class TemplateController {
private:
    Business::TemplateService* templateService;
public:
    TemplateController(Business::TemplateService* ts);
    void downloadTemplate(const std::string& chartType);
};

class ChartGeneratorController {
private:
    Business::ChartStorageService* storageService;
public:
    ChartGeneratorController(Business::ChartStorageService* ss);
    void generateChart(const std::string& csvFile, const std::string& chartType, const std::string& userEmail);
};

class HistoryController {
private:
    Business::HistoryService* historyService;
public:
    HistoryController(Business::HistoryService* hs);
    void viewHistory(const std::string& userEmail);
    void downloadChart(const std::string& chartId, const std::string& format);
    void deleteChart(const std::string& chartId);
};

class QuotaController {
private:
    Business::QuotaManagementService* quotaService;
    Business::PaymentService* paymentService;
public:
    QuotaController(Business::QuotaManagementService* qs, Business::PaymentService* ps);
    void purchaseQuotas(const std::string& userEmail, int quotas, const std::string& paymentDetails);
};

} // namespace Presentation

#endif // MYCHARTS_ARCHITECTURE_H