#ifndef MYCHARTS_CLASS_DIAGRAM_HPP
#define MYCHARTS_CLASS_DIAGRAM_HPP

#include <string>
#include <vector>
#include <map>
#include <chrono> // For timestamps

// Forward declarations for cross-namespace dependencies
namespace AuthService {
    class UserAccount;
    class AccountManager;
}

namespace QuotaService {
    class UserQuotaStatus;
    class QuotaManager;
    class PaymentTransaction;
}

namespace TemplateService {
    class ChartTemplateType;
    class TemplateCatalog;
}

namespace ChartGenService {
    class ChartInputData;
    class ChartCreationEngine;
    class CsvInputValidator;
    class HighchartsAdapter;
}

namespace ChartHistoryService {
    class ChartRecord;
    class ChartFileStorage;
    class UserChartHistory;
}

namespace GatewayService {
    class ApiRequest;
    class ApiResponse;
    class AuthMiddleware;
    class ServiceRouter;
}

// --------------------------------------------------------------------------
// AuthService Microservice
// Handles user authentication via Google and manages user profiles.
// --------------------------------------------------------------------------
namespace AuthService {

class UserAccount {
public:
    std::string userId;
    std::string name;
    std::string email;
    std::string profilePictureUrl;
    std::chrono::system_clock::time_point accountCreationTimestamp;
    std::chrono::system_clock::time_point lastLoginTimestamp;

    UserAccount(std::string userId, std::string name, std::string email,
                std::string profilePictureUrl,
                std::chrono::system_clock::time_point creationTime,
                std::chrono::system_clock::time_point lastLoginTime);

    void updateLastLogin(std::chrono::system_clock::time_point newLoginTime);
};

class GoogleAuthAdapter {
public:
    std::string clientId;
    std::string clientSecret;

    GoogleAuthAdapter(std::string clientId, std::string clientSecret);

    std::string generateAuthUrl() const;
    UserAccount authenticate(std::string authCode);
};

class AccountManager {
public:
    GoogleAuthAdapter googleAuthAdapter;
    // Represents a repository or database client for user profiles
    std::map<std::string, UserAccount> userProfiles;

    AccountManager(GoogleAuthAdapter authAdapter);

    UserAccount loginUser(std::string authCode);
    UserAccount getUserProfile(std::string userId) const;
    void registerUser(const UserAccount& newUser);
    void updateLastLoginTimestamp(std::string userId);
};

} // namespace AuthService

// --------------------------------------------------------------------------
// QuotaService Microservice
// Manages user quotas, purchases, and integrates with payment gateways.
// --------------------------------------------------------------------------
namespace QuotaService {

class UserQuotaStatus {
public:
    std::string userId;
    int remainingQuota;
    int totalQuotaPurchased;

    UserQuotaStatus(std::string userId, int initialQuota);

    void incrementQuota(int amount);
    bool decrementQuota();
    int getRemainingQuota() const;
};

class PaymentTransaction {
public:
    std::string transactionId;
    std::string userId;
    double amount;
    int quotaAmount;
    std::chrono::system_clock::time_point timestamp;
    std::string status;

    PaymentTransaction(std::string transactionId, std::string userId,
                       double amount, int quotaAmount,
                       std::chrono::system_clock::time_point timestamp,
                       std::string status);
};

class PaymentProcessor {
public:
    std::string paymentGatewayApiKey;
    std::string paymentGatewayEndpoint;

    PaymentProcessor(std::string apiKey, std::string endpoint);

    std::string initiatePayment(std::string userId, double amount, int quotaAmount);
    bool confirmPayment(std::string transactionId, std::string paymentGatewayResponse);
};

class QuotaManager {
public:
    PaymentProcessor paymentProcessor;
    // Represents a repository or database client for user quotas
    std::map<std::string, UserQuotaStatus> userQuotas;
    std::vector<PaymentTransaction> transactionHistory;

    QuotaManager(PaymentProcessor processor);

    UserQuotaStatus getQuotaStatus(std::string userId) const;
    bool hasQuota(std::string userId) const;
    void consumeQuota(std::string userId);
    std::string purchaseQuota(std::string userId, int quotaAmount, double price);
    void finalizeQuotaPurchase(std::string transactionId, std::string userId,
                               int quotaAmount, double price, bool success);
};

} // namespace QuotaService

// --------------------------------------------------------------------------
// TemplateService Microservice
// Provides CSV templates for different chart types.
// --------------------------------------------------------------------------
namespace TemplateService {

class ChartTemplateType {
public:
    std::string typeId;
    std::string name;
    std::vector<std::string> requiredColumns;
    std::map<std::string, std::string> columnDataTypes;
    std::string sampleDataCsvContent;
    std::string description;

    ChartTemplateType(std::string typeId, std::string name,
                      std::vector<std::string> requiredCols,
                      std::map<std::string, std::string> colDataTypes,
                      std::string sampleCsv, std::string desc);
};

class CsvTemplateBuilder {
public:
    CsvTemplateBuilder();

    std::string buildTemplate(const ChartTemplateType& chartType) const;
};

class TemplateCatalog {
public:
    CsvTemplateBuilder templateBuilder;
    std::map<std::string, ChartTemplateType> supportedChartTypes;

    TemplateCatalog(CsvTemplateBuilder builder);

    void addChartType(const ChartTemplateType& chartType);
    std::vector<ChartTemplateType> getAllChartTypes() const;
    ChartTemplateType getChartTypeDefinition(std::string typeId) const;
    std::string getCsvTemplate(std::string typeId) const;
};

} // namespace TemplateService

// --------------------------------------------------------------------------
// ChartGenService Microservice
// Handles CSV upload, validation, chart rendering via Highcharts, and export.
// --------------------------------------------------------------------------
namespace ChartGenService {

class ChartInputData {
public:
    std::string userId;
    std::string chartTypeId;
    std::string csvContent;

    ChartInputData(std::string userId, std::string chartTypeId, std::string csvContent);
};

class CsvInputValidator {
public:
    const TemplateService::TemplateCatalog& templateCatalog;

    CsvInputValidator(const TemplateService::TemplateCatalog& catalog);

    bool validateCsv(const ChartInputData& inputData, std::string& errorMessage) const;
};

class HighchartsAdapter {
public:
    HighchartsAdapter();

    std::string renderHighchartsJson(const ChartInputData& inputData) const;
    std::string generatePdf(const std::string& highchartsJsonConfig) const;
    std::string generatePng(const std::string& highchartsJsonConfig) const;
    std::string generateSvg(const std::string& highchartsJsonConfig) const;
    std::string generateHtml(const std::string& highchartsJsonConfig) const;
};

class ChartCreationEngine {
public:
    CsvInputValidator csvValidator;
    HighchartsAdapter highchartsAdapter;
    QuotaService::QuotaManager& quotaManager;
    ChartHistoryService::UserChartHistory& chartHistoryManager;

    ChartCreationEngine(CsvInputValidator validator, HighchartsAdapter adapter,
                        QuotaService::QuotaManager& qManager,
                        ChartHistoryService::UserChartHistory& chManager);

    ChartHistoryService::ChartRecord createChart(const ChartInputData& inputData, std::string& errorMessage);
};

} // namespace ChartGenService

// --------------------------------------------------------------------------
// ChartHistoryService Microservice
// Manages storage, retrieval, and deletion of generated charts.
// --------------------------------------------------------------------------
namespace ChartHistoryService {

class ChartRecord {
public:
    std::string chartId;
    std::string userId;
    std::string chartTypeId;
    std::chrono::system_clock::time_point creationTimestamp;
    std::string highchartsJsonConfig;

    ChartRecord(std::string chartId, std::string userId, std::string chartTypeId,
                std::chrono::system_clock::time_point creationTime,
                std::string highchartsJson);
};

class ChartFileStorage {
public:
    std::string baseStoragePath;

    ChartFileStorage(std::string path);

    void saveChartFile(const std::string& chartId, const std::string& format, const std::string& fileContent);
    std::string getChartFile(const std::string& chartId, const std::string& format) const;
    void deleteChartFiles(const std::string& chartId);
    bool chartExists(const std::string& chartId, const std::string& format) const;
};

class UserChartHistory {
public:
    ChartFileStorage chartFileStorage;
    // Represents a repository or database client for chart metadata
    std::map<std::string, std::vector<ChartRecord>> userChartRecords;

    UserChartHistory(ChartFileStorage storage);

    void addChartRecord(const ChartRecord& record,
                        const std::map<std::string, std::string>& formatContents);
    std::vector<ChartRecord> getChartsForUser(std::string userId) const;
    ChartRecord getChartRecordById(std::string chartId) const;
    std::string downloadChartFile(std::string chartId, std::string format) const;
    void deleteChart(std::string chartId);
};

} // namespace ChartHistoryService

// --------------------------------------------------------------------------
// GatewayService Microservice
// Acts as an API Gateway, routing requests and handling cross-cutting concerns.
// --------------------------------------------------------------------------
namespace GatewayService {

class ApiRequest {
public:
    std::string method;
    std::string path;
    std::map<std::string, std::string> headers;
    std::string body;
    std::string authenticatedUserId;

    ApiRequest(std::string method, std::string path,
               std::map<std::string, std::string> headers, std::string body);
};

class ApiResponse {
public:
    int statusCode;
    std::map<std::string, std::string> headers;
    std::string body;

    ApiResponse(int statusCode, std::map<std::string, std::string> headers, std::string body);
};

class AuthMiddleware {
public:
    AuthService::AccountManager& accountManager;

    AuthMiddleware(AuthService::AccountManager& manager);

    bool authenticateRequest(ApiRequest& request, ApiResponse& response) const;
};

class ServiceRouter {
public:
    AuthService::AccountManager& authManager;
    QuotaService::QuotaManager& quotaManager;
    TemplateService::TemplateCatalog& templateCatalog;
    ChartGenService::ChartCreationEngine& chartCreationEngine;
    ChartHistoryService::UserChartHistory& userChartHistory;

    ServiceRouter(AuthService::AccountManager& authMgr,
                  QuotaService::QuotaManager& quotaMgr,
                  TemplateService::TemplateCatalog& templateCat,
                  ChartGenService::ChartCreationEngine& chartGenEngine,
                  ChartHistoryService::UserChartHistory& chartHist);

    ApiResponse routeRequest(const ApiRequest& request) const;
};

class ApiGatewayFacade {
public:
    AuthMiddleware authMiddleware;
    ServiceRouter serviceRouter;

    ApiGatewayFacade(AuthMiddleware authMid, ServiceRouter router);

    ApiResponse handleIncomingRequest(ApiRequest& request);
};

} // namespace GatewayService

#endif // MYCHARTS_CLASS_DIAGRAM_HPP