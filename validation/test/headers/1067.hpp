#ifndef MYCHARTS_MICROSERVICES_CLASSES_H
#define MYCHARTS_MICROSERVICES_CLASSES_H

#include <string>
#include <vector>
#include <map>
#include <memory>
#include <chrono>
#include <functional>

// Forward declarations for cross-namespace dependencies
namespace auth {
    class UserSession;
}
namespace chartgen {
    class ChartTemplate;
    class ChartDataValidator;
    class HighchartsRenderer;
}
namespace storage {
    class ChartStorage;
    class QuotaManager;
}
namespace payment {
    class PaymentGateway;
    class TransactionRecord;
}
namespace api {
    class ApiRequestHandler;
}

// Namespace: auth (Authentication Service)
namespace auth {

class GoogleOAuthClient {
public:
    std::string getAuthorizationUrl();
    bool validateAccessToken(const std::string& token);
    std::map<std::string, std::string> getUserInfo(const std::string& accessToken);
};

class UserSession {
public:
    std::string sessionId;
    std::string userId;
    std::chrono::system_clock::time_point createdAt;
    std::chrono::system_clock::time_point lastActivity;
    bool isValid() const;
};

class SessionManager {
public:
    std::shared_ptr<UserSession> createSession(const std::string& userId);
    void invalidateSession(const std::string& sessionId);
    std::shared_ptr<UserSession> getSession(const std::string& sessionId);
};

} // namespace auth

// Namespace: template (Template Service)
namespace charttemplate {

class ChartType {
public:
    enum Type { BASIC_LINE, LINE_WITH_ANNOTATIONS, BASIC_COLUMN };
    static std::string toString(Type type);
};

class CSVTemplate {
public:
    ChartType::Type chartType;
    std::string headers;
    std::vector<std::string> sampleRows;
    std::string formattingGuidelines;
    
    CSVTemplate(ChartType::Type type);
    std::string generateCSVContent() const;
};

class TemplateRepository {
public:
    std::shared_ptr<CSVTemplate> getTemplate(ChartType::Type type);
    void addTemplate(const std::shared_ptr<CSVTemplate>& templatePtr);
};

} // namespace charttemplate

// Namespace: validation (Validation Service)
namespace validation {

class CSVValidator {
public:
    struct ValidationResult {
        bool isValid;
        std::vector<std::string> errors;
        ChartType::Type chartType;
    };

    ValidationResult validate(const std::string& csvContent, ChartType::Type expectedType);
};

class DataValidator {
public:
    struct FieldValidationResult {
        bool isValid;
        std::string fieldName;
        std::string errorMessage;
    };

    std::vector<FieldValidationResult> validateDataTypes(const std::string& csvContent, ChartType::Type type);
    bool checkMandatoryFields(const std::string& csvContent, const std::vector<std::string>& mandatoryFields);
};

} // namespace validation

// Namespace: chartgen (Chart Generation Service)
namespace chartgen {

class ChartData {
public:
    std::string csvContent;
    ChartType::Type chartType;
    std::map<std::string, std::string> metadata;

    ChartData(const std::string& csv, ChartType::Type type);
};

class HighchartsJSON {
public:
    std::string chartConfig;
    
    static HighchartsJSON fromChartData(const ChartData& data);
};

class HighchartsRenderer {
public:
    struct RenderedChart {
        std::string pdf;
        std::string png;
        std::string svg;
        std::string html;
    };

    RenderedChart render(const HighchartsJSON& json);
};

class ChartGenerator {
public:
    std::shared_ptr<ChartData> parseCSV(const std::string& csvContent, ChartType::Type type);
    HighchartsJSON generateHighchartsConfig(const std::shared_ptr<ChartData>& data);
};

} // namespace chartgen

// Namespace: storage (Storage Service)
namespace storage {

class User {
public:
    std::string userId;
    std::string name;
    std::string email;
    std::string profilePictureUrl;
    int remainingQuota;
    int totalQuota;
    std::chrono::system_clock::time_point createdAt;
    std::chrono::system_clock::time_point lastLogin;

    User();
};

class ChartRecord {
public:
    std::string chartId;
    std::string userId;
    ChartType::Type chartType;
    std::chrono::system_clock::time_point createdAt;
    std::string highchartsJson;
};

class ChartStorage {
public:
    bool saveChart(const ChartRecord& record);
    std::vector<ChartRecord> getUserCharts(const std::string& userId);
    ChartRecord getChartById(const std::string& chartId, const std::string& userId);
    bool deleteChart(const std::string& chartId, const std::string& userId);
};

class QuotaManager {
public:
    bool decrementQuota(const std::string& userId);
    int getRemainingQuota(const std::string& userId);
    bool increaseQuota(const std::string& userId, int amount);
    bool hasAvailableQuota(const std::string& userId);
};

class UserRepository {
public:
    User getUserById(const std::string& userId);
    void updateUser(const User& user);
    bool userExists(const std::string& userId);
};

} // namespace storage

// Namespace: payment (Payment Service)
namespace payment {

class PaymentPackage {
public:
    std::string packageId;
    int quotaAmount;
    double price;
    std::string currency;

    PaymentPackage(const std::string& id, int quota, double price);
};

class TransactionRecord {
public:
    std::string transactionId;
    std::string userId;
    int quotaPurchased;
    double amountPaid;
    std::chrono::system_clock::time_point timestamp;
    bool successful;

    TransactionRecord(const std::string& txnId, const std::string& userId, int quota, double amount);
};

class PaymentGateway {
public:
    struct PaymentResult {
        bool success;
        std::string transactionId;
        std::string errorMessage;

        PaymentResult(bool s, const std::string& txnId = "", const std::string& msg = "");
    };

    PaymentResult initiatePayment(const std::string& userId, const PaymentPackage& package);
    bool verifyPayment(const std::string& transactionId);
};

class QuotaPurchaser {
public:
    bool purchaseQuotas(const std::string& userId, const PaymentPackage& package);
};

} // namespace payment

// Namespace: api (API Gateway Service)
namespace api {

class ApiRequest {
public:
    std::string method;
    std::string path;
    std::map<std::string, std::string> headers;
    std::map<std::string, std::string> queryParams;
    std::string body;

    ApiRequest(const std::string& m, const std::string& p);
};

class ApiResponse {
public:
    int statusCode;
    std::map<std::string, std::string> headers;
    std::string body;

    ApiResponse(int code);
};

class ApiRequestHandler {
public:
    virtual ApiResponse handle(const ApiRequest& request) = 0;
};

class AuthController : public ApiRequestHandler {
public:
    ApiResponse handle(const ApiRequest& request) override;
};

class TemplateController : public ApiRequestHandler {
public:
    ApiResponse handle(const ApiRequest& request) override;
};

class ChartController : public ApiRequestHandler {
public:
    ApiResponse handle(const ApiRequest& request) override;
};

class QuotaController : public ApiRequestHandler {
public:
    ApiResponse handle(const ApiRequest& request) override;
};

class ProfileController : public ApiRequestHandler {
public:
    ApiResponse handle(const ApiRequest& request) override;
};

class ChartHistoryController : public ApiRequestHandler {
public:
    ApiResponse handle(const ApiRequest& request) override;
};

class DownloadController : public ApiRequestHandler {
public:
    ApiResponse handle(const ApiRequest& request) override;
};

class UploadController : public ApiRequestHandler {
public:
    ApiResponse handle(const ApiRequest& request) override;
};

class PaymentController : public ApiRequestHandler {
public:
    ApiResponse handle(const ApiRequest& request) override;
};

class Router {
public:
    void registerHandler(const std::string& path, const std::string& method, 
                         std::shared_ptr<ApiRequestHandler> handler);
    ApiResponse route(const ApiRequest& request);

private:
    std::map<std::string, std::map<std::string, std::shared_ptr<ApiRequestHandler>>> routes;
};

} // namespace api

#endif // MYCHARTS_MICROSERVICES_CLASSES_H