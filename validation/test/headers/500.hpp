#ifndef MYCHARTS_CLASS_DIAGRAM_HPP
#define MYCHARTS_CLASS_DIAGRAM_HPP

#include <string>
#include <vector>
#include <ctime> // For std::time_t

// Forward declarations for cross-namespace dependencies
// Presentation depends on Business
namespace Business {
    class BusinessUserManager;
    class BusinessChartManager;
    class BusinessQuotaManager;
    class BusinessTemplateService;
    class BusinessValidationService;
    class BusinessHighchartsService;
    enum class BusinessChartType; // Enum can be forward declared
}

// Business depends on Data
namespace Data {
    class DataUserRepository;
    class DataChartRepository;
    class DataTransactionRepository;
    class DataGoogleAuthClient;
    class DataHighchartsAPIClient;
    class DataPaymentGatewayClient;
    class DataUserProfile;
    class DataChartMetadata;
    class DataTransactionRecord;
    class DataCsvTemplate;
}

// Data Tier
namespace Data {

    // Represents the user profile data model
    class DataUserProfile {
    public:
        std::string name;
        std::string profilePictureUrl;
        std::string email;
        int remainingQuota;
        std::time_t accountCreationTimestamp;
        std::time_t lastLoginTimestamp;

        DataUserProfile();
        DataUserProfile(const std::string& name, const std::string& profilePictureUrl, const std::string& email,
                        int remainingQuota, std::time_t accountCreationTimestamp, std::time_t lastLoginTimestamp);
        
        const std::string& getName() const;
        const std::string& getProfilePictureUrl() const;
        const std::string& getEmail() const;
        int getRemainingQuota() const;
        std::time_t getAccountCreationTimestamp() const;
        std::time_t getLastLoginTimestamp() const;
        
        void setName(const std::string& name);
        void setProfilePictureUrl(const std::string& url);
        void setEmail(const std::string& email);
        void setRemainingQuota(int quota);
        void setAccountCreationTimestamp(std::time_t timestamp);
        void setLastLoginTimestamp(std::time_t timestamp);
    };

    // Represents chart metadata
    class DataChartMetadata {
    public:
        std::string chartId;
        std::string userId; // Foreign key to DataUserProfile
        std::string chartType;
        std::time_t creationDate;
        std::string highchartsJsonConfig; // JSON string for Highcharts configuration
        std::string pdfFilePath;
        std::string pngFilePath;
        std::string svgFilePath;
        std::string htmlFilePath;

        DataChartMetadata();
        DataChartMetadata(const std::string& chartId, const std::string& userId, const std::string& chartType,
                          std::time_t creationDate, const std::string& highchartsJsonConfig);
        
        const std::string& getChartId() const;
        const std::string& getUserId() const;
        const std::string& getChartType() const;
        std::time_t getCreationDate() const;
        const std::string& getHighchartsJsonConfig() const;
        const std::string& getPdfFilePath() const;
        const std::string& getPngFilePath() const;
        const std::string& getSvgFilePath() const;
        const std::string& getHtmlFilePath() const;
        
        void setChartId(const std::string& id);
        void setUserId(const std::string& id);
        void setChartType(const std::string& type);
        void setCreationDate(std::time_t date);
        void setHighchartsJsonConfig(const std::string& config);
        void setPdfFilePath(const std::string& path);
        void setPngFilePath(const std::string& path);
        void setSvgFilePath(const std::string& path);
        void setHtmlFilePath(const std::string& path);
    };

    // Represents a payment transaction record
    class DataTransactionRecord {
    public:
        std::string transactionId;
        std::string userId; // Foreign key to DataUserProfile
        int purchasedQuotas;
        double amount;
        std::time_t transactionTimestamp;
        std::string status; // e.g., "SUCCESS", "FAILED", "PENDING"

        DataTransactionRecord();
        DataTransactionRecord(const std::string& transactionId, const std::string& userId, int purchasedQuotas,
                              double amount, std::time_t transactionTimestamp, const std::string& status);
        
        const std::string& getTransactionId() const;
        const std::string& getUserId() const;
        int getPurchasedQuotas() const;
        double getAmount() const;
        std::time_t getTransactionTimestamp() const;
        const std::string& getStatus() const;
        
        void setTransactionId(const std::string& id);
        void setUserId(const std::string& id);
        void setPurchasedQuotas(int quotas);
        void setAmount(double amt);
        void setTransactionTimestamp(std::time_t timestamp);
        void setStatus(const std::string& status);
    };

    // Represents a CSV template structure
    class DataCsvTemplate {
    public:
        std::string chartType;
        std::vector<std::string> headers;
        std::vector<std::vector<std::string>> sampleData; // Example rows
        std::string formattingGuidelines;

        DataCsvTemplate();
        DataCsvTemplate(const std::string& chartType, const std::vector<std::string>& headers,
                        const std::vector<std::vector<std::string>>& sampleData, const std::string& guidelines);
        std::string toCsvString() const;
        
        const std::string& getChartType() const;
        const std::vector<std::string>& getHeaders() const;
        const std::vector<std::vector<std::string>>& getSampleData() const;
        const std::string& getFormattingGuidelines() const;
        
        void setChartType(const std::string& type);
        void setHeaders(const std::vector<std::string>& h);
        void setSampleData(const std::vector<std::vector<std::string>>& data);
        void setFormattingGuidelines(const std::string& guidelines);
    };

    // Manages persistence for DataUserProfile
    class DataUserRepository {
    public:
        DataUserRepository();
        DataUserProfile findUserById(const std::string& userId) const;
        DataUserProfile findUserByEmail(const std::string& email) const;
        void saveUser(const DataUserProfile& user);
        void updateUserQuota(const std::string& userId, int newQuota);
        void updateUserLoginTimestamp(const std::string& userId, std::time_t timestamp);
    };

    // Manages persistence for DataChartMetadata
    class DataChartRepository {
    public:
        DataChartRepository();
        void saveChart(const DataChartMetadata& chart);
        std::vector<DataChartMetadata> findChartsByUserId(const std::string& userId) const;
        DataChartMetadata findChartById(const std::string& chartId) const;
        void deleteChart(const std::string& chartId);
    };

    // Manages persistence for DataTransactionRecord
    class DataTransactionRepository {
    public:
        DataTransactionRepository();
        void saveTransaction(const DataTransactionRecord& transaction);
    };

    // Handles communication with Google OAuth API
    class DataGoogleAuthClient {
    public:
        DataGoogleAuthClient();
        std::string authenticateUser(const std::string& authCode); // Returns access token or similar
        DataUserProfile getUserProfileFromToken(const std::string& accessToken) const;
    };

    // Handles communication with Highcharts library/API for rendering
    class DataHighchartsAPIClient {
    public:
        DataHighchartsAPIClient();
        std::string renderChartSvg(const std::string& highchartsJsonConfig, const std::string& csvData) const;
        std::string renderChartPdf(const std::string& highchartsJsonConfig, const std::string& csvData) const;
        std::string renderChartPng(const std::string& highchartsJsonConfig, const std::string& csvData) const;
        std::string renderChartHtml(const std::string& highchartsJsonConfig, const std::string& csvData) const;
    };

    // Handles communication with external payment gateway
    class DataPaymentGatewayClient {
    public:
        DataPaymentGatewayClient();
        std::string initiatePayment(const std::string& userId, double amount, int quotas) const; // Returns payment URL or transaction ID
        bool verifyPayment(const std::string& transactionId) const;
    };

} // namespace Data

// Business Tier
namespace Business {

    // Enum for supported chart types
    enum class BusinessChartType {
        BASIC_LINE,
        LINE_WITH_ANNOTATIONS,
        BASIC_COLUMN,
        UNKNOWN
    };

    // Manages user-related business logic
    class BusinessUserManager {
    public:
        BusinessUserManager(Data::DataUserRepository& userRepo, Data::DataGoogleAuthClient& googleAuthClient);
        Data::DataUserProfile authenticateUser(const std::string& authCode);
        Data::DataUserProfile getOrCreateUser(const std::string& googleId, const std::string& email, const std::string& name, const std::string& profilePicUrl);
        void updateUserLoginTimestamp(const std::string& userId);
        Data::DataUserProfile getUserProfile(const std::string& userId) const;
        void updateUserQuota(const std::string& userId, int quotaChange); // Can be positive for increase, negative for decrease
        bool hasQuota(const std::string& userId) const;

    private:
        Data::DataUserRepository& userRepo;
        Data::DataGoogleAuthClient& googleAuthClient;
    };

    // Manages chart creation, storage, and retrieval
    class BusinessChartManager {
    public:
        BusinessChartManager(Data::DataChartRepository& chartRepo, Data::DataHighchartsAPIClient& highchartsClient,
                             BusinessUserManager& userManager, BusinessValidationService& validationService);
        std::string generateChart(const std::string& userId, BusinessChartType chartType, const std::string& csvData); // Returns Highcharts JSON config
        void saveChart(const std::string& userId, BusinessChartType chartType, const std::string& highchartsJsonConfig,
                       const std::string& svgContent, const std::string& pdfContent,
                       const std::string& pngContent, const std::string& htmlContent);
        std::vector<Data::DataChartMetadata> getChartsForUser(const std::string& userId) const;
        Data::DataChartMetadata getChartById(const std::string& chartId) const;
        void deleteChart(const std::string& chartId);
        std::string downloadChart(const std::string& chartId, const std::string& format) const; // format: "PDF", "PNG", "SVG", "HTML"

    private:
        Data::DataChartRepository& chartRepo;
        Data::DataHighchartsAPIClient& highchartsClient;
        BusinessUserManager& userManager;
        BusinessValidationService& validationService;
    };

    // Manages quota purchase and usage
    class BusinessQuotaManager {
    public:
        BusinessQuotaManager(Data::DataTransactionRepository& transactionRepo, Data::DataPaymentGatewayClient& paymentClient,
                             BusinessUserManager& userManager);
        std::string initiateQuotaPurchase(const std::string& userId, int quotasToPurchase, double amount); // Returns payment gateway URL
        bool completeQuotaPurchase(const std::string& userId, const std::string& transactionId, int purchasedQuotas, double amount);
        void decrementQuota(const std::string& userId);
        bool checkQuotaAvailability(const std::string& userId) const;

    private:
        Data::DataTransactionRepository& transactionRepo;
        Data::DataPaymentGatewayClient& paymentClient;
        BusinessUserManager& userManager;
    };

    // Validates CSV data
    class BusinessValidationService {
    public:
        BusinessValidationService();
        bool validateCsvHeaders(BusinessChartType chartType, const std::vector<std::string>& uploadedHeaders) const;
        bool validateCsvDataTypes(BusinessChartType chartType, const std::vector<std::vector<std::string>>& data) const;
        bool validateMandatoryFields(BusinessChartType chartType, const std::vector<std::vector<std::string>>& data) const;
        std::vector<std::string> getValidationErrors() const; // To return specific error messages

    private:
        mutable std::vector<std::string> validationErrors; // mutable to allow modification in const methods
        // Helper methods for specific chart type validations
        bool validateBasicLineHeaders(const std::vector<std::string>& headers) const;
        bool validateBasicLineData(const std::vector<std::vector<std::string>>& data) const;
        // ... similar for other chart types
    };

    // Orchestrates chart rendering using the Highcharts client
    class BusinessHighchartsService {
    public:
        BusinessHighchartsService(Data::DataHighchartsAPIClient& highchartsClient);
        std::string renderChartPreview(const std::string& highchartsJsonConfig, const std::string& csvData) const; // Returns SVG for preview
        std::string exportChart(const std::string& highchartsJsonConfig, const std::string& csvData, const std::string& format) const;

    private:
        Data::DataHighchartsAPIClient& highchartsClient;
    };

    // Provides CSV templates
    class BusinessTemplateService {
    public:
        BusinessTemplateService();
        Data::DataCsvTemplate getTemplateForChartType(BusinessChartType chartType) const;
        std::vector<BusinessChartType> getSupportedChartTypes() const;

    private:
        // Store predefined templates or logic to generate them
        std::vector<Data::DataCsvTemplate> templates;
        void initializeTemplates();
    };

} // namespace Business

// Presentation Tier
namespace Presentation {

    // Represents an uploaded CSV file in the presentation layer
    class PresentationCsvFile {
    public:
        std::string filename;
        std::string content;
        std::vector<std::vector<std::string>> parsedData; // Parsed content

        PresentationCsvFile();
        PresentationCsvFile(const std::string& filename, const std::string& content);
        bool parseContent(); // Parses content into parsedData
        const std::vector<std::vector<std::string>>& getParsedData() const;
    };

    // Represents a chart preview for display
    class PresentationChartPreview {
    public:
        std::string svgContent;
        std::string highchartsJsonConfig; // The configuration used to generate the preview

        PresentationChartPreview();
        PresentationChartPreview(const std::string& svgContent, const std::string& highchartsJsonConfig);
        const std::string& getSvgContent() const;
        const std::string& getHighchartsJsonConfig() const;
    };

    // Forward declarations for Presentation controllers/views
    class PresentationAuthenticationController;
    class PresentationDashboardView;
    class PresentationChartGeneratorView;
    class PresentationQuotaStoreView;
    class PresentationProfileView;

    // Main entry point for the UI
    class PresentationUserInterface {
    public:
        PresentationUserInterface(Business::BusinessUserManager& userManager,
                                  Business::BusinessChartManager& chartManager,
                                  Business::BusinessQuotaManager& quotaManager,
                                  Business::BusinessTemplateService& templateService,
                                  Business::BusinessValidationService& validationService,
                                  Business::BusinessHighchartsService& highchartsService);
        void startApplication();
        void navigateTo(const std::string& section);

    private:
        Business::BusinessUserManager& userManager;
        Business::BusinessChartManager& chartManager;
        Business::BusinessQuotaManager& quotaManager;
        Business::BusinessTemplateService& templateService;
        Business::BusinessValidationService& validationService;
        Business::BusinessHighchartsService& highchartsService;

        // These would typically be managed by the UI, but for the class diagram,
        // we can show their dependency on the business layer.
        // For a real UI, these might be separate classes instantiated by the main UI.
        // For this diagram, we can represent them as conceptual components or
        // directly embed their logic within the PresentationUserInterface for simplicity
        // or create separate controller classes. Let's create separate controller classes
        // to better reflect MVC-like separation within Presentation.
    };

    // Handles user login/logout
    class PresentationAuthenticationController {
    public:
        PresentationAuthenticationController(Business::BusinessUserManager& userManager);
        bool handleGoogleLogin(const std::string& authCode); // Returns true on success
        void handleLogout();
        std::string getCurrentUserId() const; // Returns ID of logged-in user

    private:
        Business::BusinessUserManager& userManager;
        std::string currentUserId; // Represents the currently logged-in user
    };

    // Displays user dashboard, chart history
    class PresentationDashboardView {
    public:
        PresentationDashboardView(Business::BusinessChartManager& chartManager,
                                  Business::BusinessUserManager& userManager,
                                  PresentationAuthenticationController& authController);
        void displayDashboard();
        void displayChartList(const std::string& userId, const std::vector<Data::DataChartMetadata>& charts);
        void displayNoChartsMessage();
        void handleChartSelection(const std::string& chartId);
        void handleDownloadChart(const std::string& chartId, const std::string& format);
        void handleDeleteChart(const std::string& chartId);

    private:
        Business::BusinessChartManager& chartManager;
        Business::BusinessUserManager& userManager;
        PresentationAuthenticationController& authController;
    };

    // Handles CSV upload and chart generation
    class PresentationChartGeneratorView {
    public:
        PresentationChartGeneratorView(Business::BusinessChartManager& chartManager,
                                       Business::BusinessTemplateService& templateService,
                                       Business::BusinessQuotaManager& quotaManager,
                                       Business::BusinessValidationService& validationService,
                                       Business::BusinessHighchartsService& highchartsService,
                                       PresentationAuthenticationController& authController);
        void displayChartTypes();
        void handleTemplateDownload(Business::BusinessChartType chartType);
        void handleCsvUpload(const PresentationCsvFile& csvFile, Business::BusinessChartType selectedChartType);
        void displayChartPreview(const PresentationChartPreview& preview);
        void confirmChartGeneration(const std::string& highchartsJsonConfig, const std::string& csvData, Business::BusinessChartType chartType);
        void displayValidationErrors(const std::vector<std::string>& errors);
        void displayQuotaExhausted();

    private:
        Business::BusinessChartManager& chartManager;
        Business::BusinessTemplateService& templateService;
        Business::BusinessQuotaManager& quotaManager;
        Business::BusinessValidationService& validationService;
        Business::BusinessHighchartsService& highchartsService;
        PresentationAuthenticationController& authController;
    };

    // Manages quota purchase
    class PresentationQuotaStoreView {
    public:
        PresentationQuotaStoreView(Business::BusinessQuotaManager& quotaManager,
                                   PresentationAuthenticationController& authController);
        void displayQuotaPackages();
        void handleQuotaSelection(int quotasToPurchase, double amount);
        void handlePurchaseConfirmation(const std::string& paymentGatewayUrl);
        void displayPaymentStatus(bool success, const std::string& message);

    private:
        Business::BusinessQuotaManager& quotaManager;
        PresentationAuthenticationController& authController;
    };

    // Displays user profile information
    class PresentationProfileView {
    public:
        PresentationProfileView(Business::BusinessUserManager& userManager,
                                PresentationAuthenticationController& authController);
        void displayProfileDetails();
        void displayProfileUnavailable();

    private:
        Business::BusinessUserManager& userManager;
        PresentationAuthenticationController& authController;
    };

} // namespace Presentation

#endif // MYCHARTS_CLASS_DIAGRAM_HPP