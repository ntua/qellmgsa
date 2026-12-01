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
    void updateLastLoginTimestamp();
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
    void setHighchartsJson(const std::string& json);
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
    void setPaymentStatus(const std::string& status);
};

class DataCSVTemplate {
public:
    std::string templateId;
    std::string chartType;
    std::vector<std::string> columnHeaders;
    std::vector<std::vector<std::string>> sampleData;
    std::unordered_map<std::string, std::string> formattingParameters;

    DataCSVTemplate();
    std::string generateCSVContent() const;
};

class DataRepository {
public:
    virtual ~DataRepository() = default;
    virtual std::shared_ptr<DataUserProfile> getUserProfile(const std::string& userId) = 0;
    virtual void saveUserProfile(const std::shared_ptr<DataUserProfile>& profile) = 0;
    virtual std::vector<std::shared_ptr<DataChartMetadata>> getUserCharts(const std::string& userId) = 0;
    virtual void saveChartMetadata(const std::shared_ptr<DataChartMetadata>& chart) = 0;
    virtual void deleteChart(const std::string& chartId) = 0;
    virtual std::vector<std::shared_ptr<DataTransactionRecord>> getUserTransactions(const std::string& userId) = 0;
    virtual void saveTransaction(const std::shared_ptr<DataTransactionRecord>& transaction) = 0;
    virtual std::shared_ptr<DataCSVTemplate> getCSVTemplate(const std::string& chartType) = 0;
};

class DataDatabaseRepository : public DataRepository {
public:
    std::shared_ptr<DataUserProfile> getUserProfile(const std::string& userId) override;
    void saveUserProfile(const std::shared_ptr<DataUserProfile>& profile) override;
    std::vector<std::shared_ptr<DataChartMetadata>> getUserCharts(const std::string& userId) override;
    void saveChartMetadata(const std::shared_ptr<DataChartMetadata>& chart) override;
    void deleteChart(const std::string& chartId) override;
    std::vector<std::shared_ptr<DataTransactionRecord>> getUserTransactions(const std::string& userId) override;
    void saveTransaction(const std::shared_ptr<DataTransactionRecord>& transaction) override;
    std::shared_ptr<DataCSVTemplate> getCSVTemplate(const std::string& chartType) override;
};

}

namespace Business {

class BusinessUserService {
private:
    std::shared_ptr<Data::DataRepository> repository;

public:
    explicit BusinessUserService(std::shared_ptr<Data::DataRepository> repo);
    std::shared_ptr<Data::DataUserProfile> getUserProfile(const std::string& userId);
    void updateUserProfile(const std::shared_ptr<Data::DataUserProfile>& profile);
    bool checkQuotaAvailability(const std::string& userId);
    void decrementQuota(const std::string& userId);
    void incrementQuota(const std::string& userId, int amount);
};

class BusinessChartService {
private:
    std::shared_ptr<Data::DataRepository> repository;

public:
    explicit BusinessChartService(std::shared_ptr<Data::DataRepository> repo);
    std::shared_ptr<Data::DataCSVTemplate> getCSVTemplate(const std::string& chartType);
    std::string validateCSVData(const std::string& csvContent, const std::string& chartType);
    std::string generateChartPreview(const std::string& csvContent, const std::string& chartType);
    void saveGeneratedChart(const std::string& userId, const std::string& chartType,
                           const std::string& highchartsJson, const std::vector<std::string>& formats);
    std::vector<std::shared_ptr<Data::DataChartMetadata>> getUserCharts(const std::string& userId);
    void deleteChart(const std::string& chartId);
};

class BusinessQuotaService {
private:
    std::shared_ptr<Data::DataRepository> repository;

public:
    explicit BusinessQuotaService(std::shared_ptr<Data::DataRepository> repo);
    bool processQuotaPurchase(const std::string& userId, int quotaAmount, const std::string& paymentToken);
    std::shared_ptr<Data::DataTransactionRecord> getTransactionDetails(const std::string& transactionId);
};

class BusinessAuthService {
public:
    std::string authenticateWithGoogle(const std::string& googleToken);
    std::shared_ptr<Data::DataUserProfile> getOrCreateUserProfile(const std::string& googleId,
                                                                 const std::string& name,
                                                                 const std::string& email,
                                                                 const std::string& profilePictureUrl);
};

}

namespace Presentation {

class PresentationUserController {
private:
    std::shared_ptr<Business::BusinessUserService> userService;

public:
    explicit PresentationUserController(std::shared_ptr<Business::BusinessUserService> service);
    std::string getUserProfileJson(const std::string& userId);
    std::string updateProfilePicture(const std::string& userId, const std::string& pictureUrl);
};

class PresentationChartController {
private:
    std::shared_ptr<Business::BusinessChartService> chartService;

public:
    explicit PresentationChartController(std::shared_ptr<Business::BusinessChartService> service);
    std::string getCSVTemplate(const std::string& chartType);
    std::string uploadCSVAndGeneratePreview(const std::string& csvContent, const std::string& chartType);
    std::string confirmChartGeneration(const std::string& userId, const std::string& chartType,
                                      const std::string& highchartsJson, const std::vector<std::string>& formats);
    std::string getUserChartsJson(const std::string& userId);
    std::string deleteChart(const std::string& chartId);
};

class PresentationQuotaController {
private:
    std::shared_ptr<Business::BusinessQuotaService> quotaService;

public:
    explicit PresentationQuotaController(std::shared_ptr<Business::BusinessQuotaService> service);
    std::string initiateQuotaPurchase(const std::string& userId, int quotaAmount);
    std::string completeQuotaPurchase(const std::string& userId, const std::string& paymentToken);
    std::string getTransactionStatus(const std::string& transactionId);
};

class PresentationAuthController {
private:
    std::shared_ptr<Business::BusinessAuthService> authService;

public:
    explicit PresentationAuthController(std::shared_ptr<Business::BusinessAuthService> service);
    std::string authenticateUser(const std::string& googleToken);
    std::string getCurrentUserProfile(const std::string& userId);
};

class PresentationDashboardView {
public:
    std::string renderDashboard(const std::string& userId);
    std::string renderChartHistory(const std::string& userChartsJson);
    std::string renderProfileSection(const std::string& profileJson);
    std::string renderQuotaManagementSection(const std::string& userId);
};

class PresentationChartGeneratorView {
public:
    std::string renderChartTypeSelection();
    std::string renderCSVUploadForm(const std::string& chartType);
    std::string renderChartPreview(const std::string& highchartsJson);
    std::string renderFormatSelection();
};

class PresentationResponseBuilder {
public:
    static std::string buildSuccessResponse(const std::string& data);
    static std::string buildErrorResponse(const std::string& errorMessage);
    static std::string buildChartDownloadResponse(const std::string& chartData, const std::string& format);
};

}

#endif // MYCHARTS_ARCHITECTURE_H