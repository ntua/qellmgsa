#ifndef MICROSERVICES_CLASS_DIAGRAM_HPP
#define MICROSERVICES_CLASS_DIAGRAM_HPP

#include <string>
#include <vector>
#include <map>
#include <chrono> // For std::chrono::system_clock::time_point

// Forward declarations for cross-namespace dependencies
namespace AuthenticationService { class AuthToken; }
namespace AuthenticationService { struct GoogleProfileInfo; }

namespace UserProfileService { class UserProfile; }
namespace UserProfileService { class UserProfileService; }

namespace QuotaService { class QuotaService; }

namespace ChartStorageService { class ChartMetadata; }
namespace ChartStorageService { class ChartStorageService; }

namespace ChartTemplateService { class ChartTemplateService; }
namespace ChartTemplateService { class ChartTemplate; }

// --- AuthenticationService Microservice ---
namespace AuthenticationService {

// Data structure for Google profile information obtained after authentication
struct GoogleProfileInfo {
    std::string m_id;
    std::string m_name;
    std::string m_email;
    std::string m_profilePictureUrl;
};

// Represents an internal authentication token
class AuthToken {
public:
    std::string m_tokenString;
    std::string m_userId;
    std::chrono::system_clock::time_point m_expirationTimestamp;

    // Methods
    bool isValid() const;
};

// Handles interaction with Google OAuth for user authentication
class GoogleAuthenticator {
public:
    // Methods
    GoogleProfileInfo verifyGoogleToken(const std::string& googleToken);

private:
    // Attributes
    std::string m_googleClientId;
    std::string m_googleClientSecret;
};

// Manages user sessions after successful authentication
class UserSessionManager {
public:
    // Methods
    AuthToken createSession(const std::string& userId);
    void invalidateSession(const AuthToken& token);
    std::string getSessionUser(const AuthToken& token) const;

private:
    // Attributes
    std::map<std::string, AuthToken> m_activeSessions; // tokenString -> AuthToken
};

// Generates and validates internal authentication tokens
class AuthTokenGenerator {
public:
    // Methods
    AuthToken generateToken(const std::string& userId);
    bool validateToken(const AuthToken& token) const;

private:
    // Attributes
    std::string m_secretKey;
    int m_expirationTimeSeconds;
};

// Main entry point for authentication operations
class AuthService {
public:
    // Methods
    AuthToken authenticateUser(const std::string& googleToken);
    bool validateAuthToken(const AuthToken& token);
    void logoutUser(const AuthToken& token);

    // Associations
    GoogleAuthenticator* p_googleAuthenticator;
    UserSessionManager* p_userSessionManager;
    AuthTokenGenerator* p_authTokenGenerator;
    UserProfileService::UserProfileService* p_userProfileService; // Cross-namespace dependency

private:
    // Attributes
    // (No specific attributes for AuthService itself, relies on components)
};

} // namespace AuthenticationService

// --- UserProfileService Microservice ---
namespace UserProfileService {

// Represents a user's profile data
class UserProfile {
public:
    std::string m_userId;
    std::string m_name;
    std::string m_email;
    std::string m_profilePictureUrl;
    std::chrono::system_clock::time_point m_accountCreationTimestamp;
    std::chrono::system_clock::time_point m_lastLoginTimestamp;

    // Methods
    void updateLastLoginTimestamp();
};

// Handles persistence of user profiles
class UserProfileRepository {
public:
    // Methods
    void save(const UserProfile& profile);
    UserProfile findById(const std::string& userId);
    bool exists(const std::string& userId);

private:
    // Attributes
    // (e.g., database connection details)
};

// Logs user activity like login and account creation
class UserActivityLogger {
public:
    // Methods
    void logLogin(const std::string& userId);
    void logCreation(const std::string& userId);

private:
    // Attributes
    // (e.g., logging mechanism)
};

// Manages user profile data
class UserProfileService {
public:
    // Methods
    UserProfile createUserProfile(const std::string& userId, const AuthenticationService::GoogleProfileInfo& info);
    UserProfile getUserProfile(const std::string& userId);
    void updateUserProfile(const UserProfile& profile);

    // Associations
    UserProfileRepository* p_userProfileRepository;
    UserActivityLogger* p_userActivityLogger;
    QuotaService::QuotaService* p_quotaService; // Cross-namespace dependency

private:
    // Attributes
    // (No specific attributes for UserProfileService itself, relies on components)
};

} // namespace UserProfileService

// --- QuotaService Microservice ---
namespace QuotaService {

// Represents a user's remaining chart creation quota
class UserQuota {
public:
    std::string m_userId;
    int m_remainingCharts;

    // Methods
    bool canDeduct(int amount) const;
    void deduct(int amount);
    void add(int amount);
};

// Records changes to user quotas
class QuotaTransaction {
public:
    std::string m_transactionId;
    std::string m_userId;
    int m_amount;
    std::string m_type; // e.g., "DEDUCT", "ADD", "PURCHASE"
    std::chrono::system_clock::time_point m_timestamp;

    // Methods
    // (No specific methods beyond constructor/getters for a data class)
};

// Handles persistence of user quotas and transactions
class QuotaRepository {
public:
    // Methods
    UserQuota findByUserId(const std::string& userId);
    void save(const UserQuota& quota);
    void addTransaction(const QuotaTransaction& transaction);
    bool exists(const std::string& userId);

private:
    // Attributes
    // (e.g., database connection details)
};

// Manages quota allocation, deduction, and retrieval
class QuotaService {
public:
    // Methods
    bool deductQuota(const std::string& userId, int amount);
    void addQuota(const std::string& userId, int amount);
    int getRemainingQuota(const std::string& userId);

    // Associations
    QuotaRepository* p_quotaRepository;
    UserProfileService::UserProfileService* p_userProfileService; // Cross-namespace dependency (for initial quota setup)

private:
    // Attributes
    int m_defaultInitialQuota;
};

} // namespace QuotaService

// --- PaymentService Microservice ---
namespace PaymentService {

// Represents a link for payment (e.g., a URL to a payment gateway checkout page)
class PaymentLink {
public:
    std::string m_url;
    std::string m_transactionId;

    // Methods
    // (No specific methods beyond constructor/getters for a data class)
};

// Data received from a payment gateway callback/webhook
class PaymentCallbackData {
public:
    std::string m_transactionId;
    std::string m_status; // e.g., "SUCCESS", "FAILED", "PENDING"
    std::string m_userId;
    double m_amountPaid;
    int m_quotaAmount; // Quota units purchased

    // Methods
    // (No specific methods beyond constructor/getters for a data class)
};

// Abstract base class for interacting with external payment gateways
class PaymentGatewayAdapter {
public:
    // Methods
    virtual PaymentLink createPaymentIntent(const std::string& userId, double amount, const std::string& currency) = 0;
    virtual PaymentCallbackData processWebhook(const std::string& payload) = 0;
    virtual ~PaymentGatewayAdapter() = default; // Virtual destructor for base class
};

// Concrete implementation for a specific payment gateway (e.g., Stripe)
class StripePaymentGateway : public PaymentGatewayAdapter {
public:
    // Methods
    PaymentLink createPaymentIntent(const std::string& userId, double amount, const std::string& currency) override;
    PaymentCallbackData processWebhook(const std::string& payload) override;

private:
    // Attributes
    std::string m_apiKey;
    std::string m_webhookSecret;
};

// Processes payment transactions and updates user quotas
class TransactionProcessor {
public:
    // Methods
    bool processSuccessfulPayment(const PaymentCallbackData& data);

    // Associations
    QuotaService::QuotaService* p_quotaService; // Cross-namespace dependency

private:
    // Attributes
    // (No specific attributes for TransactionProcessor itself)
};

// Orchestrates payment processing for quota purchases
class PaymentService {
public:
    // Methods
    PaymentLink initiateQuotaPurchase(const std::string& userId, int quotaAmount, double price);
    bool handlePaymentCallback(const PaymentCallbackData& data);

    // Associations
    PaymentGatewayAdapter* p_paymentGatewayAdapter;
    TransactionProcessor* p_transactionProcessor;
    QuotaService::QuotaService* p_quotaService; // Cross-namespace dependency

private:
    // Attributes
    std::string m_currency;
};

} // namespace PaymentService

// --- ChartTemplateService Microservice ---
namespace ChartTemplateService {

// Defines a column's properties within a CSV template
class TemplateColumn {
public:
    std::string m_name;
    std::string m_dataType; // e.g., "STRING", "NUMBER", "DATE"
    bool m_isMandatory;

    // Methods
    // (No specific methods beyond constructor/getters for a data class)
};

// Represents a specific chart template, including its CSV structure
class ChartTemplate {
public:
    std::string m_chartType;
    std::string m_description;
    std::vector<TemplateColumn> m_csvStructure;
    std::string m_sampleCsvData; // A small example CSV string

    // Methods
    // (No specific methods beyond constructor/getters for a data class)
};

// Generates CSV templates based on chart types
class TemplateGenerator {
public:
    // Methods
    std::string generateCsvTemplate(const ChartTemplate& chartTemplate);

private:
    // Attributes
    // (e.g., template formatting logic)
};

// Stores and retrieves chart template definitions
class TemplateRepository {
public:
    // Methods
    ChartTemplate findByChartType(const std::string& chartType);
    std::vector<std::string> findAllChartTypes();

private:
    // Attributes
    // (e.g., database connection or file system path for templates)
};

// Provides access to chart templates and their generation
class ChartTemplateService {
public:
    // Methods
    ChartTemplate getTemplate(const std::string& chartType);
    std::string downloadTemplateCsv(const std::string& chartType);
    std::vector<std::string> listAvailableTemplates();

    // Associations
    TemplateRepository* p_templateRepository;
    TemplateGenerator* p_templateGenerator;

private:
    // Attributes
    // (No specific attributes for ChartTemplateService itself)
};

} // namespace ChartTemplateService

// --- ChartGenerationService Microservice ---
namespace ChartGenerationService {

// Represents the result of CSV validation
class ValidationResult {
public:
    bool m_isValid;
    std::vector<std::string> m_errors;

    // Methods
    // (No specific methods beyond constructor/getters for a data class)
};

// Defines a specific validation rule for CSV data
class ValidationRule {
public:
    std::string m_name;
    std::string m_description;
    // Placeholder for a function pointer or a strategy pattern interface
    // void (*m_ruleFunction)(const std::string& cellValue, const ChartTemplateService::TemplateColumn& column);

    // Methods
    // (No specific methods beyond constructor/getters for a data class)
};

// Represents processed chart data ready for a charting library
class ChartData {
public:
    std::vector<std::map<std::string, std::string>> m_seriesData; // Data points for chart series
    std::map<std::string, std::string> m_chartOptions; // Highcharts-specific options

    // Methods
    // (No specific methods beyond constructor/getters for a data class)
};

// Data structure for a chart generation request
class ChartGenerationRequest {
public:
    std::string m_userId;
    std::string m_chartType;
    std::string m_csvData;
    std::vector<std::string> m_outputFormats; // e.g., "PDF", "PNG", "SVG", "HTML"

    // Methods
    // (No specific methods beyond constructor/getters for a data class)
};

// Handles receiving and temporarily storing uploaded CSV files
class CSVUploader {
public:
    // Methods
    std::string uploadFile(const std::string& fileContent); // Returns temp file path or ID

private:
    // Attributes
    std::string m_tempStoragePath;
};

// Validates uploaded CSV files against template structure and data types
class CSVValidator {
public:
    // Methods
    ValidationResult validate(const std::string& csvContent, const ChartTemplateService::ChartTemplate& chartTemplate);

private:
    // Attributes
    std::vector<ValidationRule> m_validationRules;
};

// Transforms validated CSV data into a format suitable for Highcharts
class ChartDataProcessor {
public:
    // Methods
    ChartData process(const std::string& csvContent, const ChartTemplateService::ChartTemplate& chartTemplate);

private:
    // Attributes
    // (e.g., data parsing logic)
};

// Adapts to the Highcharts library/API for chart configuration
class HighchartsAdapter {
public:
    // Methods
    std::string generateChartJson(const ChartData& data); // Returns Highcharts JSON config

private:
    // Attributes
    // (e.g., Highcharts library specific configurations)
};

// Uses HighchartsAdapter to render chart output in various formats
class ChartGenerator {
public:
    // Methods
    std::map<std::string, std::string> renderChart(const std::string& highchartsJson, const std::vector<std::string>& formats); // format -> content

    // Associations
    HighchartsAdapter* p_highchartsAdapter;

private:
    // Attributes
    // (e.g., Highcharts export server URL or local rendering engine)
};

// Orchestrates the chart generation process from upload to saving
class ChartGenerationService {
public:
    // Methods
    ChartStorageService::ChartMetadata generateChart(const ChartGenerationRequest& request);

    // Associations
    CSVUploader* p_csvUploader;
    CSVValidator* p_csvValidator;
    ChartDataProcessor* p_chartDataProcessor;
    HighchartsAdapter* p_highchartsAdapter;
    ChartGenerator* p_chartGenerator;
    ChartTemplateService::ChartTemplateService* p_chartTemplateService; // Cross-namespace dependency
    ChartStorageService::ChartStorageService* p_chartStorageService; // Cross-namespace dependency
    QuotaService::QuotaService* p_quotaService; // Cross-namespace dependency

private:
    // Attributes
    // (No specific attributes for ChartGenerationService itself)
};

} // namespace ChartGenerationService

// --- ChartStorageService Microservice ---
namespace ChartStorageService {

// Stores metadata about a saved chart
class ChartMetadata {
public:
    std::string m_chartId;
    std::string m_userId;
    std::string m_chartType;
    std::chrono::system_clock::time_point m_creationTimestamp;
    std::vector<std::string> m_availableFormats; // e.g., "PDF", "PNG", "SVG", "HTML"
    std::string m_basePath; // Base path where chart files are stored

    // Methods
    // (No specific methods beyond constructor/getters for a data class)
};

// Handles file system operations for charts
class ChartFileManager {
public:
    // Methods
    void saveFile(const std::string& path, const std::string& content);
    std::string readFile(const std::string& path);
    void deleteFile(const std::string& path);
    void createDirectory(const std::string& path);

private:
    // Attributes
    std::string m_baseStorageDirectory;
};

// Converts chart output to different formats (if not handled by ChartGenerator)
class ChartFileConverter {
public:
    // Methods
    std::string convert(const std::string& sourceContent, const std::string& sourceFormat, const std::string& targetFormat);

private:
    // Attributes
    // (e.g., external conversion tool integration)
};

// Handles persistence of chart metadata
class ChartStorageRepository {
public:
    // Methods
    void save(const ChartMetadata& metadata);
    ChartMetadata findById(const std::string& chartId);
    std::vector<ChartMetadata> findByUserId(const std::string& userId);
    void deleteById(const std::string& chartId);

private:
    // Attributes
    // (e.g., database connection details)
};

// Manages saving, retrieving, and deleting generated charts
class ChartStorageService {
public:
    // Methods
    ChartMetadata saveChart(const std::string& userId, const std::string& chartType, const std::map<std::string, std::string>& chartContents);
    std::string getChart(const std::string& chartId, const std::string& format);
    bool deleteChart(const std::string& chartId);
    std::vector<ChartMetadata> getChartsByUserId(const std::string& userId);

    // Associations
    ChartFileManager* p_chartFileManager;
    ChartFileConverter* p_chartFileConverter;
    ChartStorageRepository* p_chartStorageRepository;

private:
    // Attributes
    // (No specific attributes for ChartStorageService itself)
};

} // namespace ChartStorageService

// --- DashboardService Microservice ---
namespace DashboardService {

// Data structure for displaying dashboard information
class DashboardViewData {
public:
    UserProfileService::UserProfile m_userProfile; // Cross-namespace
    int m_remainingQuota;
    std::vector<ChartStorageService::ChartMetadata> m_chartHistory; // Cross-namespace

    // Methods
    // (No specific methods beyond constructor/getters for a data class)
};

// Retrieves and manages a user's chart history
class ChartHistoryManager {
public:
    // Methods
    std::vector<ChartStorageService::ChartMetadata> getHistory(const std::string& userId);

    // Associations
    ChartStorageService::ChartStorageService* p_chartStorageService; // Cross-namespace dependency

private:
    // Attributes
    // (No specific attributes for ChartHistoryManager itself)
};

// Generates small previews of charts
class ChartPreviewGenerator {
public:
    // Methods
    std::string generatePreview(const ChartStorageService::ChartMetadata& metadata); // Returns image/svg content

    // Associations
    ChartStorageService::ChartStorageService* p_chartStorageService; // Cross-namespace dependency

private:
    // Attributes
    // (e.g., thumbnail generation library)
};

// Provides user dashboard functionality
class DashboardService {
public:
    // Methods
    DashboardViewData getUserDashboard(const std::string& userId);
    std::string getChartPreview(const std::string& chartId);
    std::string downloadChart(const std::string& chartId, const std::string& format);
    bool deleteUserChart(const std::string& chartId);

    // Associations
    ChartHistoryManager* p_chartHistoryManager;
    ChartPreviewGenerator* p_chartPreviewGenerator;
    UserProfileService::UserProfileService* p_userProfileService; // Cross-namespace dependency
    QuotaService::QuotaService* p_quotaService; // Cross-namespace dependency
    ChartStorageService::ChartStorageService* p_chartStorageService; // Cross-namespace dependency

private:
    // Attributes
    // (No specific attributes for DashboardService itself)
};

} // namespace DashboardService

#endif // MICROSERVICES_CLASS_DIAGRAM_HPP