#pragma once

#include <string>
#include <vector>
#include <map>
#include <chrono> // For std::chrono::system_clock::time_point

// --- Common Enums and Structs (placed globally as no additional namespaces are allowed) ---

enum class ChartExportFormat {
    PDF,
    PNG,
    SVG,
    HTML
};

enum class ChartType {
    BasicLine,
    LineWithAnnotations,
    BasicColumn
};

// Simple representation for HTTP request/response for GatewayService
struct HttpRequest {
    std::string method;
    std::string path;
    std::map<std::string, std::string> headers;
    std::string body;
};

struct HttpResponse {
    int statusCode;
    std::map<std::string, std::string> headers;
    std::string body;
};

// --- Forward Declarations for Cross-Namespace Dependencies ---
// These are necessary to allow classes in one namespace to reference classes in another.

// Forward declarations for UserService
namespace UserService {
    class UserServiceUserAccount;
    class UserServiceQuotaManager;
}

// Forward declarations for ChartService
namespace ChartService {
    class ChartServiceTemplateManager;
    class ChartServiceCsvValidator;
    class ChartServiceHighchartsGenerator;
    class ChartServiceChartExporter;
}

// Forward declarations for StorageService
namespace StorageService {
    class StorageServiceChartMetadata;
    class StorageServiceChartStorageManager;
    class StorageServiceChartHistoryViewer;
}

// Forward declarations for BillingService
namespace BillingService {
    class BillingServiceQuotaPackage;
    class BillingServicePaymentGatewayIntegrator;
    class BillingServiceTransactionRecord;
    class BillingServiceBillingManager;
}

// Forward declarations for GatewayService
namespace GatewayService {
    class GatewayServiceApiRequestRouter;
    class GatewayServiceAuthTokenValidator;
    class GatewayServiceGatewayLogger;
}

// --- Microservice: User Service ---
namespace UserService {

    // Manages user profile data and core account operations.
    class UserServiceUserAccount {
    public:
        std::string userId;
        std::string name;
        std::string profilePictureUrl;
        std::string email;
        int remainingQuota;
        std::chrono::system_clock::time_point accountCreationTimestamp;
        std::chrono::system_clock::time_point lastLoginTimestamp;

        // Methods
        void authenticateWithGoogle(const std::string& googleAuthToken);
        UserServiceUserAccount getProfileDetails(const std::string& userId);
        void updateLastLogin(const std::string& userId);
        void decrementQuota(const std::string& userId, int amount);
        void incrementQuota(const std::string& userId, int amount);
    };

    // Handles integration with Google OAuth for user authentication.
    class UserServiceGoogleAuthenticator {
    public:
        std::string googleApiUrl;
        std::string clientId;
        std::string clientSecret;

        // Methods
        std::string initiateOAuthFlow();
        bool verifyToken(const std::string& token);
        UserServiceUserAccount fetchUserProfileFromGoogle(const std::string& accessToken);
    };

    // Manages the remaining chart creation quotas for users.
    class UserServiceQuotaManager {
    public:
        // Methods
        int checkQuota(const std::string& userId);
        bool deductQuota(const std::string& userId, int amount);
        void addQuota(const std::string& userId, int amount);
    };

} // namespace UserService

// --- Microservice: Chart Service ---
namespace ChartService {

    // Manages available chart templates and generates CSV templates.
    class ChartServiceTemplateManager {
    public:
        std::map<ChartType, std::string> templateDefinitions; // Stores template structures/JSON snippets

        // Methods
        std::vector<ChartType> getAvailableChartTypes();
        std::string getTemplateStructure(ChartType type);
        std::string generateCsvTemplate(ChartType type);
    };

    // Validates uploaded CSV files against predefined rules.
    class ChartServiceCsvValidator {
    public:
        // Methods
        bool validateHeaders(const std::string& csvData, ChartType chartType);
        bool validateDataTypes(const std::string& csvData, ChartType chartType);
        bool validateMandatoryFields(const std::string& csvData, ChartType chartType);
        bool validateCsv(const std::string& csvData, ChartType chartType); // Composite validation
    };

    // Integrates with Highcharts library to generate chart configurations and previews.
    class ChartServiceHighchartsGenerator {
    public:
        std::string highchartsApiEndpoint;

        // Methods
        std::string generateChartJson(const std::string& csvData, ChartType chartType, const std::string& chartOptions);
        std::string renderChartPreview(const std::string& chartJson); // Returns URL or base64 image
    };

    // Handles exporting generated charts into various formats.
    class ChartServiceChartExporter {
    public:
        // Methods
        std::string exportToPdf(const std::string& chartJson);
        std::string exportToPng(const std::string& chartJson);
        std::string exportToSvg(const std::string& chartJson);
        std::string exportToHtml(const std::string& chartJson);
        std::map<ChartExportFormat, std::string> exportAllFormats(const std::string& chartJson);
    };

} // namespace ChartService

// --- Microservice: Storage Service ---
namespace StorageService {

    // Represents the metadata associated with a stored chart.
    class StorageServiceChartMetadata {
    public:
        std::string chartId;
        std::string userId;
        ChartType chartType;
        std::chrono::system_clock::time_point creationDate;
        std::string highchartsJsonConfig;
        std::string previewImageUrl; // URL to a generated preview image

        // Methods
        std::string getChartId() const;
        std::string getUserId() const;
        std::chrono::system_clock::time_point getCreationDate() const;
    };

    // Manages the persistence of chart metadata and actual chart files.
    class StorageServiceChartStorageManager {
    public:
        std::string databaseConnectionDetails;
        std::string fileStorageBasePath;

        // Methods
        std::string saveChart(const StorageServiceChartMetadata& metadata, const std::map<ChartExportFormat, std::string>& chartFilePaths);
        StorageServiceChartMetadata getChartMetadata(const std::string& chartId);
        std::string getChartFilePath(const std::string& chartId, ChartExportFormat format);
        std::vector<StorageServiceChartMetadata> getChartsByUserId(const std::string& userId);
        bool deleteChart(const std::string& chartId);
    };

    // Provides functionality to view and retrieve user's chart history.
    class StorageServiceChartHistoryViewer {
    public:
        // Methods
        std::vector<StorageServiceChartMetadata> getChartHistoryForUser(const std::string& userId);
        std::string getChartPreviewUrl(const std::string& chartId);
    };

} // namespace StorageService

// --- Microservice: Billing Service ---
namespace BillingService {

    // Defines the structure and details of available quota packages.
    class BillingServiceQuotaPackage {
    public:
        std::string packageId;
        std::string name;
        int quotaAmount;
        double price;

        // Methods
        BillingServiceQuotaPackage getPackageDetails(const std::string& packageId);
    };

    // Handles integration with external payment gateways (e.g., Stripe/PayPal).
    class BillingServicePaymentGatewayIntegrator {
    public:
        std::string paymentGatewayApiUrl;
        std::string apiKey;

        // Methods
        std::string initiatePayment(const std::string& userId, const std::string& packageId, double amount); // Returns transaction ID
        bool verifyPayment(const std::string& transactionId);
        bool processRefund(const std::string& transactionId);
    };

    // Stores and manages records of payment transactions.
    class BillingServiceTransactionRecord {
    public:
        std::string transactionId;
        std::string userId;
        std::string packageId;
        double amount;
        std::chrono::system_clock::time_point timestamp;
        std::string status; // e.g., "PENDING", "COMPLETED", "FAILED"

        // Methods
        void saveTransaction();
        BillingServiceTransactionRecord getTransactionDetails(const std::string& transactionId);
    };

    // Orchestrates the process of purchasing quotas, including payment and quota updates.
    class BillingServiceBillingManager {
    public:
        // Methods
        bool purchaseQuota(const std::string& userId, const std::string& packageId);
        void sendConfirmationEmail(const std::string& userId, const std::string& transactionId);
    };

} // namespace BillingService

// --- Microservice: Gateway Service ---
namespace GatewayService {

    // Routes incoming API requests to the appropriate backend microservice.
    class GatewayServiceApiRequestRouter {
    public:
        std::map<std::string, std::string> serviceEndpoints; // Maps path prefixes to service URLs

        // Methods
        HttpResponse routeRequest(const HttpRequest& request);
    };

    // Validates authentication tokens (e.g., JWTs) from incoming requests.
    class GatewayServiceAuthTokenValidator {
    public:
        std::string jwtSecretKey;

        // Methods
        bool validateToken(const std::string& token);
        std::string extractUserId(const std::string& token);
    };

    // Provides centralized logging for requests, responses, and errors.
    class GatewayServiceGatewayLogger {
    public:
        // Methods
        void logRequest(const HttpRequest& request);
        void logResponse(const HttpResponse& response);
        void logError(const std::string& errorMessage);
    };

} // namespace GatewayService