#ifndef MYCHARTS_ARCHITECTURE_H
#define MYCHARTS_ARCHITECTURE_H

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
    void updateLastLogin();
    void updateQuota(int newQuota);
};

class DataChartMetadata {
public:
    std::string chartId;
    std::string chartType;
    std::time_t creationDate;
    std::string highchartsJson;
    std::string userId;

    DataChartMetadata();
};

class DataTransactionRecord {
public:
    std::string transactionId;
    std::string userId;
    int quotaPurchased;
    std::time_t transactionDate;
    std::string paymentStatus;
    std::string paymentGatewayReceipt;

    DataTransactionRecord();
};

class DataTemplate {
public:
    std::string templateId;
    std::string chartType;
    std::string csvHeaders;
    std::string sampleData;
    std::string formattingParameters;

    DataTemplate();
};

class DataChartStorage {
public:
    std::string chartId;
    std::vector<unsigned char> pdfData;
    std::vector<unsigned char> pngData;
    std::vector<unsigned char> svgData;
    std::vector<unsigned char> htmlData;

    DataChartStorage();
};

class DataRepository {
public:
    virtual ~DataRepository() = default;
    virtual std::unique_ptr<DataUserProfile> getUserProfile(const std::string& userId) = 0;
    virtual void saveUserProfile(const DataUserProfile& profile) = 0;
    virtual std::vector<DataChartMetadata> getUserCharts(const std::string& userId) = 0;
    virtual void saveChartMetadata(const DataChartMetadata& metadata) = 0;
    virtual void saveChartData(const DataChartStorage& storage) = 0;
    virtual std::unique_ptr<DataChartStorage> getChartData(const std::string& chartId) = 0;
    virtual void deleteChart(const std::string& chartId) = 0;
    virtual std::vector<DataTransactionRecord> getUserTransactions(const std::string& userId) = 0;
    virtual void saveTransaction(const DataTransactionRecord& transaction) = 0;
    virtual std::vector<DataTemplate> getAllTemplates() = 0;
    virtual std::unique_ptr<DataTemplate> getTemplateByType(const std::string& chartType) = 0;
};

class DataDatabaseRepository : public DataRepository {
public:
    std::unique_ptr<DataUserProfile> getUserProfile(const std::string& userId) override;
    void saveUserProfile(const DataUserProfile& profile) override;
    std::vector<DataChartMetadata> getUserCharts(const std::string& userId) override;
    void saveChartMetadata(const DataChartMetadata& metadata) override;
    void saveChartData(const DataChartStorage& storage) override;
    std::unique_ptr<DataChartStorage> getChartData(const std::string& chartId) override;
    void deleteChart(const std::string& chartId) override;
    std::vector<DataTransactionRecord> getUserTransactions(const std::string& userId) override;
    void saveTransaction(const DataTransactionRecord& transaction) override;
    std::vector<DataTemplate> getAllTemplates() override;
    std::unique_ptr<DataTemplate> getTemplateByType(const std::string& chartType) override;
};

}

namespace Business {

class BusinessUserService {
private:
    Data::DataRepository* repository;

public:
    explicit BusinessUserService(Data::DataRepository* repo);
    std::unique_ptr<Data::DataUserProfile> getUserProfile(const std::string& userId);
    void updateUserProfile(const Data::DataUserProfile& profile);
    void updateUserQuota(const std::string& userId, int newQuota);
    void recordUserLogin(const std::string& userId);
};

class BusinessChartService {
private:
    Data::DataRepository* repository;

public:
    explicit BusinessChartService(Data::DataRepository* repo);
    std::vector<Data::DataTemplate> getAvailableTemplates();
    std::unique_ptr<Data::DataTemplate> getTemplateForType(const std::string& chartType);
    bool validateCsvData(const std::string& csvData, const std::string& chartType);
    std::string generateChartPreview(const std::string& csvData, const std::string& chartType);
    void saveGeneratedChart(const std::string& userId, const std::string& chartType,
                           const std::string& highchartsJson, const std::vector<unsigned char>& pdfData,
                           const std::vector<unsigned char>& pngData, const std::vector<unsigned char>& svgData,
                           const std::vector<unsigned char>& htmlData);
    std::vector<Data::DataChartMetadata> getUserChartHistory(const std::string& userId);
    std::unique_ptr<Data::DataChartStorage> getChartData(const std::string& chartId);
    void deleteChart(const std::string& chartId, const std::string& userId);
};

class BusinessQuotaService {
private:
    Data::DataRepository* repository;

public:
    explicit BusinessQuotaService(Data::DataRepository* repo);
    int getUserQuota(const std::string& userId);
    bool hasSufficientQuota(const std::string& userId);
    void decrementQuota(const std::string& userId);
    void incrementQuota(const std::string& userId, int amount);
    void recordTransaction(const std::string& userId, int quotaPurchased, const std::string& paymentStatus,
                          const std::string& paymentGatewayReceipt);
};

class BusinessAuthService {
public:
    std::string authenticateWithGoogle(const std::string& googleToken);
    std::string getUserIdFromToken(const std::string& authToken);
    bool validateAuthToken(const std::string& authToken);
};

class BusinessPaymentService {
public:
    std::string initiatePayment(const std::string& userId, int quotaAmount);
    bool verifyPayment(const std::string& paymentToken);
    void completePayment(const std::string& paymentToken, const std::string& userId, int quotaAmount);
};

class BusinessCsvValidator {
public:
    bool validateHeaders(const std::string& csvData, const std::string& expectedHeaders);
    bool validateDataTypes(const std::string& csvData);
    bool validateMandatoryFields(const std::string& csvData);
    std::vector<std::string> getValidationErrors(const std::string& csvData, const std::string& chartType);
};

class BusinessHighchartsGenerator {
public:
    std::string generateHighchartsJson(const std::string& csvData, const std::string& chartType);
    std::vector<unsigned char> generatePdf(const std::string& highchartsJson);
    std::vector<unsigned char> generatePng(const std::string& highchartsJson);
    std::vector<unsigned char> generateSvg(const std::string& highchartsJson);
    std::vector<unsigned char> generateHtml(const std::string& highchartsJson);
};

}

namespace Presentation {

class PresentationUserController {
private:
    Business::BusinessUserService* userService;
    Business::BusinessAuthService* authService;

public:
    explicit PresentationUserController(Business::BusinessUserService* userSvc, Business::BusinessAuthService* authSvc);
    std::string getProfileData(const std::string& authToken);
    void updateProfilePicture(const std::string& authToken, const std::string& pictureUrl);
};

class PresentationChartController {
private:
    Business::BusinessChartService* chartService;
    Business::BusinessQuotaService* quotaService;
    Business::BusinessAuthService* authService;

public:
    explicit PresentationChartController(Business::BusinessChartService* chartSvc,
                                        Business::BusinessQuotaService* quotaSvc,
                                        Business::BusinessAuthService* authSvc);
    std::vector<std::string> getAvailableChartTypes();
    std::string downloadTemplate(const std::string& chartType);
    std::vector<std::string> validateCsvUpload(const std::string& authToken, const std::string& csvData,
                                              const std::string& chartType);
    std::string generateChartPreview(const std::string& authToken, const std::string& csvData,
                                    const std::string& chartType);
    bool saveGeneratedChart(const std::string& authToken, const std::string& chartType,
                           const std::string& highchartsJson);
    std::vector<std::unordered_map<std::string, std::string>> getChartHistory(const std::string& authToken);
    std::unordered_map<std::string, std::vector<unsigned char>> downloadChart(const std::string& authToken,
                                                                             const std::string& chartId);
    bool deleteChart(const std::string& authToken, const std::string& chartId);
};

class PresentationQuotaController {
private:
    Business::BusinessQuotaService* quotaService;
    Business::BusinessPaymentService* paymentService;
    Business::BusinessAuthService* authService;

public:
    explicit PresentationQuotaController(Business::BusinessQuotaService* quotaSvc,
                                        Business::BusinessPaymentService* paymentSvc,
                                        Business::BusinessAuthService* authSvc);
    int getRemainingQuota(const std::string& authToken);
    std::string initiateQuotaPurchase(const std::string& authToken, int quotaAmount);
    bool completeQuotaPurchase(const std::string& authToken, const std::string& paymentToken);
};

class PresentationAuthController {
private:
    Business::BusinessAuthService* authService;

public:
    explicit PresentationAuthController(Business::BusinessAuthService* authSvc);
    std::string loginWithGoogle(const std::string& googleToken);
    bool validateSession(const std::string& authToken);
    void logout(const std::string& authToken);
};

class PresentationDashboardView {
public:
    std::string renderDashboard(const std::string& authToken);
    std::string renderChartHistory(const std::string& authToken);
    std::string renderProfile(const std::string& authToken);
    std::string renderQuotaManagement(const std::string& authToken);
    std::string renderChartGenerator(const std::string& authToken);
};

class PresentationResponseBuilder {
public:
    std::string buildSuccessResponse(const std::string& data);
    std::string buildErrorResponse(const std::string& errorMessage);
    std::string buildChartPreviewResponse(const std::string& previewData);
    std::string buildChartHistoryResponse(const std::vector<std::unordered_map<std::string, std::string>>& charts);
    std::string buildProfileResponse(const std::unordered_map<std::string, std::string>& profileData);
    std::string buildQuotaResponse(int remainingQuota, const std::vector<std::unordered_map<std::string, std::string>>& packages);
};

}

#endif // MYCHARTS_ARCHITECTURE_H