// MyCharts Microservices Class Diagram in C++ Header Format
#pragma once

#include <string>
#include <vector>
#include <memory>
#include <ctime>
#include <unordered_map>

namespace AuthService {
    class AuthUserProfile {
    public:
        std::string googleId;
        std::string name;
        std::string email;
        std::string profilePictureUrl;
        time_t accountCreationTimestamp;
        time_t lastLoginTimestamp;

        void updateLastLogin();
        std::string getProfileSummary() const;
    };

    class GoogleOAuthClient {
    public:
        std::string clientId;
        std::string clientSecret;
        std::string redirectUri;

        std::string generateAuthUrl() const;
        AuthUserProfile exchangeCodeForToken(const std::string& authCode);
        bool validateToken(const std::string& token);
    };

    class AuthSession {
    public:
        std::string sessionId;
        std::string userId;
        time_t expirationTime;

        bool isValid() const;
        void extendSession();
    };
}

namespace UserService {
    class UserQuota {
    public:
        int totalQuota;
        int usedQuota;
        time_t lastUpdated;

        bool hasAvailableQuota() const;
        void decrementQuota();
        void incrementQuota(int amount);
        int getRemainingQuota() const;
    };

    class UserProfile {
    public:
        std::string userId;
        std::string name;
        std::string email;
        std::string profilePictureUrl;
        UserQuota quota;
        time_t accountCreationTimestamp;
        time_t lastLoginTimestamp;

        void updateProfile(const AuthService::AuthUserProfile& authProfile);
        std::string getProfileInfo() const;
    };

    class UserRepository {
    public:
        virtual std::shared_ptr<UserProfile> getUserById(const std::string& userId) = 0;
        virtual void saveUser(const UserProfile& user) = 0;
        virtual ~UserRepository() = default;
    };
}

namespace ChartService {
    enum class ChartType {
        BASIC_LINE,
        LINE_WITH_ANNOTATIONS,
        BASIC_COLUMN
    };

    enum class ChartFormat {
        PDF,
        PNG,
        SVG,
        HTML
    };

    class ChartTemplate {
    public:
        ChartType type;
        std::vector<std::string> requiredHeaders;
        std::vector<std::string> sampleData;
        std::string formattingGuidelines;

        std::string generateCsvContent() const;
        bool validateHeaders(const std::vector<std::string>& headers) const;
    };

    class ChartDataValidator {
    public:
        bool validateCsvData(const std::vector<std::vector<std::string>>& csvData,
                           const ChartTemplate& templateData) const;
        std::vector<std::string> getValidationErrors() const;
    };

    class ChartMetadata {
    public:
        std::string chartId;
        std::string userId;
        ChartType type;
        time_t creationTimestamp;
        std::string highchartsConfig;
        std::unordered_map<ChartFormat, std::string> filePaths;

        std::string getPreviewUrl() const;
        std::string getDownloadUrl(ChartFormat format) const;
    };

    class ChartGenerator {
    public:
        virtual std::string generateHighchartsConfig(const std::vector<std::vector<std::string>>& csvData,
                                                   ChartType type) = 0;
        virtual ~ChartGenerator() = default;
    };

    class ChartStorage {
    public:
        virtual void saveChartFiles(const ChartMetadata& metadata,
                                  const std::vector<std::pair<ChartFormat, std::vector<char>>>& files) = 0;
        virtual std::vector<char> getChartFile(const std::string& chartId, ChartFormat format) = 0;
        virtual ~ChartStorage() = default;
    };

    class ChartRepository {
    public:
        virtual void saveChartMetadata(const ChartMetadata& metadata) = 0;
        virtual std::vector<ChartMetadata> getUserCharts(const std::string& userId) = 0;
        virtual ChartMetadata getChartById(const std::string& chartId) = 0;
        virtual void deleteChart(const std::string& chartId) = 0;
        virtual ~ChartRepository() = default;
    };
}

namespace QuotaService {
    class QuotaPackage {
    public:
        int quotaAmount;
        double price;
        std::string currency;
        std::string description;

        std::string getFormattedPrice() const;
    };

    class QuotaTransaction {
    public:
        std::string transactionId;
        std::string userId;
        int quotaAmount;
        double amountPaid;
        std::string currency;
        time_t transactionTimestamp;
        std::string paymentGatewayReference;
        bool isSuccessful;

        std::string getReceipt() const;
    };

    class PaymentGatewayClient {
    public:
        virtual std::string initiatePayment(double amount, const std::string& currency,
                                          const std::string& description) = 0;
        virtual bool verifyPayment(const std::string& paymentReference) = 0;
        virtual ~PaymentGatewayClient() = default;
    };

    class QuotaManager {
    public:
        virtual void processQuotaPurchase(const std::string& userId, int quotaAmount,
                                        const std::string& paymentReference) = 0;
        virtual bool verifyQuotaAvailability(const std::string& userId) = 0;
        virtual ~QuotaManager() = default;
    };
}

namespace ApiGateway {
    class AuthMiddleware {
    public:
        bool validateRequest(const std::string& authToken);
        std::string getUserIdFromToken(const std::string& authToken);
    };

    class RequestRouter {
    public:
        void routeRequest(const std::string& endpoint, const std::string& requestData);
    };

    class ResponseBuilder {
    public:
        std::string buildSuccessResponse(const std::string& data);
        std::string buildErrorResponse(const std::string& errorMessage);
    };
}

// Forward declarations for cross-namespace dependencies
namespace AuthService {
    class AuthUserProfile;
}

namespace UserService {
    class UserProfile;
    class UserRepository;
}

namespace ChartService {
    class ChartMetadata;
    class ChartGenerator;
    class ChartStorage;
    class ChartRepository;
    class ChartTemplate;
}

namespace QuotaService {
    class QuotaPackage;
    class QuotaTransaction;
    class PaymentGatewayClient;
    class QuotaManager;
}