#include <string>
#include <vector>
// No other includes like <memory> are strictly necessary for this architectural diagram,
// as dependencies are shown via constructor references, not smart pointers.

// --- Forward declarations for cross-namespace dependencies ---
// These declarations allow classes in different namespaces to refer to each other
// without needing full definitions until later.

namespace UserProfileService {
    class UserProfileData;
    class UserProfileManager;
}

namespace QuotaService {
    class UserQuotaAccount;
    class QuotaManagerService;
}

namespace TemplateService {
    class ChartTemplateDefinition;
    class TemplateProviderService;
}

namespace DataIngestionService {
    class ParsedCSVData;
    class ValidationResult;
}

namespace ChartGenerationService {
    class GeneratedChartOutput;
}

namespace ChartStorageService {
    class ChartMetadata;
    class ChartStorageManager;
}

// --- Microservice Definitions ---

// Microservice: AuthenticationService
namespace AuthenticationService {

    class AuthServiceUser {
    public:
        std::string userId;
        std::string googleId;
        std::string email;
        // No methods for a data-holding class in this context
    };

    class GoogleAuthAdapter {
    public:
        // Verifies a Google token with Google's API
        bool verifyGoogleToken(const std::string& token);
        // Fetches basic profile info from Google
        AuthServiceUser fetchGoogleProfile(const std::string& token);
    };

    class UserSessionManager {
    public:
        // Creates a new session for a user, returning a session ID
        std::string createSession(const std::string& userId);
        // Invalidates an existing session
        bool invalidateSession(const std::string& sessionId);
        // Retrieves session information (e.g., userId)
        std::string getSessionInfo(const std::string& sessionId);
    };

    class AuthServiceManager {
    public:
        // Constructor for dependency injection
        AuthServiceManager(GoogleAuthAdapter& googleAuthAdapter,
                           UserSessionManager& sessionManager,
                           UserProfileService::UserProfileManager& userProfileManager);

        // Authenticates a user using a Google token, returns session ID on success
        std::string authenticateUser(const std::string& googleToken);
        // Validates an active session ID
        bool validateSession(const std::string& sessionId);

    private:
        GoogleAuthAdapter& googleAuthAdapter;
        UserSessionManager& sessionManager;
        UserProfileService::UserProfileManager& userProfileManager; // Dependency: to create/update user profile
    };

} // namespace AuthenticationService

// Microservice: UserProfileService
namespace UserProfileService {

    class UserProfileData {
    public:
        std::string userId;
        std::string name;
        std::string email;
        std::string profilePictureUrl;
        int remainingQuota; // Stored here for display, managed by QuotaService
        std::string accountCreationTimestamp;
        std::string lastLoginTimestamp;
    };

    class UserProfileRepository {
    public:
        // Saves a user profile to persistent storage
        bool saveProfile(const UserProfileData& profile);
        // Loads a user profile from persistent storage
        UserProfileData loadProfile(const std::string& userId);
        // Checks if a profile exists for a given user ID
        bool profileExists(const std::string& userId);
    };

    class UserProfileManager {
    public:
        // Constructor for dependency injection
        UserProfileManager(UserProfileRepository& profileRepository,
                           QuotaService::QuotaManagerService& quotaManagerService);

        // Creates a new user profile
        UserProfileData createUserProfile(const UserProfileData& data);
        // Retrieves a user profile by ID
        UserProfileData getUserProfile(const std::string& userId);
        // Updates an existing user profile
        bool updateUserProfile(const std::string& userId, const UserProfileData& data);
        // Updates only the last login timestamp for a user
        bool updateLastLogin(const std::string& userId, const std::string& timestamp);
        // Updates the remaining quota in the user's profile (called by QuotaService)
        bool updateRemainingQuota(const std::string& userId, int newQuota);

    private:
        UserProfileRepository& profileRepository;
        QuotaService::QuotaManagerService& quotaManagerService; // Dependency: to initialize quota for new users
    };

} // namespace UserProfileService

// Microservice: QuotaService
namespace QuotaService {

    class UserQuotaAccount {
    public:
        std::string userId;
        int currentQuota;
    };

    class QuotaRepository {
    public:
        // Saves a user's quota account to persistent storage
        bool saveQuota(const UserQuotaAccount& quota);
        // Loads a user's quota account from persistent storage
        UserQuotaAccount loadQuota(const std::string& userId);
        // Checks if a quota account exists for a given user ID
        bool quotaAccountExists(const std::string& userId);
    };

    class QuotaPolicyEngine {
    public:
        // Determines if a user can create a chart based on their current quota and chart cost
        bool canCreateChart(const std::string& userId, int cost, int currentQuota);
        // Returns the cost of creating a specific chart type
        int getChartCreationCost(const std::string& chartType);
    };

    class QuotaManagerService {
    public:
        // Constructor for dependency injection
        QuotaManagerService(QuotaRepository& quotaRepository,
                            QuotaPolicyEngine& policyEngine,
                            UserProfileService::UserProfileManager& userProfileManager);

        // Deducts a specified amount of quota from a user's account
        bool deductQuota(const std::string& userId, int amount);
        // Adds a specified amount of quota to a user's account
        bool addQuota(const std::string& userId, int amount);
        // Retrieves the remaining quota for a user
        int getRemainingQuota(const std::string& userId);
        // Initializes quota for a new user
        bool initializeUserQuota(const std::string& userId, int initialAmount);

    private:
        QuotaRepository& quotaRepository;
        QuotaPolicyEngine& policyEngine;
        UserProfileService::UserProfileManager& userProfileManager; // Dependency: to update quota in user profile
    };

} // namespace QuotaService

// Microservice: PaymentService
namespace PaymentService {

    class QuotaPackage {
    public:
        std::string packageId;
        std::string name;
        int quotaAmount;
        double price;
    };

    class PaymentTransaction {
    public:
        std::string transactionId;
        std::string userId;
        double amount;
        std::string status; // e.g., "pending", "completed", "failed"
        std::string timestamp;
        std::string quotaPackageId;
    };

    class PaymentGatewayAdapter {
    public:
        // Sends a payment request to an external payment gateway, returns gateway's transaction ID
        std::string sendPaymentRequest(const PaymentTransaction& details);
        // Processes a callback/webhook from the payment gateway, parsing the response
        PaymentTransaction receivePaymentResponse(const std::string& gatewayResponse);
    };

    class PaymentProcessorService {
    public:
        // Constructor for dependency injection
        PaymentProcessorService(PaymentGatewayAdapter& gatewayAdapter,
                                QuotaService::QuotaManagerService& quotaManagerService);

        // Initiates a payment for a quota package, returns internal transaction ID
        std::string initiatePayment(const std::string& userId, const std::string& quotaPackageId);
        // Processes the payment callback from the gateway, updating transaction status and user quota
        bool processPaymentCallback(const std::string& transactionId, const std::string& status);

    private:
        PaymentGatewayAdapter& gatewayAdapter;
        QuotaService::QuotaManagerService& quotaManagerService; // Dependency: to add quotas after successful payment
    };

} // namespace PaymentService

// Microservice: TemplateService
namespace TemplateService {

    class TemplateColumn {
    public:
        std::string name;
        std::string dataType; // e.g., "string", "number", "date"
        bool isMandatory;
        std::string description;
    };

    class ChartTemplateDefinition {
    public:
        std::string templateId;
        std::string chartType; // e.g., "Basic line", "Line with annotations", "Basic column"
        std::string description;
        std::vector<TemplateColumn> columns;
        std::string csvExampleContent; // Example CSV content for download
    };

    class TemplateRepository {
    public:
        // Loads a chart template definition by ID
        ChartTemplateDefinition loadTemplate(const std::string& templateId);
        // Saves a chart template definition
        bool saveTemplate(const ChartTemplateDefinition& templateDef);
        // Lists all available template IDs
        std::vector<std::string> listTemplateIds();
    };

    class TemplateProviderService {
    public:
        // Constructor for dependency injection
        TemplateProviderService(TemplateRepository& templateRepository);

        // Retrieves a specific chart template by chart type
        ChartTemplateDefinition getTemplate(const std::string& chartType);
        // Lists all supported chart types and their descriptions
        std::vector<std::string> listAvailableTemplates();

    private:
        TemplateRepository& templateRepository;
    };

} // namespace TemplateService

// Microservice: DataIngestionService
namespace DataIngestionService {

    // Forward declarations for cross-namespace dependencies are at the top of the file.

    class ParsedCSVData {
    public:
        std::vector<std::string> headers;
        std::vector<std::vector<std::string>> rows; // Each inner vector is a row of string values
    };

    class ValidationResult {
    public:
        bool isValid;
        std::vector<std::string> errors;
    };

    class CSVFileParser {
    public:
        // Parses raw CSV content into structured data
        ParsedCSVData parse(const std::string& csvContent);
    };

    class CSVDataValidator {
    public:
        // Validates parsed CSV data against a template definition
        ValidationResult validate(const ParsedCSVData& data, const TemplateService::ChartTemplateDefinition& templateDef);
    };

    class DataIngestionProcessor {
    public:
        // Constructor for dependency injection
        DataIngestionProcessor(CSVFileParser& csvParser,
                              CSVDataValidator& csvValidator,
                              TemplateService::TemplateProviderService& templateProviderService);

        // Ingests, parses, and validates CSV data, returning validation result and parsed data
        ValidationResult ingestCSVData(const std::string& userId,
                                       const std::string& chartType,
                                       const std::string& csvContent,
                                       ParsedCSVData& outParsedData);

    private:
        CSVFileParser& csvParser;
        CSVDataValidator& csvValidator;
        TemplateService::TemplateProviderService& templateProviderService; // Dependency: to get template definitions
    };

} // namespace DataIngestionService

// Microservice: ChartGenerationService
namespace ChartGenerationService {

    // Forward declarations for cross-namespace dependencies are at the top of the file.

    class GeneratedChartOutput {
    public:
        std::string chartId; // Unique ID for the generated chart
        std::string format; // e.g., "PDF", "PNG", "SVG", "HTML"
        std::vector<unsigned char> content; // Binary content of the chart file
    };

    class HighchartsConfigurator {
    public:
        // Builds Highcharts JSON options from parsed data and chart type
        std::string buildHighchartsOptions(const std::string& chartType, const DataIngestionService::ParsedCSVData& data);
    };

    class HighchartsRendererAdapter {
    public:
        // Renders a chart using Highcharts (e.g., via an external Highcharts export server)
        GeneratedChartOutput renderChart(const std::string& highchartsOptionsJson, const std::string& format);
    };

    class ChartGeneratorService {
    public:
        // Constructor for dependency injection
        ChartGeneratorService(HighchartsConfigurator& configurator,
                              HighchartsRendererAdapter& renderer,
                              QuotaService::QuotaManagerService& quotaManagerService,
                              ChartStorageService::ChartStorageManager& chartStorageManager);

        // Generates a chart from validated CSV data, deducts quota, and saves the chart
        GeneratedChartOutput generateChart(const std::string& userId,
                                           const std::string& chartType,
                                           const DataIngestionService::ParsedCSVData& chartData);

    private:
        HighchartsConfigurator& configurator;
        HighchartsRendererAdapter& renderer;
        QuotaService::QuotaManagerService& quotaManagerService;     // Dependency: to deduct quota
        ChartStorageService::ChartStorageManager& chartStorageManager; // Dependency: to save the generated chart
    };

} // namespace ChartGenerationService

// Microservice: ChartStorageService
namespace ChartStorageService {

    // Forward declarations for cross-namespace dependencies are at the top of the file.

    class ChartMetadata {
    public:
        std::string chartId;
        std::string userId;
        std::string chartType;
        std::string creationTimestamp;
        std::vector<std::string> availableFormats; // e.g., {"PDF", "PNG", "SVG", "HTML"}
        std::string title; // Optional: derived from chart data or user input
    };

    class ChartFileRepository {
    public:
        // Stores a chart file in a specific format
        bool storeFile(const std::string& chartId, const std::string& format, const std::vector<unsigned char>& content);
        // Retrieves a chart file by ID and format
        std::vector<unsigned char> retrieveFile(const std::string& chartId, const std::string& format);
        // Deletes a chart file by ID and format
        bool deleteFile(const std::string& chartId, const std::string& format);
    };

    class ChartMetadataRepository {
    public:
        // Saves chart metadata to persistent storage
        bool saveMetadata(const ChartMetadata& metadata);
        // Loads chart metadata by chart ID
        ChartMetadata loadMetadata(const std::string& chartId);
        // Deletes chart metadata by chart ID
        bool deleteMetadata(const std::string& chartId);
        // Finds all chart metadata for a given user ID
        std::vector<ChartMetadata> findMetadataByUserId(const std::string& userId);
    };

    class ChartStorageManager {
    public:
        // Constructor for dependency injection
        ChartStorageManager(ChartFileRepository& fileRepository,
                            ChartMetadataRepository& metadataRepository);

        // Saves a generated chart output and its associated metadata
        bool saveChart(const ChartGenerationService::GeneratedChartOutput& chartOutput,
                       const std::string& userId,
                       const std::string& chartType);
        // Retrieves a chart file by ID and format
        std::vector<unsigned char> getChart(const std::string& chartId, const std::string& format);
        // Deletes a chart (all formats and its metadata)
        bool deleteChart(const std::string& chartId);
        // Lists all charts generated by a specific user
        std::vector<ChartMetadata> listUserCharts(const std::string& userId);

    private:
        ChartFileRepository& fileRepository;
        ChartMetadataRepository& metadataRepository;
    };

} // namespace ChartStorageService

// Microservice: DashboardService
namespace DashboardService {

    // Forward declarations for cross-namespace dependencies are at the top of the file.

    class DashboardChartSummary {
    public:
        std::string chartId;
        std::string chartType;
        std::string creationDate;
        std::string previewImageUrl; // URL to a small preview image (e.g., PNG)
        std::string title; // Optional: from ChartMetadata
    };

    class ChartHistoryAggregator {
    public:
        // Constructor for dependency injection
        ChartHistoryAggregator(ChartStorageService::ChartStorageManager& chartStorageManager);

        // Fetches chart history (metadata) for a user from ChartStorageService
        std::vector<ChartStorageService::ChartMetadata> getChartHistory(const std::string& userId);

    private:
        ChartStorageService::ChartStorageManager& chartStorageManager; // Dependency
    };

    class ChartPreviewGenerator {
    public:
        // Constructor for dependency injection
        ChartPreviewGenerator(ChartStorageService::ChartStorageManager& chartStorageManager);

        // Generates a preview image URL for a chart (e.g., by requesting a PNG preview from storage)
        std::string generatePreview(const std::string& chartId, const std::string& format);

    private:
        ChartStorageService::ChartStorageManager& chartStorageManager; // Dependency
    };

    class DashboardDisplayService {
    public:
        // Constructor for dependency injection
        DashboardDisplayService(ChartHistoryAggregator& historyAggregator,
                                ChartPreviewGenerator& previewGenerator);

        // Retrieves all data needed to display a user's dashboard, including chart summaries and previews
        std::vector<DashboardChartSummary> getUserDashboard(const std::string& userId);

    private:
        ChartHistoryAggregator& historyAggregator;
        ChartPreviewGenerator& previewGenerator;
    };

} // namespace DashboardService