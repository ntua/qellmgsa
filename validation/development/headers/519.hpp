#pragma once

#include <string>
#include <vector>
#include <map>
#include <chrono> // For std::chrono::system_clock::time_point

// Forward declarations for cross-namespace dependencies

// UserManagement namespace dependencies
namespace QuotaBilling {
    class QuotaBillingUserQuota;
}

// TemplateService namespace dependencies
namespace TemplateService {
    class TemplateServiceChartTemplate;
}

// ChartStorage namespace dependencies
namespace ChartStorage {
    class ChartStorageChartEntity;
}

// =============================================================================
// UserManagement Microservice
// Handles user profiles, Google authentication integration, and user data.
// =============================================================================
namespace UserManagement {

class UserManagementUser {
public:
    std::string userId;
    std::string googleId;
    std::string name;
    std::string email;
    std::string profilePictureUrl;
    std::string quotaId; // Foreign key/association to QuotaBillingUserQuota
    std::chrono::system_clock::time_point creationTimestamp;
    std::chrono::system_clock::time_point lastLoginTimestamp;

    UserManagementUser(std::string googleId, std::string name, std::string email, std::string profilePictureUrl);
    void updateLoginTimestamp();
    void setQuotaId(std::string quotaId);
};

class UserManagementAuthService {
public:
    // Authenticates a user via Google token, extracts profile info.
    bool authenticateGoogleUser(std::string googleToken, std::string& googleId, std::string& name, std::string& email, std::string& profilePictureUrl);
    // Generates a session token for an authenticated user.
    std::string generateSessionToken(std::string userId);
};

class UserManagementProfileManager {
public:
    // Creates a new user profile.
    UserManagementUser createUserProfile(std::string googleId, std::string name, std::string email, std::string profilePictureUrl);
    // Retrieves a user profile by userId.
    UserManagementUser getUserProfile(std::string userId);
    // Updates an existing user profile.
    void updateUserProfile(UserManagementUser user);
    // Checks if a user exists by Google ID.
    bool userExists(std::string googleId);
};

class UserManagementQuotaClient { // Client to QuotaBilling service
public:
    // Retrieves quota information for a given user.
    QuotaBilling::QuotaBillingUserQuota getQuotaInfo(std::string userId);
    // Updates quota information for a given user.
    void updateQuotaInfo(std::string userId, int newQuota);
};

} // namespace UserManagement

// =============================================================================
// TemplateService Microservice
// Manages and provides chart templates for download and validation.
// =============================================================================
namespace TemplateService {

class TemplateServiceChartTemplate {
public:
    std::string templateId;
    std::string chartType; // e.g., "Basic line", "Line with annotations", "Basic column"
    std::string description;
    std::vector<std::string> requiredColumns;
    std::map<std::string, std::string> columnDataTypes; // e.g., "columnName" -> "string", "number"
    std::string csvSchema; // A string representation of the CSV schema (e.g., JSON)

    TemplateServiceChartTemplate(std::string id, std::string type, std::string desc);
    // Generates a CSV header string based on the template's required columns.
    std::string generateCsvHeader() const;
};

class TemplateServiceTemplateManager {
public:
    // Loads chart templates from a persistent store.
    void loadTemplates();
    // Retrieves a specific chart template by its ID.
    TemplateServiceChartTemplate getTemplate(std::string templateId);
    // Retrieves all available chart templates.
    std::vector<TemplateServiceChartTemplate> getAllTemplates();
};

class TemplateServiceCsvGenerator {
public:
    // Generates a CSV file content based on a chart template, including headers.
    std::string generateTemplateCsv(const TemplateServiceChartTemplate& chartTemplate);
};

} // namespace TemplateService

// =============================================================================
// ChartGeneration Microservice
// Handles CSV upload, validation, chart generation using Highcharts, and saving.
// =============================================================================
namespace ChartGeneration {

class ChartGenerationCsvValidator {
public:
    // Validates uploaded CSV content against a specific chart template.
    bool validateCsv(const std::string& csvContent, const TemplateService::TemplateServiceChartTemplate& chartTemplate);
};

class ChartGenerationHighchartsGenerator {
public:
    // Generates a chart using Highcharts based on data and type, returning a path/URL.
    std::string generateChart(const std::string& chartData, const std::string& chartType, const std::string& outputFormat);
};

class ChartGenerationStorageClient { // Client to ChartStorage service
public:
    // Saves chart files and their metadata to the ChartStorage service.
    ChartStorage::ChartStorageChartEntity saveChart(std::string userId, std::string chartType, std::map<std::string, std::string> formatFilePaths, std::string previewPath);
};

class ChartGenerationQuotaClient { // Client to QuotaBilling service
public:
    // Deducts a specified amount of quota for a user.
    bool deductQuota(std::string userId, int amount);
    // Retrieves the remaining quota for a user.
    int getRemainingQuota(std::string userId);
};

class ChartGenerationTemplateClient { // Client to TemplateService
public:
    // Retrieves a chart template from the TemplateService.
    TemplateService::TemplateServiceChartTemplate getTemplate(std::string templateId);
};

class ChartGenerationChartProcessor {
public:
    ChartGenerationStorageClient storageClient;
    ChartGenerationQuotaClient quotaClient;
    ChartGenerationTemplateClient templateClient;
    ChartGenerationCsvValidator csvValidator;
    ChartGenerationHighchartsGenerator highchartsGenerator;

    // Orchestrates the entire chart generation process: validation, quota deduction, generation, and saving.
    ChartStorage::ChartStorageChartEntity processChartRequest(std::string userId, std::string chartType, std::string csvData);
};

} // namespace ChartGeneration

// =============================================================================
// ChartStorage Microservice
// Manages the storage, retrieval, and deletion of generated charts.
// =============================================================================
namespace ChartStorage {

class ChartStorageChartEntity {
public:
    std::string chartId;
    std::string userId; // Foreign key/association to UserManagementUser
    std::string chartType; // e.g., "Basic line" (implicitly associated with TemplateServiceChartTemplate)
    std::map<std::string, std::string> formatFilePaths; // e.g., "pdf" -> "/path/to/chart.pdf"
    std::string previewPath; // Path to a small preview image/SVG
    std::chrono::system_clock::time_point creationTimestamp;

    ChartStorageChartEntity(std::string userId, std::string chartType, std::map<std::string, std::string> formatFilePaths, std::string previewPath);
};

class ChartStorageFileManager {
public:
    std::string baseStoragePath;

    // Saves content to a file and returns its path.
    std::string saveFile(const std::string& content, const std::string& fileName, const std::string& format);
    // Retrieves the file path for a specific chart and format.
    std::string getFilePath(std::string chartId, std::string format);
    // Deletes a file from storage.
    void deleteFile(std::string filePath);
};

class ChartStorageRepository {
public:
    // Saves chart metadata to the database.
    ChartStorageChartEntity saveChartMetadata(const ChartStorageChartEntity& chart);
    // Retrieves chart metadata by chart ID.
    ChartStorageChartEntity getChartMetadata(std::string chartId);
    // Retrieves all chart metadata for a specific user.
    std::vector<ChartStorageChartEntity> getUserCharts(std::string userId);
    // Deletes chart metadata by chart ID.
    void deleteChartMetadata(std::string chartId);
};

} // namespace ChartStorage

// =============================================================================
// QuotaBilling Microservice
// Manages user quotas, processes payments, and handles quota deductions.
// =============================================================================
namespace QuotaBilling {

class QuotaBillingUserQuota {
public:
    std::string userId; // Foreign key/association to UserManagementUser
    int remainingQuota;

    QuotaBillingUserQuota(std::string userId, int initialQuota);
};

class QuotaBillingPaymentGateway {
public:
    // Processes a payment transaction via an external gateway.
    bool processPayment(std::string userId, double amount, std::string currency, std::string paymentToken);
    // Generates a payment link for quota purchase.
    std::string generatePaymentLink(std::string userId, double amount, std::string currency);
};

class QuotaBillingTransactionRecord {
public:
    std::string transactionId;
    std::string userId;
    std::string type; // e.g., "purchase", "deduction"
    int quotaChange; // Positive for additions, negative for deductions
    double amountPaid; // Amount paid for purchases, 0 for deductions
    std::chrono::system_clock::time_point timestamp;

    QuotaBillingTransactionRecord(std::string userId, std::string type, int quotaChange, double amountPaid);
};

class QuotaBillingQuotaManager {
public:
    // Initializes quota for a new user.
    QuotaBillingUserQuota initializeUserQuota(std::string userId, int initialQuota);
    // Deducts quota from a user's balance.
    bool deductQuota(std::string userId, int amount);
    // Adds quota to a user's balance (e.g., after a purchase).
    bool addQuota(std::string userId, int amount);
    // Retrieves a user's current quota.
    QuotaBillingUserQuota getQuota(std::string userId);
};

} // namespace QuotaBilling

// =============================================================================
// DashboardService Microservice
// Provides the user-facing dashboard, displaying profile, chart history, and actions.
// =============================================================================
namespace DashboardService {

class DashboardServiceUserClient { // Client to UserManagement service
public:
    // Retrieves user profile information.
    UserManagement::UserManagementUser getUserProfile(std::string userId);
};

class DashboardServiceChartClient { // Client to ChartStorage service
public:
    // Retrieves a list of charts generated by a user.
    std::vector<ChartStorage::ChartStorageChartEntity> getUserCharts(std::string userId);
    // Downloads a specific chart in a given format.
    std::string downloadChart(std::string chartId, std::string format);
    // Deletes a specific chart.
    void deleteChart(std::string chartId);
};

class DashboardServiceQuotaClient { // Client to QuotaBilling service
public:
    // Retrieves user quota information.
    QuotaBilling::QuotaBillingUserQuota getQuotaInfo(std::string userId);
    // Initiates a quota purchase process.
    std::string initiateQuotaPurchase(std::string userId, int amount);
};

class DashboardServiceTemplateClient { // Client to TemplateService
public:
    // Retrieves all available chart templates.
    std::vector<TemplateService::TemplateServiceChartTemplate> getAllTemplates();
    // Downloads a CSV template for a specific chart type.
    std::string downloadTemplate(std::string templateId);
};

class DashboardServiceChartGenerationClient { // Client to ChartGeneration service
public:
    // Sends a request to create a new chart.
    ChartStorage::ChartStorageChartEntity createChart(std::string userId, std::string chartType, std::string csvData);
};

class DashboardServiceUserDashboard {
public:
    DashboardServiceUserClient userClient;
    DashboardServiceChartClient chartClient;
    DashboardServiceQuotaClient quotaClient;
    DashboardServiceTemplateClient templateClient;
    DashboardServiceChartGenerationClient chartGenerationClient;

    // Retrieves the current user's profile.
    UserManagement::UserManagementUser getUserProfile(std::string userId);
    // Retrieves the history of charts generated by the user.
    std::vector<ChartStorage::ChartStorageChartEntity> getUserChartHistory(std::string userId);
    // Retrieves the user's remaining quota.
    QuotaBilling::QuotaBillingUserQuota getUserQuota(std::string userId);
    // Retrieves available chart templates.
    std::vector<TemplateService::TemplateServiceChartTemplate> getAvailableTemplates();
};

class DashboardServiceChartHistoryViewer {
public:
    // Displays a preview of a single chart.
    void displayChartPreview(const ChartStorage::ChartStorageChartEntity& chart);
    // Displays a list of charts, typically with previews.
    void displayChartList(const std::vector<ChartStorage::ChartStorageChartEntity>& charts);
};

class DashboardServiceProfileViewer {
public:
    // Displays the user's profile information and remaining quotas.
    void displayProfile(const UserManagement::UserManagementUser& user, const QuotaBilling::QuotaBillingUserQuota& quota);
};

} // namespace DashboardService