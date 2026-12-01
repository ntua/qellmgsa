// Microservices Architecture Class Diagram in C++ Header Format
// Namespaces represent microservices:
// 1. AuthService - User authentication and profile management
// 2. TemplateService - CSV template management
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
    class AuthGoogleClient;
    class UserProfileManager;
    class UserProfile;
    class SessionManager;
    class SessionToken;
}

namespace TemplateService {
    class CSVTemplateManager;
    class CSVTemplate;
    class TemplateValidator;
    class ChartTypeDefinition;
}

namespace ChartService {
    class ChartGenerator;
    class HighchartsRenderer;
    class ChartDataProcessor;
    class ChartValidationResult;
    class ChartOutput;
}

namespace StorageService {
    class FileStorageManager;
    class ChartFileHandler;
    class StorageQuotaManager;
    class FileMetadata;
}

namespace PaymentService {
    class QuotaManager;
    class PaymentGatewayClient;
    class QuotaPurchase;
    class PaymentTransaction;
}

namespace DashboardService {
    class DashboardRenderer;
    class ChartHistoryManager;
    class ChartPreviewGenerator;
    class UserDashboard;
    class ChartHistoryEntry;
}

// AuthService Namespace
namespace AuthService {
    class AuthGoogleClient {
    public:
        virtual std::unique_ptr<UserProfile> authenticate(const std::string& authCode) = 0;
        virtual std::string getAuthUrl() const = 0;
    };

    class UserProfile {
    public:
        UserProfile(const std::string& name, const std::string& email,
                   const std::string& pictureUrl, int quota);
        std::string getName() const;
        std::string getEmail() const;
        std::string getPictureUrl() const;
        int getRemainingQuota() const;
        void setRemainingQuota(int quota);
        std::chrono::system_clock::time_point getAccountCreationTime() const;
        std::chrono::system_clock::time_point getLastLoginTime() const;
        void updateLastLoginTime();

    private:
        std::string m_name;
        std::string m_email;
        std::string m_pictureUrl;
        int m_remainingQuota;
        std::chrono::system_clock::time_point m_accountCreationTime;
        std::chrono::system_clock::time_point m_lastLoginTime;
    };

    class UserProfileManager {
    public:
        std::shared_ptr<UserProfile> getUserProfile(const std::string& userId);
        void updateUserProfile(const std::string& userId, const UserProfile& profile);
        void createUserProfile(const std::string& userId, const UserProfile& profile);
    };

    class SessionToken {
    public:
        SessionToken(const std::string& token, const std::string& userId);
        std::string getToken() const;
        std::string getUserId() const;
        bool isValid() const;
        void invalidate();

    private:
        std::string m_token;
        std::string m_userId;
        bool m_isValid;
    };

    class SessionManager {
    public:
        std::shared_ptr<SessionToken> createSession(const std::string& userId);
        std::shared_ptr<SessionToken> validateSession(const std::string& token);
        void invalidateSession(const std::string& token);
    };
}

// TemplateService Namespace
namespace TemplateService {
    enum class ChartType {
        BASIC_LINE,
        LINE_WITH_ANNOTATIONS,
        BASIC_COLUMN
    };

    class ChartTypeDefinition {
    public:
        ChartTypeDefinition(ChartType type, const std::string& description,
                          const std::vector<std::string>& requiredColumns);
        ChartType getType() const;
        std::string getDescription() const;
        const std::vector<std::string>& getRequiredColumns() const;

    private:
        ChartType m_type;
        std::string m_description;
        std::vector<std::string> m_requiredColumns;
    };

    class CSVTemplate {
    public:
        CSVTemplate(const ChartTypeDefinition& typeDef, const std::string& templateContent);
        const ChartTypeDefinition& getTypeDefinition() const;
        std::string getTemplateContent() const;
        std::string generateTemplateFile() const;

    private:
        ChartTypeDefinition m_typeDef;
        std::string m_templateContent;
    };

    class TemplateValidator {
    public:
        bool validateAgainstTemplate(const std::string& csvData, const CSVTemplate& templateObj);
        bool checkDataTypes(const std::string& csvData, const CSVTemplate& templateObj);
        bool checkMandatoryData(const std::string& csvData, const CSVTemplate& templateObj);
    };

    class CSVTemplateManager {
    public:
        std::shared_ptr<CSVTemplate> getTemplate(ChartType type);
        std::vector<ChartTypeDefinition> getAvailableTemplates() const;
        void addTemplate(const CSVTemplate& templateObj);
    };
}

// ChartService Namespace
namespace ChartService {
    class ChartValidationResult {
    public:
        ChartValidationResult(bool isValid, const std::string& errorMessage = "");
        bool isValid() const;
        std::string getErrorMessage() const;

    private:
        bool m_isValid;
        std::string m_errorMessage;
    };

    class ChartDataProcessor {
    public:
        ChartValidationResult validateCSV(const std::string& csvData,
                                        const TemplateService::CSVTemplate& templateObj);
        std::string processDataForChart(const std::string& csvData,
                                      const TemplateService::ChartTypeDefinition& typeDef);
    };

    class HighchartsRenderer {
    public:
        std::string generateChartJson(const std::string& processedData,
                                    TemplateService::ChartType type);
        std::string renderHtml(const std::string& chartJson);
    };

    class ChartOutput {
    public:
        ChartOutput(const std::string& pdfData, const std::string& pngData,
                   const std::string& svgData, const std::string& htmlData);
        std::string getPdfData() const;
        std::string getPngData() const;
        std::string getSvgData() const;
        std::string getHtmlData() const;

    private:
        std::string m_pdfData;
        std::string m_pngData;
        std::string m_svgData;
        std::string m_htmlData;
    };

    class ChartGenerator {
    public:
        std::unique_ptr<ChartOutput> generateChart(const std::string& csvData,
                                                 TemplateService::ChartType type,
                                                 const std::string& userId);
        bool saveChartToStorage(const ChartOutput& chartOutput, const std::string& chartId,
                              const std::string& userId);
    };
}

// StorageService Namespace
namespace StorageService {
    class FileMetadata {
    public:
        FileMetadata(const std::string& fileId, const std::string& userId,
                    const std::string& fileName, size_t fileSize,
                    const std::chrono::system_clock::time_point& uploadTime);
        std::string getFileId() const;
        std::string getUserId() const;
        std::string getFileName() const;
        size_t getFileSize() const;
        std::chrono::system_clock::time_point getUploadTime() const;

    private:
        std::string m_fileId;
        std::string m_userId;
        std::string m_fileName;
        size_t m_fileSize;
        std::chrono::system_clock::time_point m_uploadTime;
    };

    class ChartFileHandler {
    public:
        bool storeChartFiles(const std::string& chartId, const ChartService::ChartOutput& output);
        std::unique_ptr<ChartService::ChartOutput> retrieveChartFiles(const std::string& chartId);
        bool deleteChartFiles(const std::string& chartId);
        std::vector<FileMetadata> listUserCharts(const std::string& userId);
    };

    class StorageQuotaManager {
    public:
        bool checkQuota(const std::string& userId, size_t fileSize);
        void updateQuota(const std::string& userId, size_t fileSize);
        int getRemainingQuota(const std::string& userId);
    };

    class FileStorageManager {
    public:
        bool storeFile(const std::string& fileId, const std::string& content);
        std::string retrieveFile(const std::string& fileId);
        bool deleteFile(const std::string& fileId);
        FileMetadata getFileMetadata(const std::string& fileId);
    };
}

// PaymentService Namespace
namespace PaymentService {
    class PaymentTransaction {
    public:
        PaymentTransaction(const std::string& transactionId, const std::string& userId,
                          int quotaAmount, double amount, const std::string& currency);
        std::string getTransactionId() const;
        std::string getUserId() const;
        int getQuotaAmount() const;
        double getAmount() const;
        std::string getCurrency() const;
        bool isCompleted() const;
        void setCompleted(bool completed);

    private:
        std::string m_transactionId;
        std::string m_userId;
        int m_quotaAmount;
        double m_amount;
        std::string m_currency;
        bool m_completed;
    };

    class QuotaPurchase {
    public:
        QuotaPurchase(int quotaAmount, double price, const std::string& description);
        int getQuotaAmount() const;
        double getPrice() const;
        std::string getDescription() const;

    private:
        int m_quotaAmount;
        double m_price;
        std::string m_description;
    };

    class PaymentGatewayClient {
    public:
        virtual PaymentTransaction processPayment(const std::string& userId,
                                                const QuotaPurchase& purchase,
                                                const std::string& paymentToken) = 0;
        virtual std::vector<QuotaPurchase> getAvailablePurchases() const = 0;
    };

    class QuotaManager {
    public:
        void addQuota(const std::string& userId, int amount);
        bool deductQuota(const std::string& userId, int amount);
        int getRemainingQuota(const std::string& userId);
        void recordTransaction(const PaymentTransaction& transaction);
    };
}

// DashboardService Namespace
namespace DashboardService {
    class ChartHistoryEntry {
    public:
        ChartHistoryEntry(const std::string& chartId, const std::string& chartName,
                         TemplateService::ChartType type,
                         const std::chrono::system_clock::time_point& creationTime,
                         const std::string& previewUrl);
        std::string getChartId() const;
        std::string getChartName() const;
        TemplateService::ChartType getChartType() const;
        std::chrono::system_clock::time_point getCreationTime() const;
        std::string getPreviewUrl() const;

    private:
        std::string m_chartId;
        std::string m_chartName;
        TemplateService::ChartType m_type;
        std::chrono::system_clock::time_point m_creationTime;
        std::string m_previewUrl;
    };

    class ChartPreviewGenerator {
    public:
        std::string generatePreview(const ChartService::ChartOutput& chartOutput,
                                  const std::string& chartId);
    };

    class ChartHistoryManager {
    public:
        void addChartToHistory(const std::string& userId, const ChartHistoryEntry& entry);
        std::vector<ChartHistoryEntry> getUserHistory(const std::string& userId);
        bool deleteChartFromHistory(const std::string& userId, const std::string& chartId);
    };

    class UserDashboard {
    public:
        std::string renderDashboard(const std::string& userId,
                                  const AuthService::UserProfile& profile,
                                  const std::vector<ChartHistoryEntry>& history);
        std::string renderProfileSection(const AuthService::UserProfile& profile);
        std::string renderHistorySection(const std::vector<ChartHistoryEntry>& history);
    };

    class DashboardRenderer {
    public:
        std::string renderFullDashboard(const std::string& userId);
    };
}

#endif // MICROSERVICES_ARCHITECTURE_H