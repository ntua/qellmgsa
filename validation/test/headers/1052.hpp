#ifndef CHART_SERVICE_ARCHITECTURE_H
#define CHART_SERVICE_ARCHITECTURE_H

#include <string>
#include <vector>
#include <map>
#include <memory>
#include <chrono>
#include <functional>

// Forward declarations for cross-namespace dependencies
namespace auth {
    class GoogleOAuthClient;
}
namespace user {
    class UserProfileManager;
}
namespace chart {
    class ChartGenerator;
}
namespace storage {
    class ChartStorageService;
}
namespace quota {
    class QuotaManager;
}
namespace payment {
    class PaymentGatewayClient;
}
namespace dashboard {
    class DashboardRenderer;
}
namespace validation {
    class CSVValidator;
}
namespace api {
    class ChartAPIServer;
}

// Namespace: auth
namespace auth {

class GoogleOAuthClient {
public:
    struct OAuthToken {
        std::string accessToken;
        std::string idToken;
        std::chrono::system_clock::time_point expiryTime;
    };

    struct UserInfo {
        std::string name;
        std::string email;
        std::string profilePictureURL;
    };

    GoogleOAuthClient();
    ~GoogleOAuthClient();

    bool validateToken(const std::string& token);
    UserInfo getUserInfo(const OAuthToken& token);
    std::string generateAuthorizationURL();
    OAuthToken exchangeCodeForTokens(const std::string& authorizationCode);

private:
    std::string clientId_;
    std::string clientSecret_;
    std::string redirectURI_;
};

} // namespace auth

// Namespace: user
namespace user {

class UserProfileManager {
public:
    struct UserProfile {
        std::string name;
        std::string email;
        std::string profilePictureURL;
        int remainingQuota;
        std::chrono::system_clock::time_point accountCreationTime;
        std::chrono::system_clock::time_point lastLoginTime;
    };

    UserProfileManager();
    ~UserProfileManager();

    bool createUser(const std::string& googleId, const auth::GoogleOAuthClient::UserInfo& info);
    UserProfile getUserProfile(const std::string& googleId);
    bool updateLastLogin(const std::string& googleId);
    bool decrementQuota(const std::string& googleId, int amount = 1);
    bool incrementQuota(const std::string& googleId, int amount = 1);
    bool userExists(const std::string& googleId) const;

private:
    std::map<std::string, UserProfile> userProfiles_;
};

} // namespace user

// Namespace: chart
namespace chart {

class ChartGenerator {
public:
    enum class ChartType {
        BasicLine,
        LineWithAnnotations,
        BasicColumn
    };

    struct ChartData {
        std::string chartType;
        std::vector<std::pair<double, double>> dataPoints;
        std::map<std::string, std::vector<std::pair<double, double>>> annotations; // for LineWithAnnotations
        std::string title;
        std::string xAxisLabel;
        std::string yAxisLabel;
    };

    struct GeneratedChart {
        std::string chartId;
        ChartType type;
        std::map<std::string, std::string> formats; // format -> content (base64 or path)
    };

    ChartGenerator();
    ~ChartGenerator();

    bool generateChart(const ChartData& data, const std::string& userId);
    GeneratedChart getGeneratedChart(const std::string& chartId);
    bool saveToFormats(const ChartData& data, const std::string& chartId);

private:
    std::map<std::string, GeneratedChart> generatedCharts_;
    std::mutex chartsMutex_;
};

} // namespace chart

// Namespace: storage
namespace storage {

class ChartStorageService {
public:
    struct StoredChart {
        std::string chartId;
        std::string userId;
        std::map<std::string, std::string> filePaths; // format -> path
        std::chrono::system_clock::time_point creationTime;
    };

    ChartStorageService();
    ~ChartStorageService();

    bool storeChart(const std::string& chartId, const std::map<std::string, std::string>& formats);
    StoredChart retrieveChart(const std::string& chartId);
    bool deleteChart(const std::string& chartId);
    std::vector<StoredChart> getUserCharts(const std::string& userId);

private:
    std::map<std::string, StoredChart> chartStorage_;
    std::mutex storageMutex_;
};

} // namespace storage

// Namespace: quota
namespace quota {

class QuotaManager {
public:
    struct QuotaPlan {
        std::string planId;
        int chartLimit;
        double price;
    };

    QuotaManager();
    ~QuoatManager();

    int getRemainingQuota(const std::string& userId);
    bool consumeQuota(const std::string& userId, int amount = 1);
    bool addQuota(const std::string& userId, int amount);
    std::vector<QuotaPlan> getAvailablePlans();
    bool purchaseQuotas(const std::string& userId, const std::string& planId);

private:
    std::map<std::string, int> userQuotas_;
    std::vector<QuotaPlan> plans_ = {
        {"basic", 10, 4.99},
        {"standard", 50, 19.99},
        {"premium", 200, 69.99}
    };
};

} // namespace quota

// Namespace: payment
namespace payment {

class PaymentGatewayClient {
public:
    struct TransactionResult {
        bool success;
        std::string transactionId;
        std::string errorMessage;
    };

    PaymentGatewayClient();
    ~PaymentGatewayClient();

    TransactionResult processPayment(const std::string& userId, double amount, const std::string& planId);
    bool verifyWebhook(const std::string& payload, const std::string& signature);

private:
    std::string apiKey_;
    std::string webhookSecret_;
};

} // namespace payment

// Namespace: dashboard
namespace dashboard {

class DashboardRenderer {
public:
    struct ChartPreview {
        std::string chartId;
        std::string thumbnailPath;
        std::string title;
        std::chrono::system_clock::time_point creationTime;
    };

    DashboardRenderer();
    ~DashboardRenderer();

    std::vector<ChartPreview> getUserChartPreviews(const std::string& userId);
    bool renderDashboardHTML(const std::string& userId, const std::string& outputPath);

private:
    std::map<std::string, std::vector<ChartPreview>> userPreviews_;
};

} // namespace dashboard

// Namespace: validation
namespace validation {

class CSVValidator {
public:
    struct ValidationResult {
        bool isValid;
        std::string errorMessage;
        std::vector<std::map<std::string, std::string>> parsedRows;
    };

    struct TemplateSpec {
        std::vector<std::pair<std::string, std::string>> columns; // name -> type (e.g., "timestamp", "double")
        std::vector<std::string> mandatoryColumns;
    };

    CSVValidator();
    ~CSVValidator();

    ValidationResult validate(const std::string& csvContent, const TemplateSpec& spec);
    TemplateSpec getTemplateSpec(chart::ChartGenerator::ChartType type);

private:
    std::map<chart::ChartGenerator::ChartType, TemplateSpec> templates_;
};

} // namespace validation

// Namespace: api
namespace api {

class ChartAPIServer {
public:
    struct APIRequest {
        std::string endpoint;
        std::map<std::string, std::string> headers;
        std::string body;
    };

    struct APIResponse {
        int statusCode;
        std::map<std::string, std::string> headers;
        std::string body;
    };

    ChartAPIServer();
    ~ChartAPIServer();

    APIResponse handleRequest(const APIRequest& request);
    void startServer(int port);

private:
    auth::GoogleOAuthClient oauthClient_;
    user::UserProfileManager userProfileManager_;
    chart::ChartGenerator chartGenerator_;
    storage::ChartStorageService chartStorage_;
    quota::QuotaManager quotaManager_;
    payment::PaymentGatewayClient paymentClient_;
    dashboard::DashboardRenderer dashboardRenderer_;
    validation::CSVValidator csvValidator_;

    APIResponse handleAuth(const APIRequest& request);
    APIResponse handleUploadCSV(const APIRequest& request);
    APIResponse handleGenerateChart(const APIRequest& request);
    APIResponse handleDownloadChart(const APIRequest& request);
    APIResponse handleDashboardData(const APIRequest& request);
    APIResponse handleQuotaPurchase(const APIRequest& request);
};

} // namespace api

#endif // CHART_SERVICE_ARCHITECTURE_H