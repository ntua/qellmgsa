// Microservices-based C++ Class Diagram for Chart Generation System
// Namespaces represent microservices: Auth, Template, Chart, Storage, Payment, Profile, Dashboard

#ifndef CHART_GENERATION_SYSTEM_H
#define CHART_GENERATION_SYSTEM_H

#include <string>
#include <vector>
#include <memory>
#include <chrono>
#include <unordered_map>

namespace AuthService {

class AuthGoogleClient {
public:
    std::string authenticateUser(const std::string& authCode);
    std::string getUserToken(const std::string& userId);
    bool validateToken(const std::string& token);
    std::string getUserIdFromToken(const std::string& token);
};

class AuthSessionManager {
public:
    void createSession(const std::string& userId, const std::string& token);
    void invalidateSession(const std::string& token);
    bool isSessionValid(const std::string& token);
    std::string getUserId(const std::string& token);
};

class AuthTokenValidator {
public:
    bool validateAccessToken(const std::string& token);
    std::string extractUserId(const std::string& token);
};

} // namespace AuthService

namespace TemplateService {

enum class TemplateChartType {
    BASIC_LINE,
    LINE_WITH_ANNOTATIONS,
    BASIC_COLUMN
};

class TemplateCSVGenerator {
public:
    std::string generateCSVTemplate(TemplateChartType type);
    std::vector<std::string> getTemplateHeaders(TemplateChartType type);
};

class TemplateStructureValidator {
public:
    bool validateCSVStructure(const std::string& csvData, TemplateChartType type);
    bool validateDataTypes(const std::string& csvData, TemplateChartType type);
    bool checkMandatoryData(const std::string& csvData, TemplateChartType type);
};

class TemplateTypeConverter {
public:
    std::string chartTypeToString(TemplateChartType type);
    TemplateChartType stringToChartType(const std::string& typeStr);
};

} // namespace TemplateService

namespace ChartService {

class ChartDataProcessor {
public:
    std::vector<std::unordered_map<std::string, std::string>>
    processCSVData(const std::string& csvData);
};

class ChartHighchartsGenerator {
public:
    std::string generateChartJSON(const std::vector<std::unordered_map<std::string, std::string>>& data,
                                TemplateService::TemplateChartType type);
    std::string generateBasicLineChart(const std::vector<std::unordered_map<std::string, std::string>>& data);
    std::string generateAnnotatedLineChart(const std::vector<std::unordered_map<std::string, std::string>>& data);
    std::string generateBasicColumnChart(const std::vector<std::unordered_map<std::string, std::string>>& data);
};

class ChartRenderer {
public:
    bool renderChartToPDF(const std::string& chartJSON, const std::string& outputPath);
    bool renderChartToPNG(const std::string& chartJSON, const std::string& outputPath);
    bool renderChartToSVG(const std::string& chartJSON, const std::string& outputPath);
    bool renderChartToHTML(const std::string& chartJSON, const std::string& outputPath);
};

class ChartQuotaManager {
public:
    bool checkQuota(const std::string& userId);
    void deductQuota(const std::string& userId);
    void addQuota(const std::string& userId, int amount);
};

} // namespace ChartService

namespace StorageService {

class StorageFileManager {
public:
    bool saveFile(const std::string& content, const std::string& path);
    std::string readFile(const std::string& path);
    bool deleteFile(const std::string& path);
    bool fileExists(const std::string& path);
};

class StorageChartRepository {
public:
    bool saveChartMetadata(const std::string& userId, const std::string& chartId,
                          const std::string& chartName, const std::string& chartType,
                          const std::vector<std::string>& filePaths);
    std::vector<std::unordered_map<std::string, std::string>> getUserCharts(const std::string& userId);
    bool deleteChart(const std::string& userId, const std::string& chartId);
    std::unordered_map<std::string, std::string> getChartMetadata(const std::string& userId,
                                                                const std::string& chartId);
};

class StorageUserDirectoryManager {
public:
    std::string getUserDirectory(const std::string& userId);
    std::string getChartDirectory(const std::string& userId, const std::string& chartId);
    bool createUserDirectory(const std::string& userId);
};

} // namespace StorageService

namespace PaymentService {

class PaymentGatewayClient {
public:
    std::string createPaymentIntent(int amount, const std::string& currency,
                                  const std::string& userId);
    bool confirmPayment(const std::string& paymentIntentId);
    std::string getPaymentStatus(const std::string& paymentIntentId);
};

class PaymentQuotaManager {
public:
    int calculateQuotaAmount(int paymentAmount);
    bool processQuotaPurchase(const std::string& userId, int quotaAmount);
    std::string generateReceipt(const std::string& userId, int quotaAmount, int paymentAmount);
};

class PaymentValidator {
public:
    bool validatePaymentRequest(const std::string& userId, int amount);
    bool validatePaymentMethod(const std::string& paymentMethodId);
};

} // namespace PaymentService

namespace ProfileService {

class ProfileDataManager {
public:
    void createUserProfile(const std::string& userId, const std::string& name,
                          const std::string& email, const std::string& profilePictureUrl);
    void updateLastLogin(const std::string& userId);
    std::unordered_map<std::string, std::string> getUserProfile(const std::string& userId);
    void updateQuota(const std::string& userId, int newQuota);
};

class ProfileGoogleDataFetcher {
public:
    std::unordered_map<std::string, std::string> fetchGoogleProfileData(const std::string& accessToken);
};

class ProfileQuotaManager {
public:
    int getRemainingQuota(const std::string& userId);
    void setRemainingQuota(const std::string& userId, int quota);
};

} // namespace ProfileService

namespace DashboardService {

class DashboardChartHistory {
public:
    std::vector<std::unordered_map<std::string, std::string>>
    getUserChartHistory(const std::string& userId);
    std::string generateChartPreview(const std::string& chartId, const std::string& userId);
    bool deleteChartFromHistory(const std::string& userId, const std::string& chartId);
};

class DashboardUIDataGenerator {
public:
    std::string generateDashboardJSON(const std::string& userId);
    std::string generateChartCardHTML(const std::unordered_map<std::string, std::string>& chartData);
};

class DashboardChartPreviewGenerator {
public:
    std::string generateThumbnail(const std::string& chartId, const std::string& userId);
    bool cachePreview(const std::string& chartId, const std::string& userId,
                     const std::string& previewData);
};

} // namespace DashboardService

// Cross-service dependencies (forward declarations)
namespace AuthService {
    class AuthTokenValidator;
}

namespace ChartService {
    class ChartQuotaManager;
}

namespace ProfileService {
    class ProfileQuotaManager;
}

#endif // CHART_GENERATION_SYSTEM_H