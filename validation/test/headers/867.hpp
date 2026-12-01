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
        DataUserProfile(const std::string& name, const std::string& email,
                        const std::string& profilePicture, int remainingQuota,
                        time_t accountCreationTimestamp, time_t lastLoginTimestamp);
        ~DataUserProfile();

        std::string getName() const;
        std::string getEmail() const;
        std::string getProfilePicture() const;
        int getRemainingQuota() const;
        time_t getAccountCreationTimestamp() const;
        time_t getLastLoginTimestamp() const;

        void setRemainingQuota(int quota);
        void setLastLoginTimestamp(time_t timestamp);

    private:
        std::string name_;
        std::string email_;
        std::string profilePicture_;
        int remainingQuota_;
        time_t accountCreationTimestamp_;
        time_t lastLoginTimestamp_;
    };

    class DataChartMetadata {
    public:
        DataChartMetadata(const std::string& chartId, const std::string& userId,
                          const std::string& chartType, const std::string& highchartsJson,
                          time_t creationDate, const std::vector<std::string>& filePaths);
        ~DataChartMetadata();

        std::string getChartId() const;
        std::string getUserId() const;
        std::string getChartType() const;
        std::string getHighchartsJson() const;
        time_t getCreationDate() const;
        std::vector<std::string> getFilePaths() const;

        void addFilePath(const std::string& filePath);

    private:
        std::string chartId_;
        std::string userId_;
        std::string chartType_;
        std::string highchartsJson_;
        time_t creationDate_;
        std::vector<std::string> filePaths_;
    };

    class DataQuotaTransaction {
    public:
        DataQuotaTransaction(const std::string& transactionId, const std::string& userId,
                            int quotaChange, time_t transactionDate, bool isSuccessful);
        ~DataQuotaTransaction();

        std::string getTransactionId() const;
        std::string getUserId() const;
        int getQuotaChange() const;
        time_t getTransactionDate() const;
        bool isSuccessful() const;

    private:
        std::string transactionId_;
        std::string userId_;
        int quotaChange_;
        time_t transactionDate_;
        bool isSuccessful_;
    };

    class DataDatabaseManager {
    public:
        DataDatabaseManager();
        ~DataDatabaseManager();

        bool saveUserProfile(const DataUserProfile& profile);
        std::unique_ptr<DataUserProfile> loadUserProfile(const std::string& userId);
        bool updateUserProfile(const DataUserProfile& profile);

        bool saveChartMetadata(const DataChartMetadata& metadata);
        std::vector<DataChartMetadata> loadUserCharts(const std::string& userId);
        bool deleteChart(const std::string& chartId);

        bool saveQuotaTransaction(const DataQuotaTransaction& transaction);
        std::vector<DataQuotaTransaction> loadUserTransactions(const std::string& userId);

        bool updateUserQuota(const std::string& userId, int newQuota);

    private:
        // Database connection details would be here
    };

}

namespace Business {

    class BusinessUserManager {
    public:
        BusinessUserManager(Data::DataDatabaseManager& dbManager);
        ~BusinessUserManager();

        bool authenticateUser(const std::string& googleToken);
        std::unique_ptr<Data::DataUserProfile> getUserProfile(const std::string& userId);
        bool updateUserProfile(const Data::DataUserProfile& profile);
        bool recordUserLogin(const std::string& userId);

    private:
        Data::DataDatabaseManager& dbManager_;
    };

    class BusinessChartGenerator {
    public:
        BusinessChartGenerator(Data::DataDatabaseManager& dbManager);
        ~BusinessChartGenerator();

        std::string generateTemplate(const std::string& chartType);
        bool validateCsvData(const std::string& csvData, const std::string& chartType);
        std::string generateHighchartsJson(const std::string& csvData, const std::string& chartType);
        bool saveGeneratedChart(const std::string& userId, const std::string& chartType,
                               const std::string& highchartsJson, const std::vector<std::string>& filePaths);
        bool decrementUserQuota(const std::string& userId);

    private:
        Data::DataDatabaseManager& dbManager_;
    };

    class BusinessChartManager {
    public:
        BusinessChartManager(Data::DataDatabaseManager& dbManager);
        ~BusinessChartManager();

        std::vector<Data::DataChartMetadata> getUserCharts(const std::string& userId);
        bool deleteUserChart(const std::string& chartId);
        std::string getChartPreview(const std::string& chartId);

    private:
        Data::DataDatabaseManager& dbManager_;
    };

    class BusinessQuotaManager {
    public:
        BusinessQuotaManager(Data::DataDatabaseManager& dbManager);
        ~BusinessQuotaManager();

        int getUserQuota(const std::string& userId);
        bool purchaseQuota(const std::string& userId, int quotaAmount, const std::string& paymentToken);
        bool recordQuotaTransaction(const std::string& userId, int quotaChange, bool isSuccessful);

    private:
        Data::DataDatabaseManager& dbManager_;
    };

    class BusinessCsvValidator {
    public:
        BusinessCsvValidator();
        ~BusinessCsvValidator();

        bool validateHeaders(const std::string& csvData, const std::string& chartType);
        bool validateDataTypes(const std::string& csvData, const std::string& chartType);
        bool validateMandatoryFields(const std::string& csvData, const std::string& chartType);
        std::vector<std::string> getValidationErrors(const std::string& csvData, const std::string& chartType);

    private:
        std::unordered_map<std::string, std::vector<std::string>> chartTypeHeaders_;
    };

}

namespace Presentation {

    class PresentationUserInterface {
    public:
        PresentationUserInterface(Business::BusinessUserManager& userManager,
                                 Business::BusinessChartGenerator& chartGenerator,
                                 Business::BusinessChartManager& chartManager,
                                 Business::BusinessQuotaManager& quotaManager);
        ~PresentationUserInterface();

        std::string renderLandingPage();
        std::string renderAuthenticationPage();
        std::string renderProfileDashboard(const std::string& userId);
        std::string renderChartManagement(const std::string& userId);
        std::string renderChartGenerator(const std::string& userId);
        std::string renderQuotaStore(const std::string& userId);

    private:
        Business::BusinessUserManager& userManager_;
        Business::BusinessChartGenerator& chartGenerator_;
        Business::BusinessChartManager& chartManager_;
        Business::BusinessQuotaManager& quotaManager_;
    };

    class PresentationChartController {
    public:
        PresentationChartController(Business::BusinessChartGenerator& chartGenerator,
                                   Business::BusinessChartManager& chartManager);
        ~PresentationChartController();

        std::string handleTemplateDownload(const std::string& chartType);
        std::string handleCsvUpload(const std::string& userId, const std::string& csvData, const std::string& chartType);
        std::string handleChartPreview(const std::string& chartId);
        std::string handleChartDownload(const std::string& chartId, const std::string& format);
        bool handleChartDeletion(const std::string& chartId);

    private:
        Business::BusinessChartGenerator& chartGenerator_;
        Business::BusinessChartManager& chartManager_;
    };

    class PresentationUserController {
    public:
        PresentationUserController(Business::BusinessUserManager& userManager);
        ~PresentationUserController();

        std::string handleAuthentication(const std::string& googleToken);
        std::string handleProfileView(const std::string& userId);
        bool handleProfileUpdate(const std::string& userId, const std::string& name, const std::string& profilePicture);

    private:
        Business::BusinessUserManager& userManager_;
    };

    class PresentationQuotaController {
    public:
        PresentationQuotaController(Business::BusinessQuotaManager& quotaManager);
        ~PresentationQuotaController();

        std::string handleQuotaPurchase(const std::string& userId, int quotaAmount, const std::string& paymentToken);
        std::string handleQuotaStatus(const std::string& userId);

    private:
        Business::BusinessQuotaManager& quotaManager_;
    };

    class PresentationErrorHandler {
    public:
        PresentationErrorHandler();
        ~PresentationErrorHandler();

        std::string handleError(const std::string& errorCode);
        std::string getUserFriendlyMessage(const std::string& technicalError);

    private:
        std::unordered_map<std::string, std::string> errorMessages_;
    };

}

#endif // MYCHARTS_CLASS_DIAGRAM_H