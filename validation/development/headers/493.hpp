#ifndef CHART_GENERATOR_SYSTEM_HPP
#define CHART_GENERATOR_SYSTEM_HPP

#include <string>
#include <vector>
#include <map>
#include <chrono> // For timestamps

// Forward declarations for cross-namespace dependencies
namespace Data {
    class DataUserProfile;
    class DataChartRecord;
    class DataQuotaPackage;
    class DataTransactionRecord;
    class DataChartStorage;
    class DataGoogleAuthToken;
}

namespace Business {
    class BusinessAuthManager;
    class BusinessUserProfileService;
    class BusinessChartTemplateService;
    class BusinessCsvValidator;
    class BusinessChartGenerator;
    class BusinessChartSaver;
    class BusinessQuotaManager;
    class BusinessPaymentGateway; // Interface
    class BusinessStripePaymentGateway; // Implementation
    class BusinessQuotaPurchaseService;
    class BusinessChartHistoryService;
    class BusinessChartManagementService;
}

namespace Presentation {
    class PresentationMainApp;
    class PresentationLoginView;
    class PresentationDashboardView;
    class PresentationProfileView;
    class PresentationChartUploadView;
    class PresentationTemplateDownloadView;
    class PresentationQuotaPurchaseView;
    class PresentationAuthController;
    class PresentationChartController;
    class PresentationProfileController;
    class PresentationQuotaController;
}

// Global Enums for common types
enum class ChartType {
    BasicLine,
    LineWithAnnotations,
    BasicColumn,
    Unknown
};

enum class ChartFormat {
    PDF,
    PNG,
    SVG,
    HTML,
    Unknown
};

enum class ValidationStatus {
    Success,
    InvalidStructure,
    InvalidDataType,
    MissingMandatoryData,
    UnknownError
};

// --- Data Layer ---
namespace Data {

// Represents a user's profile data stored in the data layer.
class DataUserProfile {
public:
    std::string userId;
    std::string googleId;
    std::string name;
    std::string profilePictureUrl;
    std::string email;
    int remainingQuota;
    std::chrono::system_clock::time_point accountCreationTimestamp;
    std::chrono::system_clock::time_point lastLoginTimestamp;

    DataUserProfile();
    bool save();
    bool load(const std::string& userId);
    bool update();
};

// Represents a record of a generated chart stored in the data layer.
class DataChartRecord {
public:
    std::string chartId;
    std::string userId;
    ChartType chartType;
    std::string csvDataRef; // Reference to the uploaded CSV data (e.g., file path or hash)
    std::vector<ChartFormat> generatedFormats;
    std::string previewUrl; // URL or path to a small preview image
    std::chrono::system_clock::time_point creationTimestamp;

    DataChartRecord();
    bool save();
    bool load(const std::string& chartId);
    std::vector<DataChartRecord> loadByUser(const std::string& userId);
    bool deleteRecord(const std::string& chartId);
};

// Represents a package of quotas available for purchase.
class DataQuotaPackage {
public:
    std::string packageId;
    std::string name;
    std::string description;
    double price;
    int quotaAmount;

    DataQuotaPackage();
    std::vector<DataQuotaPackage> loadAll();
    bool load(const std::string& packageId);
};

// Represents a transaction record for quota purchases.
class DataTransactionRecord {
public:
    std::string transactionId;
    std::string userId;
    std::string packageId;
    double amountPaid;
    std::string paymentGatewayRef; // Reference from the payment gateway (e.g., Stripe charge ID)
    std::chrono::system_clock::time_point transactionTimestamp;
    std::string status; // e.g., "completed", "pending", "failed"

    DataTransactionRecord();
    bool save();
    bool load(const std::string& transactionId);
    std::vector<DataTransactionRecord> loadByUser(const std::string& userId);
};

// Manages the storage and retrieval of chart files (PDF, PNG, SVG, HTML).
class DataChartStorage {
public:
    DataChartStorage();
    std::string saveChartFile(const std::string& chartId, ChartFormat format, const std::string& fileData);
    std::string loadChartFile(const std::string& chartId, ChartFormat format);
    bool deleteChartFile(const std::string& chartId, ChartFormat format);
    bool deleteAllChartFiles(const std::string& chartId);
};

// Stores Google authentication tokens for users.
class DataGoogleAuthToken {
public:
    std::string userId;
    std::string accessToken;
    std::string refreshToken;
    std::chrono::system_clock::time_point expiryTimestamp;

    DataGoogleAuthToken();
    bool save();
    bool load(const std::string& userId);
    bool update();
};

} // namespace Data

// --- Business Layer ---
namespace Business {

// Manages user authentication via Google and user session.
class BusinessAuthManager {
public:
    BusinessAuthManager(Data::DataUserProfile& userProfileData, Data::DataGoogleAuthToken& authTokenData);
    std::string authenticateWithGoogle(const std::string& googleAuthCode); // Returns userId on success
    bool logout(const std::string& userId);
    Data::DataUserProfile getLoggedInUser(const std::string& userId);
private:
    Data::DataUserProfile& m_userProfileData;
    Data::DataGoogleAuthToken& m_authTokenData;
};

// Provides services related to user profiles.
class BusinessUserProfileService {
public:
    BusinessUserProfileService(Data::DataUserProfile& userProfileData);
    Data::DataUserProfile getUserProfile(const std::string& userId);
    bool updateUserProfile(const std::string& userId, const Data::DataUserProfile& profileData);
private:
    Data::DataUserProfile& m_userProfileData;
};

// Provides CSV templates for different chart types.
class BusinessChartTemplateService {
public:
    BusinessChartTemplateService();
    std::string getTemplate(ChartType type);
};

// Validates uploaded CSV files against predefined structures and data types.
class BusinessCsvValidator {
public:
    BusinessCsvValidator();
    ValidationStatus validateCsv(ChartType type, const std::string& csvContent, std::string& errorMessage);
};

// Generates charts using Highcharts based on validated CSV data.
class BusinessChartGenerator {
public:
    BusinessChartGenerator(BusinessChartSaver& chartSaver, BusinessQuotaManager& quotaManager, Data::DataChartRecord& chartRecordData);
    std::string generateChart(const std::string& userId, ChartType type, const std::string& csvData, const std::vector<ChartFormat>& formatsToSave); // Returns chartId
private:
    BusinessChartSaver& m_chartSaver;
    BusinessQuotaManager& m_quotaManager;
    Data::DataChartRecord& m_chartRecordData;
};

// Saves generated chart files to storage and records chart metadata.
class BusinessChartSaver {
public:
    BusinessChartSaver(Data::DataChartStorage& chartStorageData, Data::DataChartRecord& chartRecordData);
    bool saveChart(const std::string& chartId, const std::string& userId, ChartType type, const std::map<ChartFormat, std::string>& chartDataMap);
private:
    Data::DataChartStorage& m_chartStorageData;
    Data::DataChartRecord& m_chartRecordData;
};

// Manages user quotas for chart creation.
class BusinessQuotaManager {
public:
    BusinessQuotaManager(Data::DataUserProfile& userProfileData);
    bool chargeQuota(const std::string& userId, int amount);
    bool addQuota(const std::string& userId, int amount);
    int getRemainingQuota(const std::string& userId);
private:
    Data::DataUserProfile& m_userProfileData;
};

// Abstract interface for payment gateway integration.
class BusinessPaymentGateway {
public:
    virtual ~BusinessPaymentGateway() = default;
    virtual std::string processPayment(const std::string& userId, const std::string& packageId, double amount) = 0; // Returns transactionRef
    virtual std::string getGatewayName() const = 0;
};

// Concrete implementation of a payment gateway (e.g., Stripe).
class BusinessStripePaymentGateway : public BusinessPaymentGateway {
public:
    BusinessStripePaymentGateway(Data::DataTransactionRecord& transactionRecordData);
    std::string processPayment(const std::string& userId, const std::string& packageId, double amount) override;
    std::string getGatewayName() const override;
private:
    Data::DataTransactionRecord& m_transactionRecordData;
};

// Manages the purchase of quota packages.
class BusinessQuotaPurchaseService {
public:
    BusinessQuotaPurchaseService(Data::DataQuotaPackage& quotaPackageData, BusinessPaymentGateway& paymentGateway, BusinessQuotaManager& quotaManager, Data::DataTransactionRecord& transactionRecordData);
    std::vector<Data::DataQuotaPackage> getAvailableQuotaPackages();
    bool purchaseQuota(const std::string& userId, const std::string& packageId);
private:
    Data::DataQuotaPackage& m_quotaPackageData;
    BusinessPaymentGateway& m_paymentGateway;
    BusinessQuotaManager& m_quotaManager;
    Data::DataTransactionRecord& m_transactionRecordData;
};

// Provides historical data and previews of user-generated charts.
class BusinessChartHistoryService {
public:
    BusinessChartHistoryService(Data::DataChartRecord& chartRecordData, Data::DataChartStorage& chartStorageData);
    std::vector<Data::DataChartRecord> getChartHistory(const std::string& userId);
    std::string getChartPreview(const std::string& chartId); // Returns URL/path to preview
private:
    Data::DataChartRecord& m_chartRecordData;
    Data::DataChartStorage& m_chartStorageData;
};

// Manages operations like downloading and deleting user charts.
class BusinessChartManagementService {
public:
    BusinessChartManagementService(Data::DataChartRecord& chartRecordData, Data::DataChartStorage& chartStorageData);
    std::string downloadChart(const std::string& chartId, ChartFormat format); // Returns file data or URL
    bool deleteChart(const std::string& chartId);
private:
    Data::DataChartRecord& m_chartRecordData;
    Data::DataChartStorage& m_chartStorageData;
};

} // namespace Business

// --- Presentation Layer ---
namespace Presentation {

// The main application class, orchestrates views and controllers.
class PresentationMainApp {
public:
    PresentationMainApp(PresentationAuthController& authController, PresentationChartController& chartController, PresentationProfileController& profileController, PresentationQuotaController& quotaController);
    void run();
    void showLoginView();
    void showDashboardView(const std::string& userId);
private:
    PresentationAuthController& m_authController;
    PresentationChartController& m_chartController;
    PresentationProfileController& m_profileController;
    PresentationQuotaController& m_quotaController;
    std::string m_currentUserId;
};

// Handles user login/logout UI and interaction with the auth controller.
class PresentationLoginView {
public:
    PresentationLoginView(PresentationAuthController& authController);
    void display();
    std::string getGoogleAuthCode(); // Simulates getting auth code from UI
private:
    PresentationAuthController& m_authController;
};

// Displays the dashboard with chart history and previews.
class PresentationDashboardView {
public:
    PresentationDashboardView(PresentationChartController& chartController, PresentationProfileController& profileController);
    void display(const std::string& userId, const std::vector<Data::DataChartRecord>& chartHistory, const Data::DataUserProfile& userProfilePreview);
    void showChartPreview(const std::string& chartId, const std::string& previewUrl);
    ChartFormat promptChartDownloadFormat(const std::string& chartId);
    bool confirmChartDelete(const std::string& chartId);
private:
    PresentationChartController& m_chartController;
    PresentationProfileController& m_profileController;
};

// Displays the user's profile information and remaining quotas.
class PresentationProfileView {
public:
    PresentationProfileView(PresentationProfileController& profileController, PresentationQuotaController& quotaController);
    void display(const Data::DataUserProfile& userProfile, const std::vector<Data::DataQuotaPackage>& availablePackages);
    std::string promptQuotaPurchase(const std::vector<Data::DataQuotaPackage>& availablePackages); // Returns packageId
private:
    PresentationProfileController& m_profileController;
    PresentationQuotaController& m_quotaController;
};

// Handles UI for uploading CSV files and selecting chart types.
class PresentationChartUploadView {
public:
    PresentationChartUploadView(PresentationChartController& chartController);
    void display();
    ChartType getChartTypeSelection();
    std::string getUploadedCsvFileContent();
    std::vector<ChartFormat> getDesiredOutputFormats();
private:
    PresentationChartController& m_chartController;
};

// Handles UI for downloading CSV templates.
class PresentationTemplateDownloadView {
public:
    PresentationTemplateDownloadView(PresentationChartController& chartController);
    void display();
    ChartType getChartTypeSelection();
    void saveTemplateToFile(const std::string& filename, const std::string& content);
private:
    PresentationChartController& m_chartController;
};

// Handles UI for purchasing quotas.
class PresentationQuotaPurchaseView {
public:
    PresentationQuotaPurchaseView(PresentationQuotaController& quotaController);
    void display(const std::vector<Data::DataQuotaPackage>& quotaPackages);
    std::string getSelectedPackageId();
    bool confirmPurchase(const std::string& packageId);
private:
    PresentationQuotaController& m_quotaController;
};

// Controller for authentication-related actions.
class PresentationAuthController {
public:
    PresentationAuthController(Business::BusinessAuthManager& authManager, Business::BusinessUserProfileService& userProfileService, PresentationMainApp& mainApp);
    void handleGoogleLogin(const std::string& googleAuthCode);
    void handleLogout(const std::string& userId);
private:
    Business::BusinessAuthManager& m_authManager;
    Business::BusinessUserProfileService& m_userProfileService;
    PresentationMainApp& m_mainApp; // To navigate views
};

// Controller for chart-related actions (generation, history, download, delete).
class PresentationChartController {
public:
    PresentationChartController(Business::BusinessChartTemplateService& templateService, Business::BusinessCsvValidator& csvValidator, Business::BusinessChartGenerator& chartGenerator, Business::BusinessChartHistoryService& historyService, Business::BusinessChartManagementService& managementService, PresentationMainApp& mainApp);
    void requestTemplateDownload(ChartType type);
    void uploadChartData(const std::string& userId, ChartType type, const std::string& csvFileContent, const std::vector<ChartFormat>& formats);
    std::vector<Data::DataChartRecord> displayUserCharts(const std::string& userId);
    std::string getChartPreview(const std::string& chartId);
    void downloadUserChart(const std::string& userId, const std::string& chartId, ChartFormat format);
    void deleteUserChart(const std::string& userId, const std::string& chartId);
private:
    Business::BusinessChartTemplateService& m_templateService;
    Business::BusinessCsvValidator& m_csvValidator;
    Business::BusinessChartGenerator& m_chartGenerator;
    Business::BusinessChartHistoryService& m_historyService;
    Business::BusinessChartManagementService& m_managementService;
    PresentationMainApp& m_mainApp;
};

// Controller for user profile-related actions.
class PresentationProfileController {
public:
    PresentationProfileController(Business::BusinessUserProfileService& userProfileService, PresentationMainApp& mainApp);
    Data::DataUserProfile displayUserProfile(const std::string& userId);
private:
    Business::BusinessUserProfileService& m_userProfileService;
    PresentationMainApp& m_mainApp;
};

// Controller for quota-related actions (display, purchase).
class PresentationQuotaController {
public:
    PresentationQuotaController(Business::BusinessQuotaPurchaseService& quotaPurchaseService, Business::BusinessQuotaManager& quotaManager, PresentationMainApp& mainApp);
    std::pair<Data::DataUserProfile, std::vector<Data::DataQuotaPackage>> displayQuotaInfo(const std::string& userId);
    void initiateQuotaPurchase(const std::string& userId, const std::string& packageId);
private:
    Business::BusinessQuotaPurchaseService& m_quotaPurchaseService;
    Business::BusinessQuotaManager& m_quotaManager;
    PresentationMainApp& m_mainApp;
};

} // namespace Presentation

#endif // CHART_GENERATOR_SYSTEM_HPP