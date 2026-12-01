#ifndef CHART_SERVICE_ARCHITECTURE_H
#define CHART_SERVICE_ARCHITECTURE_H

#include <string>
#include <vector>
#include <map>
#include <chrono>
#include <memory>

// Forward declarations for cross-namespace dependencies
namespace auth { class GoogleAuthService; }
namespace user { class UserProfileManager; }
namespace chart { class ChartGenerator; }
namespace file { class CSVValidator; }
namespace storage { class ChartStorage; }
namespace payment { class PaymentGateway; }
namespace dashboard { class DashboardRenderer; }

// Namespace: auth (Authentication Service)
namespace auth {
    class GoogleOAuthClient;
    
    class GoogleAuthService {
    public:
        std::string authenticateUser(const std::string& idToken);
        void validateIdToken(const std::string& token);
        bool isTokenValid(const std::string& token) const;
    private:
        std::string clientId_;
        std::string clientSecret_;
    };

    class GoogleOAuthClient {
    public:
        std::string fetchUserInfo(const std::string& accessToken);
        std::string getAuthorizationUrl();
        void setRedirectUri(const std::string& uri);
    private:
        std::string redirectUri_;
        std::map<std::string, std::string> tokenCache_;
    };
}

// Namespace: user (User Management Service)
namespace user {
    class UserSessionManager;
    
    class UserProfile {
    public:
        std::string userId_;
        std::string name_;
        std::string email_;
        std::string profilePictureUrl_;
        int remainingQuota_;
        std::chrono::system_clock::time_point accountCreated_;
        std::chrono::system_clock::time_point lastLogin_;

        UserProfile();
        void updateLastLogin();
        bool hasQuota() const;
    };

    class UserProfileManager {
    public:
        std::shared_ptr<UserProfile> getUserProfile(const std::string& userId);
        void updateUserProfile(const UserProfile& profile);
        void createNewUser(const std::string& googleId, const std::string& name,
                          const std::string& email, const std::string& pictureUrl);
        void deductQuota(const std::string& userId);
    private:
        std::map<std::string, std::shared_ptr<UserProfile>> userProfiles_;
    };

    class UserSessionManager {
    public:
        std::string createSession(const std::string& userId);
        void invalidateSession(const std::string& sessionId);
        std::string getUserIdFromSession(const std::string& sessionId) const;
    private:
        std::map<std::string, std::string> sessionToUserId_;
        std::chrono::system_clock::time_point sessionExpiryTime_;
    };
}

// Namespace: file (File Handling Service)
namespace file {
    class CSVTemplateLoader;
    class CSVDataValidator;
    
    enum class ChartType { BASIC_LINE, LINE_WITH_ANNOTATIONS, BASIC_COLUMN };

    struct CSVTemplate {
        ChartType chartType_;
        std::vector<std::string> headers_;
        std::map<std::string, std::string> columnTypes_; // header -> type
        std::vector<std::string> mandatoryColumns_;
    };

    class CSVTemplateLoader {
    public:
        CSVTemplate loadTemplate(ChartType type);
        std::vector<ChartType> getSupportedChartTypes() const;
    private:
        std::map<ChartType, CSVTemplate> templates_;
    };

    class CSVDataValidator {
    public:
        bool validate(const std::string& csvContent, const CSVTemplate& template_);
        std::vector<std::string> getValidationErrors() const;
    private:
        std::vector<std::string> errors_;
        bool validateHeaders(const std::string& csvContent, const CSVTemplate& template_);
        bool validateDataTypes(const std::string& csvContent, const CSVTemplate& template_);
    };
}

// Namespace: chart (Chart Generation Service)
namespace chart {
    class ChartDataParser;
    class HighchartsRenderer;
    
    struct ChartData {
        std::string title_;
        std::vector<std::string> categories_;
        std::map<std::string, std::vector<double>> seriesData_;
    };

    class ChartGenerator {
    public:
        ChartData parseCSV(const std::string& csvContent, file::ChartType type);
        bool generateChart(const ChartData& data, const std::string& outputFormat,
                          const std::string& outputPath);
        int getGenerationTimeMs() const;
    private:
        ChartDataParser* dataParser_;
        HighchartsRenderer* renderer_;
    };

    class ChartDataParser {
    public:
        ChartData parse(const std::string& csvContent, file::ChartType type);
    private:
        ChartData parseBasicLine(const std::string& csvContent);
        ChartData parseLineWithAnnotations(const std::string& csvContent);
        ChartData parseBasicColumn(const std::string& csvContent);
    };

    class HighchartsRenderer {
    public:
        bool renderToPDF(const ChartData& data, const std::string& outputPath);
        bool renderToPNG(const ChartData& data, const std::string& outputPath);
        bool renderToSVG(const ChartData& data, const std::string& outputPath);
        bool renderToHTML(const ChartData& data, const std::string& outputPath);
    private:
        std::string generateHighchartsConfig(const ChartData& data) const;
    };
}

// Namespace: storage (Storage Service)
namespace storage {
    class ChartRepository;
    
    struct StoredChart {
        std::string chartId_;
        std::string userId_;
        file::ChartType chartType_;
        std::vector<std::string> outputPaths_; // PDF, PNG, SVG, HTML paths
        std::chrono::system_clock::time_point createdAt_;
    };

    class ChartStorage {
    public:
        std::string saveChart(const StoredChart& chart);
        StoredChart getChart(const std::string& chartId) const;
        void deleteChart(const std::string& chartId);
    private:
        std::map<std::string, StoredChart> charts_;
    };

    class ChartRepository {
    public:
        std::vector<StoredChart> getUserCharts(const std::string& userId);
        void updateChartMetadata(const StoredChart& chart);
    private:
        ChartStorage* storage_;
    };
}

// Namespace: payment (Payment Service)
namespace payment {
    class QuotaManager;
    
    struct QuotaTransaction {
        std::string transactionId_;
        std::string userId_;
        int quotaAmount_;
        double amountPaid_;
        std::string paymentMethod_;
        bool success_;
    };

    class QuotaManager {
    public:
        void sellQuotas(const std::string& userId, int amount);
        void addQuota(const std::string& userId, int amount);
        bool processPayment(double amount, const std::string& paymentMethod);
    private:
        int defaultQuotaPerTransaction_;
    };

    class PaymentGateway {
    public:
        bool initiatePayment(double amount, const std::string& currency);
        void handleWebhook(const std::string& payload);
    private:
        std::string merchantId_;
        bool isSandboxMode_ = true;
    };
}

// Namespace: dashboard (Dashboard Service)
namespace dashboard {
    class ChartHistoryRenderer;
    
    struct ChartPreview {
        std::string chartId_;
        file::ChartType chartType_;
        std::string previewImagePath_;
        std::chrono::system_clock::time_point createdAt_;
    };

    class DashboardRenderer {
    public:
        std::vector<ChartPreview> getUserChartPreviews(const std::string& userId);
        void renderUserDashboard(const std::string& userId, const std::string& outputPath);
    private:
        storage::ChartRepository* chartRepo_;
        user::UserProfileManager* profileManager_;
    };

    class ChartHistoryRenderer {
    public:
        std::string generateChartListHTML(const std::vector<ChartPreview>& previews);
        void addTooltipSupport(std::string& htmlContent) const;
    private:
        std::string createPreviewImageURL(const std::string& chartId) const;
    };
}

#endif // CHART_SERVICE_ARCHITECTURE_H