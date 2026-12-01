#ifndef MYCHARTS_CLASS_DIAGRAM_HPP
#define MYCHARTS_CLASS_DIAGRAM_HPP

#include <string>
#include <vector>
#include <map>
#include <chrono> // For timestamps, more modern than long

// Forward declarations for cross-namespace dependencies

// UserManagementService
namespace UserManagementService {
    class UserManagementUser;
    class UserManagementAuthService;
    class UserManagementQuotaManager;
}

// ChartGenerationService
namespace ChartGenerationService {
    class ChartGenerationTemplateManager;
    class ChartGenerationCsvValidator;
    class ChartGenerationHighchartsAdapter;
    class ChartGenerationFormatConverter;
    class ChartGenerationService;
}

// ChartStorageService
namespace ChartStorageService {
    class ChartStorageChartMetadata;
    class ChartStorageChartFile;
    class ChartStorageRepository;
    class ChartStorageHistoryService;
}

// PaymentService
namespace PaymentService {
    class PaymentServiceQuotaPackage;
    class PaymentServiceGatewayAdapter;
    class PaymentServiceTransaction;
    class PaymentServiceProcessor;
}

// Actual class definitions

namespace UserManagementService {
    class UserManagementUser {
    public:
        // Attributes
        std::string userId; // Unique identifier for the user
        std::string name;
        std::string profilePictureUrl;
        std::string email;
        int remainingQuota;
        std::chrono::system_clock::time_point accountCreationTimestamp;
        std::chrono::system_clock::time_point lastLoginTimestamp;

        // Methods
        void updateProfile(const std::string& newName, const std::string& newProfilePictureUrl);
        // Note: Quota adjustments are handled by UserManagementQuotaManager
    };

    class UserManagementAuthService {
    public:
        // Methods
        UserManagementUser authenticateWithGoogle(const std::string& googleAuthToken);
        void logout(const std::string& sessionId);
        bool isAuthenticated(const std::string& sessionId) const;
        std::string getAuthenticatedUserId(const std::string& sessionId) const;
    };

    class UserManagementQuotaManager {
    public:
        // Associations: Manages quotas for UserManagementUser
        // Methods
        void adjustUserQuota(const std::string& userId, int amount); // Can be positive or negative
        int getUserRemainingQuota(const std::string& userId) const;
        bool checkQuotaAvailability(const std::string& userId) const;
    };
} // namespace UserManagementService

namespace ChartGenerationService {
    // Forward declarations for cross-namespace dependencies used here
    using UserManagementService::UserManagementQuotaManager;
    using ChartStorageService::ChartStorageChartMetadata;
    using ChartStorageService::ChartStorageRepository;

    class ChartGenerationTemplateManager {
    public:
        // Attributes
        enum ChartType {
            BASIC_LINE,
            LINE_WITH_ANNOTATIONS,
            BASIC_COLUMN,
            UNKNOWN_CHART_TYPE // Default or error state
        };

        // Methods
        std::string getCsvTemplate(ChartType type) const;
        std::vector<ChartType> getSupportedChartTypes() const;
        ChartType getChartTypeFromString(const std::string& typeName) const;
    };

    class ChartGenerationCsvValidator {
    public:
        // Associations: Uses ChartGenerationTemplateManager for ChartType
        using ChartType = ChartGenerationTemplateManager::ChartType;

        // Methods
        bool validateCsv(ChartType type, const std::string& csvData) const;
        std::string getValidationErrors() const;
    };

    class ChartGenerationHighchartsAdapter {
    public:
        // Methods
        std::string generateHighchartsJson(const std::string& csvData, const std::string& chartTypeConfig) const;
        std::string renderChartPreview(const std::string& highchartsJson) const; // Returns SVG or similar preview
    };

    class ChartGenerationFormatConverter {
    public:
        // Attributes
        enum OutputFormat {
            PDF,
            PNG,
            SVG,
            HTML,
            UNKNOWN_FORMAT // Default or error state
        };

        // Methods
        std::string convertChart(const std::string& highchartsJson, OutputFormat format) const;
        std::map<OutputFormat, std::string> convertAllFormats(const std::string& highchartsJson) const;
        OutputFormat getOutputFormatFromString(const std::string& formatName) const;
    };

    class ChartGenerationService {
    public:
        // Associations:
        // - Uses ChartGenerationTemplateManager
        // - Uses ChartGenerationCsvValidator
        // - Uses ChartGenerationHighchartsAdapter
        // - Uses ChartGenerationFormatConverter
        // - Interacts with UserManagementQuotaManager (dependency)
        // - Interacts with ChartStorageRepository (dependency)

        ChartGenerationService(
            ChartGenerationTemplateManager& templateMgr,
            ChartGenerationCsvValidator& validator,
            ChartGenerationHighchartsAdapter& highchartsAdapter,
            ChartGenerationFormatConverter& converter,
            UserManagementQuotaManager& quotaMgr,
            ChartStorageRepository& chartRepo
        );

        // Methods
        ChartStorageChartMetadata generateAndSaveChart(
            const std::string& userId,
            ChartGenerationTemplateManager::ChartType chartType,
            const std::string& csvData
        );
        // Other methods related to chart generation orchestration
    private:
        ChartGenerationTemplateManager& templateManager;
        ChartGenerationCsvValidator& csvValidator;
        ChartGenerationHighchartsAdapter& highchartsAdapter;
        ChartGenerationFormatConverter& formatConverter;
        UserManagementQuotaManager& userQuotaManager;
        ChartStorageRepository& chartRepository;
    };
} // namespace ChartGenerationService

namespace ChartStorageService {
    // Forward declarations for cross-namespace dependencies used here
    using ChartGenerationService::ChartGenerationTemplateManager; // For ChartType enum
    using ChartGenerationService::ChartGenerationFormatConverter; // For OutputFormat enum

    class ChartStorageChartMetadata {
    public:
        // Attributes
        std::string chartId;
        ChartGenerationTemplateManager::ChartType chartType;
        std::chrono::system_clock::time_point creationDate;
        std::string highchartsJsonConfig; // The full Highcharts JSON object
        std::string userId; // Owner of the chart

        // Methods
        // Constructor, getters, setters
    };

    class ChartStorageChartFile {
    public:
        // Attributes
        std::string fileId;
        std::string chartId; // Associates with ChartStorageChartMetadata
        ChartGenerationFormatConverter::OutputFormat format;
        std::string filePath; // Path to the stored file or identifier for binary data

        // Methods
        // Constructor, getters, setters
    };

    class ChartStorageRepository {
    public:
        // Methods
        void saveChartMetadata(const ChartStorageChartMetadata& metadata);
        void saveChartFile(const ChartStorageChartFile& file);
        ChartStorageChartMetadata getChartMetadata(const std::string& chartId) const;
        std::vector<ChartStorageChartMetadata> getChartsByUserId(const std::string& userId) const;
        ChartStorageChartFile getChartFile(const std::string& fileId) const;
        std::vector<ChartStorageChartFile> getChartFilesByChartId(const std::string& chartId) const;
        void deleteChartAndFiles(const std::string& chartId);
    };

    class ChartStorageHistoryService {
    public:
        // Associations: Uses ChartStorageRepository
        using OutputFormat = ChartGenerationFormatConverter::OutputFormat;

        ChartStorageHistoryService(ChartStorageRepository& repo);

        // Methods
        std::vector<ChartStorageChartMetadata> getUserChartHistory(const std::string& userId) const;
        std::string getChartPreview(const std::string& chartId) const; // Returns SVG or similar
        std::string downloadChart(const std::string& chartId, OutputFormat format) const;
        void deleteUserChart(const std::string& userId, const std::string& chartId);
    private:
        ChartStorageRepository& chartRepository;
    };
} // namespace ChartStorageService

namespace PaymentService {
    // Forward declarations for cross-namespace dependencies used here
    using UserManagementService::UserManagementQuotaManager;

    class PaymentServiceQuotaPackage {
    public:
        // Attributes
        std::string packageId;
        std::string name;
        int quotaAmount;
        double price;

        // Methods
        // Constructor, getters
    };

    class PaymentServiceGatewayAdapter {
    public:
        // Methods
        bool processPayment(const std::string& userId, double amount, const std::string& paymentToken) const;
        std::string getPaymentRedirectUrl(const std::string& userId, double amount, const std::string& successUrl, const std::string& cancelUrl) const;
    };

    class PaymentServiceTransaction {
    public:
        // Attributes
        std::string transactionId;
        std::string userId;
        std::string packageId; // Reference to PaymentServiceQuotaPackage
        double amountPaid;
        std::chrono::system_clock::time_point transactionTimestamp;
        bool success;
        std::string paymentGatewayReference;

        // Methods
        // Constructor, getters
    };

    class PaymentServiceProcessor {
    public:
        // Associations:
        // - Uses PaymentServiceGatewayAdapter
        // - Uses PaymentServiceTransaction (for recording)
        // - Interacts with UserManagementQuotaManager (dependency)

        PaymentServiceProcessor(
            PaymentServiceGatewayAdapter& gatewayAdapter,
            UserManagementQuotaManager& quotaManager
        );

        // Methods
        PaymentServiceTransaction purchaseQuota(const std::string& userId, const std::string& packageId);
        std::vector<PaymentServiceQuotaPackage> getAvailableQuotaPackages() const;
    private:
        PaymentServiceGatewayAdapter& paymentGatewayAdapter;
        UserManagementQuotaManager& userQuotaManager;
        // A repository for PaymentServiceTransaction would typically be managed here
        // For simplicity, we assume the adapter or processor handles persistence.
    };
} // namespace PaymentService

#endif // MYCHARTS_CLASS_DIAGRAM_HPP