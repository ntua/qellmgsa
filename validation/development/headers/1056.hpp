#include <string>
#include <vector>
#include <map>
#include <chrono>
#include <memory>

namespace GoogleAuthService {
    class UserCredential;
    class OAuth2TokenValidator;
    class GoogleUserProfileFetcher;

    class UserSession {
    public:
        std::string sessionId;
        std::string userId;
        std::chrono::system_clock::time_point createdAt;
        bool isValid() const;
    };

    class GoogleUserProfile {
    public:
        std::string name;
        std::string email;
        std::string profilePictureUrl;
    };

    class GoogleAuthManager {
    public:
        static GoogleUserProfile fetchUserProfile(const std::string& accessToken);
        static bool validateAccessToken(const std::string& token);
    };
}

namespace UserService {
    class User;
    class QuotaManager;

    class UserProfile {
    public:
        std::string userId;
        std::string name;
        std::string email;
        std::string profilePictureUrl;
        int remainingQuota;
        std::chrono::system_clock::time_point accountCreationTime;
        std::chrono::system_clock::time_point lastLoginTime;

        void updateLastLogin();
    };

    class UserRepository {
    public:
        static UserProfile* findUserById(const std::string& userId);
        static void saveUserProfile(UserProfile* profile);
    };

    class QuotaService {
    public:
        static bool deductQuota(const std::string& userId, int amount);
        static void refillQuota(const std::string& userId, int amount);
        static int getRemainingQuota(const std::string& userId);
    };
}

namespace ChartTemplateService {
    class ChartTemplate;
    class TemplateValidator;

    enum class ChartType {
        BASIC_LINE,
        LINE_WITH_ANNOTATIONS,
        BASIC_COLUMN
    };

    class ChartTemplate {
    public:
        std::string templateId;
        ChartType chartType;
        std::vector<std::string> requiredColumns;
        std::map<std::string, std::string> columnDataTypes;

        static ChartTemplate getTemplate(ChartType type);
    };

    class TemplateValidator {
    public:
        static bool validateCSVAgainstTemplate(const std::string& csvContent, ChartType type);
    };
}

namespace CSVUploadService {
    class CSVFile;
    class CSVParser;

    class CSVFile {
    public:
        std::string fileId;
        std::string userId;
        ChartTemplateService::ChartType chartType;
        std::string filePath;
        std::chrono::system_clock::time_point uploadTime;

        bool isValid() const;
    };

    class CSVUploadHandler {
    public:
        static CSVFile* parseAndStoreCSV(const std::string& uploadedFilePath, const std::string& userId);
        static bool validateUploadedCSV(const CSVFile* file);
    };
}

namespace ChartGenerationService {
    class GeneratedChart;
    class HighchartsEngine;

    enum class OutputFormat {
        PDF,
        PNG,
        SVG,
        HTML
    };

    class GeneratedChart {
    public:
        std::string chartId;
        std::string userId;
        ChartTemplateService::ChartType chartType;
        std::vector<std::string> outputPaths; // one per format
        std::chrono::system_clock::time_point generationTime;

        void addOutputPath(const std::string& path, OutputFormat format);
    };

    class ChartGenerator {
    public:
        static GeneratedChart* generateChart(const CSVFileService::CSVFile* csvFile, ChartTemplateService::ChartType type);
    };
}

namespace CSVFileService {
    class CSVFile;
}

namespace ChartStorageService {
    class StoredChart;

    class StoredChart {
    public:
        std::string chartId;
        std::string userId;
        std::map<ChartGenerationService::OutputFormat, std::string> outputPaths;
        std::chrono::system_clock::time_point storedTime;

        static StoredChart* loadByChartId(const std::string& chartId);
        bool deleteFromStorage();
    };

    class ChartPersistenceManager {
    public:
        static void saveChart(const GeneratedChart* chart);
        static StoredChart* retrieveChart(const std::string& chartId);
    };
}

namespace DashboardService {
    class ChartPreview;
    class UserChartHistory;

    class ChartPreview {
    public:
        std::string chartId;
        std::string thumbnailPath;
        ChartTemplateService::ChartType chartType;
        std::chrono::system_clock::time_point generationTime;

        static std::vector<ChartPreview> getHistoryForUser(const std::string& userId);
    };

    class DashboardManager {
    public:
        static std::vector<ChartPreview> getUserDashboardData(const std::string& userId);
    };
}

namespace ChartDownloadService {
    class ChartDownloader;

    class ChartDownloader {
    public:
        static std::string getDownloadPath(const std::string& chartId, ChartGenerationService::OutputFormat format);
        static bool downloadChart(const std::string& chartId, ChartGenerationService::OutputFormat format, const std::string& destinationPath);
    };
}

namespace QuotaBillingService {
    class QuotaPlan;
    class PaymentTransaction;

    enum class PlanType {
        FREE,
        BASIC,
        PREMIUM
    };

    class QuotaPlan {
    public:
        PlanType planId;
        int monthlyQuota;
        std::string description;

        static QuotaPlan getPlanForUser(const std::string& userId);
    };

    class PaymentGatewayAdapter {
    public:
        static bool processPayment(const std::string& userId, int quotaAmount);
        static void recordTransaction(const std::string& transactionId, const std::string& userId, int quotaAmount);
    };

    class QuotaPurchaseHandler {
    public:
        static bool purchaseQuota(const std::string& userId, int amount);
    };
}

namespace ChartHistoryService {
    class UserChartRecord;

    class UserChartRecord {
    public:
        std::string chartId;
        std::string userId;
        ChartTemplateService::ChartType chartType;
        std::chrono::system_clock::time_point creationTime;

        static void logChartCreation(const GeneratedChart* chart);
        static std::vector<UserChartRecord> getHistoryForUser(const std::string& userId);
    };

    class ChartHistoryRepository {
    public:
        static void saveRecord(const UserChartRecord* record);
        static std::vector<UserChartRecord> findRecordsByUser(const std::string& userId);
    };
}

namespace ChartDeletionService {
    class ChartDeleter;

    class ChartDeleter {
    public:
        static bool deleteChart(const std::string& chartId);
    };
}

namespace SSLSecurityService {
    class SSLEncryptionManager;

    class SSLEncryptionManager {
    public:
        static bool isSSLEnabled();
        static std::string encryptData(const std::string& data);
        static std::string decryptData(const std::string& encryptedData);
    };
}

namespace AvailabilityService {
    class PartitionAwareAvailabilityManager;

    class PartitionAwareAvailabilityManager {
    public:
        static bool isServiceAvailable();
        static void prioritizeAvailabilityOverConsistency(bool enabled);
    };
}

namespace ScalabilityService {
    class LoadBalancer;

    class LoadBalancer {
    public:
        static bool canHandleConcurrentUsers(int userCount);
        static void scaleUp();
    };
}