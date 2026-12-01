#include <string>
#include <vector>
#include <map>
#include <chrono>
#include <memory>

// Forward declarations to resolve cross-namespace dependencies
namespace auth { class UserSession; }
namespace chart { class ChartMetadata; }
namespace csv { class TemplateManager; }
namespace quota { class QuotaService; }
namespace payment { class PaymentGateway; }

// Namespace: auth (Authentication & User Profile Management)
namespace auth {
    class GoogleOAuthClient;
    class UserService;

    class UserProfile {
    public:
        std::string userId;
        std::string name;
        std::string email;
        std::string profilePictureUrl;
        std::chrono::system_clock::time_point accountCreationTime;
        std::chrono::system_clock::time_point lastLoginTime;

        UserProfile();
        virtual ~UserProfile();

        void updateLastLogin();
    };

    class UserSession {
    public:
        std::string sessionId;
        std::string userId;
        std::chrono::system_clock::time_point createdAt;
        bool isValid;

        UserSession();
        virtual ~UserSession();

        void invalidate();
    };

    class GoogleOAuthClient {
    public:
        GoogleOAuthClient();
        virtual ~GoogleOAuthClient();

        std::string authenticate(const std::string& idToken);
        UserProfile fetchUserProfile(const std::string& accessToken);
    };

    class UserService {
    public:
        UserService();
        virtual ~UserService();

        UserProfile* getUserProfile(const std::string& userId);
        void updateUserProfile(UserProfile* profile);
        UserSession* createSession(const std::string& userId);
        void invalidateSession(const std::string& sessionId);
    };
}

// Namespace: csv (CSV Template & Upload Management)
namespace csv {
    class CSVValidator;
    class ChartTypeTemplate;

    enum class ChartType {
        BASIC_LINE,
        LINE_WITH_ANNOTATIONS,
        BASIC_COLUMN
    };

    class ChartTypeTemplate {
    public:
        ChartType chartType;
        std::string name;
        std::vector<std::string> requiredColumns;
        std::map<std::string, std::string> columnDataTypes; // e.g., "Date" -> "string", "Revenue" -> "number"
        std::vector<std::string> optionalColumns;
        std::string sampleData;

        ChartTypeTemplate();
        virtual ~ChartTypeTemplate();

        bool validateColumnHeaders(const std::vector<std::string>& headers) const;
    };

    class CSVValidator {
    public:
        CSVValidator();
        virtual ~CSVValidator();

        bool validate(const std::string& csvContent, ChartType chartType);
        std::vector<std::string> getValidationErrors() const;
    };

    class TemplateManager {
    public:
        TemplateManager();
        virtual ~TemplateManager();

        ChartTypeTemplate* getTemplate(ChartType chartType);
        std::string generateDownloadableCSV(const ChartType& chartType);
    };
}

// Namespace: chart (Chart Generation & Storage)
namespace chart {
    class ChartRenderer;
    class ChartStorage;

    enum class ExportFormat {
        PDF,
        PNG,
        SVG,
        HTML
    };

    struct ChartMetadata {
        std::string chartId;
        std::string userId;
        ChartType chartType;
        std::chrono::system_clock::time_point creationTime;
        std::string highchartsJson;

        ChartMetadata();
        virtual ~ChartMetadata();
    };

    class ChartRenderer {
    public:
        ChartRenderer();
        virtual ~ChartRenderer();

        bool renderPreview(const std::string& csvContent, ChartType chartType);
        bool exportChart(const std::string& highchartsJson, ExportFormat format, const std::string& outputPath);
    };

    class ChartStorage {
    public:
        ChartStorage();
        virtual ~ChartStorage();

        void saveChart(const ChartMetadata& metadata);
        std::vector<ChartMetadata> getUserCharts(const std::string& userId);
        ChartMetadata* getChartById(const std::string& chartId, const std::string& userId);
        void deleteChart(const std::string& chartId, const std::string& userId);
    };

    class ChartService {
    public:
        ChartService();
        virtual ~ChartService();

        bool generateChart(const std::string& userId, const std::string& csvContent, ChartType chartType);
        void exportChart(const std::string& chartId, const std::string& userId, ExportFormat format);
        std::vector<ChartMetadata> getHistory(const std::string& userId);
    };
}

// Namespace: quota (Quota Management)
namespace quota {
    class QuotaManager;

    struct UserQuota {
        std::string userId;
        int remainingQuota;
        int totalPurchased;

        UserQuota();
        virtual ~UserQuota();
    };

    class QuotaManager {
    public:
        QuotaManager();
        virtual ~QuotaManager();

        bool hasAvailableQuota(const std::string& userId);
        void decrementQuota(const std::string& userId);
        void incrementQuota(const std::string& userId, int amount);
        UserQuota* getUserQuota(const std::string& userId);
    };
}

// Namespace: payment (Payment & Transaction Handling)
namespace payment {
    class PaymentGateway;
    class TransactionRecord;

    struct QuotaPackage {
        int quotaAmount;
        double price;
        std::string currency;

        QuotaPackage();
        virtual ~QuotaPackage();
    };

    class TransactionRecord {
    public:
        std::string transactionId;
        std::string userId;
        int quotaPurchased;
        double amountPaid;
        std::chrono::system_clock::time_point timestamp;
        bool successful;

        TransactionRecord();
        virtual ~TransactionRecord();
    };

    class PaymentGateway {
    public:
        PaymentGateway();
        virtual ~PaymentGateway();

        bool initiatePayment(const std::string& userId, const QuotaPackage& package);
        void recordTransaction(const TransactionRecord& record);
    };

    class QuotaStoreService {
    public:
        QuotaStoreService();
        virtual ~QuotaStoreService();

        std::vector<QuotaPackage> getAvailablePackages();
        bool purchaseQuotas(const std::string& userId, const QuotaPackage& package);
    };
}

// Namespace: api (API Gateway & Request Routing)
namespace api {
    class ApiController;
    class AuthMiddleware;

    struct HttpRequest {
        std::string method;
        std::string path;
        std::map<std::string, std::string> headers;
        std::string body;

        HttpRequest();
        virtual ~HttpRequest();
    };

    struct HttpResponse {
        int statusCode;
        std::map<std::string, std::string> headers;
        std::string body;

        HttpResponse();
        virtual ~HttpResponse();
    };

    class AuthMiddleware {
    public:
        AuthMiddleware();
        virtual ~AuthMiddleware();

        bool validateToken(const HttpRequest& request);
        std::string extractUserId(const HttpRequest& request);
    };

    class ApiController {
    public:
        ApiController();
        virtual ~ApiController();

        HttpResponse handleRequest(const HttpRequest& request);
    };
}

// Namespace: dashboard (Dashboard & UI Data Aggregation)
namespace dashboard {
    class DashboardService;

    struct UserDashboardData {
        auth::UserProfile* userProfile;
        quota::UserQuota* userQuota;
        std::vector<chart::ChartMetadata> chartHistory;

        UserDashboardData();
        virtual ~UserDashboardData();
    };

    class DashboardService {
    public:
        DashboardService();
        virtual ~DashboardService();

        UserDashboardData* getDashboardData(const std::string& userId);
    };
}

// Cross-namespace dependency resolution (must appear after all namespace definitions)
namespace auth {
    class UserService;
}

namespace chart {
    class ChartStorage;
}

namespace quota {
    class QuotaManager;
}

namespace payment {
    class PaymentGateway;
}