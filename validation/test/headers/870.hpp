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

    void updateLastLoginTimestamp();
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
    std::vector<std::string> filePaths; // PDF, PNG, SVG, HTML

    void addFilePath(const std::string& format, const std::string& path);
    std::string getFilePath(const std::string& format) const;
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

class DataDatabaseAccessor {
public:
    std::shared_ptr<DataUserProfile> getUserProfile(const std::string& userId);
    void saveUserProfile(const DataUserProfile& profile);

    std::shared_ptr<DataChartMetadata> getChartMetadata(const std::string& chartId);
    void saveChartMetadata(const DataChartMetadata& metadata);

    std::vector<std::shared_ptr<DataChartMetadata>> getUserCharts(const std::string& userId);
    void deleteChart(const std::string& chartId);

    std::shared_ptr<DataQuotaTransaction> getTransaction(const std::string& transactionId);
    void saveTransaction(const DataQuotaTransaction& transaction);

    std::shared_ptr<DataChartStorage> getChartStorage(const std::string& chartId);
    void saveChartStorage(const DataChartStorage& storage);

    std::shared_ptr<DataTemplate> getTemplate(const std::string& chartType);
};

} // namespace Data

namespace Business {

class BusinessAuthenticationService {
public:
    bool authenticateUser(const std::string& googleToken);
    std::shared_ptr<Data::DataUserProfile> getAuthenticatedUserProfile(const std::string& userId);
};

class BusinessCsvValidator {
public:
    bool validateHeaders(const std::string& csvData, const std::string& chartType);
    bool validateDataTypes(const std::string& csvData);
    bool validateMandatoryFields(const std::string& csvData);
    std::vector<std::string> getValidationErrors(const std::string& csvData, const std::string& chartType);
};

class BusinessChartGenerator {
public:
    std::string generateHighchartsJson(const std::string& csvData, const std::string& chartType);
    bool saveChartFiles(const std::string& chartId, const std::string& highchartsJson);
};

class BusinessQuotaManager {
public:
    bool checkQuotaAvailability(const std::string& userId);
    bool decrementQuota(const std::string& userId);
    bool incrementQuota(const std::string& userId, int amount);
    int getRemainingQuota(const std::string& userId);
};

class BusinessPaymentProcessor {
public:
    bool processPayment(const std::string& userId, int quotaAmount, const std::string& paymentToken);
    bool verifyPayment(const std::string& transactionId);
};

class BusinessTemplateManager {
public:
    std::shared_ptr<Data::DataTemplate> getTemplateForChartType(const std::string& chartType);
    std::string generateTemplateCsv(const std::string& chartType);
};

class BusinessChartManager {
public:
    std::shared_ptr<Data::DataChartMetadata> createChart(
        const std::string& userId,
        const std::string& chartType,
        const std::string& csvData
    );
    bool deleteChart(const std::string& chartId);
    std::vector<std::shared_ptr<Data::DataChartMetadata>> getUserCharts(const std::string& userId);
    std::string getChartFilePath(const std::string& chartId, const std::string& format);
};

class BusinessUserProfileManager {
public:
    std::shared_ptr<Data::DataUserProfile> getUserProfile(const std::string& userId);
    void updateLastLogin(const std::string& userId);
    void updateProfilePicture(const std::string& userId, const std::string& pictureUrl);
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

class PresentationChartType {
public:
    std::string typeId;
    std::string displayName;
    std::string description;

    std::string getDisplayName() const;
};

class PresentationTemplateDownloader {
public:
    std::string downloadTemplate(const std::string& chartType);
    std::vector<PresentationChartType> getAvailableChartTypes();
};

class PresentationCsvUploader {
public:
    std::vector<std::string> uploadCsv(const std::string& csvData, const std::string& chartType);
    bool confirmChartGeneration(const std::string& chartId);
};

class PresentationChartPreviewer {
public:
    std::string generatePreview(const std::string& highchartsJson);
    bool showPreview(const std::string& chartId);
};

class PresentationChartHistory {
public:
    std::vector<std::shared_ptr<Data::DataChartMetadata>> getUserChartHistory(const std::string& userId);
    std::string getChartPreview(const std::string& chartId);
    bool deleteChartFromHistory(const std::string& chartId);
};

class PresentationQuotaManager {
public:
    int getCurrentQuota(const std::string& userId);
    std::vector<int> getQuotaPackages();
    bool purchaseQuota(const std::string& userId, int packageId, const std::string& paymentToken);
};

class PresentationUserProfile {
public:
    std::shared_ptr<Data::DataUserProfile> getProfileData(const std::string& userId);
    bool updateProfilePicture(const std::string& userId, const std::string& pictureUrl);
};

class PresentationDashboard {
public:
    void displayDashboard(const std::string& userId);
    void displayChartHistory(const std::string& userId);
    void displayQuotaManagement(const std::string& userId);
    void displayProfile(const std::string& userId);
};

class PresentationAuthHandler {
public:
    bool handleGoogleAuth(const std::string& authCode);
    void showLoginPage();
};

class PresentationChartDownloadHandler {
public:
    bool downloadChart(const std::string& chartId, const std::string& format);
};

} // namespace Presentation

#endif // MYCHARTS_CLASS_DIAGRAM_H