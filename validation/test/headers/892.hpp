#ifndef MYCHARTS_ARCHITECTURE_H
#define MYCHARTS_ARCHITECTURE_H

#include <string>
#include <vector>
#include <memory>
#include <ctime>
#include <unordered_map>

namespace AuthService {
    class AuthUserProfile;
    class AuthGoogleOAuthClient;
    class AuthSessionManager;
}

namespace UserService {
    class UserProfileManager;
    class UserQuotaManager;
    class UserTransaction;
}

namespace ChartService {
    class ChartTemplateManager;
    class ChartGenerator;
    class ChartValidator;
    class ChartStorage;
    class ChartMetadata;
}

namespace PaymentService {
    class PaymentGatewayClient;
    class PaymentTransaction;
    class QuotaPackage;
}

namespace ApiGateway {
    class ApiRequestHandler;
    class ApiResponse;
}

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
    std::string getAccessToken() const;
    void setAccessToken(const std::string& token);
    time_t getLastLoginTimestamp() const;
    void updateLastLoginTimestamp();

private:
    std::string googleId_;
    std::string name_;
    std::string email_;
    std::string profilePictureUrl_;
    std::string accessToken_;
    time_t lastLoginTimestamp_;
};

class AuthGoogleOAuthClient {
public:
    AuthGoogleOAuthClient();
    ~AuthGoogleOAuthClient();

    std::string generateAuthUrl() const;
    std::unique_ptr<AuthUserProfile> authenticateUser(const std::string& authCode);
    bool validateToken(const std::string& token) const;
};

class AuthSessionManager {
public:
    AuthSessionManager();
    ~AuthSessionManager();

    std::string createSession(const AuthUserProfile& userProfile);
    bool validateSession(const std::string& sessionId) const;
    std::unique_ptr<AuthUserProfile> getUserProfile(const std::string& sessionId) const;
    void invalidateSession(const std::string& sessionId);

private:
    std::unordered_map<std::string, AuthUserProfile> activeSessions_;
};

} // namespace AuthService

namespace UserService {

class UserProfile {
public:
    UserProfile(const std::string& userId, const std::string& name,
               const std::string& email, const std::string& profilePictureUrl,
               int initialQuota);
    ~UserProfile();

    std::string getUserId() const;
    std::string getName() const;
    std::string getEmail() const;
    std::string getProfilePictureUrl() const;
    int getRemainingQuota() const;
    void setRemainingQuota(int quota);
    time_t getAccountCreationTimestamp() const;
    time_t getLastLoginTimestamp() const;
    void updateLastLoginTimestamp();

private:
    std::string userId_;
    std::string name_;
    std::string email_;
    std::string profilePictureUrl_;
    int remainingQuota_;
    time_t accountCreationTimestamp_;
    time_t lastLoginTimestamp_;
};

class UserQuotaManager {
public:
    UserQuotaManager();
    ~UserQuotaManager();

    bool checkQuota(const std::string& userId) const;
    bool decrementQuota(const std::string& userId);
    void incrementQuota(const std::string& userId, int amount);
    int getRemainingQuota(const std::string& userId) const;

private:
    std::unordered_map<std::string, int> userQuotas_;
};

class UserTransaction {
public:
    enum class TransactionStatus { PENDING, COMPLETED, FAILED };

    UserTransaction(const std::string& transactionId, const std::string& userId,
                   int quotaChange, const std::string& paymentReference);
    ~UserTransaction();

    std::string getTransactionId() const;
    std::string getUserId() const;
    int getQuotaChange() const;
    std::string getPaymentReference() const;
    TransactionStatus getStatus() const;
    void setStatus(TransactionStatus status);
    time_t getTransactionTimestamp() const;

private:
    std::string transactionId_;
    std::string userId_;
    int quotaChange_;
    std::string paymentReference_;
    TransactionStatus status_;
    time_t transactionTimestamp_;
};

class UserProfileManager {
public:
    UserProfileManager();
    ~UserProfileManager();

    std::unique_ptr<UserProfile> getUserProfile(const std::string& userId) const;
    void updateUserProfile(const UserProfile& userProfile);
    void createUserProfile(const std::string& userId, const std::string& name,
                          const std::string& email, const std::string& profilePictureUrl);
    void updateLastLogin(const std::string& userId);

private:
    std::unordered_map<std::string, UserProfile> userProfiles_;
};

} // namespace UserService

namespace ChartService {

enum class ChartType { BASIC_LINE, LINE_WITH_ANNOTATIONS, BASIC_COLUMN };

class ChartTemplate {
public:
    ChartTemplate(ChartType type, const std::string& csvTemplate,
                 const std::string& highchartsConfig);
    ~ChartTemplate();

    ChartType getType() const;
    std::string getCsvTemplate() const;
    std::string getHighchartsConfig() const;

private:
    ChartType type_;
    std::string csvTemplate_;
    std::string highchartsConfig_;
};

class ChartTemplateManager {
public:
    ChartTemplateManager();
    ~ChartTemplateManager();

    std::unique_ptr<ChartTemplate> getTemplate(ChartType type) const;
    std::vector<ChartType> getAvailableChartTypes() const;

private:
    std::unordered_map<ChartType, ChartTemplate> templates_;
};

class ChartData {
public:
    ChartData(const std::vector<std::string>& headers, const std::vector<std::vector<std::string>>& rows);
    ~ChartData();

    const std::vector<std::string>& getHeaders() const;
    const std::vector<std::vector<std::string>>& getRows() const;
    bool validateHeaders(const std::vector<std::string>& expectedHeaders) const;

private:
    std::vector<std::string> headers_;
    std::vector<std::vector<std::string>> rows_;
};

class ChartValidator {
public:
    ChartValidator();
    ~ChartValidator();

    bool validateCsvData(const ChartData& chartData, ChartType type) const;
    std::vector<std::string> getValidationErrors() const;

private:
    std::vector<std::string> validationErrors_;
    bool validateDataTypes(const ChartData& chartData) const;
    bool validateMandatoryFields(const ChartData& chartData) const;
};

class ChartMetadata {
public:
    ChartMetadata(const std::string& chartId, const std::string& userId,
                 ChartType type, const std::string& highchartsJson,
                 const std::vector<std::string>& filePaths);
    ~ChartMetadata();

    std::string getChartId() const;
    std::string getUserId() const;
    ChartType getType() const;
    std::string getHighchartsJson() const;
    std::vector<std::string> getFilePaths() const;
    time_t getCreationTimestamp() const;

private:
    std::string chartId_;
    std::string userId_;
    ChartType type_;
    std::string highchartsJson_;
    std::vector<std::string> filePaths_;
    time_t creationTimestamp_;
};

class ChartGenerator {
public:
    ChartGenerator();
    ~ChartGenerator();

    std::unique_ptr<ChartMetadata> generateChart(const ChartData& chartData,
                                                ChartType type,
                                                const std::string& userId);
    std::string renderPreview(const ChartData& chartData, ChartType type) const;

private:
    std::string generateHighchartsJson(const ChartData& chartData, ChartType type) const;
};

class ChartStorage {
public:
    ChartStorage();
    ~ChartStorage();

    void saveChart(const ChartMetadata& metadata);
    std::unique_ptr<ChartMetadata> getChart(const std::string& chartId) const;
    std::vector<std::unique_ptr<ChartMetadata>> getUserCharts(const std::string& userId) const;
    void deleteChart(const std::string& chartId);

private:
    std::unordered_map<std::string, ChartMetadata> chartStore_;
};

} // namespace ChartService

namespace PaymentService {

class QuotaPackage {
public:
    QuotaPackage(int id, const std::string& name, int quotaAmount, double price);
    ~QuotaPackage();

    int getId() const;
    std::string getName() const;
    int getQuotaAmount() const;
    double getPrice() const;

private:
    int id_;
    std::string name_;
    int quotaAmount_;
    double price_;
};

class PaymentTransaction {
public:
    enum class PaymentStatus { PENDING, COMPLETED, FAILED, REFUNDED };

    PaymentTransaction(const std::string& transactionId, const std::string& userId,
                      int packageId, double amount, const std::string& paymentReference);
    ~PaymentTransaction();

    std::string getTransactionId() const;
    std::string getUserId() const;
    int getPackageId() const;
    double getAmount() const;
    std::string getPaymentReference() const;
    PaymentStatus getStatus() const;
    void setStatus(PaymentStatus status);
    time_t getTransactionTimestamp() const;

private:
    std::string transactionId_;
    std::string userId_;
    int packageId_;
    double amount_;
    std::string paymentReference_;
    PaymentStatus status_;
    time_t transactionTimestamp_;
};

class PaymentGatewayClient {
public:
    PaymentGatewayClient();
    ~PaymentGatewayClient();

    std::string initiatePayment(const std::string& userId, double amount,
                               const std::string& currency, const std::string& description);
    bool verifyPayment(const std::string& paymentReference);
    bool refundPayment(const std::string& paymentReference);

private:
    // Simulated payment gateway integration
};

class QuotaPackageManager {
public:
    QuotaPackageManager();
    ~QuotaPackageManager();

    std::vector<QuotaPackage> getAvailablePackages() const;
    std::unique_ptr<QuotaPackage> getPackageById(int id) const;

private:
    std::vector<QuotaPackage> packages_;
};

} // namespace PaymentService

namespace ApiGateway {

class ApiRequest {
public:
    enum class RequestType {
        AUTHENTICATE,
        GET_PROFILE,
        UPDATE_PROFILE,
        DOWNLOAD_TEMPLATE,
        UPLOAD_CSV,
        GENERATE_CHART,
        GET_CHART_HISTORY,
        DOWNLOAD_CHART,
        DELETE_CHART,
        PURCHASE_QUOTA,
        GET_QUOTA_PACKAGES
    };

    ApiRequest(RequestType type, const std::string& sessionId,
              const std::unordered_map<std::string, std::string>& parameters);
    ~ApiRequest();

    RequestType getType() const;
    std::string getSessionId() const;
    std::unordered_map<std::string, std::string> getParameters() const;

private:
    RequestType type_;
    std::string sessionId_;
    std::unordered_map<std::string, std::string> parameters_;
};

class ApiResponse {
public:
    enum class Status { SUCCESS, UNAUTHORIZED, BAD_REQUEST, NOT_FOUND, ERROR };

    ApiResponse(Status status, const std::string& message,
               const std::unordered_map<std::string, std::string>& data);
    ~ApiResponse();

    Status getStatus() const;
    std::string getMessage() const;
    std::unordered_map<std::string, std::string> getData() const;

private:
    Status status_;
    std::string message_;
    std::unordered_map<std::string, std::string> data_;
};

class ApiRequestHandler {
public:
    ApiRequestHandler(std::shared_ptr<AuthService::AuthSessionManager> authSessionManager,
                     std::shared_ptr<UserService::UserProfileManager> userProfileManager,
                     std::shared_ptr<UserService::UserQuotaManager> userQuotaManager,
                     std::shared_ptr<ChartService::ChartTemplateManager> chartTemplateManager,
                     std::shared_ptr<ChartService::ChartGenerator> chartGenerator,
                     std::shared_ptr<ChartService::ChartStorage> chartStorage,
                     std::shared_ptr<PaymentService::PaymentGatewayClient> paymentGatewayClient,
                     std::shared_ptr<PaymentService::QuotaPackageManager> quotaPackageManager);
    ~ApiRequestHandler();

    ApiResponse handleRequest(const ApiRequest& request);

private:
    std::shared_ptr<AuthService::AuthSessionManager> authSessionManager_;
    std::shared_ptr<UserService::UserProfileManager> userProfileManager_;
    std::shared_ptr<UserService::UserQuotaManager> userQuotaManager_;
    std::shared_ptr<ChartService::ChartTemplateManager> chartTemplateManager_;
    std::shared_ptr<ChartService::ChartGenerator> chartGenerator_;
    std::shared_ptr<ChartService::ChartStorage> chartStorage_;
    std::shared_ptr<PaymentService::PaymentGatewayClient> paymentGatewayClient_;
    std::shared_ptr<PaymentService::QuotaPackageManager> quotaPackageManager_;

    ApiResponse handleAuthentication(const ApiRequest& request);
    ApiResponse handleGetProfile(const ApiRequest& request);
    ApiResponse handleDownloadTemplate(const ApiRequest& request);
    ApiResponse handleUploadCsv(const ApiRequest& request);
    ApiResponse handleGenerateChart(const ApiRequest& request);
    ApiResponse handleGetChartHistory(const ApiRequest& request);
    ApiResponse handleDownloadChart(const ApiRequest& request);
    ApiResponse handleDeleteChart(const ApiRequest& request);
    ApiResponse handlePurchaseQuota(const ApiRequest& request);
    ApiResponse handleGetQuotaPackages(const ApiRequest& request);
};

} // namespace ApiGateway

#endif // MYCHARTS_ARCHITECTURE_H