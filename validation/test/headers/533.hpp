#include <string>
#include <vector>
#include <map>

// Forward declarations for cross-namespace dependencies
namespace UserManagementService {
    class UserManagementServiceUser;
    class UserManagementServiceAuthManager;
    class UserManagementServiceQuotaManager;
    class UserManagementServiceProfileRepository;
}

namespace ChartGenerationService {
    class ChartGenerationServiceChartGenerator;
    class ChartGenerationServiceCsvTemplateManager;
    class ChartGenerationServiceCsvValidator;
    class ChartGenerationServiceHighchartsAdapter;
    class ChartGenerationServiceChartFormatter;
    class ChartGenerationServiceTemplateRepository;
}

namespace ChartStorageService {
    class ChartStorageServiceChartManager;
    class ChartStorageServiceChartMetadata;
    class ChartStorageServiceChartRepository;
    class ChartStorageServiceFileStorageManager;
}

namespace PaymentService {
    class PaymentServiceQuotaPackage;
    class PaymentServicePaymentProcessor;
    class PaymentServiceTransaction;
    class PaymentServiceTransactionRepository;
    class PaymentServiceQuotaStoreManager;
    class PaymentServiceQuotaPackageRepository;
}

namespace APIGatewayService {
    class APIGatewayServiceGateway;
    class APIGatewayServiceRequestRouter;
    class APIGatewayServiceSecurityFilter;
    class APIGatewayServiceLoadBalancer;
}

namespace FrontendService {
    class FrontendServiceApp;
    class FrontendServiceApiClient;
    class FrontendServiceAuthPage;
    class FrontendServiceDashboardPage;
    class FrontendServiceChartGeneratorPage;
    class FrontendServiceQuotaStorePage;
}

// Microservice Definitions

namespace UserManagementService {

// Represents a user profile in the User Management Service.
class UserManagementServiceUser {
public:
    // Attributes
    std::string userId;
    std::string name;
    std::string profilePictureUrl;
    std::string email;
    int remainingQuota;
    std::string accountCreationTimestamp;
    std::string lastLoginTimestamp;

    // Methods
    void authenticateWithGoogle(const std::string& googleAuthCode);
    void getUserProfile(const std::string& userId);
    void updateQuota(int delta);
    void recordLogin();
};

// Manages Google OAuth authentication.
class UserManagementServiceAuthManager {
public:
    // Attributes
    std::string googleAuthApiUrl;

    // Methods
    std::string initiateOAuth();
    UserManagementServiceUser handleOAuthCallback(const std::string& callbackCode);
    bool validateToken(const std::string& token);
};

// Manages user quotas.
class UserManagementServiceQuotaManager {
public:
    // Methods
    int getRemainingQuota(const std::string& userId);
    void decrementQuota(const std::string& userId, int amount = 1);
    void incrementQuota(const std::string& userId, int amount);
};

// Repository for storing and retrieving user profiles.
class UserManagementServiceProfileRepository {
public:
    // Methods
    UserManagementServiceUser findUserById(const std::string& userId);
    void saveUser(const UserManagementServiceUser& user);
    void updateUser(const UserManagementServiceUser& user);
};

} // namespace UserManagementService

namespace ChartGenerationService {

// Orchestrates the chart generation process.
class ChartGenerationServiceChartGenerator {
public:
    // Associations: Uses ChartGenerationServiceCsvValidator, ChartGenerationServiceHighchartsAdapter, ChartGenerationServiceChartFormatter
    // Attributes
    ChartGenerationServiceCsvValidator* csvValidator;
    ChartGenerationServiceHighchartsAdapter* highchartsAdapter;
    ChartGenerationServiceChartFormatter* chartFormatter;
    UserManagementService::UserManagementServiceQuotaManager* quotaManager; // Cross-service dependency

    // Methods
    std::string generateChart(const std::string& userId, const std::string& chartType, const std::string& csvData);
    std::string getChartPreview(const std::string& chartType, const std::string& csvData);
};

// Manages CSV templates for different chart types.
class ChartGenerationServiceCsvTemplateManager {
public:
    // Associations: Uses ChartGenerationServiceTemplateRepository
    // Attributes
    ChartGenerationServiceTemplateRepository* templateRepository;

    // Methods
    std::string getTemplateForChartType(const std::string& chartType);
    std::vector<std::string> listSupportedChartTypes();
};

// Validates uploaded CSV files against predefined schemas.
class ChartGenerationServiceCsvValidator {
public:
    // Associations: Uses ChartGenerationServiceTemplateRepository
    // Attributes
    ChartGenerationServiceTemplateRepository* templateRepository;

    // Methods
    bool validateCsvHeaders(const std::string& chartType, const std::string& csvData);
    bool validateCsvDataTypes(const std::string& chartType, const std::string& csvData);
    bool validateCsvMandatoryFields(const std::string& chartType, const std::string& csvData);
};

// Adapts to the Highcharts library for rendering.
class ChartGenerationServiceHighchartsAdapter {
public:
    // Attributes
    std::string highchartsLibraryUrl; // URL or path to Highcharts rendering service/library

    // Methods
    std::string renderChartJson(const std::string& highchartsConfigJson);
};

// Converts generated charts into various output formats.
class ChartGenerationServiceChartFormatter {
public:
    // Methods
    std::string convertToPdf(const std::string& chartSvg);
    std::string convertToPng(const std::string& chartSvg);
    std::string convertToSvg(const std::string& highchartsConfigJson); // Highcharts can directly output SVG
    std::string convertToHtml(const std::string& highchartsConfigJson);
};

// Repository for storing chart templates and validation schemas.
class ChartGenerationServiceTemplateRepository {
public:
    // Methods
    std::string findTemplateByType(const std::string& chartType);
    std::string findSchemaByType(const std::string& chartType);
};

} // namespace ChartGenerationService

namespace ChartStorageService {

// Manages the storage, retrieval, and deletion of user-generated charts.
class ChartStorageServiceChartManager {
public:
    // Associations: Uses ChartStorageServiceChartRepository, ChartStorageServiceFileStorageManager
    // Attributes
    ChartStorageServiceChartRepository* chartRepository;
    ChartStorageServiceFileStorageManager* fileStorageManager;

    // Methods
    std::string saveChart(const std::string& userId, const std::string& chartType, const std::string& highchartsJson, const std::map<std::string, std::string>& formattedChartData);
    ChartStorageServiceChartMetadata getChartMetadata(const std::string& chartId);
    std::string getChartFile(const std::string& chartId, const std::string& format);
    void deleteChart(const std::string& chartId);
    std::vector<ChartStorageServiceChartMetadata> listUserCharts(const std::string& userId);
};

// Represents the metadata for a stored chart.
class ChartStorageServiceChartMetadata {
public:
    // Attributes
    std::string chartId;
    std::string userId;
    std::string chartType;
    std::string creationDate;
    std::string highchartsJson; // The JSON object used to generate the chart
    std::map<std::string, std::string> filePaths; // Map of format (e.g., "pdf", "png") to file path/URL

    // Methods
    std::string getPreviewUrl();
};

// Repository for storing and retrieving chart metadata.
class ChartStorageServiceChartRepository {
public:
    // Methods
    void saveMetadata(const ChartStorageServiceChartMetadata& metadata);
    ChartStorageServiceChartMetadata findMetadataById(const std::string& chartId);
    std::vector<ChartStorageServiceChartMetadata> findMetadataByUserId(const std::string& userId);
    void deleteMetadata(const std::string& chartId);
};

// Manages the physical storage and retrieval of chart files.
class ChartStorageServiceFileStorageManager {
public:
    // Methods
    std::string storeFile(const std::string& chartId, const std::string& format, const std::string& fileContent);
    std::string retrieveFile(const std::string& filePath);
    void deleteFile(const std::string& filePath);
};

} // namespace ChartStorageService

namespace PaymentService {

// Defines a quota package available for purchase.
class PaymentServiceQuotaPackage {
public:
    // Attributes
    std::string packageId;
    std::string name;
    int quotaAmount;
    double price;
};

// Integrates with external payment gateways.
class PaymentServicePaymentProcessor {
public:
    // Attributes
    std::string paymentGatewayApiUrl;

    // Methods
    std::string initiatePayment(const std::string& userId, const std::string& packageId, double amount);
    bool processPaymentCallback(const std::string& paymentGatewayResponse);
    bool validatePayment(const std::string& transactionId);
};

// Represents a record of a payment transaction.
class PaymentServiceTransaction {
public:
    // Attributes
    std::string transactionId;
    std::string userId;
    std::string packageId;
    double amount;
    std::string status; // e.g., "pending", "completed", "failed"
    std::string timestamp;
};

// Repository for storing and retrieving payment transactions.
class PaymentServiceTransactionRepository {
public:
    // Methods
    void saveTransaction(const PaymentServiceTransaction& transaction);
    PaymentServiceTransaction findTransactionById(const std::string& transactionId);
};

// Orchestrates the quota purchase workflow.
class PaymentServiceQuotaStoreManager {
public:
    // Associations: Uses PaymentServicePaymentProcessor, PaymentServiceQuotaPackageRepository, PaymentServiceTransactionRepository
    // Attributes
    PaymentServicePaymentProcessor* paymentProcessor;
    PaymentServiceQuotaPackageRepository* quotaPackageRepository;
    PaymentServiceTransactionRepository* transactionRepository;
    UserManagementService::UserManagementServiceQuotaManager* userQuotaManager; // Cross-service dependency

    // Methods
    std::vector<PaymentServiceQuotaPackage> listQuotaPackages();
    std::string purchaseQuotaPackage(const std::string& userId, const std::string& packageId);
    void handlePaymentSuccess(const std::string& transactionId);
    void handlePaymentFailure(const std::string& transactionId);
};

// Repository for storing and retrieving available quota packages.
class PaymentServiceQuotaPackageRepository {
public:
    // Methods
    std::vector<PaymentServiceQuotaPackage> findAllPackages();
    PaymentServiceQuotaPackage findPackageById(const std::string& packageId);
};

} // namespace PaymentService

namespace APIGatewayService {

// The main entry point for all client requests, routing them to appropriate microservices.
class APIGatewayServiceGateway {
public:
    // Associations: Uses APIGatewayServiceRequestRouter, APIGatewayServiceSecurityFilter, APIGatewayServiceLoadBalancer
    // Attributes
    APIGatewayServiceRequestRouter* router;
    APIGatewayServiceSecurityFilter* securityFilter;
    APIGatewayServiceLoadBalancer* loadBalancer;

    // Cross-service dependencies (for direct interaction or configuration)
    UserManagementService::UserManagementServiceAuthManager* authManager;
    ChartGenerationService::ChartGenerationServiceChartGenerator* chartGenerator;
    ChartStorageService::ChartStorageServiceChartManager* chartStorageManager;
    PaymentService::PaymentServiceQuotaStoreManager* quotaStoreManager;

    // Methods
    std::string handleRequest(const std::string& requestUrl, const std::string& requestBody, const std::map<std::string, std::string>& headers);
    std::string routeRequest(const std::string& path, const std::string& method, const std::string& payload);
    bool authenticateRequest(const std::string& token);
};

// Routes incoming requests to the correct microservice endpoint.
class APIGatewayServiceRequestRouter {
public:
    // Attributes
    std::map<std::string, std::string> serviceEndpoints; // Maps path patterns to service URLs

    // Methods
    std::string dispatchRequest(const std::string& path, const std::string& method, const std::string& payload);
};

// Applies security policies like authentication and authorization.
class APIGatewayServiceSecurityFilter {
public:
    // Associations: Uses UserManagementServiceAuthManager (for token validation)
    // Attributes
    UserManagementService::UserManagementServiceAuthManager* authManager;

    // Methods
    bool filterRequest(const std::string& requestToken);
};

// Distributes incoming requests across multiple instances of a microservice.
class APIGatewayServiceLoadBalancer {
public:
    // Methods
    std::string selectServiceInstance(const std::string& serviceName);
};

} // namespace APIGatewayService

namespace FrontendService {

// The main application component for the React frontend.
class FrontendServiceApp {
public:
    // Associations: Uses FrontendServiceApiClient
    // Attributes
    FrontendServiceApiClient* apiClient;

    // Methods
    void init();
    void render(); // Represents the rendering lifecycle of the React app
};

// Handles all client-side communication with the API Gateway.
class FrontendServiceApiClient {
public:
    // Attributes
    std::string apiGatewayUrl;

    // Methods
    std::string get(const std::string& path, const std::map<std::string, std::string>& params);
    std::string post(const std::string& path, const std::string& body);
    std::string uploadFile(const std::string& path, const std::string& fileContent, const std::string& fileName);
    std::string downloadFile(const std::string& path);
};

// Represents the authentication page/component.
class FrontendServiceAuthPage {
public:
    // Associations: Uses FrontendServiceApiClient
    // Attributes
    FrontendServiceApiClient* apiClient;

    // Methods
    void displayLoginButton();
    void handleLoginCallback(const std::string& authCode);
};

// Represents the user dashboard page/component.
class FrontendServiceDashboardPage {
public:
    // Associations: Uses FrontendServiceApiClient
    // Attributes
    FrontendServiceApiClient* apiClient;

    // Methods
    void displayProfile(const UserManagementService::UserManagementServiceUser& userProfile); // Cross-service data model
    void displayChartList(const std::vector<ChartStorageService::ChartStorageServiceChartMetadata>& charts); // Cross-service data model
    void handleChartDownload(const std::string& chartId, const std::string& format);
    void handleChartDelete(const std::string& chartId);
};

// Represents the chart generation page/component.
class FrontendServiceChartGeneratorPage {
public:
    // Associations: Uses FrontendServiceApiClient
    // Attributes
    FrontendServiceApiClient* apiClient;

    // Methods
    void displayChartTypes(const std::vector<std::string>& types);
    void handleTemplateDownload(const std::string& chartType);
    void handleCsvUpload(const std::string& chartType, const std::string& csvContent);
    void displayChartPreview(const std::string& chartSvg);
    void handleChartSave(const std::string& chartType, const std::string& csvContent);
};

// Represents the quota store page/component.
class FrontendServiceQuotaStorePage {
public:
    // Associations: Uses FrontendServiceApiClient
    // Attributes
    FrontendServiceApiClient* apiClient;

    // Methods
    void displayQuotaPackages(const std::vector<PaymentService::PaymentServiceQuotaPackage>& packages); // Cross-service data model
    void handlePurchase(const std::string& packageId);
};

} // namespace FrontendService