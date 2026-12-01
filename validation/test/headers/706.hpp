#ifndef MYCHARTS_H
#define MYCHARTS_H

#include <string>
#include <vector>
#include <map>
#include <ctime>

namespace UserProfile {

class User {
private:
    std::string id;
    std::string name;
    std::string profilePicture;
    std::string email;
    int remainingQuota;
    std::time_t creationTimestamp;
    std::time_t lastLoginTimestamp;
public:
    User();
    const std::string& getId() const;
    const std::string& getName() const;
    const std::string& getProfilePicture() const;
    const std::string& getEmail() const;
    int getRemainingQuota() const;
    std::time_t getCreationTimestamp() const;
    std::time_t getLastLoginTimestamp() const;
    void setRemainingQuota(int quota);
    void setLastLoginTimestamp(std::time_t time);
};

class UserRepository {
public:
    void save(const User& user);
    User findById(const std::string& id);
    void update(const User& user);
};

class QuotaManager {
private:
    UserRepository* userRepo;
public:
    QuotaManager();
    bool hasQuota(const std::string& userId);
    void decrementQuota(const std::string& userId);
    void addQuota(const std::string& userId, int amount);
};

class ProfileService {
private:
    UserRepository* userRepo;
public:
    ProfileService();
    User getProfile(const std::string& userId);
    void updateLastLogin(const std::string& userId, std::time_t time);
};

} // namespace UserProfile

namespace Authentication {

namespace UserProfile {
class User;
class UserRepository;
class QuotaManager;
class ProfileService;
}

class GoogleAuthHandler {
private:
    UserProfile::UserRepository* userRepo;
    UserProfile::QuotaManager* quotaManager;
    UserProfile::ProfileService* profileService;
public:
    GoogleAuthHandler();
    std::string login(const std::string& code);
    void logout(const std::string& token);
};

class AuthSession {
private:
    std::string token;
    std::string userId;
    std::time_t expiry;
public:
    AuthSession();
    bool isValid() const;
    const std::string& getToken() const;
    const std::string& getUserId() const;
    std::time_t getExpiry() const;
};

} // namespace Authentication

namespace Chart {

namespace UserProfile {
class QuotaManager;
}

enum class ChartType {
    BasicLine,
    LineWithAnnotations,
    BasicColumn
};

class CSVTemplate {
private:
    ChartType type;
    std::vector<std::string> headers;
    std::vector<std::vector<std::string>> sampleData;
public:
    CSVTemplate(ChartType t);
    std::string toCSVString();
};

class TemplateService {
public:
    CSVTemplate getTemplate(ChartType type);
};

class CSVFile {
private:
    std::string filename;
    std::string content;
public:
    CSVFile(const std::string& fn, const std::string& cont);
    const std::string& getFilename() const;
    const std::string& getContent() const;
};

class CSVValidator {
private:
    std::string error;
public:
    bool validate(const CSVFile& file, ChartType type);
    const std::string& getError() const;
};

class HighchartsRenderer {
public:
    std::string generateJson(const CSVFile& file, ChartType type);
};

class Chart {
private:
    std::string id;
    std::string userId;
    ChartType type;
    std::time_t creationDate;
    std::string highchartsJson;
    std::map<std::string, std::string> formatPaths;
public:
    Chart();
    const std::string& getId() const;
    const std::string& getUserId() const;
    ChartType getType() const;
    std::time_t getCreationDate() const;
    const std::string& getHighchartsJson() const;
    const std::map<std::string, std::string>& getFormatPaths() const;
};

class ChartExporter {
public:
    void exportToFormats(Chart& chart);
};

class ChartRepository {
public:
    void save(const Chart& chart);
    std::vector<Chart> findByUserId(const std::string& userId);
    Chart findById(const std::string& id);
    void deleteById(const std::string& id);
};

class ChartService {
private:
    CSVValidator* validator;
    HighchartsRenderer* renderer;
    ChartExporter* exporter;
    ChartRepository* repository;
    UserProfile::QuotaManager* quotaManager;
public:
    ChartService();
    Chart generateAndSave(const std::string& userId, const CSVFile& file, ChartType type);
};

class HistoryService {
private:
    ChartRepository* repository;
public:
    HistoryService();
    std::vector<Chart> getHistory(const std::string& userId);
    std::string getPreview(const std::string& chartId);
    void deleteChart(const std::string& chartId);
};

class DownloadService {
private:
    ChartRepository* repository;
public:
    DownloadService();
    std::string getDownloadPath(const std::string& chartId, const std::string& format);
};

} // namespace Chart

namespace Payment {

namespace UserProfile {
class QuotaManager;
}

class QuotaPackage {
private:
    int quotaAmount;
    double price;
public:
    QuotaPackage(int amt, double pr);
    int getQuotaAmount() const;
    double getPrice() const;
};

class PaymentTransaction {
private:
    std::string id;
    std::string userId;
    int quotaAmount;
    double amountPaid;
    std::time_t timestamp;
    std::string status;
public:
    PaymentTransaction();
    const std::string& getId() const;
    const std::string& getUserId() const;
    int getQuotaAmount() const;
    double getAmountPaid() const;
    std::time_t getTimestamp() const;
    const std::string& getStatus() const;
    void setStatus(const std::string& st);
};

class TransactionRepository {
public:
    void save(const PaymentTransaction& t);
    PaymentTransaction findById(const std::string& id);
};

class PaymentGatewayIntegrator {
public:
    std::string initiatePayment(const PaymentTransaction& t);
    bool confirmPayment(const std::string& paymentId);
};

class EmailNotifier {
public:
    void sendReceipt(const std::string& email, const PaymentTransaction& t);
};

class QuotaPurchaseService {
private:
    PaymentGatewayIntegrator* gateway;
    TransactionRepository* repo;
    UserProfile::QuotaManager* quotaManager;
    EmailNotifier* notifier;
public:
    QuotaPurchaseService();
    void purchaseQuota(const std::string& userId, const QuotaPackage& pkg);
};

} // namespace Payment

#endif // MYCHARTS_H