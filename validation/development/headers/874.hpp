// Microservices-based C++ class diagram for chart generation system
// Namespaces represent microservices: Auth, Template, Chart, Storage, Payment, Profile, Dashboard

#ifndef CHART_GENERATION_SYSTEM_H
#define CHART_GENERATION_SYSTEM_H

#include <string>
#include <vector>
#include <memory>
#include <chrono>
#include <unordered_map>

namespace Auth {

class AuthGoogleClient {
public:
    std::string authenticate(const std::string& authCode);
    std::string getAccessToken() const;
    bool validateToken(const std::string& token) const;
    std::string getUserEmail(const std::string& token) const;
    std::string getUserName(const std::string& token) const;
    std::string getProfilePictureUrl(const std::string& token) const;

private:
    std::string accessToken_;
    std::chrono::system_clock::time_point tokenExpiry_;
};

class AuthService {
public:
    std::string loginWithGoogle(const std::string& authCode);
    bool logout(const std::string& sessionToken);
    bool isAuthenticated(const std::string& sessionToken) const;
    std::string getCurrentUserEmail(const std::string& sessionToken) const;

private:
    std::unordered_map<std::string, std::string> activeSessions_;
    AuthGoogleClient googleClient_;
};

class AuthSession {
public:
    AuthSession(const std::string& userEmail, const std::string& token);
    std::string getToken() const;
    std::string getUserEmail() const;
    std::chrono::system_clock::time_point getExpiryTime() const;
    bool isValid() const;

private:
    std::string userEmail_;
    std::string token_;
    std::chrono::system_clock::time_point expiryTime_;
};

} // namespace Auth

namespace Template {

enum class ChartTemplateType {
    BASIC_LINE,
    LINE_WITH_ANNOTATIONS,
    BASIC_COLUMN
};

class TemplateStructure {
public:
    struct ColumnDefinition {
        std::string name;
        std::string dataType;
        bool isMandatory;
    };

    TemplateStructure(ChartTemplateType type);
    ChartTemplateType getType() const;
    const std::vector<ColumnDefinition>& getColumnDefinitions() const;
    std::string getTemplateCsv() const;

private:
    ChartTemplateType type_;
    std::vector<ColumnDefinition> columnDefinitions_;
};

class TemplateService {
public:
    std::string generateTemplateCsv(ChartTemplateType type);
    std::vector<TemplateStructure> getAvailableTemplates() const;
    bool validateTemplateType(ChartTemplateType type) const;

private:
    std::vector<TemplateStructure> availableTemplates_;
};

class TemplateDownloader {
public:
    std::string downloadTemplate(ChartTemplateType type);
    bool validateTemplateFile(const std::string& filePath) const;
};

} // namespace Template

namespace Chart {

class ChartData {
public:
    struct DataPoint {
        std::string xValue;
        double yValue;
        std::string annotation;
    };

    void addDataPoint(const DataPoint& point);
    const std::vector<DataPoint>& getDataPoints() const;
    void clearData();

private:
    std::vector<DataPoint> dataPoints_;
};

class ChartValidator {
public:
    bool validateCsvStructure(const std::string& csvData, Template::ChartTemplateType templateType);
    bool validateDataTypes(const std::string& csvData, Template::ChartTemplateType templateType);
    bool checkMandatoryData(const std::string& csvData, Template::ChartTemplateType templateType);
    std::vector<std::string> getValidationErrors() const;

private:
    std::vector<std::string> validationErrors_;
};

class ChartGenerator {
public:
    std::string generateHighchartsConfig(const ChartData& chartData, Template::ChartTemplateType type);
    std::string generateChart(const std::string& highchartsConfig);
    bool validateGenerationRequest(const ChartData& chartData, Template::ChartTemplateType type);
};

class ChartExporter {
public:
    bool exportToPdf(const std::string& chartHtml, const std::string& outputPath);
    bool exportToPng(const std::string& chartHtml, const std::string& outputPath);
    bool exportToSvg(const std::string& chartHtml, const std::string& outputPath);
    bool exportToHtml(const std::string& chartHtml, const std::string& outputPath);
};

class ChartQuotaManager {
public:
    bool checkQuota(const std::string& userEmail);
    bool deductQuota(const std::string& userEmail);
    int getRemainingQuota(const std::string& userEmail) const;
    void restoreQuota(const std::string& userEmail, int amount);

private:
    std::unordered_map<std::string, int> userQuotas_;
};

} // namespace Chart

namespace Storage {

class ChartMetadata {
public:
    ChartMetadata(const std::string& id, const std::string& userEmail,
                 Template::ChartTemplateType type, const std::string& name,
                 const std::chrono::system_clock::time_point& creationTime);

    std::string getId() const;
    std::string getUserEmail() const;
    Template::ChartTemplateType getType() const;
    std::string getName() const;
    std::chrono::system_clock::time_point getCreationTime() const;
    std::string getPreviewUrl() const;
    void setPreviewUrl(const std::string& url);

private:
    std::string id_;
    std::string userEmail_;
    Template::ChartTemplateType type_;
    std::string name_;
    std::chrono::system_clock::time_point creationTime_;
    std::string previewUrl_;
};

class StorageService {
public:
    std::string storeChart(const std::string& userEmail, const std::string& chartData,
                          Template::ChartTemplateType type, const std::string& name);
    bool deleteChart(const std::string& chartId, const std::string& userEmail);
    std::vector<ChartMetadata> getUserCharts(const std::string& userEmail) const;
    std::string getChartData(const std::string& chartId, const std::string& userEmail) const;
    bool storeChartPreview(const std::string& chartId, const std::string& previewData);
    std::string getChartPreview(const std::string& chartId) const;

private:
    std::unordered_map<std::string, std::string> chartDataStore_;
    std::unordered_map<std::string, ChartMetadata> chartMetadataStore_;
    std::unordered_map<std::string, std::string> chartPreviewStore_;
};

class FileStorageClient {
public:
    std::string uploadFile(const std::string& fileData, const std::string& fileName);
    std::string downloadFile(const std::string& fileId);
    bool deleteFile(const std::string& fileId);
};

} // namespace Storage

namespace Payment {

class PaymentGatewayClient {
public:
    struct PaymentResult {
        bool success;
        std::string transactionId;
        std::string errorMessage;
    };

    PaymentResult processPayment(const std::string& userEmail, double amount,
                                const std::string& paymentMethodToken);
    bool refundPayment(const std::string& transactionId);
};

class QuotaPackage {
public:
    QuotaPackage(int quotaAmount, double price, const std::string& description);
    int getQuotaAmount() const;
    double getPrice() const;
    std::string getDescription() const;

private:
    int quotaAmount_;
    double price_;
    std::string description_;
};

class PaymentService {
public:
    std::vector<QuotaPackage> getAvailablePackages() const;
    PaymentGatewayClient::PaymentResult purchaseQuota(const std::string& userEmail,
                                                     int packageId,
                                                     const std::string& paymentMethodToken);
    bool validatePackage(int packageId) const;

private:
    std::vector<QuotaPackage> availablePackages_;
    PaymentGatewayClient paymentGateway_;
};

} // namespace Payment

namespace Profile {

class UserProfile {
public:
    UserProfile(const std::string& email, const std::string& name,
               const std::string& profilePictureUrl);

    std::string getEmail() const;
    std::string getName() const;
    std::string getProfilePictureUrl() const;
    int getRemainingQuota() const;
    void setRemainingQuota(int quota);
    std::chrono::system_clock::time_point getAccountCreationTime() const;
    std::chrono::system_clock::time_point getLastLoginTime() const;
    void updateLastLoginTime();

private:
    std::string email_;
    std::string name_;
    std::string profilePictureUrl_;
    int remainingQuota_;
    std::chrono::system_clock::time_point accountCreationTime_;
    std::chrono::system_clock::time_point lastLoginTime_;
};

class ProfileService {
public:
    UserProfile getUserProfile(const std::string& userEmail) const;
    bool updateUserProfile(const UserProfile& profile);
    void updateLastLoginTime(const std::string& userEmail);
    int getRemainingQuota(const std::string& userEmail) const;
    void setRemainingQuota(const std::string& userEmail, int quota);

private:
    std::unordered_map<std::string, UserProfile> userProfiles_;
};

class ProfileSyncService {
public:
    void syncWithAuthService(const std::string& userEmail, const std::string& name,
                            const std::string& profilePictureUrl);
    void syncQuotaWithChartService(const std::string& userEmail, int quota);
};

} // namespace Profile

namespace Dashboard {

class ChartPreview {
public:
    ChartPreview(const std::string& chartId, const std::string& previewUrl,
                Template::ChartTemplateType type, const std::string& name,
                const std::chrono::system_clock::time_point& creationTime);

    std::string getChartId() const;
    std::string getPreviewUrl() const;
    Template::ChartTemplateType getType() const;
    std::string getName() const;
    std::chrono::system_clock::time_point getCreationTime() const;

private:
    std::string chartId_;
    std::string previewUrl_;
    Template::ChartTemplateType type_;
    std::string name_;
    std::chrono::system_clock::time_point creationTime_;
};

class DashboardService {
public:
    std::vector<ChartPreview> getUserDashboard(const std::string& userEmail) const;
    bool deleteChartFromDashboard(const std::string& userEmail, const std::string& chartId);
    std::string getChartDownloadUrl(const std::string& chartId) const;
    void refreshDashboardCache(const std::string& userEmail);

private:
    std::unordered_map<std::string, std::vector<ChartPreview>> userDashboards_;
};

class DashboardCache {
public:
    void cacheDashboard(const std::string& userEmail, const std::vector<ChartPreview>& previews);
    std::vector<ChartPreview> getCachedDashboard(const std::string& userEmail) const;
    void invalidateCache(const std::string& userEmail);
    bool isCacheValid(const std::string& userEmail) const;

private:
    std::unordered_map<std::string, std::vector<ChartPreview>> cache_;
    std::unordered_map<std::string, std::chrono::system_clock::time_point> cacheTimestamps_;
};

} // namespace Dashboard

// Forward declarations for cross-namespace dependencies
namespace Auth {
    class AuthService;
}

namespace Template {
    class TemplateService;
}

namespace Chart {
    class ChartQuotaManager;
    class ChartGenerator;
}

namespace Storage {
    class StorageService;
}

namespace Payment {
    class PaymentService;
}

namespace Profile {
    class ProfileService;
    class ProfileSyncService;
}

namespace Dashboard {
    class DashboardService;
}

#endif // CHART_GENERATION_SYSTEM_H