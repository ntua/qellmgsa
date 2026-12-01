#ifndef CHART_GENERATOR_MICROSERVICES_HPP
#define CHART_GENERATOR_MICROSERVICES_HPP

#include <string>
#include <vector>
#include <map>
#include <chrono> // For std::chrono::system_clock::time_point

// Forward declarations for cross-namespace dependencies
namespace UserProfile {
    class UserProfileData;
    class UserProfileManager;
}

namespace Quota {
    class QuotaManager;
}

namespace ChartTemplate {
    class ChartTemplateDefinition;
    enum class ChartType; // Forward declare enum
}

namespace ChartStorage {
    class ChartMetadata;
    class ChartStorageManager;
    class ChartFileAccessor;
}

namespace Billing {
    class BillingQuotaPurchase;
}

namespace ChartGeneration {
    enum class ChartOutputFormat; // Forward declare enum
}

// --- Identity Microservice ---
namespace Identity {

// Forward declarations within Identity namespace
class IdentityUserSession;

class IdentityGoogleAuthenticator {
public:
    // Authenticates a user using a Google token and returns basic profile info.
    // This method would interact with an external Google OAuth API.
    std::map<std::string, std::string> authenticate(const std::string& googleAuthToken);
    // Retrieves detailed Google profile information for a given user ID.
    std::map<std::string, std::string> getGoogleProfileInfo(const std::string& userId);
};

class IdentitySessionManager {
public:
    // Creates a new session for a given user ID, returning a session object.
    IdentityUserSession createSession(const std::string& userId);
    // Validates an existing session token.
    bool validateSession(const std::string& sessionToken);
    // Invalidate an active session, typically on logout.
    void invalidateSession(const std::string& sessionToken);
};

class IdentityUserSession {
public:
    std::string sessionId;
    std::string userId;
    std::chrono::system_clock::time_point creationTime;
    std::chrono::system_clock::time_point expirationTime;

    // Constructor
    IdentityUserSession(const std::string& sessionId, const std::string& userId,
                        std::chrono::system_clock::time_point creationTime,
                        std::chrono::system_clock::time_point expirationTime);
};

} // namespace Identity

// --- UserProfile Microservice ---
namespace UserProfile {

class UserProfileData {
public:
    std::string userId;
    std::string name;
    std::string profilePictureUrl;
    std::string email;
    std::chrono::system_clock::time_point accountCreationTimestamp;
    std::chrono::system_clock::time_point lastLoginTimestamp;

    // Constructor
    UserProfileData(const std::string& userId, const std::string& name,
                    const std::string& profilePictureUrl, const std::string& email,
                    std::chrono::system_clock::time_point accountCreationTimestamp,
                    std::chrono::system_clock::time_point lastLoginTimestamp);
};

class UserProfileManager {
public:
    // Creates a new user profile based on initial Google information.
    UserProfileData createUserProfile(const std::string& userId, const std::map<std::string, std::string>& googleProfileInfo);
    // Retrieves a user's profile data.
    UserProfileData getUserProfile(const std::string& userId);
    // Updates specific fields of a user's profile.
    void updateUserProfile(const std::string& userId, const std::map<std::string, std::string>& updates);
    // Deletes a user's profile.
    void deleteUserProfile(const std::string& userId);
    // Updates the last login timestamp for a user.
    void updateLastLogin(const std::string& userId);
};

} // namespace UserProfile

// --- Quota Microservice ---
namespace Quota {

enum class QuotaTransactionType {
    CHARGE,
    TOPUP
};

class QuotaTransaction {
public:
    std::string transactionId;
    std::string userId;
    int amount; // Amount of quota units
    QuotaTransactionType type;
    std::chrono::system_clock::time_point timestamp;

    // Constructor
    QuotaTransaction(const std::string& transactionId, const std::string& userId,
                     int amount, QuotaTransactionType type,
                     std::chrono::system_clock::time_point timestamp);
};

class QuotaManager {
public:
    // Retrieves the remaining quota for a user.
    int getRemainingQuota(const std::string& userId);
    // Charges a specified amount of quota from a user. Returns true if successful, false if not enough quota.
    bool chargeQuota(const std::string& userId, int amount);
    // Adds a specified amount of quota to a user's balance.
    void addQuota(const std::string& userId, int amount);
    // Checks if a user has enough quota for a given operation.
    bool hasEnoughQuota(const std::string& userId, int requiredAmount);
};

} // namespace Quota

// --- ChartTemplate Microservice ---
namespace ChartTemplate {

enum class ChartType {
    BASIC_LINE,
    LINE_WITH_ANNOTATIONS,
    BASIC_COLUMN
};

class ChartTemplateDefinition {
public:
    std::string templateId;
    ChartType chartType;
    std::string csvStructureSchema; // e.g., JSON schema describing expected CSV columns and types
    std::string description;
    std::string downloadUrl;

    // Constructor
    ChartTemplateDefinition(const std::string& templateId, ChartType chartType,
                            const std::string& csvStructureSchema, const std::string& description,
                            const std::string& downloadUrl);
};

class ChartTemplateProvider {
public:
    // Retrieves the template definition for a specific chart type.
    ChartTemplateDefinition getTemplate(ChartType chartType);
    // Lists all available chart templates.
    std::vector<ChartTemplateDefinition> listAvailableTemplates();
};

} // namespace ChartTemplate

// --- ChartGeneration Microservice ---
namespace ChartGeneration {

enum class ChartOutputFormat {
    PDF,
    PNG,
    SVG,
    HTML
};

class ChartGenerationRequest {
public:
    std::string requestId;
    std::string userId;
    ChartTemplate::ChartType chartType;
    std::string csvData; // Raw CSV content
    std::vector<ChartOutputFormat> outputFormats;

    // Constructor
    ChartGenerationRequest(const std::string& requestId, const std::string& userId,
                           ChartTemplate::ChartType chartType, const std::string& csvData,
                           const std::vector<ChartOutputFormat>& outputFormats);
};

class ChartGenerationOrchestrator {
public:
    // Orchestrates the entire chart generation process, including validation, rendering, and saving.
    // Returns a map of generated chart file URLs by format.
    std::map<ChartOutputFormat, std::string> generateChart(const ChartGenerationRequest& request);
    // Processes CSV upload, validates it, and prepares for chart generation.
    bool processCsvUpload(const std::string& userId, ChartTemplate::ChartType chartType, const std::string& csvData);
};

class ChartDataValidator {
public:
    // Validates uploaded CSV data against a template structure.
    bool validate(const std::string& csvData, const ChartTemplate::ChartTemplateDefinition& templateDefinition);
};

class HighchartsRenderer {
public:
    // Renders chart data into an SVG string using Highcharts configuration.
    std::string render(const std::string& chartDataJson, const std::string& chartTypeConfigJson);
};

class ChartFormatConverter {
public:
    // Converts an SVG chart string to PDF format.
    std::string convertToPdf(const std::string& chartSvg);
    // Converts an SVG chart string to PNG format.
    std::string convertToPng(const std::string& chartSvg);
    // Converts an SVG chart string to HTML format (e.g., embedding the chart).
    std::string convertToHtml(const std::string& chartSvg);
};

} // namespace ChartGeneration

// --- ChartStorage Microservice ---
namespace ChartStorage {

class ChartMetadata {
public:
    std::string chartId;
    std::string userId;
    ChartTemplate::ChartType chartType;
    std::chrono::system_clock::time_point generationTimestamp;
    std::string previewImageUrl; // URL to a small preview image (e.g., PNG thumbnail)
    std::vector<ChartGeneration::ChartOutputFormat> availableFormats;

    // Constructor
    ChartMetadata(const std::string& chartId, const std::string& userId,
                  ChartTemplate::ChartType chartType,
                  std::chrono::system_clock::time_point generationTimestamp,
                  const std::string& previewImageUrl,
                  const std::vector<ChartGeneration::ChartOutputFormat>& availableFormats);
};

class ChartStorageManager {
public:
    // Saves a generated chart along with its metadata.
    void saveChart(const std::string& chartId, const std::string& userId,
                   const std::map<ChartGeneration::ChartOutputFormat, std::string>& chartFiles,
                   const ChartMetadata& metadata);
    // Retrieves metadata for a specific chart.
    ChartMetadata getChartMetadata(const std::string& chartId);
    // Deletes a chart and all its associated files.
    void deleteChart(const std::string& chartId);
    // Lists all charts generated by a specific user.
    std::vector<ChartMetadata> listUserCharts(const std::string& userId);
};

class ChartFileAccessor {
public:
    // Retrieves the file content for a specific chart and format.
    std::string getChartFile(const std::string& chartId, ChartGeneration::ChartOutputFormat format);
    // Stores a chart file for a specific chart and format.
    void storeChartFile(const std::string& chartId, ChartGeneration::ChartOutputFormat format, const std::string& fileData);
    // Deletes all files associated with a chart.
    void deleteAllChartFiles(const std::string& chartId);
};

} // namespace ChartStorage

// --- Billing Microservice ---
namespace Billing {

enum class PaymentStatus {
    PENDING,
    COMPLETED,
    FAILED,
    REFUNDED
};

class BillingQuotaPurchase {
public:
    std::string purchaseId;
    std::string userId;
    double amountPaid; // Monetary amount
    int quotaAmountAdded; // Quota units added
    std::string paymentGatewayRef; // Reference ID from the payment gateway
    PaymentStatus status;
    std::chrono::system_clock::time_point timestamp;

    // Constructor
    BillingQuotaPurchase(const std::string& purchaseId, const std::string& userId,
                         double amountPaid, int quotaAmountAdded,
                         const std::string& paymentGatewayRef, PaymentStatus status,
                         std::chrono::system_clock::time_point timestamp);
};

class BillingPaymentGateway {
public:
    // Initiates a payment process with the payment gateway. Returns a payment URL or transaction ID.
    std::string initiatePayment(const std::string& userId, double amount, int quotaAmount);
    // Processes a callback from the payment gateway to update payment status.
    PaymentStatus processPaymentCallback(const std::string& paymentGatewayRef, const std::string& callbackData);
};

} // namespace Billing

// --- UserDashboard Microservice ---
namespace UserDashboard {

class UserDashboardChartPreview {
public:
    std::string chartId;
    std::string chartTitle; // Derived from chart type or user input
    std::string thumbnailUrl; // URL to the chart's preview image
    std::chrono::system_clock::time_point generationDate;
    std::map<ChartGeneration::ChartOutputFormat, std::string> downloadLinks; // Map of format to download URL

    // Constructor
    UserDashboardChartPreview(const std::string& chartId, const std::string& chartTitle,
                              const std::string& thumbnailUrl,
                              std::chrono::system_clock::time_point generationDate,
                              const std::map<ChartGeneration::ChartOutputFormat, std::string>& downloadLinks);
};

class UserDashboardAggregator {
public:
    // Retrieves all necessary data to display the user dashboard.
    // Returns a map containing profile info, remaining quota, and a list of chart previews.
    // This method would internally call UserProfileManager, QuotaManager, and ChartStorageManager.
    std::map<std::string, std::string> getDashboardData(const std::string& userId);
    // Retrieves detailed preview information for a specific chart.
    UserDashboardChartPreview getChartPreview(const std::string& chartId);
};

} // namespace UserDashboard

#endif // CHART_GENERATOR_MICROSERVICES_HPP