#ifndef MYCHARTS_CLASSES_HPP
#define MYCHARTS_CLASSES_HPP

#include <string>
#include <vector>
#include <map>
#include <memory> // For smart pointers if needed, but references are used for dependencies

// Forward declarations for cross-namespace dependencies
namespace Data {
    class DataUserProfile;
    class DataChartMetadata;
    class DataCsvTemplate;
    class DataTransactionRecord;
    // Repository Interfaces
    class DataUserRepository;
    class DataChartRepository;
    class DataTemplateRepository;
    class DataTransactionRepository;
}

namespace Business {
    class BusinessAuthenticationService;
    class BusinessChartService;
    class BusinessQuotaService;
    class BusinessUserProfileService;
    class BusinessCsvValidator;
    class BusinessChartGenerator;
    class BusinessPaymentGateway;
}

namespace Presentation {
    class PresentationAuthController;
    class PresentationChartController;
    class PresentationQuotaController;
    class PresentationProfileController;
    class PresentationApiGateway;
}

// Data Tier
namespace Data {

/**
 * @brief Represents a user's profile data stored in the system.
 */
class DataUserProfile {
public:
    DataUserProfile(const std::string& userId, const std::string& name, const std::string& profilePictureUrl,
                    const std::string& email, int remainingQuota,
                    const std::string& accountCreationTimestamp, const std::string& lastLoginTimestamp);

    std::string getUserId() const;
    std::string getName() const;
    std::string getProfilePictureUrl() const;
    std::string getEmail() const;
    int getRemainingQuota() const;
    std::string getAccountCreationTimestamp() const;
    std::string getLastLoginTimestamp() const;

    void setRemainingQuota(int quota);

private:
    std::string m_userId;
    std::string m_name;
    std::string m_profilePictureUrl;
    std::string m_email;
    int m_remainingQuota;
    std::string m_accountCreationTimestamp;
    std::string m_lastLoginTimestamp;
};

/**
 * @brief Represents metadata and storage paths for a generated chart.
 */
class DataChartMetadata {
public:
    DataChartMetadata(const std::string& chartId, const std::string& userId, const std::string& chartType,
                      const std::string& creationDate, const std::string& highchartsJson,
                      const std::string& pdfPath, const std::string& pngPath,
                      const std::string& svgPath, const std::string& htmlPath);

    std::string getChartId() const;
    std::string getUserId() const;
    std::string getChartType() const;
    std::string getCreationDate() const;
    std::string getHighchartsJson() const;
    std::string getPdfPath() const;
    std::string getPngPath() const;
    std::string getSvgPath() const;
    std::string getHtmlPath() const;

private:
    std::string m_chartId;
    std::string m_userId;
    std::string m_chartType;
    std::string m_creationDate;
    std::string m_highchartsJson; // The Highcharts JSON configuration object
    std::string m_pdfPath;
    std::string m_pngPath;
    std::string m_svgPath;
    std::string m_htmlPath;
};

/**
 * @brief Represents a record of a quota purchase transaction.
 */
class DataTransactionRecord {
public:
    DataTransactionRecord(const std::string& transactionId, const std::string& userId, int purchasedQuotas,
                          double amountPaid, const std::string& transactionDate,
                          const std::string& paymentGatewayRef);

    std::string getTransactionId() const;
    std::string getUserId() const;
    int getPurchasedQuotas() const;
    double getAmountPaid() const;
    std::string getTransactionDate() const;
    std::string getPaymentGatewayRef() const;

private:
    std::string m_transactionId;
    std::string m_userId;
    int m_purchasedQuotas;
    double m_amountPaid;
    std::string m_transactionDate;
    std::string m_paymentGatewayRef;
};

/**
 * @brief Represents a CSV template structure for a specific chart type.
 */
class DataCsvTemplate {
public:
    DataCsvTemplate(const std::string& templateId, const std::string& chartType,
                    const std::string& templateStructureJson, const std::string& sampleDataCsv);

    std::string getTemplateId() const;
    std::string getChartType() const;
    std::string getTemplateStructureJson() const; // e.g., JSON schema for validation rules
    std::string getSampleDataCsv() const;         // CSV content with headers and sample rows

private:
    std::string m_templateId;
    std::string m_chartType;
    std::string m_templateStructureJson;
    std::string m_sampleDataCsv;
};

/**
 * @brief Abstract interface for user profile data access operations.
 */
class DataUserRepository {
public:
    virtual ~DataUserRepository() = default;
    virtual DataUserProfile getUserById(const std::string& userId) const = 0;
    virtual void saveUser(const DataUserProfile& user) = 0;
    virtual void updateUserQuota(const std::string& userId, int newQuota) = 0;
};

/**
 * @brief Abstract interface for chart metadata data access operations.
 */
class DataChartRepository {
public:
    virtual ~DataChartRepository() = default;
    virtual void saveChart(const DataChartMetadata& chart) = 0;
    virtual std::vector<DataChartMetadata> getChartsByUserId(const std::string& userId) const = 0;
    virtual DataChartMetadata getChartById(const std::string& chartId) const = 0;
    virtual void deleteChart(const std::string& chartId) = 0;
};

/**
 * @brief Abstract interface for CSV template data access operations.
 */
class DataTemplateRepository {
public:
    virtual ~DataTemplateRepository() = default;
    virtual DataCsvTemplate getTemplateByChartType(const std::string& chartType) const = 0;
    virtual std::vector<DataCsvTemplate> getAllTemplates() const = 0;
};

/**
 * @brief Abstract interface for transaction record data access operations.
 */
class DataTransactionRepository {
public:
    virtual ~DataTransactionRepository() = default;
    virtual void saveTransaction(const DataTransactionRecord& transaction) = 0;
};

} // namespace Data

// Business Tier
namespace Business {

/**
 * @brief Handles validation logic for uploaded CSV files against predefined templates.
 */
class BusinessCsvValidator {
public:
    BusinessCsvValidator();
    bool validateCsv(const std::string& csvData, const Data::DataCsvTemplate& templateData) const;
};

/**
 * @brief Interfaces with the Highcharts library to generate and export charts.
 */
class BusinessChartGenerator {
public:
    BusinessChartGenerator();
    std::string generateHighchartsJson(const std::string& csvData, const std::string& chartType) const;
    // Returns a map of format (e.g., "pdf", "png") to file path/content
    std::map<std::string, std::string> exportChart(const std::string& highchartsJson) const;
};

/**
 * @brief Manages interaction with external payment gateways for quota purchases.
 */
class BusinessPaymentGateway {
public:
    BusinessPaymentGateway();
    bool processPayment(double amount, const std::string& paymentToken, std::string& transactionRef) const;
};

/**
 * @brief Provides services for user authentication, primarily via Google OAuth.
 */
class BusinessAuthenticationService {
public:
    BusinessAuthenticationService(Data::DataUserRepository& userRepository);
    std::string authenticateWithGoogle(const std::string& googleAuthCode); // Returns userId or session token
    // Note: User profile retrieval is now primarily handled by BusinessUserProfileService

private:
    Data::DataUserRepository& m_userRepository;
};

/**
 * @brief Manages all business logic related to chart creation, storage, and retrieval.
 */
class BusinessChartService {
public:
    BusinessChartService(Data::DataChartRepository& chartRepository,
                         Data::DataTemplateRepository& templateRepository,
                         Data::DataUserRepository& userRepository,
                         BusinessCsvValidator& csvValidator,
                         BusinessChartGenerator& chartGenerator);

    std::string downloadTemplate(const std::string& chartType) const;
    std::string generateChart(const std::string& userId, const std::string& chartType, const std::string& csvData);
    std::vector<Data::DataChartMetadata> getUserCharts(const std::string& userId) const;
    Data::DataChartMetadata getChartDetails(const std::string& chartId) const;
    std::string downloadChartFile(const std::string& chartId, const std::string& format) const;
    void deleteUserChart(const std::string& userId, const std::string& chartId);

private:
    Data::DataChartRepository& m_chartRepository;
    Data::DataTemplateRepository& m_templateRepository;
    Data::DataUserRepository& m_userRepository;
    BusinessCsvValidator& m_csvValidator;
    BusinessChartGenerator& m_chartGenerator;
};

/**
 * @brief Handles business logic for purchasing and managing user quotas.
 */
class BusinessQuotaService {
public:
    BusinessQuotaService(Data::DataUserRepository& userRepository,
                         Data::DataTransactionRepository& transactionRepository,
                         BusinessPaymentGateway& paymentGateway);

    bool purchaseQuotas(const std::string& userId, int quantity, double amount, const std::string& paymentToken);
    int getUserRemainingQuota(const std::string& userId) const;

private:
    Data::DataUserRepository& m_userRepository;
    Data::DataTransactionRepository& m_transactionRepository;
    BusinessPaymentGateway& m_paymentGateway;
};

/**
 * @brief Provides business logic for retrieving and managing user profile information.
 */
class BusinessUserProfileService {
public:
    BusinessUserProfileService(Data::DataUserRepository& userRepository);
    Data::DataUserProfile getUserProfile(const std::string& userId) const;

private:
    Data::DataUserRepository& m_userRepository;
};

} // namespace Business

// Presentation Tier
namespace Presentation {

/**
 * @brief Handles incoming requests related to user authentication.
 */
class PresentationAuthController {
public:
    PresentationAuthController(Business::BusinessAuthenticationService& authService);
    std::string handleGoogleLogin(const std::string& authCode); // Returns JSON with userId/session token

private:
    Business::BusinessAuthenticationService& m_authService;
};

/**
 * @brief Handles incoming requests related to chart generation, management, and download.
 */
class PresentationChartController {
public:
    PresentationChartController(Business::BusinessChartService& chartService);
    std::string handleTemplateDownload(const std::string& chartType) const; // Returns CSV content
    std::string handleChartUpload(const std::string& userId, const std::string& chartType, const std::string& csvData); // Returns JSON with chartId
    std::vector<Data::DataChartMetadata> handleChartHistoryRequest(const std::string& userId) const; // Returns JSON list of chart metadata
    std::string handleChartDownloadRequest(const std::string& chartId, const std::string& format) const; // Returns file content/path
    void handleDeleteChartRequest(const std::string& userId, const std::string& chartId);

private:
    Business::BusinessChartService& m_chartService;
};

/**
 * @brief Handles incoming requests related to quota purchase and status.
 */
class PresentationQuotaController {
public:
    PresentationQuotaController(Business::BusinessQuotaService& quotaService);
    bool handleQuotaPurchase(const std::string& userId, int quantity, double amount, const std::string& paymentToken); // Returns success status
    int handleQuotaStatusRequest(const std::string& userId) const; // Returns remaining quota

private:
    Business::BusinessQuotaService& m_quotaService;
};

/**
 * @brief Handles incoming requests related to displaying user profile information.
 */
class PresentationProfileController {
public:
    PresentationProfileController(Business::BusinessUserProfileService& userProfileService);
    Data::DataUserProfile handleUserProfileRequest(const std::string& userId) const; // Returns JSON with profile data

private:
    Business::BusinessUserProfileService& m_userProfileService;
};

/**
 * @brief Represents the API Gateway, acting as the entry point for frontend requests
 *        and dispatching them to the appropriate controllers.
 */
class PresentationApiGateway {
public:
    PresentationApiGateway(PresentationAuthController& authController,
                           PresentationChartController& chartController,
                           PresentationQuotaController& quotaController,
                           PresentationProfileController& profileController);

    // In a real system, this would involve parsing HTTP requests and routing.
    // For a class diagram, its dependencies illustrate its role.
    // Example method signature:
    // std::string processHttpRequest(const std::string& method, const std::string& path,
    //                                const std::map<std::string, std::string>& headers,
    //                                const std::string& body);

private:
    PresentationAuthController& m_authController;
    PresentationChartController& m_chartController;
    PresentationQuotaController& m_quotaController;
    PresentationProfileController& m_profileController;
};

} // namespace Presentation

#endif // MYCHARTS_CLASSES_HPP