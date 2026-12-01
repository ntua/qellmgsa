// MyCharts Microservices Class Diagram in C++ Header Format
#ifndef MYCHARTS_CLASS_DIAGRAM_H
#define MYCHARTS_CLASS_DIAGRAM_H

#include <string>
#include <vector>
#include <memory>
#include <ctime>
#include <map>

// Forward declarations for cross-namespace dependencies
namespace AuthService {
    class AuthUserProfile;
    class AuthQuotaManager;
}

namespace ChartService {
    class ChartGenerator;
    class ChartMetadata;
    class ChartStorage;
}

namespace DataService {
    class DataValidator;
    class TemplateManager;
}

namespace PaymentService {
    class PaymentProcessor;
    class QuotaTransaction;
}

namespace UserService {
    class UserProfileManager;
    class UserDashboard;
}

namespace FrontendService {
    class ChartPreviewRenderer;
    class DashboardUI;
}

// ====================== MICROSERVICE NAMESPACES ======================

namespace AuthService {

class AuthUserProfile {
public:
    AuthUserProfile(const std::string& googleId, const std::string& name,
                    const std::string& email, const std::string& profilePictureUrl);
    ~AuthUserProfile();

    std::string getGoogleId() const;
    std::string getName() const;
    std::string getEmail() const;
    std::string getProfilePictureUrl() const;
    time_t getAccountCreationTimestamp() const;
    time_t getLastLoginTimestamp() const;
    void updateLastLoginTimestamp();

private:
    std::string googleId_;
    std::string name_;
    std::string email_;
    std::string profilePictureUrl_;
    time_t accountCreationTimestamp_;
    time_t lastLoginTimestamp_;
};

class AuthQuotaManager {
public:
    AuthQuotaManager();
    ~AuthQuotaManager();

    bool hasSufficientQuota(const std::string& userId) const;
    int getRemainingQuota(const std::string& userId) const;
    void decrementQuota(const std::string& userId);
    void incrementQuota(const std::string& userId, int amount);
    void setQuota(const std::string& userId, int newQuota);

private:
    std::map<std::string, int> userQuotas_;
};

class GoogleAuthClient {
public:
    GoogleAuthClient();
    ~GoogleAuthClient();

    std::unique_ptr<AuthUserProfile> authenticateUser(const std::string& authToken);
    bool validateToken(const std::string& authToken) const;
};

class AuthSessionManager {
public:
    AuthSessionManager();
    ~AuthSessionManager();

    std::string createSession(const std::string& userId);
    bool validateSession(const std::string& sessionId) const;
    std::string getUserIdFromSession(const std::string& sessionId) const;
    void invalidateSession(const std::string& sessionId);

private:
    std::map<std::string, std::string> activeSessions_;
};

} // namespace AuthService

namespace ChartService {

enum class ChartType {
    BASIC_LINE,
    LINE_WITH_ANNOTATIONS,
    BASIC_COLUMN
};

enum class ChartFormat {
    PDF,
    PNG,
    SVG,
    HTML
};

class ChartMetadata {
public:
    ChartMetadata(const std::string& chartId, ChartType type, const std::string& userId,
                  const std::string& highchartsConfig, time_t creationTime);
    ~ChartMetadata();

    std::string getChartId() const;
    ChartType getChartType() const;
    std::string getUserId() const;
    std::string getHighchartsConfig() const;
    time_t getCreationTime() const;
    void setHighchartsConfig(const std::string& config);

private:
    std::string chartId_;
    ChartType chartType_;
    std::string userId_;
    std::string highchartsConfig_;
    time_t creationTime_;
};

class ChartStorage {
public:
    ChartStorage();
    ~ChartStorage();

    void saveChart(const ChartMetadata& metadata, const std::map<ChartFormat, std::vector<char>>& chartData);
    std::map<ChartFormat, std::vector<char>> loadChart(const std::string& chartId) const;
    bool deleteChart(const std::string& chartId);
    std::vector<ChartMetadata> getUserCharts(const std::string& userId) const;

private:
    std::map<std::string, std::map<ChartFormat, std::vector<char>>> chartDataStore_;
    std::vector<ChartMetadata> chartMetadataStore_;
};

class ChartGenerator {
public:
    ChartGenerator();
    ~ChartGenerator();

    std::string generateHighchartsConfig(const std::vector<std::map<std::string, std::string>>& csvData,
                                        ChartType chartType);
    std::map<ChartFormat, std::vector<char>> renderChart(const std::string& highchartsConfig,
                                                        const std::vector<ChartFormat>& formats);
};

class ChartPreviewRenderer {
public:
    ChartPreviewRenderer();
    ~ChartPreviewRenderer();

    std::vector<char> renderPreview(const std::string& highchartsConfig);
};

} // namespace ChartService

namespace DataService {

class TemplateManager {
public:
    TemplateManager();
    ~TemplateManager();

    std::vector<char> generateCSVTemplate(ChartService::ChartType chartType) const;
    std::vector<ChartService::ChartType> getSupportedChartTypes() const;
};

class DataValidator {
public:
    DataValidator();
    ~DataValidator();

    bool validateCSVData(const std::vector<std::map<std::string, std::string>>& csvData,
                        ChartService::ChartType chartType) const;
    std::vector<std::string> getValidationErrors() const;

private:
    bool validateHeaders(const std::vector<std::string>& headers, ChartService::ChartType chartType) const;
    bool validateDataTypes(const std::vector<std::map<std::string, std::string>>& csvData) const;
    bool validateMandatoryFields(const std::vector<std::map<std::string, std::string>>& csvData) const;

    mutable std::vector<std::string> validationErrors_;
};

class CSVParser {
public:
    CSVParser();
    ~CSVParser();

    std::vector<std::map<std::string, std::string>> parseCSV(const std::vector<char>& csvData) const;
    std::vector<char> serializeCSV(const std::vector<std::map<std::string, std::string>>& data) const;
};

} // namespace DataService

namespace PaymentService {

class QuotaTransaction {
public:
    QuotaTransaction(const std::string& transactionId, const std::string& userId,
                    int quotaAmount, double price, time_t transactionTime, bool success);
    ~QuotaTransaction();

    std::string getTransactionId() const;
    std::string getUserId() const;
    int getQuotaAmount() const;
    double getPrice() const;
    time_t getTransactionTime() const;
    bool wasSuccessful() const;

private:
    std::string transactionId_;
    std::string userId_;
    int quotaAmount_;
    double price_;
    time_t transactionTime_;
    bool success_;
};

class PaymentProcessor {
public:
    PaymentProcessor();
    ~PaymentProcessor();

    std::string initiatePayment(const std::string& userId, int quotaAmount, double price);
    bool completePayment(const std::string& paymentToken);
    bool cancelPayment(const std::string& paymentToken);
};

class QuotaPackage {
public:
    QuotaPackage(int quotaAmount, double price, const std::string& description);
    ~QuotaPackage();

    int getQuotaAmount() const;
    double getPrice() const;
    std::string getDescription() const;

private:
    int quotaAmount_;
    double price_;
    std::string description_;
};

class PaymentGatewayClient {
public:
    PaymentGatewayClient();
    ~PaymentGatewayClient();

    std::string createPaymentSession(double amount, const std::string& currency,
                                    const std::string& successUrl, const std::string& cancelUrl);
    bool verifyPayment(const std::string& sessionId);
};

} // namespace PaymentService

namespace UserService {

class UserProfileManager {
public:
    UserProfileManager();
    ~UserProfileManager();

    void updateUserProfile(const AuthService::AuthUserProfile& profile);
    AuthService::AuthUserProfile getUserProfile(const std::string& userId) const;
    void updateLastLogin(const std::string& userId);
};

class UserDashboard {
public:
    UserDashboard();
    ~UserDashboard();

    std::vector<ChartService::ChartMetadata> getUserChartHistory(const std::string& userId) const;
    void addChartToHistory(const std::string& userId, const ChartService::ChartMetadata& metadata);
    bool deleteChartFromHistory(const std::string& userId, const std::string& chartId);
};

class ProfileDataCache {
public:
    ProfileDataCache();
    ~ProfileDataCache();

    void cacheProfile(const AuthService::AuthUserProfile& profile);
    AuthService::AuthUserProfile getCachedProfile(const std::string& userId) const;
    void clearCache(const std::string& userId);
};

} // namespace UserService

namespace FrontendService {

class ChartPreviewUI {
public:
    ChartPreviewUI();
    ~ChartPreviewUI();

    void displayPreview(const std::vector<char>& previewData);
    bool confirmPreview();
};

class DashboardUI {
public:
    DashboardUI();
    ~DashboardUI();

    void displayChartHistory(const std::vector<ChartService::ChartMetadata>& charts);
    void displayChartPreview(const std::vector<char>& previewData);
    ChartService::ChartFormat selectDownloadFormat();
    std::string selectChartToView(const std::vector<ChartService::ChartMetadata>& charts);
    bool confirmChartDeletion();
};

class ChartGeneratorUI {
public:
    ChartGeneratorUI();
    ~ChartGeneratorUI();

    ChartService::ChartType selectChartType();
    std::vector<char> uploadCSVFile();
    void displayValidationErrors(const std::vector<std::string>& errors);
    void displaySuccessMessage(const std::string& message);
};

class QuotaManagementUI {
public:
    QuotaManagementUI();
    ~QuotaManagementUI();

    void displayQuotaStatus(int remainingQuota, int totalQuota);
    int selectQuotaPackage(const std::vector<PaymentService::QuotaPackage>& packages);
    void displayPaymentInitiated();
    void displayPaymentSuccess();
    void displayPaymentFailure();
};

class ProfileUI {
public:
    ProfileUI();
    ~ProfileUI();

    void displayProfile(const AuthService::AuthUserProfile& profile, int remainingQuota);
    void displayErrorMessage(const std::string& message);
};

class LandingPageUI {
public:
    LandingPageUI();
    ~LandingPageUI();

    void displayLandingPage();
    bool promptForLogin();
};

} // namespace FrontendService

// ====================== MICROSERVICE COORDINATION CLASSES ======================

namespace MicroserviceCoordination {

class ChartGenerationCoordinator {
public:
    ChartGenerationCoordinator(std::shared_ptr<DataService::DataValidator> validator,
                              std::shared_ptr<ChartService::ChartGenerator> generator,
                              std::shared_ptr<ChartService::ChartStorage> storage,
                              std::shared_ptr<AuthService::AuthQuotaManager> quotaManager);
    ~ChartGenerationCoordinator();

    bool processChartGeneration(const std::string& userId,
                               const std::vector<std::map<std::string, std::string>>& csvData,
                               ChartService::ChartType chartType,
                               const std::vector<ChartService::ChartFormat>& formats);

private:
    std::shared_ptr<DataService::DataValidator> validator_;
    std::shared_ptr<ChartService::ChartGenerator> generator_;
    std::shared_ptr<ChartService::ChartStorage> storage_;
    std::shared_ptr<AuthService::AuthQuotaManager> quotaManager_;
};

class UserSessionCoordinator {
public:
    UserSessionCoordinator(std::shared_ptr<AuthService::GoogleAuthClient> authClient,
                          std::shared_ptr<AuthService::AuthSessionManager> sessionManager,
                          std::shared_ptr<UserService::UserProfileManager> profileManager);
    ~UserSessionCoordinator();

    std::string authenticateUser(const std::string& authToken);
    bool validateSession(const std::string& sessionId);
    std::string getUserIdFromSession(const std::string& sessionId);

private:
    std::shared_ptr<AuthService::GoogleAuthClient> authClient_;
    std::shared_ptr<AuthService::AuthSessionManager> sessionManager_;
    std::shared_ptr<UserService::UserProfileManager> profileManager_;
};

class QuotaPurchaseCoordinator {
public:
    QuotaPurchaseCoordinator(std::shared_ptr<PaymentService::PaymentProcessor> paymentProcessor,
                            std::shared_ptr<AuthService::AuthQuotaManager> quotaManager,
                            std::shared_ptr<PaymentService::PaymentGatewayClient> gatewayClient);
    ~QuotaPurchaseCoordinator();

    bool processQuotaPurchase(const std::string& userId, int quotaAmount, double price);

private:
    std::shared_ptr<PaymentService::PaymentProcessor> paymentProcessor_;
    std::shared_ptr<AuthService::AuthQuotaManager> quotaManager_;
    std::shared_ptr<PaymentService::PaymentGatewayClient> gatewayClient_;
};

} // namespace MicroserviceCoordination

#endif // MYCHARTS_CLASS_DIAGRAM_H