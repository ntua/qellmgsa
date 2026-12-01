#ifndef CHART_GENERATOR_CLASSES_HPP
#define CHART_GENERATOR_CLASSES_HPP

#include <string>
#include <vector>
#include <map>
#include <chrono> // For timestamps

// Forward declarations for cross-namespace dependencies
// Data namespace classes
namespace Data {
    class DataGoogleAuthService;
    class DataTemplateRepository;
    class DataHighchartsApiService;
    class DataChartFileRepository;
    class DataChartMetadataRepository;
    class DataUserProfileRepository;
    class DataUserQuotaRepository;
    class DataPaymentGatewayService;
}

// Business namespace classes
namespace Business {
    class BusinessAuthManager;
    class BusinessTemplateManager;
    class BusinessCsvValidator;
    class BusinessChartGenerator;
    class BusinessChartStorageManager;
    class BusinessChartHistoryManager;
    class BusinessQuotaManager;
    class BusinessPaymentProcessor;
    class BusinessUserProfileManager;
}

// Presentation namespace classes
namespace Presentation {
    class PresentationAuthUI;
    class PresentationTemplateDownloadUI;
    class PresentationFileUploadUI;
    class PresentationDashboardUI;
    class PresentationChartManagementUI;
    class PresentationQuotaPurchaseUI;
    class PresentationProfileDisplayUI;
    class PresentationMainApp;
}

// --- Common Data Structures ---
// These structs represent data entities passed between tiers.
// They are defined outside specific namespaces for broader utility,
// but their usage is strictly within the class definitions.
struct UserProfileData {
    std::string userId;
    std::string name;
    std::string profilePictureUrl;
    std::string email;
    int remainingQuota;
    std::chrono::system_clock::time_point accountCreationTimestamp;
    std::chrono::system_clock::time_point lastLoginTimestamp;
};

struct ChartMetadata {
    std::string chartId;
    std::string userId;
    std::string chartType; // e.g., "Basic line", "Line with annotations", "Basic column"
    std::chrono::system_clock::time_point generationDate;
    std::vector<std::string> availableFormats; // e.g., "PDF", "PNG", "SVG", "HTML"
    std::string previewImageUrl; // URL or base64 for a small preview
};

struct CsvValidationResult {
    bool isValid;
    std::vector<std::string> errors;
};

struct PaymentDetails {
    std::string transactionId;
    double amount;
    std::string currency;
    std::string paymentMethodToken; // e.g., stripe token
};

// --- Namespace Data ---
// This tier is responsible for data storage and retrieval.
namespace Data {

class DataGoogleAuthService {
public:
    // Attributes: Configuration for Google API access
    std::string googleApiKey;
    std::string googleClientSecret;

    // Methods: Interact with Google's authentication API
    std::string authenticate(const std::string& authCode); // Returns access token
    UserProfileData getUserInfo(const std::string& accessToken);
};

class DataTemplateRepository {
public:
    // Attributes: Path or connection to template storage
    std::string templateStoragePath;

    // Methods: Retrieve CSV template definitions
    std::string getTemplate(const std::string& chartType); // Returns CSV template content
};

class DataHighchartsApiService {
public:
    // Attributes: Highcharts API endpoint and key
    std::string highchartsApiEndpoint;
    std::string highchartsApiKey;

    // Methods: Communicate with the Highcharts generation service
    std::map<std::string, std::string> generateChart(const std::string& chartConfigJson, const std::vector<std::string>& formats); // Returns map of format to file data/URL
};

class DataChartFileRepository {
public:
    // Attributes: Path or connection to chart file storage (e.g., file system, cloud storage)
    std::string chartFileStoragePath;

    // Methods: Manage storage of generated chart files
    void saveChart(const std::string& chartId, const std::string& format, const std::string& fileData);
    std::string getChart(const std::string& chartId, const std::string& format);
    void deleteChart(const std::string& chartId, const std::string& format);
    void deleteAllChartFormats(const std::string& chartId); // Deletes all formats for a given chartId
};

class DataChartMetadataRepository {
public:
    // Attributes: Database connection string for metadata storage
    std::string dbConnectionString;

    // Methods: Store and retrieve metadata about generated charts
    void saveChartMetadata(const ChartMetadata& metadata);
    std::vector<ChartMetadata> getChartsByUser(const std::string& userId);
    ChartMetadata getChartMetadata(const std::string& chartId);
    void deleteChartMetadata(const std::string& chartId);
};

class DataUserProfileRepository {
public:
    // Attributes: Database connection string for user profiles
    std::string dbConnectionString;

    // Methods: Persist and retrieve user profile data
    void saveProfile(const UserProfileData& profile);
    UserProfileData getProfile(const std::string& userId);
    void updateProfile(const UserProfileData& profile);
};

class DataUserQuotaRepository {
public:
    // Attributes: Database connection string for user quotas
    std::string dbConnectionString;

    // Methods: Manage user quota information
    int getQuota(const std::string& userId);
    void updateQuota(const std::string& userId, int amountChange); // amountChange can be positive or negative
};

class DataPaymentGatewayService {
public:
    // Attributes: Payment Gateway API endpoint and key
    std::string gatewayApiEndpoint;
    std::string gatewayApiKey;

    // Methods: Interact with an external payment gateway
    PaymentDetails processPayment(const std::string& userId, double amount, const std::string& paymentToken);
    std::string generatePaymentToken(const std::map<std::string, std::string>& cardDetails); // For UI integration
};

} // namespace Data

// --- Namespace Business ---
// This tier contains the core application logic, orchestrating data access and enforcing rules.
namespace Business {

class BusinessAuthManager {
public:
    // Associations: Dependencies on Data tier services
    Data::DataGoogleAuthService* googleAuthService;
    Data::DataUserProfileRepository* userProfileRepository;
    Data::DataUserQuotaRepository* userQuotaRepository;

    // Methods: Handle user authentication and registration
    std::string login(const std::string& authCode); // Returns userId or session token
    void logout(const std::string& userId);
    UserProfileData registerUser(const std::string& googleAccessToken); // Creates new profile after Google auth
};

class BusinessTemplateManager {
public:
    // Associations: Dependency on Data tier repository
    Data::DataTemplateRepository* templateRepository;

    // Methods: Provide chart templates
    std::string getChartTemplate(const std::string& chartType); // Returns template content
};

class BusinessCsvValidator {
public:
    // Attributes: Configuration for validation rules
    std::map<std::string, std::string> validationRules; // ChartType -> JSON schema/rules

    // Methods: Validate uploaded CSV data
    CsvValidationResult validate(const std::string& csvData, const std::string& chartType);
};

class BusinessChartGenerator {
public:
    // Associations: Dependencies on other Business and Data tier components
    BusinessCsvValidator* csvValidator;
    Data::DataHighchartsApiService* highchartsApiService;
    BusinessQuotaManager* quotaManager;
    BusinessChartStorageManager* chartStorageManager;

    // Methods: Orchestrate chart generation
    std::string createChart(const std::string& userId, const std::string& chartType, const std::string& csvData); // Returns chartId
};

class BusinessChartStorageManager {
public:
    // Associations: Dependencies on Data tier repositories
    Data::DataChartFileRepository* chartFileRepository;
    Data::DataChartMetadataRepository* chartMetadataRepository;

    // Methods: Manage saving and retrieving chart files and their metadata
    void saveGeneratedChart(const std::string& chartId, const std::string& userId, const std::string& chartType,
                            const std::map<std::string, std::string>& chartFiles, const std::string& previewImageUrl);
    std::string retrieveChartFile(const std::string& chartId, const std::string& format);
};

class BusinessChartHistoryManager {
public:
    // Associations: Dependencies on Data tier repositories
    Data::DataChartMetadataRepository* chartMetadataRepository;
    Data::DataChartFileRepository* chartFileRepository;

    // Methods: Manage user's chart history
    std::vector<ChartMetadata> getUserChartHistory(const std::string& userId);
    void deleteUserChart(const std::string& userId, const std::string& chartId);
};

class BusinessQuotaManager {
public:
    // Associations: Dependency on Data tier repository
    Data::DataUserQuotaRepository* userQuotaRepository;

    // Methods: Manage user quotas
    bool checkQuota(const std::string& userId, int requiredAmount = 1);
    void decrementQuota(const std::string& userId, int amount = 1);
    void addQuota(const std::string& userId, int amount);
};

class BusinessPaymentProcessor {
public:
    // Associations: Dependencies on Data tier service and Business tier manager
    Data::DataPaymentGatewayService* paymentGatewayService;
    BusinessQuotaManager* quotaManager;

    // Methods: Handle quota purchases and payment processing
    PaymentDetails purchaseQuota(const std::string& userId, int quotaAmount, double price, const std::string& paymentToken);
};

class BusinessUserProfileManager {
public:
    // Associations: Dependencies on Data tier repository and Business tier manager
    Data::DataUserProfileRepository* userProfileRepository;
    BusinessQuotaManager* quotaManager;

    // Methods: Manage user profile data
    UserProfileData getUserProfile(const std::string& userId);
    void updateUserProfile(const std::string& userId, const UserProfileData& profileData);
};

} // namespace Business

// --- Namespace Presentation ---
// This tier handles user interaction, displaying the UI, and receiving user input.
namespace Presentation {

class PresentationAuthUI {
public:
    // Associations: Dependency on Business tier manager
    Business::BusinessAuthManager* authManager;

    // Methods: Display authentication-related UI
    void displayLoginScreen();
    void handleGoogleAuthCallback(const std::string& authCode);
    void displayLogoutConfirmation();
};

class PresentationTemplateDownloadUI {
public:
    // Associations: Dependency on Business tier manager
    Business::BusinessTemplateManager* templateManager;

    // Methods: Display and handle template download options
    void displayTemplateOptions();
    void downloadTemplate(const std::string& chartType);
};

class PresentationFileUploadUI {
public:
    // Associations: Dependency on Business tier generator
    Business::BusinessChartGenerator* chartGenerator;

    // Attributes: Current user context
    std::string currentUserId;

    // Methods: Display and handle CSV file uploads
    void displayUploadForm();
    void uploadCsvFile(const std::string& filename, const std::string& fileContent, const std::string& chartType);
    void displayValidationHints(const CsvValidationResult& result);
};

class PresentationDashboardUI {
public:
    // Associations: Dependency on Business tier manager
    Business::BusinessChartHistoryManager* chartHistoryManager;

    // Attributes: Current user context
    std::string currentUserId;

    // Methods: Display user's chart history and previews
    void displayDashboard();
    void displayChartPreview(const std::string& chartId, const std::string& previewUrl);
};

class PresentationChartManagementUI {
public:
    // Associations: Dependencies on Business tier managers
    Business::BusinessChartStorageManager* chartStorageManager;
    Business::BusinessChartHistoryManager* chartHistoryManager;

    // Attributes: Current user context
    std::string currentUserId;

    // Methods: Provide options to download or delete charts
    void displayChartOptions(const std::string& chartId);
    void requestChartDownload(const std::string& chartId, const std::string& format);
    void requestChartDeletion(const std::string& chartId);
};

class PresentationQuotaPurchaseUI {
public:
    // Associations: Dependency on Business tier processor
    Business::BusinessPaymentProcessor* paymentProcessor;

    // Attributes: Current user context
    std::string currentUserId;

    // Methods: Display and handle quota purchase options
    void displayQuotaPurchaseOptions();
    void initiateQuotaPurchase(int quotaAmount, double price, const std::string& paymentToken);
};

class PresentationProfileDisplayUI {
public:
    // Associations: Dependency on Business tier manager
    Business::BusinessUserProfileManager* userProfileManager;

    // Attributes: Current user context
    std::string currentUserId;

    // Methods: Display and allow updates to user profile information
    void displayUserProfile();
    void updateProfileInfo(const UserProfileData& updatedData);
};

class PresentationMainApp {
public:
    // Associations: Aggregates all other Presentation tier UI components
    PresentationAuthUI authUI;
    PresentationTemplateDownloadUI templateDownloadUI;
    PresentationFileUploadUI fileUploadUI;
    PresentationDashboardUI dashboardUI;
    PresentationChartManagementUI chartManagementUI;
    PresentationQuotaPurchaseUI quotaPurchaseUI;
    PresentationProfileDisplayUI profileDisplayUI;

    // Methods: Entry point and overall orchestration of the UI
    void run();
    void initialize(); // Method to set up dependencies for all UI components
};

} // namespace Presentation

#endif // CHART_GENERATOR_CLASSES_HPP