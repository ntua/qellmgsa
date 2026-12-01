#ifndef MYCHARTS_MICROSERVICES_CLASSES_H
#define MYCHARTS_MICROSERVICES_CLASSES_H

#include <string>
#include <vector>
#include <map>
#include <chrono>
#include <memory>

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
    class ChartMetadataStore;
    class FileStorageService;
}
namespace quota {
    class UserQuotaManager;
    class QuotaTransactionRecord;
}
namespace payment {
    class PaymentGatewayAdapter;
    class TransactionProcessor;
}
namespace dashboard {
    class UserProfile;
    class ChartHistoryViewer;
}

// Namespace: auth (Authentication Service)
namespace auth {
    using namespace std::chrono;

    class GoogleOAuthClient;
    class UserSessionManager;

    class User {
    public:
        std::string userId;
        std::string googleId;
        std::string name;
        std::string email;
        std::string profilePictureUrl;
        time_t createdAt;
        time_t lastLogin;

        User();
        virtual ~User();

        void updateLastLogin();
    };

    class GoogleOAuthClient {
    public:
        GoogleOAuthClient();
        virtual ~GoogleOAuthClient();

        virtual std::string authenticate(const std::string& authorizationCode);
        virtual bool validateToken(const std::string& token);
        virtual User getUserInfo(const std::string& accessToken);
    };

    class UserSession {
    public:
        std::string sessionId;
        std::string userId;
        time_t createdAt;
        bool isActive;

        UserSession();
        virtual ~UserSession();

        void expire();
    };

    class UserSessionManager {
    public:
        UserSessionManager();
        virtual ~UserSessionManager();

        std::shared_ptr<UserSession> createSession(const std::string& userId);
        void invalidateSession(const std::string& sessionId);
        std::shared_ptr<User> getCurrentUser(const std::string& sessionId);
    };
}

// Namespace: chartgen (Chart Generation Service)
namespace chartgen {
    using namespace std::chrono;

    class ChartTemplate;
    class ChartDataValidator;
    class HighchartsRenderer;
    class ChartGenerator;

    enum class ChartType {
        BASIC_LINE,
        LINE_WITH_ANNOTATIONS,
        BASIC_COLUMN
    };

    class ChartTemplate {
    public:
        ChartType chartType;
        std::string templateId;
        std::vector<std::string> requiredColumns;
        std::map<std::string, std::string> columnDataTypes;
        std::vector<std::string> optionalColumns;
        std::string sampleData;

        ChartTemplate();
        virtual ~ChartTemplate();

        static std::shared_ptr<ChartTemplate> getTemplate(ChartType type);
    };

    class ChartDataValidator {
    public:
        ChartDataValidator();
        virtual ~ChartDataValidator();

        bool validate(const std::string& csvContent, ChartType chartType);
        std::vector<std::string> getValidationErrors(const std::string& csvContent, ChartType chartType);
    };

    class HighchartsRenderer {
    public:
        HighchartsRenderer();
        virtual ~HighchartsRenderer();

        std::string renderChart(const std::string& chartData, ChartType chartType);
    };

    class Chart {
    public:
        std::string chartId;
        std::string userId;
        ChartType type;
        std::string csvData;
        std::string highchartsJson;
        time_t createdAt;

        Chart();
        virtual ~Chart();

        void setHighchartsJson(const std::string& json);
    };

    class ChartGenerator {
    public:
        ChartGenerator();
        virtual ~ChartGenerator();

        std::shared_ptr<Chart> generate(const std::string& csvContent, ChartType chartType, const std::string& userId);
    };
}

// Namespace: storage (Storage Service)
namespace storage {
    using namespace std::chrono;

    class ChartMetadataStore;
    class FileStorageService;
    class ChartFileRecord;

    class ChartMetadata {
    public:
        std::string chartId;
        std::string userId;
        std::string chartType;
        time_t createdAt;

        ChartMetadata();
        virtual ~ChartMetadata();

        void setFromChart(const chartgen::Chart& chart);
    };

    class ChartFileRecord {
    public:
        std::string chartId;
        std::string userId;
        std::map<std::string, std::string> fileLocations; // format -> path
        time_t createdAt;

        ChartFileRecord();
        virtual ~ChartFileRecord();

        void addFile(const std::string& format, const std::string& path);
    };

    class ChartMetadataStore {
    public:
        ChartMetadataStore();
        virtual ~ChartMetadataStore();

        void save(const ChartMetadata& metadata);
        std::shared_ptr<ChartMetadata> getById(const std::string& chartId, const std::string& userId);
        std::vector<ChartMetadata> listByUser(const std::string& userId);
    };

    class FileStorageService {
    public:
        enum class FileType { PDF, PNG, SVG, HTML };

        FileStorageService();
        virtual ~FileStorageService();

        std::string save(const std::string& content, FileType type, const std::string& chartId);
        std::string load(const std::string& path);
    };
}

// Namespace: quota (Quota Management Service)
namespace quota {
    using namespace std::chrono;

    class UserQuotaManager;
    class QuotaTransactionRecord;
    class QuotaPackage;

    class UserQuota {
    public:
        std::string userId;
        int remainingQuota;
        time_t lastUpdated;

        UserQuota();
        virtual ~UserQuota();

        void decrement(int amount = 1);
        void increment(int amount);
    };

    class QuotaTransactionRecord {
    public:
        std::string transactionId;
        std::string userId;
        int quotaChange;
        time_t timestamp;
        std::string description;

        QuotaTransactionRecord();
        virtual ~QuotaTransactionRecord();

        void recordDebit(int amount);
        void recordCredit(int amount, const std::string& description = "");
    };

    class QuotaPackage {
    public:
        int quotaAmount;
        double price;

        QuotaPackage();
        virtual ~QuotaPackage();

        static std::vector<QuotaPackage> getDefaultPackages();
    };

    class UserQuotaManager {
    public:
        UserQuotaManager();
        virtual ~UserQuotaManager();

        std::shared_ptr<UserQuota> getQuota(const std::string& userId);
        bool consumeQuota(const std::string& userId, int amount = 1);
        void replenishQuota(const std::string& userId, int amount);
    };
}

// Namespace: payment (Payment Service)
namespace payment {
    using namespace std::chrono;

    class PaymentGatewayAdapter;
    class TransactionProcessor;
    class PaymentRecord;

    enum class PaymentStatus {
        PENDING,
        SUCCESS,
        FAILED,
        PARTIAL
    };

    class PaymentRecord {
    public:
        std::string transactionId;
        std::string userId;
        int purchasedQuotaAmount;
        double amountPaid;
        PaymentStatus status;
        time_t timestamp;

        PaymentRecord();
        virtual ~PaymentRecord();

        void markSuccess(double amountPaid);
        void markFailure(const std::string& reason = "");
    };

    class PaymentGatewayAdapter {
    public:
        enum class GatewayType { STRIPE, PAYPAL };

        PaymentGatewayAdapter();
        virtual ~PaymentGatewayAdapter();

        std::string initiateCheckout(double amount, const std::string& userId);
        bool verifyPayment(const std::string& transactionId);
    };

    class TransactionProcessor {
    public:
        TransactionProcessor();
        virtual ~TransactionProcessor();

        std::shared_ptr<PaymentRecord> processPurchase(const std::string& userId, int quotaAmount);
        void finalizeTransaction(const std::string& transactionId, PaymentStatus status);
    };
}

// Namespace: dashboard (Dashboard Service)
namespace dashboard {
    using namespace std::chrono;

    class UserProfile;
    class ChartHistoryViewer;
    class DashboardManager;

    class UserProfile {
    public:
        std::string userId;
        std::string name;
        std::string email;
        std::string profilePictureUrl;
        int remainingQuota;
        time_t createdAt;
        time_t lastLogin;

        UserProfile();
        virtual ~UserProfile();

        void updateFromAuthUser(const auth::User& user);
    };

    class ChartHistoryViewer {
    public:
        ChartHistoryViewer();
        virtual ~ChartHistoryViewer();

        std::vector<std::shared_ptr<chartgen::Chart>> listCharts(const std::string& userId);
        std::shared_ptr<chartgen::Chart> getChartById(const std::string& chartId, const std::string& userId);
    };

    class DashboardManager {
    public:
        DashboardManager();
        virtual ~DashboardManager();

        std::shared_ptr<UserProfile> getUserProfile(const std::string& userId);
        void updateLastLogin(const std::string& userId);
    };
}

// Cross-namespace dependencies (explicit forward declarations for completeness)
namespace auth {
    class UserSessionManager;
}
namespace chartgen {
    class ChartGenerator;
}
namespace storage {
    class ChartMetadataStore;
    class FileStorageService;
}
namespace quota {
    class UserQuotaManager;
}
namespace payment {
    class TransactionProcessor;
}
namespace dashboard {
    class DashboardManager;
}

#endif // MYCHARTS_MICROSERVICES_CLASSES_H