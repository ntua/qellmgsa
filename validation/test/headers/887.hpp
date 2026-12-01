#ifndef MYCHARTS_ARCHITECTURE_H
#define MYCHARTS_ARCHITECTURE_H

#include <string>
#include <vector>
#include <memory>
#include <ctime>
#include <unordered_map>

namespace AuthService {
    class AuthUserProfile;
    class AuthGoogleOAuthClient;
    class AuthSessionManager;
    class AuthTokenValidator;
}

namespace UserService {
    class UserProfileManager;
    class UserQuotaManager;
    class UserTransactionRecorder;
    class UserProfile;
    class UserQuota;
    class UserTransaction;
}

namespace TemplateService {
    class TemplateGenerator;
    class TemplateValidator;
    class ChartTemplate;
    class TemplateDownloadManager;
}

namespace ChartService {
    class ChartGenerator;
    class ChartValidator;
    class ChartStorageManager;
    class ChartMetadata;
    class ChartPreviewRenderer;
    class ChartFormatExporter;
    class ChartHistoryManager;
    class HighchartsRenderer;
}

namespace PaymentService {
    class PaymentGatewayClient;
    class PaymentProcessor;
    class QuotaPurchaseManager;
    class PaymentTransaction;
    class QuotaPackage;
}

namespace AuthService {
    class AuthUserProfile {
    public:
        AuthUserProfile(const std::string& googleId, const std::string& name,
                       const std::string& email, const std::string& profilePictureUrl);
        std::string getGoogleId() const;
        std::string getName() const;
        std::string getEmail() const;
        std::string getProfilePictureUrl() const;
        void updateLastLoginTime();
        time_t getLastLoginTime() const;
        time_t getAccountCreationTime() const;

    private:
        std::string googleId_;
        std::string name_;
        std::string email_;
        std::string profilePictureUrl_;
        time_t accountCreationTime_;
        time_t lastLoginTime_;
    };

    class AuthGoogleOAuthClient {
    public:
        std::unique_ptr<AuthUserProfile> authenticate(const std::string& authCode);
        bool validateToken(const std::string& token);
    };

    class AuthSessionManager {
    public:
        std::string createSession(const AuthUserProfile& userProfile);
        bool validateSession(const std::string& sessionId);
        void invalidateSession(const std::string& sessionId);
        std::string getUserIdFromSession(const std::string& sessionId);
    };

    class AuthTokenValidator {
    public:
        bool validateIdToken(const std::string& idToken);
    };
}

namespace UserService {
    class UserProfile {
    public:
        UserProfile(const std::string& userId, const std::string& name,
                   const std::string& email, const std::string& profilePictureUrl,
                   int initialQuota);
        std::string getUserId() const;
        std::string getName() const;
        std::string getEmail() const;
        std::string getProfilePictureUrl() const;
        int getRemainingQuota() const;
        time_t getAccountCreationTime() const;
        time_t getLastLoginTime() const;
        void updateLastLoginTime();
        void setRemainingQuota(int quota);

    private:
        std::string userId_;
        std::string name_;
        std::string email_;
        std::string profilePictureUrl_;
        int remainingQuota_;
        time_t accountCreationTime_;
        time_t lastLoginTime_;
    };

    class UserQuota {
    public:
        UserQuota(const std::string& userId, int totalQuota, int usedQuota);
        std::string getUserId() const;
        int getTotalQuota() const;
        int getUsedQuota() const;
        int getRemainingQuota() const;
        bool canCreateChart() const;
        void incrementUsedQuota();
        void addQuota(int additionalQuota);

    private:
        std::string userId_;
        int totalQuota_;
        int usedQuota_;
    };

    class UserTransaction {
    public:
        UserTransaction(const std::string& transactionId, const std::string& userId,
                       int quotaPurchased, double amount, const std::string& paymentStatus,
                       time_t transactionTime);
        std::string getTransactionId() const;
        std::string getUserId() const;
        int getQuotaPurchased() const;
        double getAmount() const;
        std::string getPaymentStatus() const;
        time_t getTransactionTime() const;

    private:
        std::string transactionId_;
        std::string userId_;
        int quotaPurchased_;
        double amount_;
        std::string paymentStatus_;
        time_t transactionTime_;
    };

    class UserProfileManager {
    public:
        std::unique_ptr<UserProfile> getUserProfile(const std::string& userId);
        void updateUserProfile(const UserProfile& userProfile);
        void createUserProfile(const AuthService::AuthUserProfile& authProfile, int initialQuota);
    };

    class UserQuotaManager {
    public:
        std::unique_ptr<UserQuota> getUserQuota(const std::string& userId);
        void updateUserQuota(const UserQuota& userQuota);
        bool canUserCreateChart(const std::string& userId);
        void decrementQuota(const std::string& userId);
        void addQuota(const std::string& userId, int additionalQuota);
    };

    class UserTransactionRecorder {
    public:
        void recordTransaction(const UserTransaction& transaction);
        std::vector<UserTransaction> getUserTransactions(const std::string& userId);
    };
}

namespace TemplateService {
    enum class ChartType {
        BASIC_LINE,
        LINE_WITH_ANNOTATIONS,
        BASIC_COLUMN
    };

    class ChartTemplate {
    public:
        ChartTemplate(ChartType type, const std::string& csvHeaders,
                     const std::vector<std::string>& sampleData,
                     const std::unordered_map<std::string, std::string>& formattingParams);
        ChartType getType() const;
        std::string getCsvHeaders() const;
        std::vector<std::string> getSampleData() const;
        std::unordered_map<std::string, std::string> getFormattingParams() const;
        std::string generateCsvContent() const;

    private:
        ChartType type_;
        std::string csvHeaders_;
        std::vector<std::string> sampleData_;
        std::unordered_map<std::string, std::string> formattingParams_;
    };

    class TemplateGenerator {
    public:
        std::unique_ptr<ChartTemplate> generateTemplate(ChartType type);
    };

    class TemplateValidator {
    public:
        bool validateCsvHeaders(const std::string& csvContent, ChartType type);
        bool validateDataTypes(const std::string& csvContent, ChartType type);
        bool validateMandatoryFields(const std::string& csvContent, ChartType type);
        std::vector<std::string> getValidationErrors(const std::string& csvContent, ChartType type);
    };

    class TemplateDownloadManager {
    public:
        std::string generateDownloadableCsv(const ChartTemplate& templateData);
    };
}

namespace ChartService {
    class ChartMetadata {
    public:
        ChartMetadata(const std::string& chartId, const std::string& userId,
                     TemplateService::ChartType type, const std::string& highchartsJson,
                     time_t creationTime);
        std::string getChartId() const;
        std::string getUserId() const;
        TemplateService::ChartType getType() const;
        std::string getHighchartsJson() const;
        time_t getCreationTime() const;

    private:
        std::string chartId_;
        std::string userId_;
        TemplateService::ChartType type_;
        std::string highchartsJson_;
        time_t creationTime_;
    };

    class HighchartsRenderer {
    public:
        std::string renderPreview(const std::string& highchartsJson);
        std::string renderPdf(const std::string& highchartsJson);
        std::string renderPng(const std::string& highchartsJson);
        std::string renderSvg(const std::string& highchartsJson);
        std::string renderHtml(const std::string& highchartsJson);
    };

    class ChartValidator {
    public:
        bool validateChartData(const std::string& csvContent, TemplateService::ChartType type);
    };

    class ChartGenerator {
    public:
        std::unique_ptr<ChartMetadata> generateChart(const std::string& userId,
                                                    TemplateService::ChartType type,
                                                    const std::string& csvContent);
    };

    class ChartPreviewRenderer {
    public:
        std::string generatePreview(const ChartMetadata& chartMetadata);
    };

    class ChartFormatExporter {
    public:
        std::string exportToPdf(const ChartMetadata& chartMetadata);
        std::string exportToPng(const ChartMetadata& chartMetadata);
        std::string exportToSvg(const ChartMetadata& chartMetadata);
        std::string exportToHtml(const ChartMetadata& chartMetadata);
    };

    class ChartStorageManager {
    public:
        void storeChart(const ChartMetadata& chartMetadata,
                       const std::string& pdfContent,
                       const std::string& pngContent,
                       const std::string& svgContent,
                       const std::string& htmlContent);
        std::vector<ChartMetadata> getUserCharts(const std::string& userId);
        std::string getChartContent(const std::string& chartId, const std::string& format);
        void deleteChart(const std::string& chartId);
    };

    class ChartHistoryManager {
    public:
        std::vector<ChartMetadata> getUserChartHistory(const std::string& userId);
        void addToHistory(const ChartMetadata& chartMetadata);
    };
}

namespace PaymentService {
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

    class PaymentTransaction {
    public:
        PaymentTransaction(const std::string& transactionId, const std::string& userId,
                          int quotaPurchased, double amount, const std::string& status,
                          time_t transactionTime);
        std::string getTransactionId() const;
        std::string getUserId() const;
        int getQuotaPurchased() const;
        double getAmount() const;
        std::string getStatus() const;
        time_t getTransactionTime() const;

    private:
        std::string transactionId_;
        std::string userId_;
        int quotaPurchased_;
        double amount_;
        std::string status_;
        time_t transactionTime_;
    };

    class PaymentGatewayClient {
    public:
        std::string initiatePayment(const std::string& userId, double amount,
                                   const std::string& currency, const std::string& description);
        std::string verifyPayment(const std::string& paymentId);
    };

    class PaymentProcessor {
    public:
        std::unique_ptr<PaymentTransaction> processPayment(const std::string& userId,
                                                          const QuotaPackage& quotaPackage);
    };

    class QuotaPurchaseManager {
    public:
        std::vector<QuotaPackage> getAvailablePackages();
        std::unique_ptr<PaymentTransaction> purchaseQuota(const std::string& userId,
                                                         const QuotaPackage& quotaPackage);
    };
}

#endif // MYCHARTS_ARCHITECTURE_H