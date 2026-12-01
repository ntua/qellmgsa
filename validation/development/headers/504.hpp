#ifndef MYCHARTS_CLASS_DIAGRAM_HPP
#define MYCHARTS_CLASS_DIAGRAM_HPP

#include <string>
#include <vector>
#include <memory> // For smart pointers, though raw pointers are used for associations as per typical class diagrams

// Forward declarations for cross-namespace dependencies
// Data Namespace
namespace Data {
    class DataUser;
    class DataChart;
    class DataTransaction;
    class DataUserRepository;
    class DataChartRepository;
    class DataTransactionRepository;
}

// Business Namespace
namespace Business {
    class BusinessUserProfile;
    class BusinessChartMetadata;
    class BusinessTransactionRecord;
    class BusinessUserManager;
    class BusinessChartService;
    class BusinessTemplateManager;
    class BusinessValidationService;
    class BusinessPaymentProcessor;
    class BusinessNotificationService;
}

// Presentation Namespace
namespace Presentation {
    class PresentationApplication;
    class PresentationLoginPage;
    class PresentationDashboardPage;
    class PresentationProfileView;
    class PresentationChartHistoryView;
    class PresentationChartGeneratorView;
    class PresentationQuotaStoreView;
}

// --- Data Namespace ---
// This namespace contains classes responsible for data storage and retrieval.
// These classes represent the persistent state of the application.
namespace Data {

    // Represents a user's persistent data as stored in the database.
    class DataUser {
    public:
        std::string userId;
        std::string name;
        std::string profilePictureUrl;
        std::string email;
        int remainingQuota;
        std::string accountCreationTimestamp;
        std::string lastLoginTimestamp;

        DataUser();
        DataUser(const std::string& userId, const std::string& name, const std::string& profilePictureUrl,
                 const std::string& email, int remainingQuota, const std::string& accountCreationTimestamp,
                 const std::string& lastLoginTimestamp);

        // Getters
        const std::string& getUserId() const;
        const std::string& getName() const;
        const std::string& getProfilePictureUrl() const;
        const std::string& getEmail() const;
        int getRemainingQuota() const;
        const std::string& getAccountCreationTimestamp() const;
        const std::string& getLastLoginTimestamp() const;

        // Setters
        void setUserId(const std::string& id);
        void setName(const std::string& n);
        void setProfilePictureUrl(const std::string& url);
        void setEmail(const std::string& e);
        void setRemainingQuota(int quota);
        void setAccountCreationTimestamp(const std::string& timestamp);
        void setLastLoginTimestamp(const std::string& timestamp);
    };

    // Represents a chart's persistent metadata and file paths in the database.
    class DataChart {
    public:
        std::string chartId;
        std::string userId;
        std::string chartType;
        std::string creationDate;
        std::string highchartsJsonConfig; // The JSON configuration used for Highcharts rendering
        std::string pdfFilePath;
        std::string pngFilePath;
        std::string svgFilePath;
        std::string htmlFilePath;

        DataChart();
        DataChart(const std::string& chartId, const std::string& userId, const std::string& chartType,
                  const std::string& creationDate, const std::string& highchartsJsonConfig,
                  const std::string& pdfFilePath, const std::string& pngFilePath,
                  const std::string& svgFilePath, const std::string& htmlFilePath);

        // Getters
        const std::string& getChartId() const;
        const std::string& getUserId() const;
        const std::string& getChartType() const;
        const std::string& getCreationDate() const;
        const std::string& getHighchartsJsonConfig() const;
        const std::string& getPdfFilePath() const;
        const std::string& getPngFilePath() const;
        const std::string& getSvgFilePath() const;
        const std::string& getHtmlFilePath() const;

        // Setters
        void setChartId(const std::string& id);
        void setUserId(const std::string& id);
        void setChartType(const std::string& type);
        void setCreationDate(const std::string& date);
        void setHighchartsJsonConfig(const std::string& json);
        void setPdfFilePath(const std::string& path);
        void setPngFilePath(const std::string& path);
        void setSvgFilePath(const std::string& path);
        void setHtmlFilePath(const std::string& path);
    };

    // Represents a payment transaction record in the database.
    class DataTransaction {
    public:
        std::string transactionId;
        std::string userId;
        int quotasPurchased;
        double amountPaid;
        std::string transactionDate;
        std::string status; // e.g., "completed", "failed", "pending"

        DataTransaction();
        DataTransaction(const std::string& transactionId, const std::string& userId, int quotasPurchased,
                        double amountPaid, const std::string& transactionDate, const std::string& status);

        // Getters
        const std::string& getTransactionId() const;
        const std::string& getUserId() const;
        int getQuotasPurchased() const;
        double getAmountPaid() const;
        const std::string& getTransactionDate() const;
        const std::string& getStatus() const;

        // Setters
        void setTransactionId(const std::string& id);
        void setUserId(const std::string& id);
        void setQuotasPurchased(int quotas);
        void setAmountPaid(double amount);
        void setTransactionDate(const std::string& date);
        void setStatus(const std::string& s);
    };

    // Repository for DataUser objects, handling database interactions for users.
    class DataUserRepository {
    public:
        DataUserRepository(); // Constructor might take database connection details
        DataUser findById(const std::string& userId) const;
        void save(const DataUser& user);
        void update(const DataUser& user);
        bool exists(const std::string& userId) const;
    };

    // Repository for DataChart objects, handling database interactions for charts.
    class DataChartRepository {
    public:
        DataChartRepository(); // Constructor might take database connection details
        DataChart findById(const std::string& chartId) const;
        std::vector<DataChart> findByUserId(const std::string& userId) const;
        void save(const DataChart& chart);
        void deleteChart(const std::string& chartId);
    };

    // Repository for DataTransaction objects, handling database interactions for transactions.
    class DataTransactionRepository {
    public:
        DataTransactionRepository(); // Constructor might take database connection details
        void save(const DataTransaction& transaction);
    };

} // namespace Data

// --- Business Namespace ---
// This namespace contains the core application logic, business rules, and orchestrates interactions
// between the Presentation and Data layers.
namespace Business {

    // Business-level representation of a user profile, potentially with business logic.
    class BusinessUserProfile {
    public:
        std::string userId;
        std::string name;
        std::string profilePictureUrl;
        std::string email;
        int remainingQuota;
        std::string accountCreationTimestamp;
        std::string lastLoginTimestamp;

        BusinessUserProfile();
        BusinessUserProfile(const std::string& userId, const std::string& name, const std::string& profilePictureUrl,
                            const std::string& email, int remainingQuota, const std::string& accountCreationTimestamp,
                            const std::string& lastLoginTimestamp);

        bool hasQuota() const; // Business logic: check if user has remaining quota

        // Getters
        const std::string& getUserId() const;
        const std::string& getName() const;
        const std::string& getProfilePictureUrl() const;
        const std::string& getEmail() const;
        int getRemainingQuota() const;
        const std::string& getAccountCreationTimestamp() const;
        const std::string& getLastLoginTimestamp() const;

        // Setters
        void setUserId(const std::string& id);
        void setName(const std::string& n);
        void setProfilePictureUrl(const std::string& url);
        void setEmail(const std::string& e);
        void setRemainingQuota(int quota);
        void setAccountCreationTimestamp(const std::string& timestamp);
        void setLastLoginTimestamp(const std::string& timestamp);
    };

    // Business-level representation of chart metadata.
    class BusinessChartMetadata {
    public:
        std::string chartId;
        std::string userId;
        std::string chartType;
        std::string creationDate;
        std::string highchartsJsonConfig;
        std::string pdfFilePath;
        std::string pngFilePath;
        std::string svgFilePath;
        std::string htmlFilePath;

        BusinessChartMetadata();
        BusinessChartMetadata(const std::string& chartId, const std::string& userId, const std::string& chartType,
                              const std::string& creationDate, const std::string& highchartsJsonConfig,
                              const std::string& pdfFilePath, const std::string& pngFilePath,
                              const std::string& svgFilePath, const std::string& htmlFilePath);

        // Getters
        const std::string& getChartId() const;
        const std::string& getUserId() const;
        const std::string& getChartType() const;
        const std::string& getCreationDate() const;
        const std::string& getHighchartsJsonConfig() const;
        const std::string& getPdfFilePath() const;
        const std::string& getPngFilePath() const;
        const std::string& getSvgFilePath() const;
        const std::string& getHtmlFilePath() const;

        // Setters
        void setChartId(const std::string& id);
        void setUserId(const std::string& id);
        void setChartType(const std::string& type);
        void setCreationDate(const std::string& date);
        void setHighchartsJsonConfig(const std::string& json);
        void setPdfFilePath(const std::string& path);
        void setPngFilePath(const std::string& path);
        void setSvgFilePath(const std::string& path);
        void setHtmlFilePath(const std::string& path);
    };

    // Business-level representation of a transaction record.
    class BusinessTransactionRecord {
    public:
        std::string transactionId;
        std::string userId;
        int quotasPurchased;
        double amountPaid;
        std::string transactionDate;
        std::string status;

        BusinessTransactionRecord();
        BusinessTransactionRecord(const std::string& transactionId, const std::string& userId, int quotasPurchased,
                                  double amountPaid, const std::string& transactionDate, const std::string& status);

        // Getters
        const std::string& getTransactionId() const;
        const std::string& getUserId() const;
        int getQuotasPurchased() const;
        double getAmountPaid() const;
        const std::string& getTransactionDate() const;
        const std::string& getStatus() const;

        // Setters
        void setTransactionId(const std::string& id);
        void setUserId(const std::string& id);
        void setQuotasPurchased(int quotas);
        void setAmountPaid(double amount);
        void setTransactionDate(const std::string& date);
        void setStatus(const std::string& s);
    };

    // Manages user authentication, profile retrieval, and quota modifications.
    class BusinessUserManager {
    private:
        Data::DataUserRepository* dataUserRepository_; // Association to Data Layer

    public:
        BusinessUserManager(Data::DataUserRepository* dataUserRepository);
        // Authenticates user via Google token, creates/updates profile, returns business profile.
        BusinessUserProfile authenticateWithGoogle(const std::string& googleAuthToken);
        BusinessUserProfile getUserProfile(const std::string& userId);
        void decrementQuota(const std::string& userId);
        void incrementQuota(const std::string& userId, int amount);
        void updateLastLogin(const std::string& userId);
    };

    // Manages chart generation, saving, retrieval, and deletion.
    class BusinessChartService {
    private:
        Data::DataChartRepository* dataChartRepository_; // Association to Data Layer
        BusinessUserManager* userManager_; // Association to BusinessUserManager for quota management
        BusinessValidationService* validationService_; // Association to BusinessValidationService for CSV validation
        // Conceptual dependency on Highcharts library for actual rendering

    public:
        BusinessChartService(Data::DataChartRepository* dataChartRepository,
                             BusinessUserManager* userManager,
                             BusinessValidationService* validationService);
        
        // Generates a chart, saves it in all formats, and decrements user quota.
        std::string generateChart(const std::string& userId, const std::string& chartType,
                                  const std::string& csvData, std::string& errorMessage);
        
        // Renders a chart preview without saving or affecting quota.
        std::string renderChartPreview(const std::string& chartType, const std::string& csvData);

        std::vector<BusinessChartMetadata> getChartHistory(const std::string& userId);
        std::string getChartFile(const std::string& chartId, const std::string& format); // Returns file content/path
        void deleteChart(const std::string& userId, const std::string& chartId);
    };

    // Provides CSV templates for supported chart types.
    class BusinessTemplateManager {
    public:
        BusinessTemplateManager();
        std::string getCsvTemplate(const std::string& chartType);
        std::vector<std::string> getSupportedChartTypes() const;
    };

    // Handles validation of uploaded CSV data against chart templates.
    class BusinessValidationService {
    public:
        BusinessValidationService();
        bool validateCsv(const std::string& chartType, const std::string& csvData, std::string& errorMessage);
    };

    // Processes payment transactions and updates user quotas.
    class BusinessPaymentProcessor {
    private:
        Data::DataTransactionRepository* dataTransactionRepository_; // Association to Data Layer
        BusinessUserManager* userManager_; // Association to BusinessUserManager for quota updates
        BusinessNotificationService* notificationService_; // Association to BusinessNotificationService for emails
        // Conceptual dependency on an external Payment Gateway API

    public:
        BusinessPaymentProcessor(Data::DataTransactionRepository* dataTransactionRepository,
                                 BusinessUserManager* userManager,
                                 BusinessNotificationService* notificationService);
        
        // Initiates and finalizes a payment process, updates quota, and records transaction.
        bool processPayment(const std::string& userId, int quotasToPurchase, double amount);
    };

    // Handles sending various notifications, e.g., confirmation emails.
    class BusinessNotificationService {
    public:
        BusinessNotificationService();
        void sendEmail(const std::string& recipientEmail, const std::string& subject, const std::string& body);
    };

} // namespace Business

// --- Presentation Namespace ---
// This namespace contains classes responsible for the user interface and user interaction.
// It acts as the client-facing layer of the application.
namespace Presentation {

    // The main application class, orchestrating UI components and acting as the primary interface
    // to the Business layer.
    class PresentationApplication {
    private:
        Business::BusinessUserManager* userManager_;
        Business::BusinessChartService* chartService_;
        Business::BusinessTemplateManager* templateManager_;
        Business::BusinessPaymentProcessor* paymentProcessor_;

        // UI components (represented as direct associations for simplicity in diagram)
        PresentationLoginPage* loginPage_;
        PresentationDashboardPage* dashboardPage_;
        PresentationProfileView* profileView_;
        PresentationChartHistoryView* chartHistoryView_;
        PresentationChartGeneratorView* chartGeneratorView_;
        PresentationQuotaStoreView* quotaStoreView_;

        std::string currentUserId_; // Represents the ID of the currently logged-in user

    public:
        PresentationApplication(Business::BusinessUserManager* userManager,
                                Business::BusinessChartService* chartService,
                                Business::BusinessTemplateManager* templateManager,
                                Business::BusinessPaymentProcessor* paymentProcessor);
        ~PresentationApplication(); // Destructor to clean up dynamically allocated UI components

        void run(); // Entry point to start the application's UI
        void showLoginPage();
        void showDashboard(const std::string& userId);
        void showProfileView(const std::string& userId);
        void showChartHistoryView(const std::string& userId);
        void showChartGeneratorView(const std::string& userId);
        void showQuotaStoreView(const std::string& userId);

        // Callbacks/Event Handlers from UI components to trigger business logic
        void onLoginAttempt(const std::string& googleAuthToken);
        void onLogout();
        void onDownloadTemplateRequest(const std::string& chartType);
        void onUploadCsvAndGenerateChartRequest(const std::string& userId, const std::string& chartType, const std::string& csvData);
        void onConfirmChartRequest(const std::string& userId, const std::string& chartType, const std::string& csvData);
        void onDownloadChartRequest(const std::string& chartId, const std::string& format);
        void onDeleteChartRequest(const std::string& chartId);
        void onPurchaseQuotasRequest(const std::string& userId, int quotas, double amount);
    };

    // Handles the user login/authentication interface.
    class PresentationLoginPage {
    private:
        PresentationApplication* app_; // Callback to the main application for event handling

    public:
        PresentationLoginPage(PresentationApplication* app);
        void display();
        void handleLoginButtonClick(const std::string& googleAuthToken); // Simulates a UI event
        void showErrorMessage(const std::string& message);
    };

    // Displays the main user dashboard with navigation to other sections.
    class PresentationDashboardPage {
    private:
        PresentationApplication* app_; // Callback to the main application
        Business::BusinessUserProfile currentUserProfile_; // Data to display

    public:
        PresentationDashboardPage(PresentationApplication* app);
        void display(const Business::BusinessUserProfile& userProfile);
        void handleViewProfileClick();
        void handleChartHistoryClick();
        void handleQuotaManagementClick();
        void handleGenerateChartClick();
    };

    // Displays the user's profile details.
    class PresentationProfileView {
    private:
        PresentationApplication* app_; // Callback to the main application

    public:
        PresentationProfileView(PresentationApplication* app);
        void display(const Business::BusinessUserProfile& userProfile);
        void showErrorMessage(const std::string& message);
    };

    // Displays a list of previously generated charts and provides download/delete options.
    class PresentationChartHistoryView {
    private:
        PresentationApplication* app_; // Callback to the main application
        std::vector<Business::BusinessChartMetadata> charts_; // Data to display

    public:
        PresentationChartHistoryView(PresentationApplication* app);
        void display(const std::vector<Business::BusinessChartMetadata>& charts);
        void handleDownloadButtonClick(const std::string& chartId, const std::string& format);
        void handleDeleteButtonClick(const std::string& chartId);
        void showNoChartsMessage();
    };

    // Handles the chart generation workflow: template download, CSV upload, preview, and confirmation.
    class PresentationChartGeneratorView {
    private:
        PresentationApplication* app_; // Callback to the main application
        std::string currentChartType_;
        std::string currentCsvData_;
        std::string currentChartPreviewJson_; // Highcharts JSON for preview

    public:
        PresentationChartGeneratorView(PresentationApplication* app);
        void display(const std::vector<std::string>& supportedChartTypes);
        void handleChartTypeSelection(const std::string& chartType);
        void handleDownloadTemplateButtonClick(const std::string& chartType);
        void handleUploadCsvFile(const std::string& csvData);
        void handlePreviewChartButtonClick();
        void handleConfirmChartButtonClick();
        void showValidationErrors(const std::string& errorMessage);
        void showQuotaExhaustedMessage();
        void displayChartPreview(const std::string& highchartsJson);
    };

    // Manages the user interface for purchasing additional quotas.
    class PresentationQuotaStoreView {
    private:
        PresentationApplication* app_; // Callback to the main application

    public:
        PresentationQuotaStoreView(PresentationApplication* app);
        void display();
        void handleSelectPackage(int quotas, double amount); // User selects a package
        void handleConfirmPurchaseButtonClick(int quotas, double amount); // User confirms purchase
        void showPaymentFailedMessage();
        void showPurchaseSuccessMessage();
    };

} // namespace Presentation

#endif // MYCHARTS_CLASS_DIAGRAM_HPP