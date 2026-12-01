// MyCharts Microservices Class Diagram in C++ Architecture as Code
#ifndef MYCHARTS_CLASS_DIAGRAM_H
#define MYCHARTS_CLASS_DIAGRAM_H

#include <string>
#include <vector>
#include <memory>
#include <ctime>
#include <unordered_map>

namespace AuthService {
    class AuthUserProfile;
    class AuthGoogleOAuthClient;
    class AuthSessionManager;
    class AuthTokenValidator;
}

namespace ChartService {
    class ChartGenerator;
    class ChartTemplateManager;
    class ChartValidator;
    class ChartStorageHandler;
    class ChartPreviewRenderer;
    class ChartFormatConverter;
}

namespace UserService {
    class UserProfileManager;
    class UserQuotaManager;
    class UserChartHistory;
    class UserTransactionRecorder;
}

namespace PaymentService {
    class PaymentGatewayClient;
    class PaymentProcessor;
    class PaymentTransaction;
    class QuotaPackage;
}

namespace ApiGateway {
    class ApiRequestRouter;
    class ApiResponseBuilder;
    class ApiAuthMiddleware;
    class ApiRateLimiter;
}

// AuthService Namespace - Handles authentication and user identity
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
    std::string getAuthToken() const;
    void updateLastLoginTimestamp();
    time_t getAccountCreationTimestamp() const;
    time_t getLastLoginTimestamp() const;

private:
    std::string googleId_;
    std::string name_;
    std::string email_;
    std::string profilePictureUrl_;
    std::string authToken_;
    time_t accountCreationTimestamp_;
    time_t lastLoginTimestamp_;
};

class AuthGoogleOAuthClient {
public:
    AuthGoogleOAuthClient();
    ~AuthGoogleOAuthClient();

    std::string generateAuthUrl();
    AuthUserProfile* authenticateUser(const std::string& authCode);
    bool validateToken(const std::string& token);
};

class AuthSessionManager {
public:
    AuthSessionManager();
    ~AuthSessionManager();

    void createSession(const AuthUserProfile& userProfile);
    void invalidateSession(const std::string& sessionId);
    bool isSessionValid(const std::string& sessionId);
    AuthUserProfile* getUserProfile(const std::string& sessionId);

private:
    std::unordered_map<std::string, AuthUserProfile*> activeSessions_;
};

class AuthTokenValidator {
public:
    AuthTokenValidator();
    ~AuthTokenValidator();

    bool validateToken(const std::string& token);
    std::string getUserIdFromToken(const std::string& token);
};

}

// ChartService Namespace - Handles chart generation, validation, and storage
namespace ChartService {

enum class ChartType { BASIC_LINE, LINE_WITH_ANNOTATIONS, BASIC_COLUMN };
enum class ChartFormat { PDF, PNG, SVG, HTML };

class ChartTemplate {
public:
    ChartTemplate(ChartType type, const std::string& csvTemplate);
    ~ChartTemplate();

    ChartType getType() const;
    std::string getCsvTemplate() const;
    std::vector<std::string> getRequiredHeaders() const;
    std::string getSampleData() const;

private:
    ChartType type_;
    std::string csvTemplate_;
    std::vector<std::string> requiredHeaders_;
    std::string sampleData_;
};

class ChartTemplateManager {
public:
    ChartTemplateManager();
    ~ChartTemplateManager();

    ChartTemplate* getTemplate(ChartType type);
    std::vector<ChartType> getAvailableChartTypes();

private:
    std::unordered_map<ChartType, ChartTemplate*> templates_;
};

class ChartData {
public:
    ChartData(const std::vector<std::string>& headers, const std::vector<std::vector<std::string>>& rows);
    ~ChartData();

    std::vector<std::string> getHeaders() const;
    std::vector<std::vector<std::string>> getRows() const;
    bool isHeaderValid(const std::vector<std::string>& requiredHeaders) const;
    bool areDataTypesValid() const;
    bool areMandatoryFieldsFilled() const;

private:
    std::vector<std::string> headers_;
    std::vector<std::vector<std::string>> rows_;
};

class ChartValidator {
public:
    ChartValidator();
    ~ChartValidator();

    bool validateChartData(const ChartData& data, ChartType type);
    std::vector<std::string> getValidationErrors() const;

private:
    std::vector<std::string> validationErrors_;
};

class Chart {
public:
    Chart(const std::string& chartId, ChartType type, const std::string& userId,
          const std::string& highchartsConfig, time_t creationTimestamp);
    ~Chart();

    std::string getChartId() const;
    ChartType getType() const;
    std::string getUserId() const;
    std::string getHighchartsConfig() const;
    time_t getCreationTimestamp() const;
    void addFormat(ChartFormat format, const std::string& filePath);

private:
    std::string chartId_;
    ChartType type_;
    std::string userId_;
    std::string highchartsConfig_;
    time_t creationTimestamp_;
    std::unordered_map<ChartFormat, std::string> formatFiles_;
};

class ChartGenerator {
public:
    ChartGenerator();
    ~ChartGenerator();

    Chart* generateChart(const ChartData& data, ChartType type, const std::string& userId);
    std::string generateHighchartsConfig(const ChartData& data, ChartType type);
};

class ChartPreviewRenderer {
public:
    ChartPreviewRenderer();
    ~ChartPreviewRenderer();

    std::string renderPreview(const std::string& highchartsConfig);
};

class ChartFormatConverter {
public:
    ChartFormatConverter();
    ~ChartFormatConverter();

    std::string convertToFormat(const std::string& highchartsConfig, ChartFormat format);
};

class ChartStorageHandler {
public:
    ChartStorageHandler();
    ~ChartStorageHandler();

    void saveChart(Chart* chart);
    Chart* loadChart(const std::string& chartId);
    std::vector<Chart*> getUserCharts(const std::string& userId);
    void deleteChart(const std::string& chartId);
    std::string getChartFilePath(const std::string& chartId, ChartFormat format);

private:
    std::unordered_map<std::string, Chart*> charts_;
};

}

// UserService Namespace - Manages user profiles, quotas, and chart history
namespace UserService {

class UserProfile {
public:
    UserProfile(const std::string& userId, const std::string& name, const std::string& email,
               const std::string& profilePictureUrl, int initialQuota);
    ~UserProfile();

    std::string getUserId() const;
    std::string getName() const;
    std::string getEmail() const;
    std::string getProfilePictureUrl() const;
    int getRemainingQuota() const;
    int getTotalQuota() const;
    time_t getAccountCreationTimestamp() const;
    time_t getLastLoginTimestamp() const;

    void updateLastLoginTimestamp();
    void setRemainingQuota(int quota);
    void incrementQuota(int amount);
    void decrementQuota();

private:
    std::string userId_;
    std::string name_;
    std::string email_;
    std::string profilePictureUrl_;
    int remainingQuota_;
    int totalQuota_;
    time_t accountCreationTimestamp_;
    time_t lastLoginTimestamp_;
};

class UserProfileManager {
public:
    UserProfileManager();
    ~UserProfileManager();

    UserProfile* createUserProfile(const std::string& userId, const std::string& name,
                                  const std::string& email, const std::string& profilePictureUrl);
    UserProfile* getUserProfile(const std::string& userId);
    void updateUserProfile(UserProfile* profile);
    void deleteUserProfile(const std::string& userId);

private:
    std::unordered_map<std::string, UserProfile*> userProfiles_;
};

class UserQuotaManager {
public:
    UserQuotaManager();
    ~UserQuotaManager();

    bool checkQuotaAvailability(const std::string& userId);
    void decrementQuota(const std::string& userId);
    void incrementQuota(const std::string& userId, int amount);
    int getRemainingQuota(const std::string& userId);

private:
    std::unordered_map<std::string, int> userQuotas_;
};

class UserChartHistory {
public:
    UserChartHistory();
    ~UserChartHistory();

    void addChartToHistory(const std::string& userId, const std::string& chartId);
    std::vector<std::string> getUserChartHistory(const std::string& userId);
    void removeChartFromHistory(const std::string& userId, const std::string& chartId);

private:
    std::unordered_map<std::string, std::vector<std::string>> userChartHistories_;
};

class UserTransactionRecorder {
public:
    UserTransactionRecorder();
    ~UserTransactionRecorder();

    void recordTransaction(const std::string& userId, const std::string& transactionId,
                          double amount, const std::string& description);
    std::vector<std::string> getUserTransactions(const std::string& userId);

private:
    std::unordered_map<std::string, std::vector<std::string>> userTransactions_;
};

}

// PaymentService Namespace - Handles quota purchases and payment processing
namespace PaymentService {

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

class PaymentTransaction {
public:
    PaymentTransaction(const std::string& transactionId, const std::string& userId,
                      double amount, const std::string& status);
    ~PaymentTransaction();

    std::string getTransactionId() const;
    std::string getUserId() const;
    double getAmount() const;
    std::string getStatus() const;
    time_t getCreationTimestamp() const;
    void setStatus(const std::string& status);

private:
    std::string transactionId_;
    std::string userId_;
    double amount_;
    std::string status_;
    time_t creationTimestamp_;
};

class PaymentGatewayClient {
public:
    PaymentGatewayClient();
    ~PaymentGatewayClient();

    std::string createPaymentSession(double amount, const std::string& currency,
                                    const std::string& description);
    bool verifyPayment(const std::string& sessionId);
    std::string getPaymentStatus(const std::string& sessionId);
};

class PaymentProcessor {
public:
    PaymentProcessor();
    ~PaymentProcessor();

    std::vector<QuotaPackage*> getAvailablePackages();
    PaymentTransaction* processPayment(const std::string& userId, const std::string& packageId,
                                      const std::string& paymentSessionId);
    bool confirmPayment(const std::string& transactionId);

private:
    std::vector<QuotaPackage*> quotaPackages_;
    std::unordered_map<std::string, PaymentTransaction*> transactions_;
};

}

// ApiGateway Namespace - Handles API requests and routing
namespace ApiGateway {

class ApiRequest {
public:
    ApiRequest(const std::string& endpoint, const std::string& method,
              const std::unordered_map<std::string, std::string>& headers,
              const std::string& body);
    ~ApiRequest();

    std::string getEndpoint() const;
    std::string getMethod() const;
    std::string getHeader(const std::string& key) const;
    std::string getBody() const;
    std::string getUserId() const;

private:
    std::string endpoint_;
    std::string method_;
    std::unordered_map<std::string, std::string> headers_;
    std::string body_;
};

class ApiResponse {
public:
    ApiResponse(int statusCode, const std::string& body);
    ~ApiResponse();

    int getStatusCode() const;
    std::string getBody() const;

private:
    int statusCode_;
    std::string body_;
};

class ApiRequestRouter {
public:
    ApiRequestRouter();
    ~ApiRequestRouter();

    ApiResponse routeRequest(const ApiRequest& request);
    void registerService(const std::string& endpoint, const std::string& serviceName);
};

class ApiResponseBuilder {
public:
    ApiResponseBuilder();
    ~ApiResponseBuilder();

    ApiResponse buildSuccessResponse(const std::string& data);
    ApiResponse buildErrorResponse(int statusCode, const std::string& message);
};

class ApiAuthMiddleware {
public:
    ApiAuthMiddleware();
    ~ApiAuthMiddleware();

    bool authenticateRequest(const ApiRequest& request);
    std::string getAuthenticatedUserId(const ApiRequest& request);
};

class ApiRateLimiter {
public:
    ApiRateLimiter();
    ~ApiRateLimiter();

    bool allowRequest(const std::string& userId);
    void recordRequest(const std::string& userId);
};

}

// Forward declarations for cross-namespace dependencies
namespace AuthService {
    class AuthUserProfile;
}

namespace UserService {
    class UserProfile;
}

namespace ChartService {
    class Chart;
}

#endif // MYCHARTS_CLASS_DIAGRAM_H