#ifndef CHART_ARCHITECTURE_H
#define CHART_ARCHITECTURE_H

#include <string>
#include <vector>
#include <ctime>

namespace UserManagement {

class UserProfile {
private:
    std::string name;
    std::string profilePicture;
    std::string email;
    int remainingQuota;
    std::time_t creationTimestamp;
    std::time_t lastLoginTimestamp;
public:
    UserProfile();
    std::string getName() const;
    std::string getProfilePicture() const;
    std::string getEmail() const;
    int getRemainingQuota() const;
    std::time_t getCreationTimestamp() const;
    std::time_t getLastLoginTimestamp() const;
    void setName(const std::string& n);
    void setProfilePicture(const std::string& p);
    void setEmail(const std::string& e);
    void setRemainingQuota(int q);
    void setLastLoginTimestamp(std::time_t t);
};

class UserRepository {
public:
    void saveUser(const UserProfile& user);
    UserProfile getUser(const std::string& userId);
};

class QuotaManager {
private:
    UserRepository* repository;
public:
    void deductQuota(const std::string& userId, int amount);
    void addQuota(const std::string& userId, int amount);
    int getQuota(const std::string& userId);
};

class ProfileManager {
private:
    UserRepository* repository;
public:
    void updateProfile(const std::string& userId, const UserProfile& profile);
    UserProfile getProfile(const std::string& userId);
    void updateLastLogin(const std::string& userId, std::time_t time);
};

}

namespace Authentication {

class GoogleAuthenticator {
public:
    bool authenticate(const std::string& token);
    std::string getUserEmail() const;
    std::string getUserName() const;
    std::string getUserPicture() const;
};

class AuthSessionManager {
private:
    UserManagement::ProfileManager* profileManager;
public:
    std::string createSession(const std::string& userId);
    bool validateSession(const std::string& sessionId);
    void updateLoginTimestamp(const std::string& userId);
};

}

namespace Payment {

class PaymentProcessor {
public:
    bool processPayment(double amount, const std::string& paymentDetails);
};

class PaymentTransaction {
private:
    std::string id;
    double amount;
    std::time_t timestamp;
    std::string userId;
public:
    std::string getId() const;
    double getAmount() const;
    std::time_t getTimestamp() const;
    std::string getUserId() const;
};

class QuotaPurchaseService {
private:
    PaymentProcessor* processor;
    UserManagement::QuotaManager* quotaManager;
public:
    void purchaseQuota(const std::string& userId, int quotaAmount, const std::string& paymentDetails);
};

}

namespace ChartManagement {

class GeneratedChart {
private:
    std::string id;
    std::string userId;
    std::string chartType;
    std::time_t creationTime;
    std::string pdfPath;
    std::string pngPath;
    std::string svgPath;
    std::string htmlPath;
public:
    std::string getId() const;
    std::string getUserId() const;
    std::string getChartType() const;
    std::time_t getCreationTime() const;
    std::string getPdfPath() const;
    std::string getPngPath() const;
    std::string getSvgPath() const;
    std::string getHtmlPath() const;
    void setId(const std::string& i);
    void setUserId(const std::string& u);
    void setChartType(const std::string& t);
    void setCreationTime(std::time_t ti);
    void setPdfPath(const std::string& p);
    void setPngPath(const std::string& p);
    void setSvgPath(const std::string& p);
    void setHtmlPath(const std::string& p);
};

class TemplateProvider {
public:
    std::string getTemplateCSV(const std::string& chartType);
};

class CSVUploader {
public:
    std::string uploadCSV(const std::string& fileContent, const std::string& userId, const std::string& chartType);
};

class CSVParser {
public:
    std::vector<std::vector<std::string>> parse(const std::string& csvContent);
};

class CSVValidator {
private:
    TemplateProvider* templateProvider;
    CSVParser* parser;
public:
    bool validate(const std::string& csvContent, const std::string& chartType);
    bool checkStructure(const std::vector<std::vector<std::string>>& data, const std::string& chartType);
    bool checkDataTypes(const std::vector<std::vector<std::string>>& data, const std::string& chartType);
    bool checkMandatoryFields(const std::vector<std::vector<std::string>>& data, const std::string& chartType);
};

class HighchartsAdapter {
public:
    std::string generateChartData(const std::vector<std::vector<std::string>>& data, const std::string& chartType);
};

class ChartGenerator {
private:
    CSVUploader* uploader;
    CSVValidator* validator;
    HighchartsAdapter* highcharts;
    UserManagement::QuotaManager* quotaManager;
    ChartExporter* exporter;
    ChartRepository* repository;
public:
    GeneratedChart generate(const std::string& userId, const std::string& csvContent, const std::string& chartType);
};

class ChartExporter {
private:
    HighchartsAdapter* highcharts;
public:
    void exportToPDF(const std::string& chartData, const std::string& path);
    void exportToPNG(const std::string& chartData, const std::string& path);
    void exportToSVG(const std::string& chartData, const std::string& path);
    void exportToHTML(const std::string& chartData, const std::string& path);
};

class ChartRepository {
public:
    void saveChart(const GeneratedChart& chart);
    GeneratedChart getChart(const std::string& chartId);
    std::vector<GeneratedChart> getChartsForUser(const std::string& userId);
    void deleteChart(const std::string& chartId);
};

}

namespace Dashboard {

class ChartHistoryService {
private:
    ChartManagement::ChartRepository* chartRepo;
public:
    std::vector<ChartManagement::GeneratedChart> getChartHistory(const std::string& userId);
};

class ChartPreviewService {
private:
    ChartManagement::ChartRepository* chartRepo;
public:
    std::string generatePreview(const ChartManagement::GeneratedChart& chart);
};

class ChartDownloadService {
private:
    ChartManagement::ChartRepository* chartRepo;
public:
    std::string downloadChart(const std::string& chartId, const std::string& format);
};

class ChartDeleteService {
private:
    ChartManagement::ChartRepository* chartRepo;
public:
    void deleteChart(const std::string& chartId);
};

class ProfileDisplayService {
private:
    UserManagement::ProfileManager* profileManager;
public:
    UserManagement::UserProfile getProfileInfo(const std::string& userId);
};

class DashboardController {
private:
    ChartHistoryService* historyService;
    ChartPreviewService* previewService;
    ChartDownloadService* downloadService;
    ChartDeleteService* deleteService;
    ProfileDisplayService* profileService;
public:
    void handleDashboardRequest(const std::string& userId);
};

}

#endif // CHART_ARCHITECTURE_H