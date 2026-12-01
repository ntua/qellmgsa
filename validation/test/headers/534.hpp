#ifndef MYCHARTS_CLASS_DIAGRAM_HPP
#define MYCHARTS_CLASS_DIAGRAM_HPP

#include <string>
#include <vector>
#include <map>
#include <chrono> // For timestamps

// Forward declarations for cross-namespace dependencies

// UserManagement Service dependencies
namespace ChartStorage {
    class ChartStorageService;
}
namespace UserManagement {
    class UserProfile;
    class UserProfileRepository;
    class QuotaManager;
}

// ChartGeneration Service dependencies
namespace UserManagement {
    class UserManagementService;
}
namespace ChartStorage {
    class ChartStorageService;
}

// Payment Service dependencies
namespace UserManagement {
    class UserManagementService;
}

// --- User Management Microservice ---
namespace UserManagement {

// Forward declarations within UserManagement namespace
class GoogleAuthClient;
class UserProfile;
class UserProfileRepository;
class QuotaManager;

class UserManagementService {
public:
    // Constructor
    UserManagementService(GoogleAuthClient* authClient, UserProfileRepository* userProfileRepo, QuotaManager* quotaMgr);

    // Methods
    bool authenticateUser(const std::string& googleAuthToken);
    UserProfile getUserProfile(const std::string& userId);
    bool updateUserProfile(const UserProfile& profile);
    bool decrementUserQuota(const std::string& userId);
    bool incrementUserQuota(const std::string& userId, int amount);

private:
    GoogleAuthClient* m_googleAuthClient;
    UserProfileRepository* m_userProfileRepository;
    QuotaManager* m_quotaManager;
};

class UserProfile {
public:
    // Constructor
    UserProfile(const std::string& userId, const std::string& name, const std::string& email,
                const std::string& profilePictureUrl, int remainingQuota,
                std::chrono::system_clock::time_point accountCreation,
                std::chrono::system_clock::time_point lastLogin);
    // Default constructor for cases where it's retrieved from DB
    UserProfile();

    // Getters
    std::string getUserId() const;
    std::string getName() const;
    std::string getEmail() const;
    std::string getProfilePictureUrl() const;
    int getRemainingQuota() const;
    std::chrono::system_clock::time_point getAccountCreationTimestamp() const;
    std::chrono::system_clock::time_point getLastLoginTimestamp() const;

    // Setters (for default constructor use or internal updates)
    void setUserId(const std::string& userId);
    void setName(const std::string& name);
    void setEmail(const std::string& email);
    void setProfilePictureUrl(const std::string& url);
    void setRemainingQuota(int quota);
    void setAccountCreationTimestamp(std::chrono::system_clock::time_point timestamp);
    void setLastLoginTimestamp(std::chrono::system_clock::time_point timestamp);

private:
    std::string m_userId;
    std::string m_name;
    std::string m_email;
    std::string m_profilePictureUrl;
    int m_remainingQuota;
    std::chrono::system_clock::time_point m_accountCreationTimestamp;
    std::chrono::system_clock::time_point m_lastLoginTimestamp;
};

class GoogleAuthClient {
public:
    // Constructor
    GoogleAuthClient(const std::string& clientId, const std::string& clientSecret);

    // Methods
    bool verifyToken(const std::string& token);
    UserProfile getUserInfo(const std::string& token); // Returns a partial UserProfile or data to create one

private:
    std::string m_clientId;
    std::string m_clientSecret;
};

class UserProfileRepository {
public:
    // Constructor
    UserProfileRepository(); // Might take a database connection object

    // Methods
    bool addProfile(const UserProfile& profile);
    UserProfile getProfileById(const std::string& userId);
    bool updateProfile(const UserProfile& profile);
    bool deleteProfile(const std::string& userId);

private:
    // Database connection details or ORM interface
};

class QuotaManager {
public:
    // Constructor
    QuotaManager(UserProfileRepository* userProfileRepo);

    // Methods
    int getUserRemainingQuota(const std::string& userId);
    bool decrementQuota(const std::string& userId);
    bool addQuota(const std::string& userId, int amount);

private:
    UserProfileRepository* m_userProfileRepository;
};

} // namespace UserManagement

// --- Chart Generation Microservice ---
namespace ChartGeneration {

// Forward declarations within ChartGeneration namespace
class CsvTemplateManager;
class CsvValidator;
class HighchartsRenderer;
class ChartDataProcessor;
class ChartFormatConverter;

class ChartGenerationService {
public:
    // Constructor
    ChartGenerationService(CsvTemplateManager* templateMgr, CsvValidator* validator,
                           HighchartsRenderer* renderer, ChartDataProcessor* dataProcessor,
                           ChartFormatConverter* formatConverter,
                           UserManagement::UserManagementService* userMgrService,
                           ChartStorage::ChartStorageService* chartStorageService);

    // Methods
    std::string downloadTemplate(const std::string& chartType); // Returns CSV content
    std::string generateChartPreview(const std::string& userId, const std::string& chartType, const std::string& csvData); // Returns Highcharts JSON or image URL
    std::string uploadAndGenerateChart(const std::string& userId, const std::string& chartType, const std::string& csvData); // Returns chartId
    
private:
    CsvTemplateManager* m_csvTemplateManager;
    CsvValidator* m_csvValidator;
    HighchartsRenderer* m_highchartsRenderer;
    ChartDataProcessor* m_chartDataProcessor;
    ChartFormatConverter* m_chartFormatConverter;
    UserManagement::UserManagementService* m_userManagementService; // Dependency
    ChartStorage::ChartStorageService* m_chartStorageService; // Dependency
};

class CsvTemplateManager {
public:
    // Constructor
    CsvTemplateManager();

    // Methods
    std::string getTemplateStructure(const std::string& chartType) const; // Returns CSV headers + sample data
    std::string generateCsvTemplateFile(const std::string& chartType) const; // Returns full CSV content

private:
    std::map<std::string, std::string> m_templateDefinitions; // chartType -> CSV structure
};

class CsvValidator {
public:
    // Constructor
    CsvValidator(const CsvTemplateManager* templateMgr);

    // Methods
    bool validateCsvData(const std::string& chartType, const std::string& csvData, std::vector<std::string>& errors) const;

private:
    const CsvTemplateManager* m_csvTemplateManager;
};

class HighchartsRenderer {
public:
    // Constructor
    HighchartsRenderer();

    // Methods
    std::string renderChartJson(const std::string& processedChartData) const; // Returns Highcharts JSON config
    std::vector<unsigned char> renderChartImage(const std::string& highchartsJsonConfig, const std::string& format) const; // Simulates image generation

private:
    // Base configuration or API endpoint for Highcharts rendering service
};

class ChartDataProcessor {
public:
    // Constructor
    ChartDataProcessor();

    // Methods
    std::string processCsvToHighchartsData(const std::string& csvData, const std::string& chartType) const; // Converts CSV to Highcharts-compatible JSON data structure

private:
    // Logic for parsing CSV and mapping to Highcharts series/categories
};

class ChartFormatConverter {
public:
    // Constructor
    ChartFormatConverter();

    // Methods
    std::vector<unsigned char> convertToPdf(const std::string& highchartsJsonConfig) const;
    std::vector<unsigned char> convertToPng(const std::string& highchartsJsonConfig) const;
    std::vector<unsigned char> convertToSvg(const std::string& highchartsJsonConfig) const;
    std::string convertToHtml(const std::string& highchartsJsonConfig) const;

private:
    // Internal tools/libraries for format conversion
};

} // namespace ChartGeneration

// --- Chart Storage Microservice ---
namespace ChartStorage {

// Forward declarations within ChartStorage namespace
class ChartRepository;
class FileStorageManager;
class ChartMetadata;

class ChartStorageService {
public:
    // Constructor
    ChartStorageService(ChartRepository* chartRepo, FileStorageManager* fileStorageMgr);

    // Methods
    std::string saveChart(const std::string& userId, const std::string& chartType,
                          const std::string& highchartsJsonConfig,
                          const std::map<std::string, std::vector<unsigned char>>& chartFormats); // Returns chartId
    ChartMetadata getChartMetadata(const std::string& chartId);
    std::vector<ChartMetadata> getChartsByUserId(const std::string& userId);
    std::vector<unsigned char> getChartFile(const std::string& chartId, const std::string& format);
    bool deleteChart(const std::string& chartId);

private:
    ChartRepository* m_chartRepository;
    FileStorageManager* m_fileStorageManager;
};

class ChartRepository {
public:
    // Constructor
    ChartRepository(); // Might take a database connection object

    // Methods
    bool addChartMetadata(const ChartMetadata& metadata);
    ChartMetadata getChartMetadataById(const std::string& chartId);
    std::vector<ChartMetadata> getChartMetadataByUserId(const std::string& userId);
    bool deleteChartMetadata(const std::string& chartId);

private:
    // Database connection details or ORM interface
};

class FileStorageManager {
public:
    // Constructor
    FileStorageManager(const std::string& baseStoragePath);

    // Methods
    std::string saveFile(const std::string& chartId, const std::string& format, const std::vector<unsigned char>& data); // Returns file path/URL
    std::vector<unsigned char> retrieveFile(const std::string& chartId, const std::string& format);
    bool deleteFile(const std::string& chartId, const std::string& format);
    bool deleteAllChartFiles(const std::string& chartId);

private:
    std::string m_baseStoragePath;
};

class ChartMetadata {
public:
    // Constructor
    ChartMetadata(const std::string& chartId, const std::string& userId, const std::string& chartType,
                  std::chrono::system_clock::time_point creationDate,
                  const std::string& highchartsJsonConfig, const std::string& previewImageUrl);
    // Default constructor for cases where it's retrieved from DB
    ChartMetadata();

    // Getters
    std::string getChartId() const;
    std::string getUserId() const;
    std::string getChartType() const;
    std::chrono::system_clock::time_point getCreationDate() const;
    std::string getHighchartsJsonConfig() const;
    std::string getPreviewImageUrl() const;

    // Setters (for default constructor use or internal updates)
    void setChartId(const std::string& chartId);
    void setUserId(const std::string& userId);
    void setChartType(const std::string& chartType);
    void setCreationDate(std::chrono::system_clock::time_point creationDate);
    void setHighchartsJsonConfig(const std::string& config);
    void setPreviewImageUrl(const std::string& url);

private:
    std::string m_chartId;
    std::string m_userId;
    std::string m_chartType;
    std::chrono::system_clock::time_point m_creationDate;
    std::string m_highchartsJsonConfig;
    std::string m_previewImageUrl; // Path or URL to a small preview image
};

} // namespace ChartStorage

// --- Payment Microservice ---
namespace Payment {

// Forward declarations within Payment namespace
class PaymentGatewayClient;
class TransactionRecord;
class QuotaPackage;

class PaymentService {
public:
    // Constructor
    PaymentService(PaymentGatewayClient* gatewayClient,
                   UserManagement::UserManagementService* userMgrService);

    // Methods
    std::string initiatePurchase(const std::string& userId, const std::string& packageId); // Returns payment URL or intent ID
    bool handlePaymentCallback(const std::string& transactionId, const std::string& paymentStatus);
    std::vector<QuotaPackage> getAvailableQuotaPackages() const;

private:
    PaymentGatewayClient* m_paymentGatewayClient;
    UserManagement::UserManagementService* m_userManagementService; // Dependency
    // Potentially a repository for TransactionRecord persistence
};

class PaymentGatewayClient {
public:
    // Constructor
    PaymentGatewayClient(const std::string& apiKey, const std::string& endpointUrl);

    // Methods
    std::string createPaymentIntent(const std::string& userId, double amount, const std::string& currency); // Returns intent ID or redirect URL
    bool confirmPayment(const std::string& paymentIntentId);
    std::string getPaymentStatus(const std::string& paymentIntentId);

private:
    std::string m_apiKey;
    std::string m_endpointUrl;
};

class TransactionRecord {
public:
    // Constructor
    TransactionRecord(const std::string& transactionId, const std::string& userId,
                      const std::string& packageId, double amount,
                      const std::string& status, std::chrono::system_clock::time_point timestamp);
    // Default constructor for cases where it's retrieved from DB
    TransactionRecord();

    // Getters
    std::string getTransactionId() const;
    std::string getUserId() const;
    std::string getPackageId() const;
    double getAmount() const;
    std::string getStatus() const;
    std::chrono::system_clock::time_point getTimestamp() const;

    // Setters
    void setTransactionId(const std::string& transactionId);
    void setUserId(const std::string& userId);
    void setPackageId(const std::string& packageId);
    void setAmount(double amount);
    void setStatus(const std::string& status);
    void setTimestamp(std::chrono::system_clock::time_point timestamp);

private:
    std::string m_transactionId;
    std::string m_userId;
    std::string m_packageId;
    double m_amount;
    std::string m_status; // e.g., "pending", "completed", "failed"
    std::chrono::system_clock::time_point m_timestamp;
};

class QuotaPackage {
public:
    // Constructor
    QuotaPackage(const std::string& packageId, const std::string& name, int quotaAmount, double price);
    // Default constructor for cases where it's retrieved from DB
    QuotaPackage();

    // Getters
    std::string getPackageId() const;
    std::string getName() const;
    int getQuotaAmount() const;
    double getPrice() const;

    // Setters
    void setPackageId(const std::string& packageId);
    void setName(const std::string& name);
    void setQuotaAmount(int quotaAmount);
    void setPrice(double price);

private:
    std::string m_packageId;
    std::string m_name;
    int m_quotaAmount;
    double m_price;
};

} // namespace Payment

#endif // MYCHARTS_CLASS_DIAGRAM_HPP