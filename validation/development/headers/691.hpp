#pragma once

#include <string>
#include <vector>
#include <map>
#include <ctime>
#include <cstdint>

namespace UserService {

class UserProfile {
private:
    std::string id;
    std::string name;
    std::string picture;
    std::string email;
    int remainingQuota;
    std::time_t creationTimestamp;
    std::time_t lastLoginTimestamp;

public:
    UserProfile();
    std::string getId() const;
    std::string getName() const;
    std::string getPicture() const;
    std::string getEmail() const;
    int getRemainingQuota() const;
    std::time_t getCreationTimestamp() const;
    std::time_t getLastLoginTimestamp() const;
    void setRemainingQuota(int quota);
    void setLastLoginTimestamp(std::time_t timestamp);
};

class ProfileManager {
public:
    void createProfile(const std::string& id, const std::string& name, const std::string& picture, const std::string& email);
    void updateLastLogin(const std::string& id);
    UserProfile getProfile(const std::string& id);
};

class QuotaManager {
public:
    bool checkQuota(const std::string& userId, int required);
    void chargeQuota(const std::string& userId, int amount);
    void addQuota(const std::string& userId, int amount);
    int getRemainingQuota(const std::string& userId);
};

} // namespace UserService

namespace ChartTemplateService {

enum class ChartType { BasicLine, LineWithAnnotations, BasicColumn };

class ChartTemplate {
private:
    ChartType type;
    std::vector<std::string> requiredColumns;

public:
    ChartTemplate(ChartType t);
    ChartType getType() const;
    const std::vector<std::string>& getRequiredColumns() const;
};

class TemplateManager {
public:
    ChartTemplate getTemplate(ChartType type);
    std::string generateCSVTemplate(ChartType type);
    void downloadTemplate(ChartType type, const std::string& outputPath);
};

} // namespace ChartTemplateService

namespace ChartUploadService {

class CSVUploader {
public:
    std::string uploadCSV(const std::vector<std::uint8_t>& fileData, const std::string& userId);
};

class CSVValidator {
private:
    ChartTemplateService::TemplateManager* templateManager;

public:
    CSVValidator();
    bool validateStructure(const std::string& csvContent, ChartTemplateService::ChartType type);
    bool validateDataTypes(const std::string& csvContent, ChartTemplateService::ChartType type);
    bool checkMandatoryData(const std::string& csvContent, ChartTemplateService::ChartType type);
    bool validateCSV(const std::string& csvContent, ChartTemplateService::ChartType type);
};

} // namespace ChartUploadService

namespace ChartStorageService {

class ChartMetadata {
private:
    std::string chartId;
    std::string userId;
    ChartTemplateService::ChartType type;
    std::time_t timestamp;
    std::map<std::string, std::string> filePaths;

public:
    ChartMetadata();
    std::string getChartId() const;
    std::string getUserId() const;
    ChartTemplateService::ChartType getType() const;
    std::time_t getTimestamp() const;
    const std::map<std::string, std::string>& getFilePaths() const;
    void setFilePath(const std::string& format, const std::string& path);
};

class ChartRepository {
public:
    void saveMetadata(const ChartMetadata& meta);
    void saveFile(const std::string& chartId, const std::string& format, const std::vector<std::uint8_t>& data);
    std::vector<ChartMetadata> getChartsForUser(const std::string& userId);
    std::vector<std::uint8_t> getChartFile(const std::string& chartId, const std::string& format);
    void deleteChart(const std::string& chartId);
};

} // namespace ChartStorageService

namespace AuthService {

class GoogleAuthHandler {
private:
    UserService::ProfileManager* profileManager;

public:
    GoogleAuthHandler();
    bool authenticateWithGoogle(const std::string& token);
    void handleNewUser(const std::string& id, const std::string& name, const std::string& picture, const std::string& email);
    void handleExistingUser(const std::string& id);
};

class SessionManager {
public:
    std::string createSession(const std::string& userId);
    bool validateSession(const std::string& sessionToken);
    void updateLastLoginFromSession(const std::string& sessionToken);
};

} // namespace AuthService

namespace PaymentService {

class PaymentGatewayIntegrator {
public:
    bool initiatePayment(double amount, const std::string& userId);
    bool processPayment(const std::string& transactionId);
};

class QuotaSeller {
private:
    UserService::QuotaManager* quotaManager;
    PaymentGatewayIntegrator* paymentIntegrator;

public:
    QuotaSeller();
    void purchaseQuota(const std::string& userId, int quotaAmount, double price);
    void confirmAndAddQuota(const std::string& userId, int quotaAmount, const std::string& transactionId);
};

} // namespace PaymentService

namespace ChartGenerationService {

class ChartDataParser {
private:
    ChartTemplateService::TemplateManager* templateManager;

public:
    ChartDataParser();
    std::string parseCSVToJson(const std::string& csvContent, ChartTemplateService::ChartType type);
};

class HighchartsIntegrator {
public:
    std::string generateHighchart(const std::string& jsonData, ChartTemplateService::ChartType type);
};

class ChartExporter {
public:
    std::vector<std::uint8_t> exportToPDF(const std::string& highchartData);
    std::vector<std::uint8_t> exportToPNG(const std::string& highchartData);
    std::vector<std::uint8_t> exportToSVG(const std::string& highchartData);
    std::vector<std::uint8_t> exportToHTML(const std::string& highchartData);
    std::map<std::string, std::vector<std::uint8_t>> exportToAllFormats(const std::string& highchartData);
};

class GenerationController {
private:
    ChartDataParser* dataParser;
    HighchartsIntegrator* highchartsIntegrator;
    ChartExporter* chartExporter;
    UserService::QuotaManager* quotaManager;
    ChartStorageService::ChartRepository* chartRepository;

public:
    GenerationController();
    void generateAndSaveChart(const std::string& validatedCsv, ChartTemplateService::ChartType type, const std::string& userId);
};

} // namespace ChartGenerationService

namespace DashboardService {

class HistoryViewer {
private:
    ChartStorageService::ChartRepository* chartRepository;

public:
    HistoryViewer();
    std::vector<ChartStorageService::ChartMetadata> getUserChartHistory(const std::string& userId);
};

class PreviewGenerator {
private:
    ChartStorageService::ChartRepository* chartRepository;

public:
    PreviewGenerator();
    std::vector<std::uint8_t> generatePreview(const std::string& chartId);
};

class DownloadHandler {
private:
    ChartStorageService::ChartRepository* chartRepository;

public:
    DownloadHandler();
    std::vector<std::uint8_t> downloadChart(const std::string& chartId, const std::string& format);
};

class DeleteHandler {
private:
    ChartStorageService::ChartRepository* chartRepository;

public:
    DeleteHandler();
    void deleteUserChart(const std::string& chartId, const std::string& userId);
};

class DashboardController {
private:
    UserService::ProfileManager* profileManager;
    HistoryViewer* historyViewer;
    PreviewGenerator* previewGenerator;
    DownloadHandler* downloadHandler;
    DeleteHandler* deleteHandler;

public:
    DashboardController();
    void displayDashboard(const std::string& userId);
    void displayProfileInfo(const std::string& userId);
};

} // namespace DashboardService