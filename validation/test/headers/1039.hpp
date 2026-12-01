#include <string>
#include <vector>
#include <map>
#include <ctime>
#include <memory>

namespace Data {
    class UserEntity;
    class ChartEntity;
    class QuotaTransactionEntity;
    class TemplateEntity;
}

namespace Business {
    class UserService;
    class ChartService;
    class QuotaService;
    class TemplateService;
}

namespace Presentation {
    class UserController;
    class ChartController;
    class QuotaController;
    class TemplateController;
}

// ============================================================================
// DATA LAYER
// ============================================================================

namespace Data {
    // Forward declarations for cross-references
    class ChartEntity;
    
    class UserEntity {
    public:
        std::string userId;
        std::string name;
        std::string email;
        std::string profilePictureUrl;
        int remainingQuota;
        time_t accountCreationTimestamp;
        time_t lastLoginTimestamp;
        
        UserEntity();
        virtual ~UserEntity();
    };

    class ChartEntity {
    public:
        std::string chartId;
        std::string userId;
        std::string chartType; // e.g., "Basic line", "Line with annotations", "Basic column"
        std::string csvData; // raw CSV content or reference
        std::string highchartsJson;
        time_t creationTimestamp;
        std::map<std::string, std::string> exportedFiles; // format -> file path/URL
        
        ChartEntity();
        virtual ~ChartEntity();
    };

    class QuotaTransactionEntity {
    public:
        std::string transactionId;
        std::string userId;
        int quotaChange; // positive for purchase, negative for chart creation
        std::string paymentTransactionId;
        time_t timestamp;
        
        QuotaTransactionEntity();
        virtual ~QuotaTransactionEntity();
    };

    class TemplateEntity {
    public:
        std::string chartType;
        std::string csvTemplateContent; // includes headers, sample rows, guidelines
        std::vector<std::string> requiredColumns;
        std::map<std::string, std::string> columnDataTypes; // column name -> expected type
        
        TemplateEntity();
        virtual ~TemplateEntity();
    };
}

// ============================================================================
// BUSINESS LAYER
// ============================================================================

namespace Business {
    class UserService {
    public:
        virtual Data::UserEntity* getUserById(const std::string& userId) = 0;
        virtual bool updateUserQuota(const std::string& userId, int delta) = 0;
        virtual Data::UserEntity* createUser(const std::string& googleId, const std::string& name,
                                             const std::string& email, const std::string& profilePictureUrl) = 0;
        virtual void updateLastLogin(const std::string& userId, time_t timestamp) = 0;
        virtual ~UserService() = default;
    };

    class ChartService {
    public:
        virtual Data::ChartEntity* createChart(const std::string& userId, const std::string& chartType,
                                               const std::string& csvData) = 0;
        virtual bool validateCSV(const std::string& chartType, const std::string& csvData) = 0;
        virtual bool saveChartToServer(Data::ChartEntity* chart, const std::string& format) = 0;
        virtual std::vector<Data::ChartEntity*> getUserCharts(const std::string& userId) = 0;
        virtual Data::ChartEntity* getChartById(const std::string& chartId) = 0;
        virtual bool deleteChart(const std::string& chartId, const std::string& userId) = 0;
        virtual ~ChartService() = default;
    };

    class QuotaService {
    public:
        virtual int getUserQuota(const std::string& userId) = 0;
        virtual bool processPaymentAndIncreaseQuota(const std::string& userId, int quotaAmount,
                                                    const std::string& paymentTransactionId) = 0;
        virtual bool recordQuotaDeduction(const std::string& userId, const std::string& chartId) = 0;
        virtual ~QuotaService() = default;
    };

    class TemplateService {
    public:
        virtual Data::TemplateEntity* getTemplateByChartType(const std::string& chartType) = 0;
        virtual bool validateCSVAgainstTemplate(Data::TemplateEntity* templateObj, const std::string& csvData) = 0;
        virtual ~TemplateService() = default;
    };
}

// ============================================================================
// PRESENTATION LAYER
// ============================================================================

namespace Presentation {
    class UserController {
    public:
        virtual void handleViewProfile(const std::string& userId) = 0;
        virtual void handleGoogleLogin(const std::string& googleId, const std::string& name,
                                       const std::string& email, const std::string& profilePictureUrl) = 0;
        virtual void handleUpdateLastLogin(const std::string& userId) = 0;
        virtual ~UserController() = default;
    };

    class ChartController {
    public:
        virtual void handleDownloadTemplate(const std::string& chartType) = 0;
        virtual void handleUploadCSVAndGenerateChart(const std::string& userId, const std::string& chartType,
                                                     const std::string& csvData) = 0;
        virtual void handleViewChartHistory(const std::string& userId) = 0;
        virtual void handleDownloadChart(const std::string& chartId, const std::string& userId,
                                         const std::string& format) = 0;
        virtual void handleDeleteChart(const std::string& chartId, const std::string& userId) = 0;
        virtual ~ChartController() = default;
    };

    class QuotaController {
    public:
        virtual void handleViewQuotas(const std::string& userId) = 0;
        virtual void handlePurchaseQuota(const std::string& userId, int quotaAmount) = 0;
        virtual void handlePaymentCallback(const std::string& userId, const std::string& transactionId,
                                           bool success) = 0;
        virtual ~QuotaController() = default;
    };

    class TemplateController {
    public:
        virtual void handleSelectChartType(const std::string& chartType) = 0;
        virtual ~TemplateController() = default;
    };
}