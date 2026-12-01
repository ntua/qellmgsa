#include <string>
#include <vector>
#include <memory> // For smart pointers if needed, but not strictly required for declarations

// Forward declarations for cross-namespace dependencies
// These are placed outside any namespace to be visible globally,
// or within the consuming namespace if only needed there.
// For simplicity and to avoid circular includes in a single file,
// we'll declare them at the top of their respective consuming namespaces.

namespace Data {
    // Forward declarations for entities used by DAOs
    class DataUserEntity;
    class DataChartEntity;
    class DataQuotaTransactionEntity;
    class DataChartTemplateEntity;

    // Entities: Represent the structure of data stored in the persistence layer.
    class DataUserEntity {
    public:
        std::string userId;
        std::string googleId;
        std::string name;
        std::string profilePictureUrl;
        std::string email;
        int remainingQuota;
        long long accountCreationTimestamp; // Unix timestamp
        long long lastLoginTimestamp;       // Unix timestamp

        // Default constructor
        DataUserEntity() : remainingQuota(0), accountCreationTimestamp(0), lastLoginTimestamp(0) {}
        // Parameterized constructor for convenience
        DataUserEntity(std::string id, std::string gId, std::string n, std::string ppUrl, std::string e, int quota, long long createTs, long long loginTs)
            : userId(std::move(id)), googleId(std::move(gId)), name(std::move(n)), profilePictureUrl(std::move(ppUrl)), email(std::move(e)),
              remainingQuota(quota), accountCreationTimestamp(createTs), lastLoginTimestamp(loginTs) {}
    };

    class DataChartEntity {
    public:
        std::string chartId;
        std::string userId;
        std::string chartType;
        long long creationTimestamp; // Unix timestamp
        std::string previewImageUrl;
        std::string pdfFilePath;
        std::string pngFilePath;
        std::string svgFilePath;
        std::string htmlFilePath;

        DataChartEntity() : creationTimestamp(0) {}
        DataChartEntity(std::string cId, std::string uId, std::string cType, long long createTs, std::string pImgUrl,
                        std::string pdfPath, std::string pngPath, std::string svgPath, std::string htmlPath)
            : chartId(std::move(cId)), userId(std::move(uId)), chartType(std::move(cType)), creationTimestamp(createTs),
              previewImageUrl(std::move(pImgUrl)), pdfFilePath(std::move(pdfPath)), pngFilePath(std::move(pngPath)),
              svgFilePath(std::move(svgPath)), htmlFilePath(std::move(htmlPath)) {}
    };

    class DataQuotaTransactionEntity {
    public:
        std::string transactionId;
        std::string userId;
        std::string type; // e.g., "purchase", "usage"
        int amount;
        long long timestamp; // Unix timestamp
        std::string paymentGatewayTransactionId; // For purchases

        DataQuotaTransactionEntity() : amount(0), timestamp(0) {}
        DataQuotaTransactionEntity(std::string tId, std::string uId, std::string t, int amt, long long ts, std::string pgTId = "")
            : transactionId(std::move(tId)), userId(std::move(uId)), type(std::move(t)), amount(amt), timestamp(ts),
              paymentGatewayTransactionId(std::move(pgTId)) {}
    };

    class DataChartTemplateEntity {
    public:
        std::string templateId;
        std::string chartType;
        std::string templateStructureJson; // JSON string describing expected CSV structure
        std::string description;

        DataChartTemplateEntity() {}
        DataChartTemplateEntity(std::string tId, std::string cType, std::string tsJson, std::string desc)
            : templateId(std::move(tId)), chartType(std::move(cType)), templateStructureJson(std::move(tsJson)),
              description(std::move(desc)) {}
    };

    // Data Access Objects (DAOs): Provide an abstract interface to a database or other persistence mechanism.
    class DataUserDAO {
    public:
        // Methods for user data persistence
        DataUserEntity findUserById(const std::string& userId);
        DataUserEntity findUserByGoogleId(const std::string& googleId);
        void saveUser(const DataUserEntity& user);
        void updateUser(const DataUserEntity& user);
        void deleteUser(const std::string& userId);
    };

    class DataChartDAO {
    public:
        // Methods for chart data persistence
        DataChartEntity findChartById(const std::string& chartId);
        std::vector<DataChartEntity> findChartsByUserId(const std::string& userId);
        void saveChart(const DataChartEntity& chart);
        void deleteChart(const std::string& chartId);
    };

    class DataQuotaDAO {
    public:
        // Methods for quota transaction and user quota updates
        void recordTransaction(const DataQuotaTransactionEntity& transaction);
        void updateUserQuota(const std::string& userId, int amountChange); // amountChange can be positive (purchase) or negative (usage)
    };

    class DataTemplateDAO {
    public:
        // Methods for chart template data persistence
        DataChartTemplateEntity getTemplateByType(const std::string& chartType);
        std::vector<DataChartTemplateEntity> getAllTemplates();
    };
} // namespace Data

namespace Business {
    // Forward declarations for Data layer dependencies
    namespace Data {
        class DataUserDAO;
        class DataChartDAO;
        class DataQuotaDAO;
        class DataTemplateDAO;
        class DataUserEntity;         // Used as return type/parameter
        class DataChartEntity;        // Used as return type/parameter
        class DataChartTemplateEntity; // Used by BusinessCsvValidator
    }

    // Business Services: Encapsulate the core business logic and orchestrate data access.
    class BusinessAuthenticationService {
    public:
        explicit BusinessAuthenticationService(Data::DataUserDAO& userDAO);
        Data::DataUserEntity authenticateWithGoogle(const std::string& googleAuthToken);
        Data::DataUserEntity createUserProfile(const std::string& googleId, const std::string& name, const std::string& email, const std::string& profilePictureUrl);
        bool isUserAuthenticated(const std::string& userId);
    private:
        Data::DataUserDAO& m_userDAO;
    };

    class BusinessUserProfileService {
    public:
        explicit BusinessUserProfileService(Data::DataUserDAO& userDAO);
        Data::DataUserEntity getUserProfile(const std::string& userId);
        void updateProfile(const std::string& userId, const std::string& newName, const std::string& newEmail, const std::string& newProfilePictureUrl);
        int getRemainingQuota(const std::string& userId);
    private:
        Data::DataUserDAO& m_userDAO;
    };

    class BusinessChartTemplateProvider {
    public:
        explicit BusinessChartTemplateProvider(Data::DataTemplateDAO& templateDAO);
        std::vector<std::string> getSupportedChartTypes();
        std::string getCsvTemplate(const std::string& chartType); // Returns CSV content as string
    private:
        Data::DataTemplateDAO& m_templateDAO;
    };

    class BusinessCsvValidator {
    public:
        explicit BusinessCsvValidator(Data::DataTemplateDAO& templateDAO);
        bool validateCsvData(const std::string& chartType, const std::string& csvData);
        std::string getValidationErrors() const; // Returns a string with error messages
    private:
        Data::DataTemplateDAO& m_templateDAO;
        std::string m_lastErrors;
    };

    class BusinessPaymentGatewayAdapter {
    public:
        // Methods to interact with an external payment gateway
        bool initiatePayment(const std::string& userId, int amount, const std::string& paymentToken);
        bool verifyPayment(const std::string& transactionId);
    };

    class BusinessQuotaManagementService {
    public:
        BusinessQuotaManagementService(Data::DataQuotaDAO& quotaDAO, Data::DataUserDAO& userDAO, BusinessPaymentGatewayAdapter& paymentAdapter);
        bool chargeQuotaForChartCreation(const std::string& userId);
        bool purchaseQuota(const std::string& userId, int amount, const std::string& paymentToken);
    private:
        Data::DataQuotaDAO& m_quotaDAO;
        Data::DataUserDAO& m_userDAO;
        BusinessPaymentGatewayAdapter& m_paymentAdapter;
    };

    class BusinessHighchartsGenerator {
    public:
        BusinessHighchartsGenerator(BusinessCsvValidator& validator, Data::DataChartDAO& chartDAO, BusinessQuotaManagementService& quotaService);
        Data::DataChartEntity generateChart(const std::string& userId, const std::string& chartType, const std::string& csvData);
        void saveChartFormats(const std::string& chartId, const std::string& chartConfigJson, const std::vector<std::string>& formats); // chartConfigJson is Highcharts config
    private:
        BusinessCsvValidator& m_validator;
        Data::DataChartDAO& m_chartDAO;
        BusinessQuotaManagementService& m_quotaService;
    };

    class BusinessChartManagementService {
    public:
        explicit BusinessChartManagementService(Data::DataChartDAO& chartDAO);
        std::vector<Data::DataChartEntity> getChartHistory(const std::string& userId);
        std::string getChartFile(const std::string& chartId, const std::string& format); // Returns file content as string
        void deleteChart(const std::string& chartId);
    private:
        Data::DataChartDAO& m_chartDAO;
    };
} // namespace Business

namespace Presentation {
    // Forward declarations for Business layer dependencies
    namespace Business {
        class BusinessAuthenticationService;
        class BusinessUserProfileService;
        class BusinessChartTemplateProvider;
        class BusinessHighchartsGenerator;
        class BusinessChartManagementService;
        class BusinessQuotaManagementService;
    }
    // Forward declarations for Data layer entities (if directly displayed, e.g., for previews)
    namespace Data {
        class DataUserEntity;
        class DataChartEntity;
    }

    // Presentation Components: Handle user interface, input, and display.
    class PresentationLoginScreen {
    public:
        explicit PresentationLoginScreen(Business::BusinessAuthenticationService& authService);
        void displayLoginPrompt();
        void handleGoogleAuthCallback(const std::string& authCode);
    private:
        Business::BusinessAuthenticationService& m_authService;
    };

    class PresentationDashboardScreen {
    public:
        explicit PresentationDashboardScreen(Business::BusinessChartManagementService& chartService);
        void displayDashboard(const std::string& userId);
        void refreshChartList(const std::string& userId);
        void handleChartPreviewClick(const std::string& chartId);
    private:
        Business::BusinessChartManagementService& m_chartService;
    };

    class PresentationProfileScreen {
    public:
        PresentationProfileScreen(Business::BusinessUserProfileService& profileService, Business::BusinessQuotaManagementService& quotaService);
        void displayProfile(const std::string& userId);
        void updateProfileDisplay(const Data::DataUserEntity& userProfile);
    private:
        Business::BusinessUserProfileService& m_profileService;
        Business::BusinessQuotaManagementService& m_quotaService;
    };

    class PresentationChartUploadScreen {
    public:
        PresentationChartUploadScreen(Business::BusinessChartTemplateProvider& templateProvider, Business::BusinessHighchartsGenerator& chartGenerator);
        void displayUploadForm();
        void handleTemplateDownloadRequest(const std::string& chartType);
        void handleCsvFileUpload(const std::string& userId, const std::string& chartType, const std::string& csvContent);
    private:
        Business::BusinessChartTemplateProvider& m_templateProvider;
        Business::BusinessHighchartsGenerator& m_chartGenerator;
    };

    class PresentationChartActionHandler {
    public:
        explicit PresentationChartActionHandler(Business::BusinessChartManagementService& chartService);
        void handleDownloadRequest(const std::string& chartId, const std::string& format);
        void handleDeleteRequest(const std::string& chartId);
    private:
        Business::BusinessChartManagementService& m_chartService;
    };

    class PresentationQuotaPurchaseScreen {
    public:
        explicit PresentationQuotaPurchaseScreen(Business::BusinessQuotaManagementService& quotaService);
        void displayQuotaOptions();
        void handlePurchaseRequest(const std::string& userId, int amount, const std::string& paymentToken);
    private:
        Business::BusinessQuotaManagementService& m_quotaService;
    };

    // Main application controller to orchestrate navigation and overall flow.
    class PresentationApplicationController {
    public:
        PresentationApplicationController(
            PresentationLoginScreen& loginScreen,
            PresentationDashboardScreen& dashboardScreen,
            PresentationProfileScreen& profileScreen,
            PresentationChartUploadScreen& chartUploadScreen,
            PresentationChartActionHandler& chartActionHandler,
            PresentationQuotaPurchaseScreen& quotaPurchaseScreen
        );
        void startApplication();
        void navigateTo(const std::string& screenName);
        void setCurrentUser(const std::string& userId);
        std::string getCurrentUserId() const;
    private:
        PresentationLoginScreen& m_loginScreen;
        PresentationDashboardScreen& m_dashboardScreen;
        PresentationProfileScreen& m_profileScreen;
        PresentationChartUploadScreen& m_chartUploadScreen;
        PresentationChartActionHandler& m_chartActionHandler;
        PresentationQuotaPurchaseScreen& m_quotaPurchaseScreen;
        std::string m_currentUserId; // Stores the ID of the currently logged-in user
    };
} // namespace Presentation