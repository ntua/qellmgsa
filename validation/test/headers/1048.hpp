#ifndef MYCHARTS_CLASS_DIAGRAM_H
#define MYCHARTS_CLASS_DIAGRAM_H

#include <string>
#include <vector>
#include <map>
#include <ctime>
#include <memory>

// Forward declarations for cross-namespace dependencies
namespace Data {
    class UserEntity;
    class ChartMetadataEntity;
    class QuotaTransactionEntity;
}

namespace Business {
    class UserService;
    class ChartService;
    class QuotaService;
    class TemplateService;
}

namespace Presentation {
    class UserSessionManager;
    class ChartGeneratorView;
    class DashboardView;
    class QuotaStoreView;
}

// ============================================================================
// NAMESPACE: Data (Persistence Layer)
// ============================================================================

namespace Data {

    class UserEntity {
    public:
        std::string userId;
        std::string googleId;
        std::string name;
        std::string email;
        std::string profilePictureUrl;
        int remainingQuota;
        time_t accountCreationTimestamp;
        time_t lastLoginTimestamp;

        UserEntity();
        virtual ~UserEntity();
    };

    class ChartMetadataEntity {
    public:
        std::string chartId;
        std::string userId;
        std::string chartType; // e.g., "Basic line", "Line with annotations", "Basic column"
        std::string csvData;
        std::string highchartsJson;
        time_t creationDate;
        std::map<std::string, std::string> exportPaths; // format -> file path (PDF/PNG/SVG/HTML)

        ChartMetadataEntity();
        virtual ~ChartMetadataEntity();
    };

    class QuotaTransactionEntity {
    public:
        std::string transactionId;
        std::string userId;
        int quotaChange;
        time_t transactionTime;
        std::string status; // "SUCCESS", "FAILED", etc.
        std::string paymentGatewayTransactionId;

        QuotaTransactionEntity();
        virtual ~QuotaTransactionEntity();
    };

} // namespace Data

// ============================================================================
// NAMESPACE: Business (Business Logic Layer)
// ============================================================================

namespace Business {

    class UserService {
    public:
        virtual void authenticateWithGoogle(const std::string& googleId) = 0;
        virtual Data::UserEntity* getUserByGoogleId(const std::string& googleId) = 0;
        virtual void updateLastLoginTimestamp(Data::UserEntity* user) = 0;
        virtual bool updateUserQuota(const std::string& userId, int delta) = 0;
        virtual Data::UserEntity* getUserByUserId(const std::string& userId) = 0;
        virtual void createNewUserFromGoogleProfile(const std::string& googleId, 
                                                    const std::string& name,
                                                    const std::string& email,
                                                    const std::string& profilePictureUrl) = 0;
        virtual ~UserService();
    };

    class ChartService {
    public:
        virtual bool validateCsvAgainstTemplate(const std::string& csvContent, 
                                                const std::string& chartType) = 0;
        virtual bool generateChartFromCsv(const std::string& csvContent, 
                                          const std::string& chartType) = 0;
        virtual bool saveChartToServer(const std::string& chartId,
                                       const std::string& highchartsJson,
                                       const std::string& csvData) = 0;
        virtual bool exportChart(const std::string& chartId, 
                                 const std::string& format) = 0;
        virtual std::vector<Data::ChartMetadataEntity*> getUserCharts(const std::string& userId) = 0;
        virtual Data::ChartMetadataEntity* getChartById(const std::string& chartId) = 0;
        virtual bool deleteChart(const std::string& chartId) = 0;
        virtual ~ChartService();
    };

    class QuotaService {
    public:
        virtual bool checkQuota(const std::string& userId) = 0;
        virtual int getRemainingQuota(const std::string& userId) = 0;
        virtual bool processPaymentForQuotas(const std::string& userId, int quotaAmount) = 0;
        virtual void recordQuotaTransaction(const std::string& userId, 
                                            int quotaChange,
                                            const std::string& status,
                                            const std::string& gatewayTxId) = 0;
        virtual ~QuotaService();
    };

    class TemplateService {
    public:
        virtual std::string getCsvTemplate(const std::string& chartType) = 0;
        virtual std::vector<std::string> getSupportedChartTypes() = 0;
        virtual bool validateTemplateColumnHeaders(const std::string& csvContent, 
                                                   const std::string& chartType) = 0;
        virtual ~TemplateService();
    };

} // namespace Business

// ============================================================================
// NAMESPACE: Presentation (User Interface Layer)
// ============================================================================

namespace Presentation {

    class UserSessionManager {
    public:
        virtual void initializeUserSession(const std::string& googleId) = 0;
        virtual void logout() = 0;
        virtual bool isUserAuthenticated() const = 0;
        virtual Data::UserEntity* getCurrentUser() const = 0;
        virtual void updateSessionFromDatabase(const std::string& googleId) = 0;
        virtual ~UserSessionManager();
    };

    class ChartGeneratorView {
    public:
        virtual void showChartTypeSelector() = 0;
        virtual void displayTemplateDownload(const std::string& chartType) = 0;
        virtual bool handleCsvUpload(const std::string& filePath) = 0;
        virtual void showChartPreview(const std::string& highchartsJson) = 0;
        virtual bool confirmAndGenerateChart() = 0;
        virtual void displayValidationErrors(const std::vector<std::string>& errors) = 0;
        virtual void showExportOptions(const std::string& chartId) = 0;
        virtual ~ChartGeneratorView();
    };

    class DashboardView {
    public:
        virtual void showUserProfile(const Data::UserEntity* user) = 0;
        virtual void showChartHistory(const std::vector<Data::ChartMetadataEntity*>& charts) = 0;
        virtual void showQuotaStatus(int remaining, int total) = 0;
        virtual void navigateToChartGenerator() = 0;
        virtual void navigateToQuotaStore() = 0;
        virtual ~DashboardView();
    };

    class QuotaStoreView {
    public:
        virtual void displayQuotaPackages(const std::vector<std::pair<int, double>>& packages) = 0;
        virtual void initiatePayment(const std::string& userId, int quotaAmount) = 0;
        virtual void showPaymentSuccess(int quotaAdded) = 0;
        virtual void showPaymentFailure(const std::string& errorMessage) = 0;
        virtual ~QuotaStoreView();
    };

} // namespace Presentation

#endif // MYCHARTS_CLASS_DIAGRAM_H