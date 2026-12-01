#ifndef MYCHARTS_CLASS_DIAGRAM_HPP
#define MYCHARTS_CLASS_DIAGRAM_HPP

#include <string>
#include <vector>
#include <chrono>
#include <map>

// Forward declarations for cross-namespace dependencies
// Presentation to Business
namespace Business {
    class BusinessUserManagementService;
    class BusinessChartGenerationService;
    class BusinessChartHistoryService;
    class BusinessQuotaPurchaseService;
    class BusinessTemplateProviderService;
}

// Business to Data
namespace Data {
    class DataUserProfileModel;
    class DataChartMetadataModel;
    class DataTransactionRecordModel;
    class DataChartTemplateModel;
    class DataGoogleAuthGateway;
    class DataPaymentGatewayConnector;
    class DataPersistenceManager;
}

// --- Data Tier ---
namespace Data {

// Represents a user's profile data stored in the database.
class DataUserProfileModel {
public:
    std::string userId; // Unique identifier, e.g., Google ID or internal system ID
    std::string name;
    std::string profilePictureUrl;
    std::string email;
    int remainingQuota;
    std::chrono::system_clock::time_point accountCreationTimestamp;
    std::chrono::system_clock::time_point lastLoginTimestamp;

    DataUserProfileModel(const std::string& userId, const std::string& name, const std::string& email);
    DataUserProfileModel(); // Default constructor for loading from DB

    void updateQuota(int delta);
};

// Represents metadata for a generated chart stored in the database.
class DataChartMetadataModel {
public:
    std::string chartId;
    std::string userId; // Foreign key linking to DataUserProfileModel
    std::string chartType;
    std::chrono::system_clock::time_point creationDate;
    std::string highchartsJsonConfig; // The full Highcharts JSON configuration string
    std::vector<std::string> availableFormats; // e.g., "PDF", "PNG", "SVG", "HTML"

    DataChartMetadataModel(const std::string& chartId, const std::string& userId, const std::string& chartType, const std::string& highchartsJson);
    DataChartMetadataModel(); // Default constructor for loading from DB
};

// Represents a record of a quota purchase transaction.
class DataTransactionRecordModel {
public:
    std::string transactionId;
    std::string userId; // Foreign key linking to DataUserProfileModel
    int purchasedQuotas;
    double amountPaid;
    std::chrono::system_clock::time_point transactionDate;
    std::string paymentStatus; // e.g., "Completed", "Failed", "Pending"

    DataTransactionRecordModel(const std::string& transactionId, const std::string& userId, int quotas, double amount, const std::string& status);
    DataTransactionRecordModel(); // Default constructor for loading from DB
};

// Stores definitions for chart templates (headers, sample data, formatting).
class DataChartTemplateModel {
public:
    std::string templateId;
    std::string chartType; // e.g., "Basic line", "Line with annotations", "Basic column"
    std::vector<std::string> requiredHeaders; // List of expected column headers
    std::string sampleCsvData; // CSV string with sample data for template download
    std::map<std::string, std::string> formattingParameters; // Highcharts specific formatting

    DataChartTemplateModel(const std::string& templateId, const std::string& chartType);
    DataChartTemplateModel(); // Default constructor for loading from DB
};

// Adapts interaction with Google OAuth API for user authentication data retrieval.
class DataGoogleAuthGateway {
public:
    // Retrieves user info from Google using an authentication token.
    // Returns a map with "email", "name", "profilePictureUrl", "googleId"
    std::map<std::string, std::string> getUserInfo(const std::string& googleAuthToken);
};

// Adapts interaction with an external payment gateway (e.g., Stripe, PayPal).
class DataPaymentGatewayConnector {
public:
    // Initiates a payment process. Returns a transaction ID or status.
    std::string processPayment(const std::string& userId, double amount, const std::string& paymentToken);
    // Verifies the status of a payment by transaction ID.
    std::string verifyPaymentStatus(const std::string& transactionId);
};

// Manages persistence operations for Data Models (e.g., database interactions).
class DataPersistenceManager {
public:
    // User Profile operations
    bool saveUserProfile(const DataUserProfileModel& user);
    DataUserProfileModel loadUserProfileByEmail(const std::string& email);
    DataUserProfileModel loadUserProfileById(const std::string& userId);
    bool updateUserProfile(const DataUserProfileModel& user);

    // Chart Metadata operations
    bool saveChartMetadata(const DataChartMetadataModel& chart);
    DataChartMetadataModel loadChartMetadata(const std::string& chartId);
    std::vector<DataChartMetadataModel> loadAllChartMetadataForUser(const std::string& userId);
    bool deleteChartMetadata(const std::string& chartId);

    // Transaction Record operations
    bool saveTransactionRecord(const DataTransactionRecordModel& transaction);
    DataTransactionRecordModel loadTransactionRecord(const std::string& transactionId);

    // Chart Template operations
    DataChartTemplateModel loadChartTemplate(const std::string& chartType);
    std::vector<DataChartTemplateModel> loadAllChartTemplates();
};

} // namespace Data

// --- Business Tier ---
namespace Business {

// Forward declarations for internal Business dependencies
class BusinessHighchartsIntegration;
class BusinessEmailSender;

// Handles user authentication, profile management, and quota updates.
class BusinessUserManagementService {
public:
    BusinessUserManagementService(Data::DataGoogleAuthGateway& authGateway, Data::DataPersistenceManager& persistenceManager);

    // Authenticates user via Google token, creates/updates profile, returns user profile.
    Data::DataUserProfileModel authenticateAndGetUserProfile(const std::string& googleAuthToken);
    // Retrieves a user's profile by ID.
    Data::DataUserProfileModel getUserProfile(const std::string& userId);
    // Updates a user's quota (e.g., after chart creation or purchase).
    bool updateRemainingQuota(const std::string& userId, int quotaChange);

private:
    Data::DataGoogleAuthGateway& m_authGateway;
    Data::DataPersistenceManager& m_persistenceManager;
};

// Handles CSV validation, chart generation using Highcharts, and saving charts.
class BusinessChartGenerationService {
public:
    BusinessChartGenerationService(Data::DataPersistenceManager& persistenceManager, Business::BusinessHighchartsIntegration& highchartsIntegration);

    // Validates a CSV file against a specific chart template structure.
    bool validateCsvData(const std::string& chartType, const std::string& csvData, std::string& validationError);
    // Generates a Highcharts JSON configuration string from CSV data.
    std::string generateHighchartsJson(const std::string& chartType, const std::string& csvData);
    // Saves the generated chart metadata to the persistence layer.
    Data::DataChartMetadataModel saveGeneratedChart(const std::string& userId, const std::string& chartType, const std::string& highchartsJson);

private:
    Data::DataPersistenceManager& m_persistenceManager;
    Business::BusinessHighchartsIntegration& m_highchartsIntegration;
};

// Manages retrieving, downloading, and deleting user-generated charts.
class BusinessChartHistoryService {
public:
    BusinessChartHistoryService(Data::DataPersistenceManager& persistenceManager, Business::BusinessHighchartsIntegration& highchartsIntegration);

    // Retrieves a list of charts for a given user.
    std::vector<Data::DataChartMetadataModel> getUserChartsHistory(const std::string& userId);
    // Provides a preview (e.g., image URL or embedded HTML) for a chart.
    std::string getChartPreview(const std::string& chartId);
    // Downloads a chart in a specified format. Returns binary data.
    std::vector<unsigned char> downloadChart(const std::string& chartId, const std::string& format);
    // Deletes a chart from the user's history.
    bool deleteChart(const std::string& chartId);

private:
    Data::DataPersistenceManager& m_persistenceManager;
    Business::BusinessHighchartsIntegration& m_highchartsIntegration;
};

// Handles the logic for purchasing additional quotas.
class BusinessQuotaPurchaseService {
public:
    BusinessQuotaPurchaseService(Data::DataPaymentGatewayConnector& paymentGateway, Data::DataPersistenceManager& persistenceManager, Business::BusinessEmailSender& emailSender);

    // Processes a quota purchase transaction.
    bool purchaseQuotas(const std::string& userId, int numQuotas, double amount, const std::string& paymentToken);

private:
    Data::DataPaymentGatewayConnector& m_paymentGateway;
    Data::DataPersistenceManager& m_persistenceManager;
    Business::BusinessEmailSender& m_emailSender;
};

// Provides access to chart templates.
class BusinessTemplateProviderService {
public:
    BusinessTemplateProviderService(Data::DataPersistenceManager& persistenceManager);

    // Retrieves a CSV template for a specific chart type.
    Data::DataChartTemplateModel getChartTemplate(const std::string& chartType);
    // Retrieves a list of all supported chart types.
    std::vector<std::string> getSupportedChartTypes();

private:
    Data::DataPersistenceManager& m_persistenceManager;
};

// Encapsulates interaction with the Highcharts rendering library.
class BusinessHighchartsIntegration {
public:
    // Renders a Highcharts JSON configuration into a specified format (e.g., PDF, PNG, SVG, HTML).
    // Returns the binary data of the rendered chart.
    std::vector<unsigned char> renderChart(const std::string& highchartsJson, const std::string& format);
};

// Handles sending emails (e.g., payment confirmations, receipts).
class BusinessEmailSender {
public:
    // Sends an email to the specified recipient with a subject and body.
    bool sendEmail(const std::string& recipientEmail, const std::string& subject, const std::string& body);
};

} // namespace Business

// --- Presentation Tier ---
namespace Presentation {

// Handles user authentication requests and displays login status.
class PresentationAuthenticationController {
public:
    PresentationAuthenticationController(Business::BusinessUserManagementService& userManager);

    // Handles a login request from the UI, typically with a Google auth token.
    void handleLoginRequest(const std::string& googleAuthToken);
    // Displays an error message to the user.
    void displayLoginError(const std::string& message);
    // Displays successful login info (e.g., redirects to dashboard).
    void displayLoginSuccess(const std::string& userName);

private:
    Business::BusinessUserManagementService& m_userManager;
};

// Manages the display of the user dashboard, profile, and chart history.
class PresentationDashboardController {
public:
    PresentationDashboardController(Business::BusinessUserManagementService& userManager, Business::BusinessChartHistoryService& chartHistoryService);

    // Requests and displays the user's profile information.
    void displayUserProfile(const std::string& userId);
    // Requests and displays the user's chart history.
    void displayChartHistory(const std::string& userId);
    // Handles a request to delete a specific chart.
    void handleDeleteChart(const std::string& chartId);
    // Handles a request to download a specific chart in a given format.
    void handleDownloadChart(const std::string& chartId, const std::string& format);

private:
    Business::BusinessUserManagementService& m_userManager;
    Business::BusinessChartHistoryService& m_chartHistoryService;
};

// Manages the chart creation workflow: template download, CSV upload, chart preview, and generation.
class PresentationChartCreationController {
public:
    PresentationChartCreationController(Business::BusinessChartGenerationService& chartGenerationService, Business::BusinessTemplateProviderService& templateProviderService, Business::BusinessUserManagementService& userManager);

    // Handles a request to download a CSV template for a specific chart type.
    void handleTemplateDownloadRequest(const std::string& chartType);
    // Handles a CSV file upload, triggers validation and chart generation.
    void handleCsvUploadRequest(const std::string& userId, const std::string& chartType, const std::string& csvData);
    // Displays a chart preview to the user.
    void displayChartPreview(const std::string& highchartsJson);
    // Displays validation errors for the uploaded CSV.
    void displayValidationError(const std::string& errorMessage);
    // Displays a message about quota exhaustion.
    void displayQuotaExhaustedMessage();

private:
    Business::BusinessChartGenerationService& m_chartGenerationService;
    Business::BusinessTemplateProviderService& m_templateProviderService;
    Business::BusinessUserManagementService& m_userManager; // To decrement quota
};

// Manages the display of quota packages and handling of purchase requests.
class PresentationQuotaStoreController {
public:
    PresentationQuotaStoreController(Business::BusinessQuotaPurchaseService& quotaPurchaseService, Business::BusinessUserManagementService& userManager);

    // Displays available quota packages to the user.
    void displayQuotaPackages();
    // Handles a request to purchase quotas.
    void handlePurchaseRequest(const std::string& userId, int numQuotas, double amount, const std::string& paymentToken);
    // Displays the result of a payment transaction.
    void displayPaymentStatus(bool success, const std::string& message);

private:
    Business::BusinessQuotaPurchaseService& m_quotaPurchaseService;
    Business::BusinessUserManagementService& m_userManager; // To update local quota display after purchase
};

// Abstract representation of a UI component for rendering messages or data.
// In a real application, this would be handled by a UI framework (e.g., React components).
class PresentationUserInterfaceRenderer {
public:
    void renderMessage(const std::string& message, bool isError = false);
    void renderChart(const std::string& chartJson);
    void renderUserProfile(const Data::DataUserProfileModel& userProfile);
    void renderChartList(const std::vector<Data::DataChartMetadataModel>& charts);
    void renderCsvContent(const std::string& csvContent, const std::string& filename);
};

} // namespace Presentation

#endif // MYCHARTS_CLASS_DIAGRAM_HPP