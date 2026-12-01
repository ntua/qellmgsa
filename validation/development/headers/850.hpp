#ifndef CHART_GENERATOR_H
#define CHART_GENERATOR_H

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

class DataChartHistory {
public:
    std::string chartId;
    std::string userId;
    std::string chartType;
    std::time_t creationTimestamp;
    std::string previewUrl;
    std::vector<std::string> filePaths; // PDF, PNG, SVG, HTML

    DataChartHistory();
    void addFilePath(const std::string& filePath);
};

class DataCSVTemplate {
public:
    enum class TemplateType { BASIC_LINE, LINE_WITH_ANNOTATIONS, BASIC_COLUMN };
    TemplateType type;
    std::string structureDefinition;
    std::vector<std::string> mandatoryFields;
    std::unordered_map<std::string, std::string> dataTypeDefinitions;

    DataCSVTemplate(TemplateType type);
    bool validateStructure(const std::string& csvData) const;
    bool validateDataTypes(const std::string& csvData) const;
    bool validateMandatoryData(const std::string& csvData) const;
};

class DataCSVFile {
public:
    std::string fileId;
    std::string userId;
    std::string content;
    std::time_t uploadTimestamp;

    DataCSVFile();
    bool isValid() const;
};

class DataPaymentTransaction {
public:
    std::string transactionId;
    std::string userId;
    int quotaPurchased;
    double amount;
    std::string paymentGatewayResponse;
    std::time_t transactionTimestamp;

    DataPaymentTransaction();
    bool isCompleted() const;
};

class DataChartGenerationRequest {
public:
    std::string requestId;
    std::string userId;
    std::string csvFileId;
    DataCSVTemplate::TemplateType templateType;
    std::time_t requestTimestamp;

    DataChartGenerationRequest();
};

class DataChartGenerationResult {
public:
    std::string resultId;
    std::string requestId;
    bool success;
    std::string errorMessage;
    std::vector<std::string> generatedFilePaths;
    std::time_t completionTimestamp;

    DataChartGenerationResult();
};

class DataRepository {
public:
    virtual ~DataRepository() = default;
    virtual std::unique_ptr<DataUserProfile> getUserProfile(const std::string& userId) = 0;
    virtual void saveUserProfile(const DataUserProfile& profile) = 0;
    virtual std::vector<DataChartHistory> getUserChartHistory(const std::string& userId) = 0;
    virtual void saveChartHistory(const DataChartHistory& history) = 0;
    virtual std::unique_ptr<DataCSVFile> getCSVFile(const std::string& fileId) = 0;
    virtual void saveCSVFile(const DataCSVFile& csvFile) = 0;
    virtual std::unique_ptr<DataPaymentTransaction> getPaymentTransaction(const std::string& transactionId) = 0;
    virtual void savePaymentTransaction(const DataPaymentTransaction& transaction) = 0;
    virtual std::unique_ptr<DataChartGenerationRequest> getChartGenerationRequest(const std::string& requestId) = 0;
    virtual void saveChartGenerationRequest(const DataChartGenerationRequest& request) = 0;
    virtual std::unique_ptr<DataChartGenerationResult> getChartGenerationResult(const std::string& resultId) = 0;
    virtual void saveChartGenerationResult(const DataChartGenerationResult& result) = 0;
};

} // namespace Data

namespace Business {

class BusinessAuthenticationService {
public:
    virtual ~BusinessAuthenticationService() = default;
    virtual std::string authenticateWithGoogle(const std::string& googleToken) = 0;
    virtual bool validateSession(const std::string& sessionToken) = 0;
    virtual std::string getUserIdFromSession(const std::string& sessionToken) = 0;
};

class BusinessCSVTemplateManager {
public:
    BusinessCSVTemplateManager();
    std::unique_ptr<Data::DataCSVTemplate> getTemplate(Data::DataCSVTemplate::TemplateType type) const;
    std::string generateCSVTemplate(Data::DataCSVTemplate::TemplateType type) const;
};

class BusinessCSVValidator {
public:
    BusinessCSVValidator();
    bool validateCSV(const std::string& csvData, Data::DataCSVTemplate::TemplateType templateType) const;
};

class BusinessChartGenerator {
public:
    BusinessChartGenerator();
    std::unique_ptr<Data::DataChartGenerationResult> generateChart(
        const std::string& csvData,
        Data::DataCSVTemplate::TemplateType templateType,
        const std::string& userId
    );
};

class BusinessQuotaManager {
public:
    BusinessQuotaManager();
    bool checkQuota(const std::string& userId);
    void deductQuota(const std::string& userId);
    void addQuota(const std::string& userId, int amount);
};

class BusinessPaymentService {
public:
    virtual ~BusinessPaymentService() = default;
    virtual std::unique_ptr<Data::DataPaymentTransaction> processPayment(
        const std::string& userId,
        int quotaAmount,
        double amount
    ) = 0;
    virtual bool verifyPayment(const std::string& transactionId) = 0;
};

class BusinessUserProfileManager {
public:
    BusinessUserProfileManager();
    std::unique_ptr<Data::DataUserProfile> getUserProfile(const std::string& userId);
    void updateUserProfile(const Data::DataUserProfile& profile);
};

class BusinessChartHistoryManager {
public:
    BusinessChartHistoryManager();
    std::vector<Data::DataChartHistory> getUserChartHistory(const std::string& userId);
    void addChartToHistory(const Data::DataChartHistory& history);
};

class BusinessServiceFacade {
public:
    BusinessServiceFacade(
        std::unique_ptr<BusinessAuthenticationService> authService,
        std::unique_ptr<BusinessPaymentService> paymentService,
        std::unique_ptr<Data::DataRepository> repository
    );

    std::string authenticateUser(const std::string& googleToken);
    bool validateUserSession(const std::string& sessionToken);
    std::string getCurrentUserId(const std::string& sessionToken);

    std::string downloadCSVTemplate(Data::DataCSVTemplate::TemplateType type);
    bool uploadCSVFile(const std::string& userId, const std::string& csvData);
    std::unique_ptr<Data::DataChartGenerationResult> generateChart(
        const std::string& userId,
        const std::string& csvFileId,
        Data::DataCSVTemplate::TemplateType templateType
    );

    std::vector<Data::DataChartHistory> getUserChartHistory(const std::string& userId);
    void deleteChart(const std::string& userId, const std::string& chartId);
    std::unique_ptr<Data::DataPaymentTransaction> purchaseQuota(
        const std::string& userId,
        int quotaAmount,
        double amount
    );

    std::unique_ptr<Data::DataUserProfile> getUserProfile(const std::string& userId);
    void updateUserProfile(const Data::DataUserProfile& profile);

private:
    std::unique_ptr<BusinessAuthenticationService> authService;
    std::unique_ptr<BusinessPaymentService> paymentService;
    std::unique_ptr<Data::DataRepository> repository;
    BusinessCSVTemplateManager templateManager;
    BusinessCSVValidator csvValidator;
    BusinessChartGenerator chartGenerator;
    BusinessQuotaManager quotaManager;
    BusinessUserProfileManager profileManager;
    BusinessChartHistoryManager historyManager;
};

} // namespace Business

namespace Presentation {

class PresentationUserProfileView {
public:
    std::string name;
    std::string profilePictureUrl;
    std::string email;
    int remainingQuota;
    std::string accountCreationDate;
    std::string lastLoginDate;

    PresentationUserProfileView();
    void display() const;
};

class PresentationChartHistoryItem {
public:
    std::string chartId;
    std::string chartType;
    std::string creationDate;
    std::string previewUrl;
    std::vector<std::string> downloadLinks;

    PresentationChartHistoryItem();
    void display() const;
};

class PresentationChartGenerationRequest {
public:
    std::string csvFileId;
    Data::DataCSVTemplate::TemplateType templateType;

    PresentationChartGenerationRequest();
    void display() const;
};

class PresentationChartGenerationResult {
public:
    bool success;
    std::string errorMessage;
    std::vector<std::string> downloadLinks;

    PresentationChartGenerationResult();
    void display() const;
};

class PresentationDashboardController {
public:
    PresentationDashboardController(std::unique_ptr<Business::BusinessServiceFacade> serviceFacade);

    void displayUserProfile(const std::string& sessionToken);
    void displayChartHistory(const std::string& sessionToken);
    void handleChartGenerationRequest(
        const std::string& sessionToken,
        const PresentationChartGenerationRequest& request
    );
    void handleChartDownload(const std::string& sessionToken, const std::string& chartId, const std::string& format);
    void handleChartDeletion(const std::string& sessionToken, const std::string& chartId);
    void handleQuotaPurchase(const std::string& sessionToken, int quotaAmount);

private:
    std::unique_ptr<Business::BusinessServiceFacade> serviceFacade;

    PresentationUserProfileView convertToView(const Data::DataUserProfile& profile) const;
    PresentationChartHistoryItem convertToView(const Data::DataChartHistory& history) const;
    PresentationChartGenerationResult convertToView(const Data::DataChartGenerationResult& result) const;
};

class PresentationAuthenticationController {
public:
    PresentationAuthenticationController(std::unique_ptr<Business::BusinessServiceFacade> serviceFacade);

    std::string handleGoogleAuthentication(const std::string& googleToken);
    bool validateSession(const std::string& sessionToken);

private:
    std::unique_ptr<Business::BusinessServiceFacade> serviceFacade;
};

class PresentationCSVController {
public:
    PresentationCSVController(std::unique_ptr<Business::BusinessServiceFacade> serviceFacade);

    std::string handleCSVTemplateDownload(Data::DataCSVTemplate::TemplateType type);
    bool handleCSVUpload(const std::string& sessionToken, const std::string& csvData);

private:
    std::unique_ptr<Business::BusinessServiceFacade> serviceFacade;
};

class PresentationMainController {
public:
    PresentationMainController(
        std::unique_ptr<Business::BusinessServiceFacade> serviceFacade,
        std::unique_ptr<PresentationAuthenticationController> authController,
        std::unique_ptr<PresentationCSVController> csvController,
        std::unique_ptr<PresentationDashboardController> dashboardController
    );

    void run();

private:
    std::unique_ptr<Business::BusinessServiceFacade> serviceFacade;
    std::unique_ptr<PresentationAuthenticationController> authController;
    std::unique_ptr<PresentationCSVController> csvController;
    std::unique_ptr<PresentationDashboardController> dashboardController;
};

} // namespace Presentation

#endif // CHART_GENERATOR_H