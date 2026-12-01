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
    std::string getName() const;
    void setName(const std::string& value);
    std::string getProfilePicture() const;
    void setProfilePicture(const std::string& value);
    std::string getEmail() const;
    void setEmail(const std::string& value);
    int getRemainingQuota() const;
    void setRemainingQuota(int value);
    std::time_t getCreationTimestamp() const;
    void setCreationTimestamp(std::time_t value);
    std::time_t getLastLoginTimestamp() const;
    void setLastLoginTimestamp(std::time_t value);
};

class ChartEntity {
private:
    std::string chartID;
    std::string chartType;
    std::time_t creationDate;
    std::string highchartsJson;
    std::string userEmail;
    std::string pdfPath;
    std::string pngPath;
    std::string svgPath;
    std::string htmlPath;
public:
    std::string getChartID() const;
    void setChartID(const std::string& value);
    std::string getChartType() const;
    void setChartType(const std::string& value);
    std::time_t getCreationDate() const;
    void setCreationDate(std::time_t value);
    std::string getHighchartsJson() const;
    void setHighchartsJson(const std::string& value);
    std::string getUserEmail() const;
    void setUserEmail(const std::string& value);
    std::string getPdfPath() const;
    void setPdfPath(const std::string& value);
    std::string getPngPath() const;
    void setPngPath(const std::string& value);
    std::string getSvgPath() const;
    void setSvgPath(const std::string& value);
    std::string getHtmlPath() const;
    void setHtmlPath(const std::string& value);
};

class TransactionEntity {
private:
    std::string transactionID;
    std::string userEmail;
    int quotasAdded;
    double amount;
    std::time_t timestamp;
    bool successful;
public:
    std::string getTransactionID() const;
    void setTransactionID(const std::string& value);
    std::string getUserEmail() const;
    void setUserEmail(const std::string& value);
    int getQuotasAdded() const;
    void setQuotasAdded(int value);
    double getAmount() const;
    void setAmount(double value);
    std::time_t getTimestamp() const;
    void setTimestamp(std::time_t value);
    bool isSuccessful() const;
    void setSuccessful(bool value);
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
    std::vector<ChartEntity> getChartsByUser(const std::string& userEmail);
    ChartEntity getChartByID(const std::string& chartID);
    void deleteChart(const std::string& chartID);
};

class TransactionRepository {
public:
    void saveTransaction(const TransactionEntity& transaction);
    std::vector<TransactionEntity> getTransactionsByUser(const std::string& userEmail);
};

class FileStorage {
public:
    void saveFile(const std::string& path, const std::string& content);
    std::string getFileContent(const std::string& path);
};

} // namespace Data

namespace Business {

class UserService {
private:
    Data::UserRepository* userRepository;
public:
    Data::UserEntity getUser(const std::string& email);
    void updateQuota(const std::string& email, int delta);
    bool hasQuota(const std::string& email);
    void updateLastLogin(const std::string& email);
    void createUser(const Data::UserEntity& user);
};

class AuthenticationService {
private:
    UserService* userService;
public:
    bool authenticate(const std::string& googleToken);
    std::string getUserEmail(const std::string& googleToken);
    void login(const std::string& googleToken);
};

class ChartService {
private:
    Data::ChartRepository* chartRepository;
    Data::FileStorage* fileStorage;
    UserService* userService;
public:
    std::string generateTemplate(const std::string& chartType);
    bool validateCsv(const std::string& csvContent, const std::string& chartType, std::vector<std::string>& errors);
    std::string generateHighchartsJson(const std::string& csvContent, const std::string& chartType);
    void generateFormats(const std::string& json, const std::string& chartID, std::string& pdfPath, std::string& pngPath, std::string& svgPath, std::string& htmlPath);
    bool createChart(const std::string& csvContent, const std::string& chartType, const std::string& email);
    std::vector<Data::ChartEntity> getUserCharts(const std::string& email);
    void deleteChart(const std::string& chartID, const std::string& email);
    std::string getChartFile(const std::string& chartID, const std::string& format);
};

class PaymentService {
private:
    UserService* userService;
    Data::TransactionRepository* transactionRepository;
public:
    bool processPurchase(const std::string& email, int quotas, double amount);
};

} // namespace Business

namespace Presentation {

class AuthController {
private:
    Business::AuthenticationService* authService;
public:
    void handleLoginRequest(const std::string& googleToken);
};

class ProfileController {
private:
    Business::UserService* userService;
public:
    void handleViewProfileRequest(const std::string& email);
};

class ChartCreationController {
private:
    Business::ChartService* chartService;
public:
    void handleDownloadTemplateRequest(const std::string& chartType);
    void handleUploadAndGenerateRequest(const std::string& csvContent, const std::string& chartType, const std::string& email);
};

class HistoryController {
private:
    Business::ChartService* chartService;
public:
    void handleViewHistoryRequest(const std::string& email);
    void handleDownloadRequest(const std::string& chartID, const std::string& format, const std::string& email);
    void handleDeleteRequest(const std::string& chartID, const std::string& email);
};

class QuotaController {
private:
    Business::PaymentService* paymentService;
public:
    void handlePurchaseRequest(const std::string& email, int quotas);
};

} // namespace Presentation

#endif // MYCHARTS_ARCHITECTURE_H