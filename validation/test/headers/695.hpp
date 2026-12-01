#include <string>
#include <vector>
#include <ctime>

// Forward declarations for cross-namespace dependencies
namespace UserMicroservice {
    class QuotaManager;
    class UserProfile;
}

namespace StorageMicroservice {

enum class ChartFormat { PDF, PNG, SVG, HTML };

class ChartStorage {
private:
    std::string storagePath;
public:
    void storeChart(const std::string& chartId, const std::string& chartData);
    std::string retrieveChart(const std::string& chartId);
    void deleteChart(const std::string& chartId);
};

class ChartPreviewGenerator {
private:
    int previewSize;
public:
    std::string generatePreview(const std::string& chartId);
};

class ChartDownloader {
public:
    std::string downloadChart(const std::string& chartId, ChartFormat format);
};

class ChartDeleter {
public:
    void deleteChart(const std::string& chartId);
};

}  // namespace StorageMicroservice

namespace ChartMicroservice {

enum class ChartType { BasicLine, LineWithAnnotations, BasicColumn };

class CSVTemplateProvider {
public:
    std::string downloadTemplate(ChartType type);
};

class CSVUploader {
private:
    CSVValidator* validator;
public:
    std::string uploadFile(const std::string& filePath, const std::string& userId);
};

class CSVValidator {
public:
    bool validateCSV(const std::string& csvData, ChartType type);
};

class HighchartsWrapper {
public:
    std::string renderChart(const std::string& data, ChartType type);
};

class ChartGenerator {
private:
    HighchartsWrapper highcharts;
    UserMicroservice::QuotaManager* quotaManager;
    StorageMicroservice::ChartStorage* storage;
public:
    std::string generateChartFromCSV(const std::string& csvData, ChartType type, const std::string& userId);
};

class ChartSaver {
public:
    void saveChart(const std::string& chartId, const std::string& chartContent, StorageMicroservice::ChartFormat format);
};

}  // namespace ChartMicroservice

namespace PaymentMicroservice {

class PaymentGatewayIntegrator {
private:
    std::string gatewayApiKey;
public:
    bool processPayment(double amount, const std::string& paymentDetails);
};

class QuotaPurchaseHandler {
private:
    PaymentGatewayIntegrator gateway;
    UserMicroservice::QuotaManager* quotaManager;
public:
    void buyQuota(const std::string& userId, int quotaAmount, const std::string& paymentDetails);
};

}  // namespace PaymentMicroservice

namespace UserMicroservice {

class UserProfile {
private:
    std::string name;
    std::string profilePic;
    std::string email;
    int remainingQuota;
    std::time_t creationTimestamp;
    std::time_t lastLoginTimestamp;
public:
    std::string getName() const;
    std::string getEmail() const;
    int getRemainingQuota() const;
    void setRemainingQuota(int quota);
    std::time_t getCreationTimestamp() const;
    std::time_t getLastLoginTimestamp() const;
    void updateLastLogin();
};

class QuotaManager {
public:
    bool checkQuota(const std::string& userId);
    void chargeQuota(const std::string& userId, int amount);
    void addQuota(const std::string& userId, int amount);
};

class ChartHistory {
private:
    std::vector<std::string> chartIds;
public:
    void addChart(const std::string& chartId);
    void removeChart(const std::string& chartId);
    std::vector<std::string> getChartIds() const;
};

class DashboardController {
private:
    UserProfile* profile;
    ChartHistory* history;
    StorageMicroservice::ChartPreviewGenerator* previewGenerator;
    StorageMicroservice::ChartDeleter* deleter;
    StorageMicroservice::ChartDownloader* downloader;
public:
    void displayDashboard(const std::string& userId);
    void showProfile(const std::string& userId);
    std::string getChartPreview(const std::string& chartId);
    void deleteSelectedChart(const std::string& chartId);
    std::string downloadSelectedChart(const std::string& chartId, StorageMicroservice::ChartFormat format);
};

}  // namespace UserMicroservice

namespace AuthenticationMicroservice {

class GoogleAuthenticator {
private:
    std::string clientId;
    std::string clientSecret;
public:
    bool authenticate(const std::string& googleToken);
    UserMicroservice::UserProfile createProfileFromGoogle(const std::string& googleToken);
};

class SessionManager {
public:
    std::string createSession(const std::string& userId);
    bool validateSession(const std::string& sessionId);
    void updateLastLogin(UserMicroservice::UserProfile& profile);
};

}  // namespace AuthenticationMicroservice