#ifndef CHART_GENERATOR_MICROSERVICES_H
#define CHART_GENERATOR_MICROSERVICES_H

#include <string>
#include <vector>
<chrono>
#include <memory>
#include <map>

// Forward declarations
namespace Auth {
    class GoogleOAuthClient;
}
namespace User {
    class UserProfile;
}
namespace ChartTemplate {
    class TemplateValidator;
}
namespace CSVProcessor {
    class CSVParser;
}
namespace ChartEngine {
    class ChartGenerator;
}
namespace Storage {
    class ChartStorage;
}
namespace Dashboard {
    class ChartHistoryManager;
}
namespace Quota {
    class QuotaManager;
}
namespace Payment {
    class PaymentGatewayClient;
}
namespace UI {
    class UserInterfaceController;
}

// ==================== AUTH SERVICE ====================
namespace Auth {

class GoogleOAuthClient {
public:
    std::string authenticateUser(const std::string& idToken);
    std::map<std::string, std::string> getUserProfileInfo(const std::string& accessToken);
    bool validateToken(const std::string& token);
};

} // namespace Auth

// ==================== USER SERVICE ====================
namespace User {

class UserProfile {
public:
    std::string name;
    std::string email;
    std::string profilePictureURL;
    int remainingQuota;
    std::chrono::system_clock::time_point accountCreationTime;
    std::chrono::system_clock::time_point lastLoginTime;

    UserProfile();
    void updateProfile(const std::string& name, const std::string& email, const std::string& pictureURL);
    void decrementQuota();
    void addQuota(int amount);
    void updateLastLogin();
};

class UserProfileManager {
public:
    std::shared_ptr<UserProfile> getUserProfile(const std::string& userId);
    void saveUserProfile(std::shared_ptr<UserProfile> profile);
};

} // namespace User

// ==================== CHART TEMPLATE SERVICE ====================
namespace ChartTemplate {

class ChartTemplate {
public:
    std::string type; // "Basic line", "Line with annotations", "Basic column"
    std::vector<std::string> requiredColumns;
    std::map<std::string, std::string> columnTypeMap; // columnName -> type (e.g., "timestamp", "numeric")
    std::string description;
};

class TemplateManager {
public:
    std::vector<ChartTemplate> getSupportedTemplates();
    ChartTemplate getTemplate(const std::string& chartType);
};

class TemplateValidator {
public:
    bool validateCSVAgainstTemplate(const std::string& csvContent, const ChartTemplate& template);
    std::vector<std::string> getValidationErrors(const std::string& csvContent, const ChartTemplate& template);
};

} // namespace ChartTemplate

// ==================== CSV PROCESSOR SERVICE ====================
namespace CSVProcessor {

class CSVParser {
public:
    std::vector<std::map<std::string, std::string>> parseCSV(const std::string& csvContent);
    bool isValidCSVFormat(const std::string& csvContent);
};

} // namespace CSVProcessor

// ==================== CHART ENGINE SERVICE ====================
namespace ChartEngine {

class HighchartsConfig {
public:
    std::string chartType;
    std::vector<std::map<std::string, std::string>> dataPoints;
    std::map<std::string, std::string> options; // e.g., title, xAxis labels
};

class ChartGenerator {
public:
    std::string generateChartHTML(const HighchartsConfig& config);
    bool exportToPDF(const std::string& htmlContent, const std::string& outputPath);
    bool exportToPNG(const std::string& htmlContent, const std::string& outputPath);
    bool exportToSVG(const std::string& htmlContent, const std::string& outputPath);
    bool exportToHTMLFile(const HighchartsConfig& config, const std::string& outputPath);
};

} // namespace ChartEngine

// ==================== STORAGE SERVICE ====================
namespace Storage {

class ChartMetadata {
public:
    std::string chartId;
    std::string userId;
    std::string chartType;
    std::string title;
    std::chrono::system_clock::time_point creationTime;
    std::map<std::string, std::string> filePaths; // format -> path (pdf, png, svg, html)
};

class ChartStorage {
public:
    std::string saveChartMetadata(const ChartMetadata& metadata);
    void updateChartMetadata(const ChartMetadata& metadata);
    std::string getFilePath(const std::string& chartId, const std::string& format);
    std::vector<ChartMetadata> getUserCharts(const std::string& userId, int limit, int offset);
    void deleteChart(const std::string& chartId);
};

} // namespace Storage

// ==================== DASHBOARD SERVICE ====================
namespace Dashboard {

class ChartPreview {
public:
    std::string chartId;
    std::string thumbnailPath;
    std::string title;
    std::chrono::system_clock::time_point creationTime;
};

class ChartHistoryManager {
public:
    std::vector<ChartPreview> getRecentCharts(const std::string& userId, int count);
    void invalidateCache(const std::string& chartId);
};

} // namespace Dashboard

// ==================== QUOTA SERVICE ====================
namespace Quota {

class ChartCreationRequest {
public:
    std::string userId;
    int quotaCost;
};

class QuotaManager {
public:
    bool checkQuota(const std::string& userId, int cost);
    void chargeQuota(const std::string& userId, int cost);
    void refundQuota(const std::string& userId, int cost);
    int getRemainingQuota(const std::string& userId);
};

} // namespace Quota

// ==================== PAYMENT SERVICE ====================
namespace Payment {

class Transaction {
public:
    std::string transactionId;
    std::string userId;
    int quotaAmount;
    double amountPaid;
    std::chrono::system_clock::time_point timestamp;
    std::string status; // "pending", "completed", "failed"
};

class PaymentGatewayClient {
public:
    std::string initiatePayment(double amount, const std::string& userId);
    bool verifyPayment(const std::string& transactionId);
    void recordTransaction(const Transaction& transaction);
};

class QuotaPurchaseService {
public:
    bool processQuotaPurchase(const std::string& userId, int quotaAmount);
};

} // namespace Payment

// ==================== UI SERVICE ====================
namespace UI {

class UserSession {
public:
    std::string userId;
    bool isAuthenticated;
    std::chrono::system_clock::time_point lastActivityTime;
};

class UserInterfaceController {
public:
    void handleGoogleLogin();
    void handleCSVUpload(const std::string& userId, const std::string& csvContent);
    void validateCSVAndShowErrors(const std::string& userId, const std::string& csvContent);
    void generateChartFromCSV(const std::string& userId, const std::string& csvContent, const std::string& chartType);
    void displayDashboard(const std::string& userId);
    void handleChartDownload(const std::string& chartId, const std::string& format);
    void handleQuotaPurchase(const std::string& userId);
    void displayUserProfile(const std::string& userId);
};

class UIHelper {
public:
    std::string generateTooltip(const std::string& message);
    std::string validateCSVColumnNames(const std::vector<std::string>& actualColumns, const ChartTemplate& template);
};

} // namespace UI

#endif // CHART_GENERATOR_MICROSERVICES_H