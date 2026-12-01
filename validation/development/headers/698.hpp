#ifndef ARCHITECTURE_H
#define ARCHITECTURE_H

#include <string>
#include <vector>
#include <map>
#include <ctime>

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
public:
    void save(const UserProfile& user);
    UserProfile load(const std::string& userId);
};

class UserService {
private:
    UserRepository repository;
public:
    UserProfile getProfile(const std::string& userId);
    void updateLastLogin(const std::string& userId);
    bool hasQuota(const std::string& userId);
    void deductQuota(const std::string& userId);
    void addQuota(const std::string& userId, int amount);
};

class UserController {
private:
    UserService service;
public:
    UserProfile handleGetProfile(const std::string& token);
};

}

namespace chart_storage {

class StoredChart {
private:
    std::string chartId;
    std::string userId;
    std::string type;
    std::time_t createdAt;
public:
    std::string getChartId() const;
    std::string getUserId() const;
    std::string getType() const;
    std::time_t getCreatedAt() const;
};

class ChartRepository {
public:
    void storeChart(const StoredChart& chart, const std::map<std::string, std::string>& fileContents);
    StoredChart getChart(const std::string& chartId);
    std::vector<StoredChart> getUserCharts(const std::string& userId);
    void deleteChart(const std::string& chartId);
    std::string getChartFile(const std::string& chartId, const std::string& format);
    std::string generatePreview(const std::string& chartId);
};

class StorageService {
private:
    ChartRepository repository;
public:
    std::string saveChart(const std::string& userId, const std::string& type, const std::map<std::string, std::string>& fileContents);
    StoredChart getStoredChart(const std::string& chartId);
    std::vector<StoredChart> getUserChartHistory(const std::string& userId);
    void removeChart(const std::string& chartId);
    std::string retrieveFile(const std::string& chartId, const std::string& format);
    std::string getPreview(const std::string& chartId);
};

class StorageController {
private:
    StorageService service;
public:
    std::string handleSaveChart(const std::string& userId, const std::string& type, const std::map<std::string, std::string>& fileContents);
    void handleRemoveChart(const std::string& chartId);
};

}

namespace auth {

class AuthUserServiceClient {
public:
    user::UserProfile getOrCreateUser(const std::string& googleId, const std::string& name, const std::string& email, const std::string& picture);
    void updateLastLogin(const std::string& userId);
};

class GoogleAuthHandler {
private:
    std::string clientId;
    std::string clientSecret;
public:
    std::string generateAuthUrl();
    bool validateCode(const std::string& code);
    std::map<std::string, std::string> getGoogleUserInfo(const std::string& accessToken);
};

class AuthService {
private:
    GoogleAuthHandler handler;
    AuthUserServiceClient userClient;
public:
    std::string authenticate(const std::string& code);
};

class AuthController {
private:
    AuthService service;
public:
    std::string handleAuthRequest(const std::string& code);
};

}

namespace payment {

class PaymentUserServiceClient {
public:
    void addQuota(const std::string& userId, int amount);
};

class PaymentGatewayIntegrator {
private:
    std::string apiKey;
public:
    bool processPayment(double amount, const std::string& paymentDetails);
};

class PaymentService {
private:
    PaymentGatewayIntegrator gateway;
    PaymentUserServiceClient userClient;
public:
    void purchaseQuota(const std::string& userId, int quotaAmount, const std::string& paymentDetails);
};

class PaymentController {
private:
    PaymentService service;
public:
    void handlePurchaseQuota(const std::string& userId, int quotaAmount, const std::string& paymentDetails);
};

}

namespace chart_generation {

class ChartTemplateProvider {
public:
    std::string getTemplateForType(const std::string& type);
};

class CsvValidator {
public:
    bool validate(const std::string& csvContent, const std::string& type);
};

class HighchartsAdapter {
public:
    std::map<std::string, std::string> generateChartFiles(const std::string& csvData, const std::string& type);
};

class ChartGenUserServiceClient {
public:
    bool checkQuota(const std::string& userId);
    void deductQuota(const std::string& userId);
};

class ChartGenStorageServiceClient {
public:
    std::string saveChart(const std::string& userId, const std::string& type, const std::map<std::string, std::string>& files);
};

class ChartGenerationService {
private:
    ChartTemplateProvider templateProvider;
    CsvValidator validator;
    HighchartsAdapter generator;
    ChartGenUserServiceClient userClient;
    ChartGenStorageServiceClient storageClient;
public:
    std::string createChart(const std::string& userId, const std::string& type, const std::string& csvContent);
};

class ChartGenerationController {
private:
    ChartGenerationService service;
public:
    std::string handleDownloadTemplate(const std::string& type);
    std::string handleUploadAndGenerate(const std::string& userId, const std::string& type, const std::string& csvContent);
};

}

namespace dashboard {

class DashboardUserServiceClient {
public:
    user::UserProfile getProfile(const std::string& userId);
};

class DashboardStorageServiceClient {
public:
    std::vector<chart_storage::StoredChart> getChartHistory(const std::string& userId);
    std::string getPreview(const std::string& chartId);
    std::string downloadFile(const std::string& chartId, const std::string& format);
    void deleteChart(const std::string& chartId);
};

class DashboardService {
private:
    DashboardUserServiceClient userClient;
    DashboardStorageServiceClient storageClient;
public:
    user::UserProfile fetchUserProfile(const std::string& userId);
    std::vector<chart_storage::StoredChart> fetchChartHistory(const std::string& userId);
    std::string fetchChartPreview(const std::string& chartId);
    void removeUserChart(const std::string& chartId);
    std::string downloadUserChart(const std::string& chartId, const std::string& format);
};

class DashboardController {
private:
    DashboardService service;
public:
    void handleGetDashboard(const std::string& userId);
};

}

#endif