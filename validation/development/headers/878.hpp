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
    class ChartGenerationRequest;
    class ChartGenerationResponse;
}

namespace StorageService {
    class FileStorageManager;
    class ChartFileMetadata;
    class StorageQuotaManager;
    class FileStorageClient;
}

namespace PaymentService {
    class QuotaManager;
    class PaymentGatewayClient;
    class QuotaPurchaseRequest;
    class QuotaPurchaseResponse;
    class PaymentProcessor;
}

namespace DashboardService {
    class ChartHistoryManager;
    class UserDashboard;
    class ChartPreviewGenerator;
    class DashboardRenderer;
    class ChartHistoryEntry;
}

// AuthService Microservice
namespace AuthService {
    class AuthGoogleClient {
    public:
        virtual std::string authenticate(const std::string& authCode) = 0;
        virtual std::unordered_map<std::string, std::string> getUserInfo(const std::string& token) = 0;
    };

    class UserProfile {
    public:
        UserProfile(const std::string& name, const std::string& email,
                   const std::string& pictureUrl, int remainingQuota);

        std::string getName() const;
        std::string getEmail() const;
        std::string getPictureUrl() const;
        int getRemainingQuota() const;
        std::chrono::system_clock::time_point getAccountCreationTime() const;
        std::chrono::system_clock::time_point getLastLoginTime() const;

        void setRemainingQuota(int quota);
        void updateLastLoginTime();

    private:
        std::string name_;
        std::string email_;
        std::string pictureUrl_;
        int remainingQuota_;
        std::chrono::system_clock::time_point accountCreationTime_;
        std::chrono::system_clock::time_point lastLoginTime_;
    };

    class UserProfileManager {
    public:
        std::shared_ptr<UserProfile> getUserProfile(const std::string& userId);
        void updateUserProfile(const std::string& userId, const UserProfile& profile);
        void createUserProfile(const std::string& userId, const UserProfile& profile);
    };

    class SessionToken {
    public:
        SessionToken(const std::string& token, const std::string& userId,
                    std::chrono::system_clock::time_point expiry);

        bool isValid() const;
        std::string getUserId() const;
        std::string getToken() const;

    private:
        std::string token_;
        std::string userId_;
        std::chrono::system_clock::time_point expiry_;
    };

    class SessionManager {
    public:
        std::shared_ptr<SessionToken> createSession(const std::string& userId);
        std::shared_ptr<SessionToken> validateSession(const std::string& token);
        void invalidateSession(const std::string& token);
    };
}

// TemplateService Microservice
namespace TemplateService {
    enum class ChartType {
        BASIC_LINE,
        LINE_WITH_ANNOTATIONS,
        BASIC_COLUMN
    };

    class ChartTypeDefinition {
    public:
        ChartTypeDefinition(ChartType type, const std::string& description,
                          const std::vector<std::string>& requiredColumns,
                          const std::vector<std::string>& dataTypes);

        ChartType getType() const;
        std::string getDescription() const;
        const std::vector<std::string>& getRequiredColumns() const;
        const std::vector<std::string>& getDataTypes() const;

    private:
        ChartType type_;
        std::string description_;
        std::vector<std::string> requiredColumns_;
        std::vector<std::string> dataTypes_;
    };

    class CSVTemplate {
    public:
        CSVTemplate(const std::string& templateId, ChartType type,
                   const std::vector<std::string>& headers,
                   const std::vector<std::string>& sampleData);

        std::string getTemplateId() const;
        ChartType getChartType() const;
        const std::vector<std::string>& getHeaders() const;
        const std::vector<std::string>& getSampleData() const;

    private:
        std::string templateId_;
        ChartType type_;
        std::vector<std::string> headers_;
        std::vector<std::string> sampleData_;
    };

    class TemplateValidator {
    public:
        bool validateAgainstTemplate(const std::vector<std::string>& csvData,
                                    const CSVTemplate& templateRef);
        bool validateDataTypes(const std::vector<std::string>& csvData,
                              const ChartTypeDefinition& typeDef);
    };

    class CSVTemplateManager {
    public:
        std::shared_ptr<CSVTemplate> getTemplate(ChartType type);
        std::vector<std::shared_ptr<CSVTemplate>> getAllTemplates();
        void addTemplate(const CSVTemplate& templateRef);
    };
}

// ChartService Microservice
namespace ChartService {
    class ChartValidationResult {
    public:
        ChartValidationResult(bool isValid, const std::string& errorMessage = "");

        bool isValid() const;
        std::string getErrorMessage() const;

    private:
        bool isValid_;
        std::string errorMessage_;
    };

    class ChartGenerationRequest {
    public:
        ChartGenerationRequest(const std::string& userId, const std::string& csvData,
                              TemplateService::ChartType chartType);

        std::string getUserId() const;
        std::string getCsvData() const;
        TemplateService::ChartType getChartType() const;

    private:
        std::string userId_;
        std::string csvData_;
        TemplateService::ChartType chartType_;
    };

    class ChartGenerationResponse {
    public:
        ChartGenerationResponse(bool success, const std::string& chartId = "",
                              const std::string& errorMessage = "");

        bool isSuccess() const;
        std::string getChartId() const;
        std::string getErrorMessage() const;

    private:
        bool success_;
        std::string chartId_;
        std::string errorMessage_;
    };

    class ChartDataProcessor {
    public:
        std::vector<std::unordered_map<std::string, std::string>>
        processCsvData(const std::string& csvData);
    };

    class HighchartsRenderer {
    public:
        std::string generateChartJson(const std::vector<std::unordered_map<std::string, std::string>>& data,
                                    TemplateService::ChartType type);
        std::string renderToHtml(const std::string& chartJson);
    };

    class ChartGenerator {
    public:
        ChartGenerationResponse generateChart(const ChartGenerationRequest& request);
        ChartValidationResult validateChartRequest(const ChartGenerationRequest& request);
    };
}

// StorageService Microservice
namespace StorageService {
    enum class FileFormat {
        PDF,
        PNG,
        SVG,
        HTML
    };

    class ChartFileMetadata {
    public:
        ChartFileMetadata(const std::string& chartId, const std::string& userId,
                         const std::string& originalFilename, FileFormat format,
                         size_t fileSize, const std::string& storagePath);

        std::string getChartId() const;
        std::string getUserId() const;
        std::string getOriginalFilename() const;
        FileFormat getFormat() const;
        size_t getFileSize() const;
        std::string getStoragePath() const;

    private:
        std::string chartId_;
        std::string userId_;
        std::string originalFilename_;
        FileFormat format_;
        size_t fileSize_;
        std::string storagePath_;
    };

    class FileStorageClient {
    public:
        virtual bool storeFile(const std::string& content, const std::string& path) = 0;
        virtual std::string retrieveFile(const std::string& path) = 0;
        virtual bool deleteFile(const std::string& path) = 0;
    };

    class StorageQuotaManager {
    public:
        bool checkQuota(const std::string& userId, size_t fileSize);
        void updateQuota(const std::string& userId, size_t fileSize);
    };

    class FileStorageManager {
    public:
        std::string storeChartFile(const std::string& userId, const std::string& content,
                                 FileFormat format, const std::string& originalFilename);
        std::string retrieveChartFile(const std::string& chartId, FileFormat format);
        bool deleteChartFile(const std::string& chartId);
        std::vector<ChartFileMetadata> getUserChartFiles(const std::string& userId);
    };
}

// PaymentService Microservice
namespace PaymentService {
    class QuotaPurchaseRequest {
    public:
        QuotaPurchaseRequest(const std::string& userId, int quotaAmount,
                            const std::string& paymentToken);

        std::string getUserId() const;
        int getQuotaAmount() const;
        std::string getPaymentToken() const;

    private:
        std::string userId_;
        int quotaAmount_;
        std::string paymentToken_;
    };

    class QuotaPurchaseResponse {
    public:
        QuotaPurchaseResponse(bool success, const std::string& transactionId = "",
                            const std::string& errorMessage = "");

        bool isSuccess() const;
        std::string getTransactionId() const;
        std::string getErrorMessage() const;

    private:
        bool success_;
        std::string transactionId_;
        std::string errorMessage_;
    };

    class PaymentGatewayClient {
    public:
        virtual QuotaPurchaseResponse processPayment(const std::string& token,
                                                   double amount) = 0;
    };

    class PaymentProcessor {
    public:
        QuotaPurchaseResponse purchaseQuota(const QuotaPurchaseRequest& request);
    };

    class QuotaManager {
    public:
        void addQuota(const std::string& userId, int amount);
        bool deductQuota(const std::string& userId, int amount);
        int getRemainingQuota(const std::string& userId);
    };
}

// DashboardService Microservice
namespace DashboardService {
    class ChartHistoryEntry {
    public:
        ChartHistoryEntry(const std::string& chartId, const std::string& chartName,
                         TemplateService::ChartType type, const std::string& previewUrl,
                         std::chrono::system_clock::time_point creationTime);

        std::string getChartId() const;
        std::string getChartName() const;
        TemplateService::ChartType getChartType() const;
        std::string getPreviewUrl() const;
        std::chrono::system_clock::time_point getCreationTime() const;

    private:
        std::string chartId_;
        std::string chartName_;
        TemplateService::ChartType type_;
        std::string previewUrl_;
        std::chrono::system_clock::time_point creationTime_;
    };

    class ChartPreviewGenerator {
    public:
        std::string generatePreview(const std::string& chartJson);
    };

    class ChartHistoryManager {
    public:
        void addChartToHistory(const std::string& userId, const ChartHistoryEntry& entry);
        std::vector<ChartHistoryEntry> getUserChartHistory(const std::string& userId);
        bool deleteChartFromHistory(const std::string& userId, const std::string& chartId);
    };

    class UserDashboard {
    public:
        std::string renderDashboard(const std::string& userId);
        std::string renderProfileSection(const AuthService::UserProfile& profile);
    };

    class DashboardRenderer {
    public:
        std::string renderChartHistory(const std::vector<ChartHistoryEntry>& history);
        std::string renderQuotaInfo(int remainingQuota);
    };
}

#endif // MICROSERVICES_ARCHITECTURE_H