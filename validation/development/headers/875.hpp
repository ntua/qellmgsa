#ifndef MICROSERVICES_ARCHITECTURE_H
#define MICROSERVICES_ARCHITECTURE_H

#include <string>
#include <vector>
#include <memory>
#include <ctime>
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
    class ChartTypeConfig;
}

namespace ChartService {
    class ChartGenerator;
    class HighchartsAdapter;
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
        virtual std::string authenticate(const std::string& authCode) = 0;
        virtual std::unordered_map<std::string, std::string> getUserInfo(const std::string& accessToken) = 0;
    };

    class UserProfile {
    public:
        UserProfile(const std::string& name, const std::string& email,
                   const std::string& pictureUrl, int initialQuota);

        std::string getName() const;
        std::string getEmail() const;
        std::string getPictureUrl() const;
        int getRemainingQuota() const;
        time_t getAccountCreationTimestamp() const;
        time_t getLastLoginTimestamp() const;

        void setRemainingQuota(int quota);
        void updateLastLoginTimestamp();

    private:
        std::string name_;
        std::string email_;
        std::string pictureUrl_;
        int remainingQuota_;
        time_t accountCreationTimestamp_;
        time_t lastLoginTimestamp_;
    };

    class UserProfileManager {
    public:
        std::shared_ptr<UserProfile> getUserProfile(const std::string& userId);
        void updateUserProfile(const std::string& userId, const UserProfile& profile);
        void createUserProfile(const std::string& userId, const UserProfile& profile);
    };

    class SessionToken {
    public:
        SessionToken(const std::string& token, const std::string& userId, time_t expiry);

        std::string getToken() const;
        std::string getUserId() const;
        bool isValid() const;
        time_t getExpiry() const;

    private:
        std::string token_;
        std::string userId_;
        time_t expiry_;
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

    class ChartTypeConfig {
    public:
        ChartTypeConfig(ChartType type, const std::string& templatePath,
                       const std::vector<std::string>& requiredColumns,
                       const std::vector<std::string>& dataTypeRequirements);

        ChartType getType() const;
        std::string getTemplatePath() const;
        std::vector<std::string> getRequiredColumns() const;
        std::vector<std::string> getDataTypeRequirements() const;

    private:
        ChartType type_;
        std::string templatePath_;
        std::vector<std::string> requiredColumns_;
        std::vector<std::string> dataTypeRequirements_;
    };

    class CSVTemplate {
    public:
        CSVTemplate(const std::string& templateId, const std::string& content,
                   const ChartTypeConfig& config);

        std::string getTemplateId() const;
        std::string getContent() const;
        ChartTypeConfig getConfig() const;

    private:
        std::string templateId_;
        std::string content_;
        ChartTypeConfig config_;
    };

    class TemplateValidator {
    public:
        bool validateCSVStructure(const std::string& csvContent, const ChartTypeConfig& config);
        bool validateDataTypes(const std::string& csvContent, const ChartTypeConfig& config);
        bool validateMandatoryData(const std::string& csvContent, const ChartTypeConfig& config);
    };

    class CSVTemplateManager {
    public:
        std::shared_ptr<CSVTemplate> getTemplate(ChartType type);
        void addTemplate(const CSVTemplate& templateObj);
        std::vector<ChartType> getAvailableTemplates() const;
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
        bool isValid_;
        std::string errorMessage_;
    };

    class ChartGenerationRequest {
    public:
        ChartGenerationRequest(const std::string& userId, const std::string& csvData,
                              ChartType type, const std::string& chartTitle);

        std::string getUserId() const;
        std::string getCsvData() const;
        ChartType getChartType() const;
        std::string getChartTitle() const;

    private:
        std::string userId_;
        std::string csvData_;
        ChartType type_;
        std::string chartTitle_;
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

    class HighchartsAdapter {
    public:
        std::string generateChart(const std::string& jsonData, const std::string& chartType);
        std::string convertToPDF(const std::string& htmlContent);
        std::string convertToPNG(const std::string& htmlContent);
        std::string convertToSVG(const std::string& htmlContent);
    };

    class ChartDataProcessor {
    public:
        std::string processCSVData(const std::string& csvData, ChartType type);
        std::string generateJSONData(const std::string& processedData);
    };

    class ChartGenerator {
    public:
        ChartGenerator(std::shared_ptr<TemplateService::TemplateValidator> validator,
                      std::shared_ptr<HighchartsAdapter> highchartsAdapter,
                      std::shared_ptr<ChartDataProcessor> dataProcessor);

        ChartValidationResult validateChartRequest(const ChartGenerationRequest& request);
        ChartGenerationResponse generateChart(const ChartGenerationRequest& request);

    private:
        std::shared_ptr<TemplateService::TemplateValidator> validator_;
        std::shared_ptr<HighchartsAdapter> highchartsAdapter_;
        std::shared_ptr<ChartDataProcessor> dataProcessor_;
    };
}

// StorageService Namespace
namespace StorageService {
    class ChartFileMetadata {
    public:
        ChartFileMetadata(const std::string& chartId, const std::string& userId,
                         const std::string& originalFileName, time_t creationTime,
                         const std::vector<std::string>& fileFormats);

        std::string getChartId() const;
        std::string getUserId() const;
        std::string getOriginalFileName() const;
        time_t getCreationTime() const;
        std::vector<std::string> getFileFormats() const;

    private:
        std::string chartId_;
        std::string userId_;
        std::string originalFileName_;
        time_t creationTime_;
        std::vector<std::string> fileFormats_;
    };

    class FileStorageClient {
    public:
        virtual bool storeFile(const std::string& fileId, const std::string& content,
                              const std::string& format) = 0;
        virtual std::string retrieveFile(const std::string& fileId, const std::string& format) = 0;
        virtual bool deleteFile(const std::string& fileId, const std::string& format) = 0;
    };

    class StorageQuotaManager {
    public:
        bool checkQuota(const std::string& userId, int requiredQuota);
        void deductQuota(const std::string& userId, int quota);
        void addQuota(const std::string& userId, int quota);
    };

    class FileStorageManager {
    public:
        FileStorageManager(std::shared_ptr<FileStorageClient> storageClient,
                          std::shared_ptr<StorageQuotaManager> quotaManager);

        bool storeChartFiles(const std::string& chartId, const std::string& userId,
                            const std::string& htmlContent, const std::string& pdfContent,
                            const std::string& pngContent, const std::string& svgContent);
        std::string retrieveChartFile(const std::string& chartId, const std::string& format);
        bool deleteChartFiles(const std::string& chartId);
        std::vector<ChartFileMetadata> getUserCharts(const std::string& userId);

    private:
        std::shared_ptr<FileStorageClient> storageClient_;
        std::shared_ptr<StorageQuotaManager> quotaManager_;
    };
}

// PaymentService Namespace
namespace PaymentService {
    class QuotaPurchaseRequest {
    public:
        QuotaPurchaseRequest(const std::string& userId, int quotaAmount, const std::string& paymentToken);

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
        virtual QuotaPurchaseResponse processPayment(const std::string& paymentToken, double amount) = 0;
    };

    class PaymentProcessor {
    public:
        PaymentProcessor(std::shared_ptr<PaymentGatewayClient> gatewayClient,
                        std::shared_ptr<AuthService::UserProfileManager> profileManager);

        QuotaPurchaseResponse purchaseQuota(const QuotaPurchaseRequest& request);

    private:
        std::shared_ptr<PaymentGatewayClient> gatewayClient_;
        std::shared_ptr<AuthService::UserProfileManager> profileManager_;
    };

    class QuotaManager {
    public:
        void addQuota(const std::string& userId, int quota);
        bool checkQuota(const std::string& userId, int requiredQuota);
        void deductQuota(const std::string& userId, int quota);
    };
}

// DashboardService Namespace
namespace DashboardService {
    class ChartHistoryEntry {
    public:
        ChartHistoryEntry(const std::string& chartId, const std::string& chartTitle,
                         time_t creationTime, const std::string& previewUrl,
                         const std::vector<std::string>& availableFormats);

        std::string getChartId() const;
        std::string getChartTitle() const;
        time_t getCreationTime() const;
        std::string getPreviewUrl() const;
        std::vector<std::string> getAvailableFormats() const;

    private:
        std::string chartId_;
        std::string chartTitle_;
        time_t creationTime_;
        std::string previewUrl_;
        std::vector<std::string> availableFormats_;
    };

    class ChartPreviewGenerator {
    public:
        std::string generatePreview(const std::string& htmlContent);
    };

    class ChartHistoryManager {
    public:
        void addChartToHistory(const std::string& userId, const ChartHistoryEntry& entry);
        std::vector<ChartHistoryEntry> getUserHistory(const std::string& userId);
        bool deleteChartFromHistory(const std::string& userId, const std::string& chartId);
    };

    class UserDashboard {
    public:
        UserDashboard(const std::string& userId,
                     std::shared_ptr<ChartHistoryManager> historyManager,
                     std::shared_ptr<AuthService::UserProfileManager> profileManager);

        std::string renderDashboard();
        std::string getUserProfileInfo() const;
        std::vector<ChartHistoryEntry> getChartHistory() const;

    private:
        std::string userId_;
        std::shared_ptr<ChartHistoryManager> historyManager_;
        std::shared_ptr<AuthService::UserProfileManager> profileManager_;
    };

    class DashboardRenderer {
    public:
        std::string renderUserProfile(const AuthService::UserProfile& profile);
        std::string renderChartHistory(const std::vector<ChartHistoryEntry>& history);
        std::string renderQuotaInfo(int remainingQuota);
    };
}

#endif // MICROSERVICES_ARCHITECTURE_H