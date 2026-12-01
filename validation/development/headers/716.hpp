#ifndef MYCHARTS_ARCHITECTURE_H
#define MYCHARTS_ARCHITECTURE_H

#include <string>
#include <vector>
#include <map>
#include <ctime>

namespace UserMicroservice {

class UserEntity {
private:
    std::string id;
    std::string name;
    std::string email;
    std::string profilePic;
    int remainingQuota;
    std::time_t creationTimestamp;
    std::time_t lastLoginTimestamp;
public:
    UserEntity();
    std::string getId() const;
    std::string getName() const;
    std::string getEmail() const;
    std::string getProfilePic() const;
    int getRemainingQuota() const;
    std::time_t getCreationTimestamp() const;
    std::time_t getLastLoginTimestamp() const;
    void setRemainingQuota(int quota);
};

class UserRepository {
public:
    UserEntity findByEmail(const std::string& email);
    void save(UserEntity& user);
    void update(UserEntity& user);
};

class AuthService {
public:
    UserEntity authenticate(const std::string& googleToken);
    void updateLastLogin(const std::string& userId);
};

class QuotaService {
public:
    int getRemainingQuota(const std::string& userId);
    void decrementQuota(const std::string& userId);
    void increaseQuota(const std::string& userId, int amount);
};

class UserController {
public:
    UserEntity getProfile(const std::string& userId);
    int getQuota(const std::string& userId);
};

}

namespace PaymentMicroservice {

class PaymentDetails {
public:
    std::string cardNumber;
    std::string expiry;
    std::string cvv;
    PaymentDetails();
};

class TransactionEntity {
private:
    std::string id;
    std::string userId;
    int quotas;
    double amount;
    std::time_t timestamp;
    bool successful;
public:
    TransactionEntity();
    std::string getId() const;
    std::string getUserId() const;
    int getQuotas() const;
    double getAmount() const;
    std::time_t getTimestamp() const;
    bool isSuccessful() const;
};

class PaymentRepository {
public:
    void save(TransactionEntity& trans);
    std::vector<TransactionEntity> getByUser(const std::string& userId);
};

class PaymentGatewayAdapter {
public:
    bool processPayment(double amount, const PaymentDetails& details);
};

class UserQuotaClient {
public:
    void increaseQuota(const std::string& userId, int amount);
};

class PaymentService {
private:
    PaymentRepository* repository;
    PaymentGatewayAdapter* gateway;
    UserQuotaClient* userQuotaClient;
public:
    bool purchaseQuota(const std::string& userId, int quotas, const PaymentDetails& details);
};

class PaymentController {
public:
    void initiatePurchase(const std::string& userId, int quotas, const PaymentDetails& details);
};

}

namespace ChartTemplateMicroservice {

enum class ChartType {
    BasicLine,
    LineWithAnnotations,
    BasicColumn
};

class TemplateGenerator {
public:
    std::string generateCsvTemplate(ChartType type);
};

class TemplateService {
private:
    TemplateGenerator* generator;
public:
    std::string getTemplate(ChartType type);
};

class TemplateController {
public:
    std::string downloadTemplate(const std::string& typeStr);
};

}

namespace ChartHistoryMicroservice {

class ChartEntity {
private:
    std::string id;
    std::string userId;
    std::string type;
    std::time_t creationDate;
    std::string highchartsJson;
public:
    ChartEntity();
    std::string getId() const;
    std::string getUserId() const;
    std::string getType() const;
    std::time_t getCreationDate() const;
    std::string getHighchartsJson() const;
};

class ChartRepository {
public:
    void save(ChartEntity& entity);
    std::vector<ChartEntity> getByUser(const std::string& userId);
    ChartEntity getById(const std::string& id);
    void deleteById(const std::string& id);
};

class HistoryStorageClient {
public:
    std::vector<char> getFile(const std::string& path);
};

class HistoryService {
private:
    ChartRepository* repository;
    HistoryStorageClient* storageClient;
public:
    std::vector<ChartEntity> getChartHistory(const std::string& userId);
    std::vector<char> downloadChart(const std::string& chartId, const std::string& format);
    void deleteChart(const std::string& chartId);
    std::string getPreview(const std::string& chartId);
};

class HistoryController {
public:
    std::vector<ChartEntity> listCharts(const std::string& userId);
    std::vector<char> download(const std::string& chartId, const std::string& format);
    void removeChart(const std::string& chartId);
};

}

namespace ChartGenerationMicroservice {

class GenerationCsvParser {
public:
    std::map<std::string, std::vector<std::string>> parse(const std::string& csv);
};

class GenerationCsvValidator {
public:
    bool validate(const std::string& csv, const std::string& chartType);
    std::vector<std::string> getValidationErrors();
};

class HighchartsGenerator {
public:
    std::string generateHighchartsJson(const std::map<std::string, std::vector<std::string>>& data, const std::string& chartType);
};

class GenerationStorageClient {
public:
    void saveFile(const std::string& path, const std::vector<char>& data);
};

class ChartFormatExporter {
private:
    GenerationStorageClient* storageClient;
public:
    void exportToPdf(const std::string& json, const std::string& chartId);
    void exportToPng(const std::string& json, const std::string& chartId);
    void exportToSvg(const std::string& json, const std::string& chartId);
    void exportToHtml(const std::string& json, const std::string& chartId);
};

class UserQuotaCheckerClient {
public:
    bool hasQuota(const std::string& userId);
    void decrementQuota(const std::string& userId);
};

class ChartHistoryClient {
public:
    void saveChartEntity(const ChartHistoryMicroservice::ChartEntity& entity);
};

class GenerationService {
private:
    GenerationCsvValidator* validator;
    GenerationCsvParser* parser;
    HighchartsGenerator* generator;
    ChartFormatExporter* exporter;
    UserQuotaCheckerClient* quotaClient;
    ChartHistoryClient* historyClient;
public:
    std::string generateAndSaveChart(const std::string& userId, const std::string& chartType, const std::string& csv);
    std::string generatePreview(const std::string& userId, const std::string& chartType, const std::string& csv);
};

class GenerationController {
public:
    std::string createChart(const std::string& userId, const std::string& chartType, const std::string& csvFile);
};

}

#endif // MYCHARTS_ARCHITECTURE_H