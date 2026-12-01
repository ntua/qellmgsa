#ifndef CHART_GENERATOR_MICROSERVICES_HPP
#define CHART_GENERATOR_MICROSERVICES_HPP

#include <string>
#include <vector>
#include <map>
#include <memory> // For potential use of smart pointers in real implementation, but raw pointers suffice for diagrammatic associations.

// Forward declarations for cross-namespace dependencies to avoid circular includes
namespace AuthService {
    class AuthGoogleAuthenticator;
}

namespace QuotaService {
    class QuotaManager;
}

namespace TemplateService {
    class TemplateTypeRegistry;
}

namespace DataService {
    class CsvParser;
}

namespace ChartService {
    class ChartSaver;
}

namespace DashboardService {
    class DashboardChartHistory;
}

// Microservice: Authentication Service
namespace AuthService {

// Handles Google OAuth authentication and user information retrieval.
class AuthGoogleAuthenticator {
public:
    std::string m_clientId;
    std::string m_clientSecret;

    AuthGoogleAuthenticator(const std::string& clientId, const std::string& clientSecret);
    // Initiates the Google authentication flow, returns a redirect URL or similar.
    std::string initiateAuthFlow() const;
    // Exchanges an authorization code for access and ID tokens.
    std::string exchangeCodeForTokens(const std::string& authCode); // Returns access token
    // Retrieves user profile information from Google using an access token.
    std::map<std::string, std::string> getUserInfo(const std::string& accessToken); // Returns map of user info
};

// Manages user sessions after successful authentication.
class AuthSessionManager {
public:
    std::map<std::string, std::string> m_activeSessions; // Session ID -> User ID

    AuthSessionManager();
    // Creates a new session for a given user ID.
    std::string createSession(const std::string& userId); // Returns session ID
    // Validates if a session ID is active.
    bool validateSession(const std::string& sessionId) const;
    // Invalidates an active session.
    void invalidateSession(const std::string& sessionId);
    // Retrieves the user ID associated with a session ID.
    std::string getUserIdFromSession(const std::string& sessionId) const;
};

} // namespace AuthService

// Microservice: User Service
namespace UserService {

// Represents a user's profile data.
class UserProfiler {
public:
    std::string m_userId;
    std::string m_name;
    std::string m_email;
    std::string m_profilePictureUrl;
    long long m_accountCreationTimestamp;
    long long m_lastLoginTimestamp;

    UserProfiler(const std::string& userId, const std::string& name, const std::string& email,
                 const std::string& profilePictureUrl, long long accountCreationTimestamp,
                 long long lastLoginTimestamp);

    const std::string& getUserId() const;
    const std::string& getName() const;
    const std::string& getEmail() const;
    const std::string& getProfilePictureUrl() const;
    long long getAccountCreationTimestamp() const;
    long long getLastLoginTimestamp() const;
    void updateLastLoginTimestamp(long long timestamp);
};

// Manages user account creation, retrieval, and updates.
class UserAccountManager {
public:
    AuthService::AuthGoogleAuthenticator* m_googleAuthenticator; // Dependency
    QuotaService::QuotaManager* m_quotaManager; // Dependency
    std::map<std::string, UserProfiler> m_userProfiles; // User ID -> UserProfiler

    UserAccountManager(AuthService::AuthGoogleAuthenticator* authenticator, QuotaService::QuotaManager* quotaManager);
    // Creates a new user profile, typically after Google authentication.
    UserProfiler createUserProfile(const std::string& googleId, const std::string& name,
                                   const std::string& email, const std::string& profilePicUrl);
    // Retrieves an existing user profile by ID.
    UserProfiler getUserProfile(const std::string& userId) const;
    // Updates an existing user profile.
    void updateUserProfile(const UserService::UserProfiler& profile);
    // Deletes a user profile and associated data.
    bool deleteUserProfile(const std::string& userId);
};

} // namespace UserService

// Microservice: Quota Service
namespace QuotaService {

// Manages the remaining chart creation quotas for each user.
class QuotaManager {
public:
    std::map<std::string, int> m_userQuotas; // User ID -> Remaining Quota

    QuotaManager();
    // Retrieves the current remaining quota for a user.
    int getRemainingQuota(const std::string& userId) const;
    // Decrements a user's quota by a specified amount.
    bool chargeQuota(const std::string& userId, int amount);
    // Increments a user's quota by a specified amount (e.g., after purchase).
    void addQuota(const std::string& userId, int amount);
    // Initializes a user's quota upon account creation.
    void initializeUserQuota(const std::string& userId, int initialAmount);
};

// Defines the rules and costs associated with quota usage.
class QuotaPolicyEngine {
public:
    int m_initialQuota;
    int m_chartCreationCost;

    QuotaPolicyEngine(int initialQuota, int chartCreationCost);
    int getInitialQuota() const;
    int getChartCreationCost() const;
    // Checks if a user has sufficient quota to create a chart.
    bool canCreateChart(const std::string& userId, QuotaService::QuotaManager* quotaManager) const;
};

} // namespace QuotaService

// Microservice: Payment Service
namespace PaymentService {

// Integrates with external payment gateways to process transactions.
class PaymentGatewayIntegrator {
public:
    std::string m_gatewayApiKey;
    std::string m_gatewayEndpoint;

    PaymentGatewayIntegrator(const std::string& gatewayApiKey, const std::string& gatewayEndpoint);
    // Initiates a payment request with the payment gateway.
    std::string initiatePayment(const std::string& userId, int amount, const std::string& currency); // Returns transaction ID
    // Processes incoming webhooks from the payment gateway to confirm payment status.
    bool processWebhook(const std::string& payload); // Processes payment gateway webhook
};

// Handles the business logic after a payment transaction, updating quotas.
class PaymentTransactionProcessor {
public:
    PaymentService::PaymentGatewayIntegrator* m_gatewayIntegrator; // Dependency
    QuotaService::QuotaManager* m_quotaManager; // Dependency

    PaymentTransactionProcessor(PaymentService::PaymentGatewayIntegrator* gatewayIntegrator, QuotaService::QuotaManager* quotaManager);
    // Handles a successful payment, typically by adding quota to the user.
    bool handlePaymentSuccess(const std::string& userId, int amount, const std::string& transactionId);
    // Handles a failed payment, logging the reason.
    void handlePaymentFailure(const std::string& userId, const std::string& transactionId, const std::string& reason);
};

} // namespace PaymentService

// Microservice: Template Service
namespace TemplateService {

// Stores and manages definitions for various chart CSV templates.
class TemplateTypeRegistry {
public:
    std::map<std::string, std::string> m_templateSchemas; // Chart Type -> Template Schema (e.g., JSON or XML string)

    TemplateTypeRegistry();
    // Registers a new chart template schema.
    void registerTemplate(const std::string& chartType, const std::string& schema);
    // Retrieves the schema for a specific chart type.
    std::string getTemplateSchema(const std::string& chartType) const;
    // Returns a list of all supported chart types.
    std::vector<std::string> getSupportedChartTypes() const;
};

// Provides functionality to download CSV templates to users.
class TemplateProvider {
public:
    TemplateService::TemplateTypeRegistry* m_templateRegistry; // Dependency

    TemplateProvider(TemplateService::TemplateTypeRegistry* templateRegistry);
    // Generates and returns a CSV template file content for a given chart type.
    std::string downloadCsvTemplate(const std::string& chartType) const; // Returns CSV content string
};

} // namespace TemplateService

// Microservice: Data Service
namespace DataService {

// Handles the uploading and storage of user CSV files.
class DataUploader {
public:
    std::string m_storagePath;

    DataUploader(const std::string& storagePath);
    // Stores an uploaded CSV file and returns a unique identifier.
    std::string uploadCsvFile(const std::string& userId, const std::string& originalFilename, const std::string& fileContent); // Returns unique file ID
    // Retrieves the file path of an uploaded CSV.
    std::string getUploadedFilePath(const std::string& fileId) const;
    // Retrieves the content of an uploaded CSV file.
    std::string getCsvFileContent(const std::string& fileId) const;
};

// Parses CSV content into structured data.
class CsvParser {
public:
    CsvParser();
    // Parses a CSV content string into a vector of string vectors.
    std::vector<std::vector<std::string>> parseCsvContent(const std::string& csvContent) const;
    // Extracts header row from CSV content.
    std::vector<std::string> getHeaders(const std::string& csvContent) const;
    // Extracts data rows (excluding headers) from CSV content.
    std::vector<std::vector<std::string>> getDataRows(const std::string& csvContent) const;
};

// Validates uploaded CSV files against predefined templates.
class DataValidator {
public:
    TemplateService::TemplateTypeRegistry* m_templateRegistry; // Dependency
    DataService::CsvParser* m_csvParser; // Dependency

    DataValidator(TemplateService::TemplateTypeRegistry* templateRegistry, DataService::CsvParser* csvParser);
    // Validates CSV content against the schema of a specified chart type.
    bool validateCsvAgainstTemplate(const std::string& chartType, const std::string& csvContent) const;
};

} // namespace DataService

// Microservice: Chart Service
namespace ChartService {

// Generates Highcharts configuration JSON from CSV data and chart type.
class ChartGenerator {
public:
    DataService::CsvParser* m_csvParser; // Dependency

    ChartGenerator(DataService::CsvParser* csvParser);
    // Converts CSV data into a Highcharts-compatible JSON configuration.
    std::string generateHighchartsConfig(const std::string& chartType, const std::string& csvData) const; // Returns Highcharts JSON config
};

// Renders Highcharts JSON configurations into various output formats.
class ChartRenderer {
public:
    std::string m_highchartsExportServerUrl;

    ChartRenderer(const std::string& highchartsExportServerUrl);
    // Sends Highcharts config to an export server and retrieves the chart in the specified format.
    std::string renderChartToFormat(const std::string& highchartsConfig, const std::string& format) const; // Returns chart content (e.g., image bytes, HTML)
};

// Saves generated charts to persistent storage and manages their metadata.
class ChartSaver {
public:
    std::string m_storageBasePath;
    std::map<std::string, std::string> m_chartMetadata; // Chart ID -> JSON metadata (e.g., chartType, userId, creationDate)

    ChartSaver(const std::string& storageBasePath);
    // Saves chart content in a specific format and returns a unique chart ID.
    std::string saveChart(const std::string& userId, const std::string& chartType, const std::string& format, const std::string& chartContent); // Returns unique chart ID
    // Retrieves the storage path for a saved chart.
    std::string getChartPath(const std::string& chartId, const std::string& format) const;
    // Retrieves the content of a saved chart.
    std::string getChartContent(const std::string& chartId, const std::string& format) const;
    // Deletes all files associated with a specific chart ID.
    bool deleteChartFiles(const std::string& chartId);
    // Retrieves metadata for a specific chart.
    std::string getChartMetadata(const std::string& chartId) const;
};

} // namespace ChartService

// Microservice: Dashboard Service
namespace DashboardService {

// Manages the history of charts generated by each user.
class DashboardChartHistory {
public:
    std::map<std::string, std::vector<std::string>> m_userChartIds; // User ID -> List of Chart IDs

    DashboardChartHistory();
    // Retrieves the list of chart IDs for a given user.
    std::vector<std::string> getChartHistory(const std::string& userId) const;
    // Adds a new chart ID to a user's history.
    void addChartToHistory(const std::string& userId, const std::string& chartId);
    // Removes a chart ID from a user's history.
    void removeChartFromHistory(const std::string& userId, const std::string& chartId);
};

// Manages the display of charts and their previews on the user dashboard.
class DashboardDisplayManager {
public:
    ChartService::ChartSaver* m_chartSaver; // Dependency
    DashboardService::DashboardChartHistory* m_chartHistory; // Dependency

    DashboardDisplayManager(ChartService::ChartSaver* chartSaver, DashboardService::DashboardChartHistory* chartHistory);
    // Retrieves chart previews (e.g., thumbnail images or URLs) for a user's history.
    std::vector<std::string> getChartPreviews(const std::string& userId) const; // Returns list of preview URLs/base64 images
    // Retrieves detailed metadata and information for a specific chart.
    std::string getChartDetails(const std::string& chartId) const; // Returns chart metadata JSON
};

// Handles the downloading of generated charts by users.
class DashboardChartDownloader {
public:
    ChartService::ChartSaver* m_chartSaver; // Dependency

    DashboardChartDownloader(ChartService::ChartSaver* chartSaver);
    // Provides the content of a specific chart for download.
    std::string downloadChart(const std::string& userId, const std::string& chartId, const std::string& format) const; // Returns chart file content
};

// Handles the deletion of user-generated charts.
class DashboardChartDeleter {
public:
    ChartService::ChartSaver* m_chartSaver; // Dependency
    DashboardService::DashboardChartHistory* m_chartHistory; // Dependency

    DashboardChartDeleter(ChartService::ChartSaver* chartSaver, DashboardService::DashboardChartHistory* chartHistory);
    // Deletes a chart from storage and removes it from the user's history.
    bool deleteChart(const std::string& userId, const std::string& chartId);
};

} // namespace DashboardService

#endif // CHART_GENERATOR_MICROSERVICES_HPP