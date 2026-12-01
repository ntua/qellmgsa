#ifndef CHART_GENERATOR_CLASSES_HPP
#define CHART_GENERATOR_CLASSES_HPP

#include <string>
#include <vector>
#include <map>

// Forward declarations for cross-namespace dependencies

// Data Namespace Classes
namespace Data {
    class DataUser;
    class DataChartMetadata;
    class DataTemplateDefinition;
    class DataTransactionRecord;
    class DataUserRepository;
    class DataChartMetadataRepository;
    class DataTemplateRepository;
    class DataChartFileStorage;
    class DataTransactionRepository;
}

// Business Namespace Classes
namespace Business {
    class BusinessAuthService;
    class BusinessUserProfileService;
    class BusinessQuotaManager;
    class BusinessChartTemplateService;
    class BusinessCsvValidator;
    class BusinessChartGenerator;
    class BusinessChartHistoryService;
    class BusinessChartManagementService;
    class BusinessPaymentService;
}

// Presentation Namespace Classes
namespace Presentation {
    class PresentationAuthView;
    class PresentationDashboardView;
    class PresentationTemplateDownloadView;
    class PresentationFileUploadView;
    class PresentationProfileView;
    class PresentationQuotaPurchaseView;
    class PresentationMainController;
}

// --- Data Tier Classes ---
namespace Data {

    // Entity representing a user profile
    class DataUser {
    public:
        std::string id;
        std::string googleId;
        std::string name;
        std::string email;
        std::string profilePictureUrl;
        int remainingQuota;
        long long accountCreationTimestamp; // Unix timestamp
        long long lastLoginTimestamp;       // Unix timestamp

        std::string getId() const;
        std::string getEmail() const;
        int getRemainingQuota() const;
        void updateQuota(int amount);
        void updateLoginTimestamp(long long timestamp);
    };

    // Entity representing metadata for a generated chart
    class DataChartMetadata {
    public:
        std::string id;
        std::string userId;
        std::string chartType; // e.g., "Basic Line", "Line with Annotations"
        long long generationTimestamp;
        std::string previewImageUrl;
        std::string pdfFilePath;
        std::string pngFilePath;
        std::string svgFilePath;
        std::string htmlFilePath;

        std::string getId() const;
        std::string getUserId() const;
        std::string getChartType() const;
        std::string getPreviewImageUrl() const;
    };

    // Entity representing a CSV template definition
    class DataTemplateDefinition {
    public:
        std::string id;
        std::string chartType;
        std::string templateName;
        std::string structureJson; // JSON string describing expected CSV structure
        std::string downloadPath;  // Path to the actual template file

        std::string getId() const;
        std::string getChartType() const;
        std::string getDownloadPath() const;
    };

    // Entity representing a payment transaction record
    class DataTransactionRecord {
    public:
        std::string id;
        std::string userId;
        double amount;
        int quotaAdded;
        long long timestamp;
        std::string paymentGatewayRef; // Reference ID from payment gateway

        std::string getId() const;
        std::string getUserId() const;
        double getAmount() const;
    };

    // Abstract base class for user data persistence
    class DataUserRepository {
    public:
        virtual DataUser findUserById(const std::string& userId) = 0;
        virtual DataUser findUserByGoogleId(const std::string& googleId) = 0;
        virtual void saveUser(const DataUser& user) = 0;
        virtual void updateUser(const DataUser& user) = 0;
        virtual ~DataUserRepository() = default;
    };

    // Abstract base class for chart metadata persistence
    class DataChartMetadataRepository {
    public:
        virtual void saveChartMetadata(const DataChartMetadata& metadata) = 0;
        virtual DataChartMetadata findChartMetadataById(const std::string& chartId) = 0;
        virtual std::vector<DataChartMetadata> findAllChartsByUserId(const std::string& userId) = 0;
        virtual void deleteChartMetadata(const std::string& chartId) = 0;
        virtual ~DataChartMetadataRepository() = default;
    };

    // Abstract base class for chart template persistence
    class DataTemplateRepository {
    public:
        virtual std::vector<DataTemplateDefinition> findAllTemplates() = 0;
        virtual DataTemplateDefinition findTemplateByType(const std::string& chartType) = 0;
        virtual std::string getTemplateFileContent(const std::string& templateId) = 0;
        virtual ~DataTemplateRepository() = default;
    };

    // Abstract base class for chart file storage
    class DataChartFileStorage {
    public:
        enum ChartFormat { PDF, PNG, SVG, HTML };
        virtual void saveChartFile(const std::string& chartId, ChartFormat format, const std::string& fileContent) = 0;
        virtual std::string getChartFileContent(const std::string& chartId, ChartFormat format) = 0;
        virtual void deleteChartFiles(const std::string& chartId) = 0;
        virtual ~DataChartFileStorage() = default;
    };

    // Abstract base class for transaction record persistence
    class DataTransactionRepository {
    public:
        virtual void saveTransaction(const DataTransactionRecord& transaction) = 0;
        virtual ~DataTransactionRepository() = default;
    };

} // namespace Data

// --- Business Tier Classes ---
namespace Business {

    // Handles user authentication and session management
    class BusinessAuthService {
    public:
        BusinessAuthService(Data::DataUserRepository* userRepo);
        std::string authenticateWithGoogle(const std::string& googleAuthToken);
        std::string createUserSession(const std::string& userId);
        bool validateSession(const std::string& sessionId);
        void logout(const std::string& sessionId);
    private:
        Data::DataUserRepository* userRepo_;
    };

    // Manages user profile data
    class BusinessUserProfileService {
    public:
        BusinessUserProfileService(Data::DataUserRepository* userRepo);
        Data::DataUser getUserProfile(const std::string& userId);
        void updateUserProfile(const std::string& userId, const std::string& newName, const std::string& newEmail);
    private:
        Data::DataUserRepository* userRepo_;
    };

    // Manages user quotas for chart creation
    class BusinessQuotaManager {
    public:
        BusinessQuotaManager(Data::DataUserRepository* userRepo);
        bool checkQuota(const std::string& userId, int requiredQuota);
        void deductQuota(const std::string& userId, int amount);
    private:
        Data::DataUserRepository* userRepo_;
    };

    // Provides chart template information and files
    class BusinessChartTemplateService {
    public:
        BusinessChartTemplateService(Data::DataTemplateRepository* templateRepo);
        std::vector<Data::DataTemplateDefinition> getAvailableChartTemplates();
        std::string downloadChartTemplateContent(const std::string& chartType);
    private:
        Data::DataTemplateRepository* templateRepo_;
    };

    // Validates uploaded CSV data against template structure
    class BusinessCsvValidator {
    public:
        BusinessCsvValidator(Data::DataTemplateRepository* templateRepo);
        bool validateCsvData(const std::string& chartType, const std::string& csvData);
    private:
        Data::DataTemplateRepository* templateRepo_;
    };

    // Generates charts using Highcharts and saves them
    class BusinessChartGenerator {
    public:
        BusinessChartGenerator(Data::DataChartMetadataRepository* metadataRepo,
                               Data::DataChartFileStorage* fileStorage,
                               BusinessQuotaManager* quotaManager);
        std::string generateChart(const std::string& userId,
                                  const std::string& chartType,
                                  const std::string& validatedCsvData,
                                  const std::vector<Data::DataChartFileStorage::ChartFormat>& outputFormats);
    private:
        Data::DataChartMetadataRepository* metadataRepo_;
        Data::DataChartFileStorage* fileStorage_;
        BusinessQuotaManager* quotaManager_;
        std::map<Data::DataChartFileStorage::ChartFormat, std::string> renderChart(
            const std::string& chartType, const std::string& chartData,
            const std::vector<Data::DataChartFileStorage::ChartFormat>& formats);
    };

    // Provides access to user's chart history
    class BusinessChartHistoryService {
    public:
        BusinessChartHistoryService(Data::DataChartMetadataRepository* metadataRepo);
        std::vector<Data::DataChartMetadata> getChartHistory(const std::string& userId);
    private:
        Data::DataChartMetadataRepository* metadataRepo_;
    };

    // Handles operations on generated charts (download, delete)
    class BusinessChartManagementService {
    public:
        BusinessChartManagementService(Data::DataChartMetadataRepository* metadataRepo,
                                       Data::DataChartFileStorage* fileStorage);
        std::string downloadChartContent(const std::string& userId, const std::string& chartId, Data::DataChartFileStorage::ChartFormat format);
        void deleteChart(const std::string& userId, const std::string& chartId);
    private:
        Data::DataChartMetadataRepository* metadataRepo_;
        Data::DataChartFileStorage* fileStorage_;
    };

    // Manages quota sales and payment processing
    class BusinessPaymentService {
    public:
        BusinessPaymentService(Data::DataUserRepository* userRepo,
                               Data::DataTransactionRepository* transactionRepo);
        std::string initiatePayment(const std::string& userId, int quotaAmount, double price);
        bool processPaymentCallback(const std::string& paymentGatewayResponse);
    private:
        Data::DataUserRepository* userRepo_;
        Data::DataTransactionRepository* transactionRepo_;
        bool callPaymentGateway(const std::string& transactionDetails);
    };

} // namespace Business

// --- Presentation Tier Classes ---
namespace Presentation {

    // Displays login UI and handles Google auth initiation
    class PresentationAuthView {
    public:
        PresentationAuthView(Business::BusinessAuthService* authService);
        void displayLoginScreen();
        std::string handleGoogleAuthResponse(const std::string& googleAuthToken);
    private:
        Business::BusinessAuthService* authService_;
    };

    // Displays user's chart history, previews, and options to download/delete
    class PresentationDashboardView {
    public:
        PresentationDashboardView(Business::BusinessChartHistoryService* historyService,
                                  Business::BusinessChartManagementService* managementService);
        void displayDashboard(const std::string& userId);
        std::string handleChartDownloadRequest(const std::string& userId, const std::string& chartId, Data::DataChartFileStorage::ChartFormat format);
        void handleChartDeleteRequest(const std::string& userId, const std::string& chartId);
    private:
        Business::BusinessChartHistoryService* historyService_;
        Business::BusinessChartManagementService* managementService_;
    };

    // UI for selecting and downloading CSV templates
    class PresentationTemplateDownloadView {
    public:
        PresentationTemplateDownloadView(Business::BusinessChartTemplateService* templateService);
        void displayTemplateOptions();
        std::string handleTemplateDownloadRequest(const std::string& chartType);
    private:
        Business::BusinessChartTemplateService* templateService_;
    };

    // UI for uploading CSV files and initiating chart generation
    class PresentationFileUploadView {
    public:
        PresentationFileUploadView(Business::BusinessChartTemplateService* templateService,
                                   Business::BusinessCsvValidator* csvValidator,
                                   Business::BusinessChartGenerator* chartGenerator,
                                   Business::BusinessQuotaManager* quotaManager);
        void displayUploadForm(const std::string& userId);
        std::string handleFileUpload(const std::string& userId, const std::string& fileName, const std::string& fileContent, const std::string& chartType, const std::vector<Data::DataChartFileStorage::ChartFormat>& outputFormats);
    private:
        Business::BusinessChartTemplateService* templateService_;
        Business::BusinessCsvValidator* csvValidator_;
        Business::BusinessChartGenerator* chartGenerator_;
        Business::BusinessQuotaManager* quotaManager_;
    };

    // Displays user profile information
    class PresentationProfileView {
    public:
        PresentationProfileView(Business::BusinessUserProfileService* profileService);
        void displayProfile(const std::string& userId);
    private:
        Business::BusinessUserProfileService* profileService_;
    };

    // UI for purchasing quotas
    class PresentationQuotaPurchaseView {
    public:
        PresentationQuotaPurchaseView(Business::BusinessPaymentService* paymentService,
                                      Business::BusinessUserProfileService* profileService);
        void displayQuotaOptions(const std::string& userId);
        std::string handlePurchaseRequest(const std::string& userId, int quotaAmount, double price);
    private:
        Business::BusinessPaymentService* paymentService_;
        Business::BusinessUserProfileService* profileService_;
    };

    // Central controller to orchestrate interactions between views and business services
    class PresentationMainController {
    public:
        PresentationMainController(
            PresentationAuthView* authView,
            PresentationDashboardView* dashboardView,
            PresentationTemplateDownloadView* templateDownloadView,
            PresentationFileUploadView* fileUploadView,
            PresentationProfileView* profileView,
            PresentationQuotaPurchaseView* quotaPurchaseView,
            Business::BusinessAuthService* authService
        );

        std::string handleWebRequest(const std::string& requestUrl, const std::map<std::string, std::string>& params, const std::string& sessionToken);

    private:
        PresentationAuthView* authView_;
        PresentationDashboardView* dashboardView_;
        PresentationTemplateDownloadView* templateDownloadView_;
        PresentationFileUploadView* fileUploadView_;
        PresentationProfileView* profileView_;
        PresentationQuotaPurchaseView* quotaPurchaseView_;
        Business::BusinessAuthService* authService_;
    };

} // namespace Presentation

#endif // CHART_GENERATOR_CLASSES_HPP