#ifndef CHART_GENERATOR_ARCHITECTURE_H
#define CHART_GENERATOR_ARCHITECTURE_H

#include <string>
#include <vector>
#include <memory>
#include <ctime>
#include <unordered_map>

namespace Data {

    class DataUserProfile {
    public:
        std::string name;
        std::string profilePictureUrl;
        std::string email;
        int remainingQuota;
        std::time_t accountCreationTimestamp;
        std::time_t lastLoginTimestamp;

        DataUserProfile();
        void updateLastLoginTimestamp();
        void updateQuota(int delta);
    };

    class DataChartHistory {
    public:
        std::string chartId;
        std::string userId;
        std::string chartType;
        std::time_t creationTimestamp;
        std::string previewUrl;
        std::vector<std::string> filePaths; // PDF, PNG, SVG, HTML

        DataChartHistory();
    };

    class DataCSVTemplate {
    public:
        std::string templateId;
        std::string chartType;
        std::vector<std::string> requiredColumns;
        std::vector<std::string> dataTypes;
        std::string description;

        DataCSVTemplate();
        bool validateStructure(const std::vector<std::string>& columns) const;
    };

    class DataPaymentTransaction {
    public:
        std::string transactionId;
        std::string userId;
        int quotaAmount;
        double amount;
        std::string currency;
        std::time_t timestamp;
        std::string status;

        DataPaymentTransaction();
    };

    class DataChartGenerationRequest {
    public:
        std::string requestId;
        std::string userId;
        std::string chartType;
        std::string csvData;
        std::time_t requestTimestamp;
        std::string status;

        DataChartGenerationRequest();
    };

    class DataChartStorage {
    public:
        void saveChartFiles(const std::string& chartId, const std::unordered_map<std::string, std::string>& fileContents);
        std::unordered_map<std::string, std::string> loadChartFiles(const std::string& chartId) const;
        void deleteChartFiles(const std::string& chartId);
    };

    class DataUserRepository {
    public:
        std::shared_ptr<DataUserProfile> getUserProfile(const std::string& userId) const;
        void saveUserProfile(const std::shared_ptr<DataUserProfile>& profile);
        void updateUserQuota(const std::string& userId, int delta);
    };

    class DataChartRepository {
    public:
        std::shared_ptr<DataChartHistory> getChartHistory(const std::string& chartId) const;
        std::vector<std::shared_ptr<DataChartHistory>> getUserChartHistory(const std::string& userId) const;
        void saveChartHistory(const std::shared_ptr<DataChartHistory>& history);
        void deleteChartHistory(const std::string& chartId);
    };

    class DataCSVTemplateRepository {
    public:
        std::shared_ptr<DataCSVTemplate> getTemplateByChartType(const std::string& chartType) const;
    };

    class DataPaymentRepository {
    public:
        std::shared_ptr<DataPaymentTransaction> getTransaction(const std::string& transactionId) const;
        void saveTransaction(const std::shared_ptr<DataPaymentTransaction>& transaction);
    };

    class DataAuthenticationToken {
    public:
        std::string token;
        std::string userId;
        std::time_t expirationTime;

        DataAuthenticationToken();
        bool isValid() const;
    };

}

namespace Business {

    class BusinessGoogleAuthService {
    public:
        std::shared_ptr<Data::DataAuthenticationToken> authenticate(const std::string& googleToken);
        std::shared_ptr<Data::DataUserProfile> getUserProfileFromGoogle(const std::string& googleToken);
    };

    class BusinessCSVTemplateService {
    public:
        std::shared_ptr<Data::DataCSVTemplate> getTemplate(const std::string& chartType) const;
        std::string generateCSVTemplateContent(const std::string& chartType) const;
    };

    class BusinessCSVValidationService {
    public:
        bool validateCSVStructure(const std::string& csvData, const std::shared_ptr<Data::DataCSVTemplate>& templateData) const;
        bool validateDataTypes(const std::string& csvData, const std::shared_ptr<Data::DataCSVTemplate>& templateData) const;
        bool validateMandatoryData(const std::string& csvData, const std::shared_ptr<Data::DataCSVTemplate>& templateData) const;
    };

    class BusinessChartGenerationService {
    public:
        std::string generateChart(const std::string& chartType, const std::string& csvData);
        void saveGeneratedChart(const std::string& chartId, const std::string& highchartsConfig);
    };

    class BusinessChartStorageService {
    public:
        void saveChartFiles(const std::string& chartId, const std::string& highchartsConfig);
        std::unordered_map<std::string, std::string> getChartFiles(const std::string& chartId) const;
        void deleteChartFiles(const std::string& chartId);
    };

    class BusinessQuotaService {
    public:
        bool checkQuota(const std::string& userId) const;
        void deductQuota(const std::string& userId);
        void addQuota(const std::string& userId, int amount);
    };

    class BusinessPaymentService {
    public:
        std::string initiatePayment(const std::string& userId, int quotaAmount, double amount, const std::string& currency);
        void completePayment(const std::string& transactionId);
        void failPayment(const std::string& transactionId);
    };

    class BusinessUserProfileService {
    public:
        std::shared_ptr<Data::DataUserProfile> getUserProfile(const std::string& userId) const;
        void updateUserProfile(const std::shared_ptr<Data::DataUserProfile>& profile);
        void updateLastLogin(const std::string& userId);
    };

    class BusinessChartHistoryService {
    public:
        std::vector<std::shared_ptr<Data::DataChartHistory>> getUserChartHistory(const std::string& userId) const;
        void addChartToHistory(const std::shared_ptr<Data::DataChartHistory>& history);
        void deleteChartFromHistory(const std::string& chartId);
    };

    class BusinessChartDownloadService {
    public:
        std::string getChartDownloadUrl(const std::string& chartId, const std::string& format) const;
    };

}

namespace Presentation {

    class PresentationUserController {
    public:
        std::string authenticateUser(const std::string& googleToken);
        std::shared_ptr<Data::DataUserProfile> getUserProfile(const std::string& authToken);
        void updateUserProfile(const std::string& authToken, const std::shared_ptr<Data::DataUserProfile>& profile);
    };

    class PresentationChartController {
    public:
        std::string getCSVTemplate(const std::string& chartType, const std::string& authToken);
        std::string uploadCSVAndGenerateChart(const std::string& chartType, const std::string& csvData, const std::string& authToken);
        std::vector<std::shared_ptr<Data::DataChartHistory>> getChartHistory(const std::string& authToken);
        void deleteChart(const std::string& chartId, const std::string& authToken);
        std::string downloadChart(const std::string& chartId, const std::string& format, const std::string& authToken);
    };

    class PresentationQuotaController {
    public:
        int getRemainingQuota(const std::string& authToken);
        std::string initiateQuotaPurchase(const std::string& authToken, int quotaAmount, double amount, const std::string& currency);
    };

    class PresentationDashboardView {
    public:
        std::string renderDashboard(const std::string& authToken);
        std::string renderChartPreview(const std::string& chartId);
    };

    class PresentationErrorHandler {
    public:
        std::string handleAuthenticationError(const std::string& error);
        std::string handleValidationError(const std::string& error);
        std::string handleQuotaError(const std::string& error);
        std::string handleChartGenerationError(const std::string& error);
    };

    class PresentationAuthMiddleware {
    public:
        bool validateAuthToken(const std::string& authToken);
        std::string getUserIdFromToken(const std::string& authToken);
    };

}

#endif // CHART_GENERATOR_ARCHITECTURE_H