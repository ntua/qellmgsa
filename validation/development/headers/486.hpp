#include <string>
#include <vector>
#include <map>
#include <chrono> // For std::chrono::system_clock::time_point

// Forward declarations for cross-namespace dependencies
// Data tier classes are needed by Business tier
namespace Data {
    class DataUserProfileStorage;
    class DataChartMetadataStorage;
    class DataChartStorage;
    class DataTemplateStorage;
    class DataPaymentTransactionStorage;
    class DataQuotaLedger;
}

// Business tier classes and structs/enums are needed by Presentation tier
namespace Business {
    // Forward declarations for Business structs/enums used by Business classes
    struct BusinessUserProfile;
    enum class BusinessChartType;
    enum class BusinessChartFormat;
    struct BusinessChartMetadata;
    struct BusinessPaymentTransaction;
    struct BusinessQuotaChangeEntry;

    class BusinessAuthService;
    class BusinessUserManager;
    class BusinessFileValidator;
    class BusinessHighchartsAdapter;
    class BusinessChartGenerator;
    class BusinessQuotaManager;
    class BusinessPaymentProcessor;
    class BusinessTemplateProvider;
}

// Presentation tier classes are the top layer and typically don't have other tiers depending on them.
namespace Presentation {
    class PresentationAuthView;
    class PresentationDashboardView;
    class PresentationChartUploadView;
    class PresentationProfileView;
    class PresentationQuotaPurchaseView;
    class PresentationNotificationService;
    class PresentationApplicationController;
}

// --- Namespace Data ---
// The Data tier is responsible for persistent storage and retrieval of data.
namespace Data {

    class DataUserProfileStorage {
    public:
        // Attributes
        std::string m_dbConnectionString;

        // Methods
        void saveUser(const Business::BusinessUserProfile& userProfile);
        Business::BusinessUserProfile getUser(const std::string& email);
        void updateUserQuota(const std::string& email, int quotaChange);
        bool deleteUser(const std::string& email);
    };

    class DataChartMetadataStorage {
    public:
        // Attributes
        std::string m_dbConnectionString;

        // Methods
        void saveChartMetadata(const Business::BusinessChartMetadata& metadata);
        std::vector<Business::BusinessChartMetadata> getChartsByUserId(const std::string& userId);
        Business::BusinessChartMetadata getChartMetadata(const std::string& chartId);
        bool deleteChartMetadata(const std::string& chartId);
    };

    class DataChartStorage {
    public:
        // Attributes
        std::string m_storageBasePath;

        // Methods
        std::string saveChartFile(const std::string& chartId, Business::BusinessChartFormat format, const std::vector<char>& fileData);
        std::vector<char> getChartFile(const std::string& filePath);
        bool deleteChartFiles(const std::string& chartId);
    };

    class DataTemplateStorage {
    public:
        // Attributes
        std::string m_templateBasePath;

        // Methods
        std::string getTemplateContent(Business::BusinessChartType chartType);
    };

    class DataPaymentTransactionStorage {
    public:
        // Attributes
        std::string m_dbConnectionString;

        // Methods
        void saveTransaction(const Business::BusinessPaymentTransaction& transaction);
        Business::BusinessPaymentTransaction getTransaction(const std::string& transactionId);
    };

    class DataQuotaLedger {
    public:
        // Attributes
        std::string m_dbConnectionString;

        // Methods
        void recordQuotaChange(const Business::BusinessQuotaChangeEntry& entry);
        std::vector<Business::BusinessQuotaChangeEntry> getQuotaHistory(const std::string& userId);
    };

} // namespace Data

// --- Namespace Business ---
// The Business tier contains the core application logic, business rules,
// and orchestrates interactions between the Presentation and Data tiers.
namespace Business {

    // Helper structs and enums representing core business entities and types.
    struct BusinessUserProfile {
        std::string name;
        std::string profilePictureUrl;
        std::string email;
        int remainingQuota;
        std::chrono::system_clock::time_point accountCreationTimestamp;
        std::chrono::system_clock::time_point lastLoginTimestamp;
    };

    enum class BusinessChartType {
        BasicLine,
        LineWithAnnotations,
        BasicColumn
    };

    enum class BusinessChartFormat {
        PDF,
        PNG,
        SVG,
        HTML
    };

    struct BusinessChartMetadata {
        std::string chartId;
        std::string userId;
        BusinessChartType chartType;
        std::chrono::system_clock::time_point creationTimestamp;
        std::map<BusinessChartFormat, std::string> filePaths; // Map format to file path
        std::string previewImageUrl; // Path to a small preview image
    };

    struct BusinessPaymentTransaction {
        std::string transactionId;
        std::string userId;
        double amount;
        int quotaPurchased;
        std::chrono::system_clock::time_point timestamp;
        std::string status; // e.g., "completed", "pending", "failed"
    };

    struct BusinessQuotaChangeEntry {
        std::string entryId;
        std::string userId;
        int changeAmount; // Positive for add, negative for deduct
        std::string changeType; // e.g., "purchase", "chart_creation", "admin_adjustment"
        std::chrono::system_clock::time_point timestamp;
    };

    class BusinessAuthService {
    public:
        // Constructor takes dependencies
        BusinessAuthService(Data::DataUserProfileStorage* userStorage);

        // Methods
        BusinessUserProfile authenticateWithGoogle(const std::string& googleToken);
        BusinessUserProfile registerUser(const std::string& googleEmail, const std::string& name, const std::string& profilePicUrl);

    private:
        Data::DataUserProfileStorage* m_userStorage;
    };

    class BusinessUserManager {
    public:
        // Constructor takes dependencies
        BusinessUserManager(Data::DataUserProfileStorage* userStorage, Data::DataQuotaLedger* quotaLedger);

        // Methods
        BusinessUserProfile getUserProfile(const std::string& userId);
        void updateUserProfile(const BusinessUserProfile& profile);
        bool deductQuota(const std::string& userId, int amount);
        void addQuota(const std::string& userId, int amount, const std::string& reason);
        bool hasEnoughQuota(const std::string& userId, int required);

    private:
        Data::DataUserProfileStorage* m_userStorage;
        Data::DataQuotaLedger* m_quotaLedger;
    };

    class BusinessFileValidator {
    public:
        // Constructor takes dependencies
        BusinessFileValidator(Data::DataTemplateStorage* templateStorage);

        // Methods
        bool validateCsv(BusinessChartType chartType, const std::string& csvData);

    private:
        Data::DataTemplateStorage* m_templateStorage;
    };

    class BusinessHighchartsAdapter {
    public:
        // Methods
        std::vector<char> generateChartImage(BusinessChartType chartType, const std::string& csvData, BusinessChartFormat outputFormat);
        std::vector<char> generateChartPreview(BusinessChartType chartType, const std::string& csvData); // For smaller preview images
    };

    class BusinessChartGenerator {
    public:
        // Constructor takes dependencies
        BusinessChartGenerator(BusinessFileValidator* fileValidator,
                               BusinessHighchartsAdapter* highchartsAdapter,
                               Data::DataChartStorage* chartStorage,
                               Data::DataChartMetadataStorage* chartMetadataStorage,
                               BusinessUserManager* userManager);

        // Methods
        BusinessChartMetadata createChart(const std::string& userId, BusinessChartType chartType, const std::string& csvData);
        std::vector<char> getChartFileContent(const std::string& chartId, BusinessChartFormat format);
        std::vector<char> getChartPreviewImage(const std::string& chartId);
        std::vector<BusinessChartMetadata> getUserChartHistory(const std::string& userId);
        bool deleteChart(const std::string& userId, const std::string& chartId);

    private:
        BusinessFileValidator* m_fileValidator;
        BusinessHighchartsAdapter* m_highchartsAdapter;
        Data::DataChartStorage* m_chartStorage;
        Data::DataChartMetadataStorage* m_chartMetadataStorage;
        BusinessUserManager* m_userManager;
    };

    class BusinessQuotaManager {
    public:
        // Constructor takes dependencies
        BusinessQuotaManager(BusinessUserManager* userManager,
                             BusinessPaymentProcessor* paymentProcessor,
                             Data::DataPaymentTransactionStorage* transactionStorage);

        // Methods
        bool purchaseQuota(const std::string& userId, int amount, const std::string& paymentToken);

    private:
        BusinessUserManager* m_userManager;
        BusinessPaymentProcessor* m_paymentProcessor;
        Data::DataPaymentTransactionStorage* m_transactionStorage;
    };

    class BusinessPaymentProcessor {
    public:
        // Constructor takes dependencies
        BusinessPaymentProcessor(Data::DataPaymentTransactionStorage* transactionStorage);

        // Methods
        std::string processPayment(const std::string& userId, double amount, const std::string& paymentToken); // Returns transaction ID or status

    private:
        Data::DataPaymentTransactionStorage* m_transactionStorage;
    };

    class BusinessTemplateProvider {
    public:
        // Constructor takes dependencies
        BusinessTemplateProvider(Data::DataTemplateStorage* templateStorage);

        // Methods
        std::string getChartTemplate(BusinessChartType chartType);

    private:
        Data::DataTemplateStorage* m_templateStorage;
    };

} // namespace Business

// --- Namespace Presentation ---
// The Presentation tier is responsible for user interface, displaying information,
// and handling user input. It interacts with the Business tier.
namespace Presentation {

    class PresentationNotificationService {
    public:
        // Methods
        void showSuccess(const std::string& message);
        void showError(const std::string& message);
        void showWarning(const std::string& message);
        void showTooltip(const std::string& message);
    };

    class PresentationAuthView {
    public:
        // Constructor takes dependencies
        PresentationAuthView(Business::BusinessAuthService* authService, PresentationNotificationService* notificationService);

        // Methods
        void displayLoginScreen();
        void handleGoogleLoginCallback(const std::string& googleToken);

    private:
        Business::BusinessAuthService* m_authService;
        PresentationNotificationService* m_notificationService;
    };

    class PresentationDashboardView {
    public:
        // Constructor takes dependencies
        PresentationDashboardView(Business::BusinessChartGenerator* chartGenerator,
                                  Business::BusinessUserManager* userManager,
                                  PresentationNotificationService* notificationService);

        // Methods
        void displayDashboard(const std::string& userId);
        void handleChartDownloadRequest(const std::string& chartId, Business::BusinessChartFormat format);
        void handleChartDeleteRequest(const std::string& chartId);
        void refreshChartHistory(const std::string& userId);

    private:
        Business::BusinessChartGenerator* m_chartGenerator;
        Business::BusinessUserManager* m_userManager;
        PresentationNotificationService* m_notificationService;
    };

    class PresentationChartUploadView {
    public:
        // Constructor takes dependencies
        PresentationChartUploadView(Business::BusinessChartGenerator* chartGenerator,
                                    Business::BusinessTemplateProvider* templateProvider,
                                    PresentationNotificationService* notificationService);

        // Methods
        void displayUploadForm(const std::string& userId);
        void handleCsvUpload(const std::string& userId, Business::BusinessChartType chartType, const std::string& csvData);
        void handleTemplateDownloadRequest(Business::BusinessChartType chartType);

    private:
        Business::BusinessChartGenerator* m_chartGenerator;
        Business::BusinessTemplateProvider* m_templateProvider;
        PresentationNotificationService* m_notificationService;
    };

    class PresentationProfileView {
    public:
        // Constructor takes dependencies
        PresentationProfileView(Business::BusinessUserManager* userManager);

        // Methods
        void displayProfile(const std::string& userId);
        void updateProfileDisplay(const Business::BusinessUserProfile& userProfile);

    private:
        Business::BusinessUserManager* m_userManager;
    };

    class PresentationQuotaPurchaseView {
    public:
        // Constructor takes dependencies
        PresentationQuotaPurchaseView(Business::BusinessQuotaManager* quotaManager,
                                      PresentationNotificationService* notificationService);

        // Methods
        void displayQuotaOptions(const std::string& userId);
        void handleQuotaPurchaseRequest(const std::string& userId, int amount, const std::string& paymentToken);

    private:
        Business::BusinessQuotaManager* m_quotaManager;
        PresentationNotificationService* m_notificationService;
    };

    // This class acts as the main orchestrator for the Presentation layer,
    // managing navigation and overall application flow.
    class PresentationApplicationController {
    public:
        // Constructor takes all necessary Presentation and Business dependencies
        PresentationApplicationController(PresentationAuthView* authView,
                                          PresentationDashboardView* dashboardView,
                                          PresentationChartUploadView* chartUploadView,
                                          PresentationProfileView* profileView,
                                          PresentationQuotaPurchaseView* quotaPurchaseView,
                                          Business::BusinessAuthService* authService,
                                          Business::BusinessUserManager* userManager);

        // Methods
        void startApplication();
        void loginUser(const std::string& googleToken);
        void navigateToDashboard(const std::string& userId);
        void navigateToChartUpload(const std::string& userId);
        void navigateToProfile(const std::string& userId);
        void navigateToQuotaPurchase(const std::string& userId);

    private:
        PresentationAuthView* m_authView;
        PresentationDashboardView* m_dashboardView;
        PresentationChartUploadView* m_chartUploadView;
        PresentationProfileView* m_profileView;
        PresentationQuotaPurchaseView* m_quotaPurchaseView;

        Business::BusinessAuthService* m_authService; // Direct dependency for initial login flow
        Business::BusinessUserManager* m_userManager; // Direct dependency for current user context
        std::string m_currentUserId; // To keep track of the logged-in user
    };

} // namespace Presentation