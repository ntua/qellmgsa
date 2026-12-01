#ifndef MYCHARTS_CLASS_DIAGRAM_H
#define MYCHARTS_CLASS_DIAGRAM_H

#include <string>
#include <vector>
#include <memory>
#include <ctime>
#include <unordered_map>

namespace Data {

class DataUserProfile {
public:
    std::string userId;
    std::string name;
    std::string profilePictureUrl;
    std::string email;
    int remainingQuota;
    std::time_t accountCreationTimestamp;
    std::time_t lastLoginTimestamp;

    void updateLastLogin();
    void updateQuota(int newQuota);
};

class DataChartMetadata {
public:
    std::string chartId;
    std::string userId;
    std::string chartType;
    std::time_t creationDate;
    std::string highchartsJson;
    std::string csvData;

    void setHighchartsJson(const std::string& json);
    void setCsvData(const std::string& csv);
};

class DataQuotaTransaction {
public:
    std::string transactionId;
    std::string userId;
    int quotaPurchased;
    std::time_t transactionDate;
    std::string paymentStatus;
    std::string paymentGatewayReceipt;

    void recordTransaction(int quota, const std::string& status, const std::string& receipt);
};

class DataChartStorage {
public:
    std::string chartId;
    std::string pdfPath;
    std::string pngPath;
    std::string svgPath;
    std::string htmlPath;

    void storeChartPaths(const std::string& pdf, const std::string& png,
                         const std::string& svg, const std::string& html);
};

class DataTemplate {
public:
    std::string templateId;
    std::string chartType;
    std::string csvHeaders;
    std::string sampleData;
    std::string guidelines;

    std::string generateCsvTemplate() const;
};

class DataDatabaseAccess {
public:
    std::shared_ptr<DataUserProfile> getUserProfile(const std::string& userId);
    std::vector<std::shared_ptr<DataChartMetadata>> getUserCharts(const std::string& userId);
    std::shared_ptr<DataChartMetadata> getChartMetadata(const std::string& chartId);
    std::shared_ptr<DataChartStorage> getChartStorage(const std::string& chartId);
    std::vector<std::shared_ptr<DataQuotaTransaction>> getUserTransactions(const std::string& userId);
    std::shared_ptr<DataTemplate> getTemplateByChartType(const std::string& chartType);

    void saveUserProfile(const DataUserProfile& profile);
    void saveChartMetadata(const DataChartMetadata& metadata);
    void saveChartStorage(const DataChartStorage& storage);
    void saveQuotaTransaction(const DataQuotaTransaction& transaction);
    void updateUserQuota(const std::string& userId, int newQuota);
};

} // namespace Data

namespace Business {

class BusinessAuthenticationService {
public:
    bool authenticateUser(const std::string& googleToken);
    std::string getUserIdFromToken(const std::string& googleToken);
    std::shared_ptr<Data::DataUserProfile> getUserProfile(const std::string& userId);
};

class BusinessCsvValidator {
public:
    bool validateCsvHeaders(const std::string& csvData, const std::string& chartType);
    bool validateDataTypes(const std::string& csvData);
    bool validateMandatoryFields(const std::string& csvData);
    std::vector<std::string> getValidationErrors(const std::string& csvData, const std::string& chartType);
};

class BusinessChartGenerator {
public:
    std::string generateHighchartsJson(const std::string& csvData, const std::string& chartType);
    std::string generateChartPreview(const std::string& highchartsJson);
    bool saveChartFormats(const std::string& chartId, const std::string& highchartsJson);
};

class BusinessQuotaManager {
public:
    bool checkQuotaAvailability(const std::string& userId);
    void decrementQuota(const std::string& userId);
    void incrementQuota(const std::string& userId, int amount);
    int getRemainingQuota(const std::string& userId);
};

class BusinessPaymentProcessor {
public:
    bool processPayment(const std::string& userId, int quotaAmount, const std::string& paymentToken);
    void recordTransaction(const std::string& userId, int quotaAmount, const std::string& status);
};

class BusinessTemplateManager {
public:
    std::string getTemplateForChartType(const std::string& chartType);
    std::vector<std::string> getAvailableChartTypes();
};

class BusinessChartManager {
public:
    std::vector<std::shared_ptr<Data::DataChartMetadata>> getUserChartHistory(const std::string& userId);
    std::shared_ptr<Data::DataChartStorage> getChartStorage(const std::string& chartId);
    bool deleteChart(const std::string& chartId);
};

} // namespace Business

namespace Presentation {

class PresentationUserSession {
public:
    std::string currentUserId;
    bool isAuthenticated;

    void loginUser(const std::string& userId);
    void logoutUser();
    bool checkAuthentication();
};

class PresentationDashboardController {
public:
    void displayUserProfile(const std::string& userId);
    void displayChartHistory(const std::string& userId);
    void displayQuotaStatus(const std::string& userId);
};

class PresentationChartGeneratorController {
public:
    void showChartTypeSelection();
    void handleCsvUpload(const std::string& csvData, const std::string& chartType);
    void displayChartPreview(const std::string& highchartsJson);
    void handleChartConfirmation(const std::string& chartId);
    void showValidationErrors(const std::vector<std::string>& errors);
};

class PresentationTemplateController {
public:
    void showTemplateDownloadOptions();
    void downloadTemplateForChartType(const std::string& chartType);
};

class PresentationQuotaController {
public:
    void showQuotaManagement();
    void handleQuotaPurchase(int quotaAmount, const std::string& paymentToken);
    void showPaymentResult(bool success);
};

class PresentationProfileController {
public:
    void showUserProfile(const std::string& userId);
};

class PresentationMainView {
public:
    void renderLandingPage();
    void renderAuthenticationPage();
    void renderDashboard();
    void renderChartGenerator();
    void renderChartHistory();
    void renderQuotaStore();
    void renderProfilePage();
};

class PresentationChartView {
public:
    void displayChartPreview(const std::string& highchartsJson);
    void displayDownloadOptions(const std::string& chartId);
    void displayChartList(const std::vector<std::shared_ptr<Data::DataChartMetadata>>& charts);
};

class PresentationErrorHandler {
public:
    void showErrorMessage(const std::string& error);
    void showValidationError(const std::vector<std::string>& errors);
    void showQuotaExceededError();
    void showPaymentError();
};

} // namespace Presentation

// Forward declarations for cross-namespace dependencies
namespace Data {
    class DataUserProfile;
    class DataChartMetadata;
    class DataChartStorage;
    class DataQuotaTransaction;
    class DataTemplate;
}

namespace Business {
    class BusinessAuthenticationService;
    class BusinessCsvValidator;
    class BusinessChartGenerator;
    class BusinessQuotaManager;
    class BusinessPaymentProcessor;
    class BusinessTemplateManager;
    class BusinessChartManager;
}

#endif // MYCHARTS_CLASS_DIAGRAM_H