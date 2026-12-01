#ifndef MYCHARTS_CLASS_DIAGRAM_HPP
#define MYCHARTS_CLASS_DIAGRAM_HPP

#include <string>
#include <vector>
#include <map>
#include <chrono> // For std::chrono::system_clock::time_point

// Forward declarations for cross-namespace dependencies to avoid circular includes
// and keep the header clean.

// --- Data Namespace Forward Declarations ---
namespace Data {
    class DataUserProfile;
    class DataChartMetadata;
    class DataTransactionRecord;
    class DataChartTemplate;
    class DataDatabaseManager;
}

// --- Business Namespace Forward Declarations ---
namespace Business {
    class BusinessUserManager;
    class BusinessChartManager;
    class BusinessQuotaManager;
    class BusinessTemplateManager;
    class BusinessPaymentGatewayAdapter;
    class BusinessHighchartsService;
    class BusinessCSVValidator;
    class BusinessChartExporter;
}

// --- Presentation Namespace Forward Declarations ---
namespace Presentation {
    class PresentationWebApp;
    class PresentationAuthController;
    class PresentationDashboardController;
    class PresentationChartGeneratorController;
    class PresentationQuotaStoreController;
    class PresentationChartHistoryController;
    class PresentationAPIClient; // Represents frontend client for clarity
}


// --- Data Tier: Responsible for data storage and retrieval ---
namespace Data {

    // Represents a user's profile data as stored in the database.
    class DataUserProfile {
    public:
        std::string userId; // Unique identifier for the user
        std::string name;
        std::string profilePictureUrl;
        std::string email;
        int remainingQuota;
        std::chrono::system_clock::time_point accountCreationTimestamp;
        std::chrono::system_clock::time_point lastLoginTimestamp;

        // Methods for data manipulation (e.g., loading from/saving to DB)
        void load(const std::string& userId);
        void save();
        void updateQuota(int amount);
    };

    // Represents metadata and storage paths for a generated chart in the database.
    class DataChartMetadata {
    public:
        std::string chartId; // Unique identifier for the chart
        std::string userId;  // Foreign key to DataUserProfile
        std::string chartType; // e.g., "Basic line", "Basic column"
        std::chrono::system_clock::time_point creationDate;
        std::string highchartsJson; // The Highcharts configuration JSON used to generate the chart
        std::string pdfPath; // Path to the PDF file on the server
        std::string pngPath; // Path to the PNG file on the server
        std::string svgPath; // Path to the SVG file on the server
        std::string htmlPath; // Path to the HTML file on the server

        void load(const std::string& chartId);
        void save();
        void deleteChart();
    };

    // Represents a record of a quota purchase transaction in the database.
    class DataTransactionRecord {
    public:
        std::string transactionId; // Unique identifier for the transaction
        std::string userId;        // Foreign key to DataUserProfile
        double amount;             // Amount paid
        int quotasPurchased;       // Number of quotas purchased
        std::chrono::system_clock::time_point timestamp;
        std::string status;        // e.g., "completed", "failed", "pending"

        void save();
    };

    // Represents a predefined chart template structure (headers, sample data) in the database.
    class DataChartTemplate {
    public:
        std::string templateId; // Unique identifier for the template
        std::string chartType;  // Descriptive name, e.g., "Basic line"
        std::vector<std::string> csvHeaders; // Expected CSV column headers
        std::string sampleCsvData; // CSV string with sample data for user guidance
        std::string formattingParametersJson; // Base JSON for Highcharts options specific to this template

        void load(const std::string& chartType);
    };

    // Manages all direct database interactions for the application's data models.
    class DataDatabaseManager {
    public:
        // Provides a singleton instance for global access to the database manager.
        static DataDatabaseManager& getInstance();

        void connect();
        void disconnect();

        // User Profile Operations
        void insertUser(const DataUserProfile& userProfile);
        void updateUser(const DataUserProfile& userProfile);
        DataUserProfile findUserById(const std::string& userId);
        DataUserProfile findUserByEmail(const std::string& email);

        // Chart Metadata Operations
        void insertChart(const DataChartMetadata& chartMetadata);
        void updateChart(const DataChartMetadata& chartMetadata);
        void deleteChart(const std::string& chartId);
        std::vector<DataChartMetadata> findChartsByUserId(const std::string& userId);
        DataChartMetadata findChartById(const std::string& chartId);

        // Transaction Record Operations
        void insertTransaction(const DataTransactionRecord& transaction);

        // Chart Template Operations
        DataChartTemplate getChartTemplate(const std::string& chartType);
        std::vector<std::string> getAvailableChartTypes(); // Returns list of supported chart types

    private:
        DataDatabaseManager() = default; // Private constructor for singleton pattern
        DataDatabaseManager(const DataDatabaseManager&) = delete; // Delete copy constructor
        DataDatabaseManager& operator=(const DataDatabaseManager&) = delete; // Delete assignment operator
        // Internal attributes for database connection pool, configuration, etc.
    };

} // namespace Data


// --- Business Tier: Contains core application logic and business rules ---
namespace Business {

    // Manages user-related business logic, including authentication, profile management, and quota updates.
    class BusinessUserManager {
    public:
        explicit BusinessUserManager(Data::DataDatabaseManager& dbManager);

        // Authenticates a user using a Google ID token, creates a new profile if necessary, or updates an existing one.
        Data::DataUserProfile authenticateUser(const std::string& googleIdToken);
        Data::DataUserProfile getUserProfile(const std::string& userId);
        void updateLastLogin(const std::string& userId);
        void decrementUserQuota(const std::string& userId);
        void incrementUserQuota(const std::string& userId, int amount);

    private:
        Data::DataDatabaseManager& m_dbManager;
        // Potentially an internal Google OAuth client for token verification.
    };

    // Manages the lifecycle of charts: creation, validation, saving, retrieval, and deletion.
    class BusinessChartManager {
    public:
        explicit BusinessChartManager(Data::DataDatabaseManager& dbManager,
                                      BusinessHighchartsService& highchartsService,
                                      BusinessCSVValidator& csvValidator,
                                      BusinessChartExporter& chartExporter,
                                      BusinessUserManager& userManager);

        // Validates CSV, generates chart, saves it in all formats, and decrements user quota.
        // Returns the ID of the newly created chart.
        std::string generateAndSaveChart(const std::string& userId, const std::string& chartType, const std::string& csvData);
        // Validates CSV data against a specific chart type template.
        bool validateCSV(const std::string& chartType, const std::string& csvData, std::vector<std::string>& validationErrors);
        // Generates and returns Highcharts JSON for a preview based on CSV data.
        std::string getChartPreviewJson(const std::string& chartType, const std::string& csvData);
        // Retrieves all chart metadata for a given user.
        std::vector<Data::DataChartMetadata> getChartsForUser(const std::string& userId);
        // Deletes a specific chart for a user.
        void deleteUserChart(const std::string& userId, const std::string& chartId);
        // Retrieves a chart in a specific format (e.g., PDF, PNG) and returns its file path.
        std::string downloadChart(const std::string& chartId, const std::string& format);

    private:
        Data::DataDatabaseManager& m_dbManager;
        BusinessHighchartsService& m_highchartsService;
        BusinessCSVValidator& m_csvValidator;
        BusinessChartExporter& m_chartExporter;
        BusinessUserManager& m_userManager;
    };

    // Manages the business logic related to purchasing and managing user quotas.
    class BusinessQuotaManager {
    public:
        explicit BusinessQuotaManager(Data::DataDatabaseManager& dbManager,
                                      BusinessPaymentGatewayAdapter& paymentAdapter,
                                      BusinessUserManager& userManager);

        // Initiates a quota purchase, interacts with the payment gateway.
        // Returns true on successful initiation (not necessarily successful payment).
        bool purchaseQuotas(const std::string& userId, int quantity, double price, const std::map<std::string, std::string>& paymentDetails);
        // Processes a callback from the payment gateway to update user quotas and transaction records.
        void processPaymentCallback(const std::string& transactionId, const std::string& status);

    private:
        Data::DataDatabaseManager& m_dbManager;
        BusinessPaymentGatewayAdapter& m_paymentAdapter;
        BusinessUserManager& m_userManager;
    };

    // Provides chart templates to the application.
    class BusinessTemplateManager {
    public:
        explicit BusinessTemplateManager(Data::DataDatabaseManager& dbManager);

        // Retrieves a specific chart template, including headers and sample data.
        Data::DataChartTemplate getTemplateCSV(const std::string& chartType);
        // Returns a list of all supported chart types.
        std::vector<std::string> getAvailableChartTypes();

    private:
        Data::DataDatabaseManager& m_dbManager;
    };

    // An adapter for interacting with an external payment gateway (e.g., Stripe, PayPal).
    class BusinessPaymentGatewayAdapter {
    public:
        // Initiates a payment process, returns a transaction ID or a redirect URL.
        std::string initiatePayment(const std::string& userId, double amount, const std::string& description);
        // Verifies the status of a payment using the transaction ID.
        bool verifyPayment(const std::string& transactionId);
        // Other methods for handling webhooks, refunds, etc.
    };

    // Encapsulates the interaction with the Highcharts library for rendering charts.
    class BusinessHighchartsService {
    public:
        // Renders a Highcharts JSON configuration string into an SVG string.
        std::string renderChartJsonToSvg(const std::string& highchartsJson);
        // Converts an SVG string to a PDF file content.
        std::string convertSvgToPdf(const std::string& svgContent);
        // Converts an SVG string to a PNG image file content.
        std::string convertSvgToPng(const std::string& svgContent);
        // Converts an SVG string to an HTML file content (embedding the SVG).
        std::string convertSvgToHtml(const std::string& svgContent);
    };

    // Validates uploaded CSV files against predefined rules and chart template structures.
    class BusinessCSVValidator {
    public:
        explicit BusinessCSVValidator(Data::DataDatabaseManager& dbManager);
        // Validates the provided CSV data for a given chart type.
        // Returns true if valid, populates the 'errors' vector with specific issues if not.
        bool validate(const std::string& chartType, const std::string& csvData, std::vector<std::string>& errors);

    private:
        Data::DataDatabaseManager& m_dbManager;
    };

    // Handles the process of exporting charts into various formats and saving them to storage.
    class BusinessChartExporter {
    public:
        explicit BusinessChartExporter(BusinessHighchartsService& highchartsService);
        // Saves a chart in all supported formats (PDF, PNG, SVG, HTML) to the server.
        // Returns a map of format to file path.
        std::map<std::string, std::string> saveChartInAllFormats(const std::string& chartId, const std::string& highchartsJson);
        // Exports a specific chart to a given format and returns the file path.
        std::string exportChartToFile(const std::string& chartId, const std::string& highchartsJson, const std::string& format);

    private:
        BusinessHighchartsService& m_highchartsService;
        std::string generateFilePath(const std::string& chartId, const std::string& format);
    };

} // namespace Business


// --- Presentation Tier: Manages user interface and interaction logic ---
namespace Presentation {

    // The main entry point for the web application, handling HTTP requests and routing them to appropriate controllers.
    class PresentationWebApp {
    public:
        explicit PresentationWebApp(PresentationAuthController& authC,
                                    PresentationDashboardController& dashC,
                                    PresentationChartGeneratorController& chartGenC,
                                    PresentationQuotaStoreController& quotaStoreC,
                                    PresentationChartHistoryController& chartHistC);

        void startServer(int port);
        // Example method for handling an incoming HTTP request, dispatches to specific controllers.
        std::string handleHttpRequest(const std::string& endpoint, const std::map<std::string, std::string>& params, const std::string& body);

    private:
        PresentationAuthController& m_authController;
        PresentationDashboardController& m_dashboardController;
        PresentationChartGeneratorController& m_chartGeneratorController;
        PresentationQuotaStoreController& m_quotaStoreController;
        PresentationChartHistoryController& m_chartHistoryController;
        // Internal routing logic and HTTP server implementation details.
    };

    // Handles user authentication, specifically integrating with Google OAuth.
    class PresentationAuthController {
    public:
        explicit PresentationAuthController(Business::BusinessUserManager& userManager);

        // Handles the callback from Google OAuth after a user logs in.
        // Returns a session token or redirect URL.
        std::string handleGoogleLoginCallback(const std::string& googleAuthCode);
        // Handles user logout.
        std::string handleLogout(const std::string& sessionId);

    private:
        Business::BusinessUserManager& m_userManager;
        // An external client library or wrapper for Google OAuth API.
    };

    // Manages the display of the user dashboard, including profile information and a summary of charts.
    class PresentationDashboardController {
    public:
        explicit PresentationDashboardController(Business::BusinessUserManager& userManager,
                                                 Business::BusinessChartManager& chartManager);

        // Generates and returns the HTML content for the main dashboard page.
        std::string displayDashboardPage(const std::string& userId);
        // Generates and returns the HTML content for the user's profile page.
        std::string displayUserProfilePage(const std::string& userId);

    private:
        Business::BusinessUserManager& m_userManager;
        Business::BusinessChartManager& m_chartManager;
    };

    // Handles user interactions related to chart generation: template downloads, CSV uploads, and chart previews/confirmations.
    class PresentationChartGeneratorController {
    public:
        explicit PresentationChartGeneratorController(Business::BusinessChartManager& chartManager,
                                                      Business::BusinessTemplateManager& templateManager);

        // Handles a request to download a CSV template for a specific chart type.
        // Returns the CSV file content.
        std::string handleTemplateDownloadRequest(const std::string& chartType);
        // Handles a CSV file upload, triggers validation and chart preview generation.
        // Returns chart preview JSON or validation errors.
        std::string handleCSVUploadRequest(const std::string& userId, const std::string& chartType, const std::string& csvFileContent);
        // Handles the user's confirmation to save a generated chart.
        // Returns success/failure message.
        std::string handleChartConfirmationRequest(const std::string& userId, const std::string& chartType, const std::string& csvFileContent);

    private:
        Business::BusinessChartManager& m_chartManager;
        Business::BusinessTemplateManager& m_templateManager;
    };

    // Manages the user interface and logic for purchasing additional chart quotas.
    class PresentationQuotaStoreController {
    public:
        explicit PresentationQuotaStoreController(Business::BusinessQuotaManager& quotaManager);

        // Generates and returns the HTML content for the quota packages page.
        std::string displayQuotaPackagesPage(const std::string& userId);
        // Handles a user's request to purchase a quota package, initiates payment.
        // Returns a redirect URL for the payment gateway.
        std::string handlePurchaseQuotaRequest(const std::string& userId, const std::string& packageId);
        // Handles the callback from the payment gateway after a transaction.
        std::string handlePaymentCallback(const std::string& transactionId, const std::map<std::string, std::string>& paymentGatewayResponse);

    private:
        Business::BusinessQuotaManager& m_quotaManager;
    };

    // Manages the display of a user's chart history and handles requests to download or delete charts.
    class PresentationChartHistoryController {
    public:
        explicit PresentationChartHistoryController(Business::BusinessChartManager& chartManager);

        // Generates and returns the HTML content for the chart history page.
        std::string displayChartHistoryPage(const std::string& userId);
        // Handles a request to download a specific chart in a chosen format.
        // Returns the file content.
        std::string handleChartDownloadRequest(const std::string& userId, const std::string& chartId, const std::string& format);
        // Handles a request to delete a specific chart from the user's history.
        std::string handleChartDeleteRequest(const std::string& userId, const std::string& chartId);

    private:
        Business::BusinessChartManager& m_chartManager;
    };

    // Represents the frontend client's interaction with the backend APIs.
    // (This class would typically reside in a separate frontend codebase, but is included here
    // for a complete architectural representation of the client-server interaction.)
    class PresentationAPIClient {
    public:
        void loginWithGoogle(const std::string& googleToken);
        std::string getAvailableTemplates();
        std::string downloadTemplate(const std::string& chartType);
        std::string uploadCSVAndGetPreview(const std::string& chartType, const std::string& csvData);
        void confirmChartCreation(const std::string& chartType, const std::string& csvData);
        std::string getChartHistory();
        std::string downloadChart(const std::string& chartId, const std::string& format);
        void deleteChart(const std::string& chartId);
        std::string getProfileInfo();
        std::string getQuotaPackages();
        void purchaseQuota(const std::string& packageId);
    };

} // namespace Presentation

#endif // MYCHARTS_CLASS_DIAGRAM_HPP