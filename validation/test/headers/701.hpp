#pragma once

#include <string>
#include <vector>
#include <ctime>

namespace auth {

struct UserInfo {
    std::string name;
    std::string profilePicture;
    std::string email;
};

class GoogleAuthenticator {
private:
    std::string clientId;
    std::string clientSecret;
public:
    std::string getAuthorizationUrl();
    bool authenticate(const std::string& code);
    UserInfo getUserInfo(const std::string& token);
};

} // namespace auth

namespace user {

class UserProfile {
private:
    std::string name;
    std::string profilePicture;
    std::string email;
    int remainingQuota;
    std::time_t creationTimestamp;
    std::time_t lastLoginTimestamp;
public:
    std::string getName() const;
    std::string getProfilePicture() const;
    std::string getEmail() const;
    int getRemainingQuota() const;
    std::time_t getCreationTimestamp() const;
    std::time_t getLastLoginTimestamp() const;
    void setRemainingQuota(int quota);
    void setLastLoginTimestamp(std::time_t timestamp);
};

class UserRepository {
private:
    // Database connection placeholder
    std::string dbConnectionString;
public:
    void saveUser(const UserProfile& user);
    UserProfile* getUserByEmail(const std::string& email);
};

class QuotaManager {
public:
    void chargeQuota(UserProfile* user, int amount);
    void addQuota(UserProfile* user, int amount);
    void updateLastLogin(UserProfile* user);
};

class ProfileManager {
private:
    UserRepository* repository;
public:
    UserProfile* createOrUpdateProfile(const auth::UserInfo& info);
    void displayProfile(const UserProfile& user);
};

} // namespace user

namespace payment {

class PaymentGateway {
private:
    std::string apiKey;
public:
    bool processPayment(double amount, const std::string& paymentDetails);
};

class QuotaSeller {
private:
    PaymentGateway* paymentGateway;
    user::QuotaManager* quotaManager;
public:
    void sellQuota(user::UserProfile* user, int quotaAmount, double price);
};

} // namespace payment

namespace chart {

enum class ChartType { BasicLine, LineWithAnnotations, BasicColumn };

class CSVTemplateProvider {
public:
    std::string getTemplate(ChartType type);
};

class CSVUploader {
public:
    std::string uploadFile(const std::string& fileContent);
};

class CSVValidator {
public:
    bool validate(const std::string& csvData, ChartType type);
};

class ChartGenerator {
private:
    // Highcharts configuration placeholder
    std::string highchartsConfig;
public:
    GeneratedChart* generate(const std::string& csvData, ChartType type);
};

class GeneratedChart {
private:
    ChartType type;
    std::string data;
public:
    ChartType getType() const;
    std::string getData() const;
};

class ChartExporter {
public:
    void exportToPDF(const GeneratedChart& chart, const std::string& filename);
    void exportToPNG(const GeneratedChart& chart, const std::string& filename);
    void exportToSVG(const GeneratedChart& chart, const std::string& filename);
    void exportToHTML(const GeneratedChart& chart, const std::string& filename);
};

class ChartRepository {
private:
    // Storage connection placeholder
    std::string storagePath;
public:
    void saveChart(const GeneratedChart& chart, user::UserProfile* user);
    std::vector<GeneratedChart*> getChartsForUser(user::UserProfile* user);
    void deleteChart(int chartId, user::UserProfile* user);
};

class Dashboard {
private:
    ChartRepository* repository;
public:
    void displayDashboard(user::UserProfile* user);
    std::string generatePreview(int chartId);
    void downloadChart(int chartId, const std::string& format);
};

class ChartManager {
private:
    CSVUploader* uploader;
    CSVValidator* validator;
    ChartGenerator* generator;
    ChartExporter* exporter;
    user::QuotaManager* quotaManager;
    ChartRepository* repository;
public:
    void createChart(user::UserProfile* user, const std::string& csvFile, ChartType type);
};

} // namespace chart