// Microservices Architecture Class Diagram in C++ Header Format
// Namespaces represent microservices:
// 1. AuthService - User authentication and profile management
// 2. TemplateService - CSV template handling
// 3. ChartService - Chart generation and processing
// 4. StorageService - File storage and retrieval
// 5. PaymentService - Quota management and payments
// 6. DashboardService - User interface and history management

#ifndef MICROSERVICES_ARCHITECTURE_H
#define MICROSERVICES_ARCHITECTURE_H

#include <string>
#include <vector>
#include <memory>
#include <chrono>
#include <unordered_map>

namespace AuthService {
    class AuthUserProfile;
    class GoogleAuthProvider;
    class UserSessionManager;
    class ProfileRepository;
}

namespace TemplateService {
    class CSVTemplate;
    class TemplateValidator;
    class TemplateManager;
}

namespace ChartService {
    class ChartGenerator;
    class ChartRenderer;
    class HighchartsAdapter;
    class ChartDataValidator;
    class ChartQuotaManager;
}

namespace StorageService {
    class FileStorage;
    class ChartFileManager;
    class StorageQuotaEnforcer;
}

namespace PaymentService {
    class PaymentGateway;
    class QuotaTransaction;
    class PaymentProcessor;
    class QuotaRepository;
}

namespace DashboardService {
    class ChartHistory;
    class DashboardRenderer;
    class UserDashboard;
    class ChartPreviewGenerator;
}

// AuthService Namespace - User authentication and profile management
namespace AuthService {
    class AuthUserProfile {
    public:
        AuthUserProfile(const std::string& googleId, const std::string& name,
                       const std::string& email, const std::string& profilePictureUrl);

        std::string getGoogleId() const;
        std::string getName() const;
        std::string getEmail() const;
        std::string getProfilePictureUrl() const;
        int getRemainingQuota() const;
        std::chrono::system_clock::time_point getAccountCreationTimestamp() const;
        std::chrono::system_clock::time_point getLastLoginTimestamp() const;

        void setRemainingQuota(int quota);
        void updateLastLoginTimestamp();

    private:
        std::string googleId_;
        std::string name_;
        std::string email_;
        std::string profilePictureUrl_;
        int remainingQuota_;
        std::chrono::system_clock::time_point accountCreationTimestamp_;
        std::chrono::system_clock::time_point lastLoginTimestamp_;
    };

    class GoogleAuthProvider {
    public:
        std::unique_ptr<AuthUserProfile> authenticate(const std::string& authToken);
        bool validateToken(const std::string& authToken);
    };

    class UserSessionManager {
    public:
        std::string createSession(const AuthUserProfile& userProfile);
        bool validateSession(const std::string& sessionToken);
        AuthUserProfile getUserProfile(const std::string& sessionToken);
        void invalidateSession(const std::string& sessionToken);
    };

    class ProfileRepository {
    public:
        void saveUserProfile(const AuthUserProfile& userProfile);
        std::unique_ptr<AuthUserProfile> getUserProfile(const std::string& googleId);
        void updateUserProfile(const AuthUserProfile& userProfile);
    };
}

// TemplateService Namespace - CSV template handling
namespace TemplateService {
    enum class ChartType { BASIC_LINE, LINE_WITH_ANNOTATIONS, BASIC_COLUMN };

    class CSVTemplate {
    public:
        CSVTemplate(ChartType type, const std::string& templateContent);
        ChartType getType() const;
        std::string getTemplateContent() const;
        std::vector<std::string> getRequiredColumns() const;
        std::unordered_map<std::string, std::string> getColumnDataTypes() const;

    private:
        ChartType type_;
        std::string templateContent_;
        std::vector<std::string> requiredColumns_;
        std::unordered_map<std::string, std::string> columnDataTypes_;
    };

    class TemplateValidator {
    public:
        bool validateAgainstTemplate(const std::string& csvData, const CSVTemplate& templateObj);
        std::vector<std::string> getValidationErrors() const;
    };

    class TemplateManager {
    public:
        std::unique_ptr<CSVTemplate> getTemplate(ChartType type);
        std::vector<CSVTemplate> getAllTemplates();
        void addTemplate(const CSVTemplate& templateObj);
    };
}

// ChartService Namespace - Chart generation and processing
namespace ChartService {
    class ChartData {
    public:
        void addDataPoint(const std::string& series, double x, double y);
        std::unordered_map<std::string, std::vector<std::pair<double, double>>> getData() const;
        void setAnnotations(const std::vector<std::string>& annotations);
        std::vector<std::string> getAnnotations() const;

    private:
        std::unordered_map<std::string, std::vector<std::pair<double, double>>> data_;
        std::vector<std::string> annotations_;
    };

    class ChartGenerator {
    public:
        std::string generateChart(const ChartData& data, TemplateService::ChartType type);
        bool validateChartData(const ChartData& data, TemplateService::ChartType type);
    };

    class HighchartsAdapter {
    public:
        std::string generateHighchartsConfig(const ChartData& data, TemplateService::ChartType type);
        std::string renderToFormat(const std::string& config, const std::string& format);
    };

    class ChartRenderer {
    public:
        std::vector<std::string> renderChart(const std::string& chartConfig);
        std::string renderPreview(const std::string& chartConfig);
    };

    class ChartDataValidator {
    public:
        bool validateDataTypes(const ChartData& data, const TemplateService::CSVTemplate& templateObj);
        bool validateMandatoryData(const ChartData& data, const TemplateService::CSVTemplate& templateObj);
    };

    class ChartQuotaManager {
    public:
        bool checkQuota(const AuthService::AuthUserProfile& userProfile);
        void deductQuota(AuthService::AuthUserProfile& userProfile);
        void refundQuota(AuthService::AuthUserProfile& userProfile);
    };
}

// StorageService Namespace - File storage and retrieval
namespace StorageService {
    class FileStorage {
    public:
        std::string storeFile(const std::string& content, const std::string& extension);
        std::string retrieveFile(const std::string& fileId);
        bool deleteFile(const std::string& fileId);
        std::string getFileUrl(const std::string& fileId);
    };

    class ChartFileManager {
    public:
        std::string storeChart(const std::string& chartContent, const std::string& format,
                              const AuthService::AuthUserProfile& userProfile);
        std::vector<std::string> getUserCharts(const AuthService::AuthUserProfile& userProfile);
        bool deleteChart(const std::string& chartId, const AuthService::AuthUserProfile& userProfile);
        std::string getChartUrl(const std::string& chartId);
    };

    class StorageQuotaEnforcer {
    public:
        bool checkStorageQuota(const AuthService::AuthUserProfile& userProfile);
        void updateStorageUsage(const AuthService::AuthUserProfile& userProfile, size_t bytesUsed);
    };
}

// PaymentService Namespace - Quota management and payments
namespace PaymentService {
    class PaymentGateway {
    public:
        std::string createPaymentIntent(double amount, const std::string& currency);
        bool processPayment(const std::string& paymentIntentId);
        std::string getPaymentStatus(const std::string& paymentIntentId);
    };

    class QuotaTransaction {
    public:
        QuotaTransaction(const std::string& transactionId, int quotaAmount,
                        const std::string& userId, const std::chrono::system_clock::time_point& timestamp);
        std::string getTransactionId() const;
        int getQuotaAmount() const;
        std::string getUserId() const;
        std::chrono::system_clock::time_point getTimestamp() const;

    private:
        std::string transactionId_;
        int quotaAmount_;
        std::string userId_;
        std::chrono::system_clock::time_point timestamp_;
    };

    class PaymentProcessor {
    public:
        std::unique_ptr<QuotaTransaction> processQuotaPurchase(const AuthService::AuthUserProfile& userProfile,
                                                              int quotaAmount, double amount, const std::string& currency);
        bool refundQuotaPurchase(const std::string& transactionId);
    };

    class QuotaRepository {
    public:
        void saveTransaction(const QuotaTransaction& transaction);
        std::vector<QuotaTransaction> getUserTransactions(const std::string& userId);
        void updateUserQuota(const std::string& userId, int newQuota);
    };
}

// DashboardService Namespace - User interface and history management
namespace DashboardService {
    class ChartHistoryItem {
    public:
        ChartHistoryItem(const std::string& chartId, const std::string& title,
                        const std::chrono::system_clock::time_point& creationTime,
                        const std::string& previewUrl, TemplateService::ChartType type);

        std::string getChartId() const;
        std::string getTitle() const;
        std::chrono::system_clock::time_point getCreationTime() const;
        std::string getPreviewUrl() const;
        TemplateService::ChartType getType() const;

    private:
        std::string chartId_;
        std::string title_;
        std::chrono::system_clock::time_point creationTime_;
        std::string previewUrl_;
        TemplateService::ChartType type_;
    };

    class ChartHistory {
    public:
        void addChart(const ChartHistoryItem& chartItem);
        std::vector<ChartHistoryItem> getUserHistory(const AuthService::AuthUserProfile& userProfile);
        bool deleteChart(const std::string& chartId, const AuthService::AuthUserProfile& userProfile);
        void clearHistory(const AuthService::AuthUserProfile& userProfile);
    };

    class DashboardRenderer {
    public:
        std::string renderDashboard(const AuthService::AuthUserProfile& userProfile,
                                   const std::vector<ChartHistoryItem>& history);
        std::string renderProfileInfo(const AuthService::AuthUserProfile& userProfile);
    };

    class UserDashboard {
    public:
        std::string getDashboard(const AuthService::AuthUserProfile& userProfile);
        std::string getProfileInfo(const AuthService::AuthUserProfile& userProfile);
    };

    class ChartPreviewGenerator {
    public:
        std::string generatePreview(const std::string& chartConfig);
        std::string generateThumbnail(const std::string& chartConfig);
    };
}

// Cross-namespace associations would be handled through service interfaces
// and dependency injection in the actual implementation

#endif // MICROSERVICES_ARCHITECTURE_H