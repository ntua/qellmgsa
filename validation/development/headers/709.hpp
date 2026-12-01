#ifndef MYCHARTS_H
#define MYCHARTS_H

#include <string>
#include <vector>
#include <map>
#include <memory>
#include <ctime>

namespace AuthService {

class AuthToken {
private:
    std::string token;
    time_t expiry;
public:
    std::string getToken() const;
    time_t getExpiry() const;
};

class UserAuthInfo {
private:
    std::string email;
    std::string name;
    std::string picture;
public:
    std::string getEmail() const;
    std::string getName() const;
    std::string getPicture() const;
};

class AuthUserClient {
public:
    std::string createOrGetUserId(const UserAuthInfo& info);
};

class GoogleOAuthAuthenticator {
private:
    std::string clientId;
    std::string clientSecret;
    std::string redirectUri;
    AuthUserClient userClient;
public:
    std::string generateLoginUrl();
    AuthToken validateCode(std::string code);
    UserAuthInfo getUserInfo(AuthToken token);
};

} // namespace AuthService

namespace UserService {

class User {
private:
    std::string id;
    std::string name;
    std::string picture;
    std::string email;
    int remainingQuota;
    time_t creationTime;
    time_t lastLoginTime;
public:
    std::string getId() const;
    std::string getName() const;
    std::string getPicture() const;
    std::string getEmail() const;
    int getRemainingQuota() const;
    time_t getCreationTime() const;
    time_t getLastLoginTime() const;
    void setName(const std::string& n);
    void setPicture(const std::string& p);
    void setEmail(const std::string& e);
    void decrementQuota();
    void addQuota(int amount);
    void setLastLoginTime(time_t t);
};

class UserRepository {
public:
    void save(User& user);
    User getById(const std::string& id);
    void update(User& user);
};

class ProfileService {
private:
    UserRepository repository;
public:
    User getProfile(const std::string& userId);
    void updateLastLogin(const std::string& userId, time_t time);
};

class UserQuotaService {
private:
    UserRepository repository;
public:
    bool hasQuota(const std::string& userId);
    void decrementQuota(const std::string& userId);
    void addQuota(const std::string& userId, int amount);
};

} // namespace UserService

namespace ChartTemplateService {

enum class ChartType : int { BasicLine = 0, LineWithAnnotations = 1, BasicColumn = 2 };

class CSVTemplate {
private:
    ChartType type;
    std::string headers;
    std::string sampleData;
    std::string guidelines;
public:
    ChartType getType() const;
    std::string getHeaders() const;
    std::string getSampleData() const;
    std::string getGuidelines() const;
    std::string generateCSV();
};

class TemplateRepository {
public:
    CSVTemplate getTemplate(ChartType type);
};

class TemplateServiceHandler {
private:
    TemplateRepository repository;
public:
    std::string downloadTemplate(ChartType type);
};

} // namespace ChartTemplateService

namespace ChartStorageService {

class StoredChartMetadata {
private:
    std::string id;
    std::string userId;
    ChartTemplateService::ChartType type;
    time_t creationDate;
    std::string highchartsJson;
public:
    std::string getId() const;
    std::string getUserId() const;
    ChartTemplateService::ChartType getType() const;
    time_t getCreationDate() const;
    std::string getHighchartsJson() const;
};

class ChartFile {
private:
    std::string chartId;
    std::string format;
    std::string path;
public:
    std::string getChartId() const;
    std::string getFormat() const;
    std::string getPath() const;
};

class ChartMetadataRepository {
public:
    void save(StoredChartMetadata& meta);
    std::vector<StoredChartMetadata> getByUser(const std::string& userId);
    void deleteMetadata(const std::string& chartId);
};

class ChartFileRepository {
public:
    void store(ChartFile& file);
    ChartFile get(const std::string& chartId, const std::string& format);
    void deleteFile(const std::string& chartId, const std::string& format);
};

class ChartStorageHandler {
private:
    ChartMetadataRepository metaRepo;
    ChartFileRepository fileRepo;
public:
    void saveChart(const std::string& userId, ChartTemplateService::ChartType type, const std::string& highchartsJson, const std::map<std::string, std::string>& files);
    std::vector<StoredChartMetadata> getHistory(const std::string& userId);
    ChartFile download(const std::string& chartId, const std::string& format);
    void deleteChart(const std::string& chartId);
};

} // namespace ChartStorageService

namespace PaymentService {

class PaymentTransaction {
private:
    std::string id;
    std::string userId;
    int quotas;
    double amount;
    time_t timestamp;
    bool successful;
public:
    std::string getId() const;
    std::string getUserId() const;
    int getQuotas() const;
    double getAmount() const;
    time_t getTimestamp() const;
    bool isSuccessful() const;
};

class PaymentRepository {
public:
    void save(PaymentTransaction& trans);
    std::vector<PaymentTransaction> getByUser(const std::string& userId);
};

class PaymentGateway {
private:
    std::string apiKey;
public:
    bool processPayment(double amount, const std::string& details);
};

class PaymentQuotaClient {
public:
    void addQuota(const std::string& userId, int amount);
};

class PaymentController {
private:
    PaymentGateway gateway;
    PaymentRepository repository;
    PaymentQuotaClient quotaClient;
public:
    void purchaseQuota(const std::string& userId, int quotas, double amount);
};

} // namespace PaymentService

namespace ChartGenerationService {

class CSVData {
private:
    std::string content;
public:
    std::string getContent() const;
};

class ChartValidator {
private:
    std::vector<std::string> errors;
public:
    bool validate(const CSVData& data, ChartTemplateService::ChartType chartType);
    std::vector<std::string> getErrors() const;
};

class HighchartsAdapter {
public:
    std::string generateJson(const CSVData& data, ChartTemplateService::ChartType chartType);
    void renderPreview(const std::string& json);
};

class ChartFormatExporter {
public:
    std::string exportToPDF(const std::string& json);
    std::string exportToPNG(const std::string& json);
    std::string exportToSVG(const std::string& json);
    std::string exportToHTML(const std::string& json);
};

class GeneratedChart {
private:
    std::string id;
    std::string highchartsJson;
    ChartTemplateService::ChartType type;
public:
    std::string getId() const;
    std::string getHighchartsJson() const;
    ChartTemplateService::ChartType getType() const;
};

class GenerationQuotaClient {
public:
    bool hasQuota(const std::string& userId);
    void decrementQuota(const std::string& userId);
};

class GenerationStorageClient {
public:
    void saveChart(const std::string& userId, ChartTemplateService::ChartType type, const std::string& highchartsJson, const std::map<std::string, std::string>& files);
};

class ChartGenerationController {
private:
    ChartValidator validator;
    HighchartsAdapter highcharts;
    ChartFormatExporter exporter;
    GenerationQuotaClient quotaClient;
    GenerationStorageClient storageClient;
public:
    GeneratedChart generate(const std::string& userId, const CSVData& data, ChartTemplateService::ChartType chartType);
};

} // namespace ChartGenerationService

#endif // MYCHARTS_H