#ifndef MYCHARTS_H
#define MYCHARTS_H

#include <string>
#include <vector>
#include <ctime>

// Forward declarations for cross-namespace dependencies
namespace UserService {
    class UserRepository;
    class QuotaUpdater;
}

namespace AuthService {
    class Session {
    private:
        std::string token;
        std::string userId;
        std::time_t expiry;
    public:
        Session();
        ~Session();
        std::string getToken() const;
        std::string getUserId() const;
        std::time_t getExpiry() const;
    };

    class SessionRepository {
    public:
        SessionRepository();
        ~SessionRepository();
        void saveSession(Session* s);
        Session* getSession(const std::string& token);
    };

    class GoogleOAuthHandler {
    public:
        GoogleOAuthHandler();
        ~GoogleOAuthHandler();
        std::string getUserInfo(const std::string& code);
    };

    class TokenGenerator {
    public:
        TokenGenerator();
        ~TokenGenerator();
        std::string generateToken(const std::string& userId);
    };

    class AuthController {
    private:
        GoogleOAuthHandler* oauthHandler;
        TokenGenerator* tokenGen;
        UserService::UserRepository* userRepo;  // Association to UserService for creating users
    public:
        AuthController();
        ~AuthController();
        std::string login(const std::string& code);
        bool validateToken(const std::string& token);
    };
}

namespace UserService {
    class UserProfile {
    private:
        std::string name;
        std::string pictureUrl;
        std::string email;
        int remainingQuota;
        std::time_t creationTimestamp;
        std::time_t lastLoginTimestamp;
    public:
        UserProfile();
        ~UserProfile();
        std::string getName() const;
        std::string getPictureUrl() const;
        std::string getEmail() const;
        int getRemainingQuota() const;
        std::time_t getCreationTimestamp() const;
        std::time_t getLastLoginTimestamp() const;
        void setRemainingQuota(int quota);
        void setLastLoginTimestamp(std::time_t timestamp);
    };

    class UserRepository {
    public:
        UserRepository();
        ~UserRepository();
        void save(UserProfile* profile);
        UserProfile* getByEmail(const std::string& email);
        void update(UserProfile* profile);
    };

    class QuotaUpdater {
    public:
        QuotaUpdater();
        ~QuotaUpdater();
        void decrementQuota(const std::string& userId);
        void addQuota(const std::string& userId, int amount);
    };

    class UserController {
    private:
        UserRepository* userRepo;
        QuotaUpdater* quotaUpdater;
    public:
        UserController();
        ~UserController();
        UserProfile* getProfile(const std::string& userId);
        void updateLastLogin(const std::string& userId);
    };
}

namespace ChartService {
    enum ChartType { BasicLine, LineWithAnnotations, BasicColumn };
    enum ChartFormat { PDF, PNG, SVG, HTML };

    class ChartTemplate {
    private:
        ChartType type;
        std::string headers;
        std::string sampleData;
    public:
        ChartTemplate();
        ~ChartTemplate();
        ChartType getType() const;
        std::string getHeaders() const;
        std::string getSampleData() const;
    };

    class TemplateDownloader {
    public:
        TemplateDownloader();
        ~TemplateDownloader();
        std::string downloadTemplate(ChartType type);
    };

    class CsvUploader {
    public:
        CsvUploader();
        ~CsvUploader();
        std::string uploadCsv(const std::string& fileContent, const std::string& userId);
    };

    class CsvValidator {
    public:
        CsvValidator();
        ~CsvValidator();
        bool validate(const std::string& csvContent, ChartType type);
        std::vector<std::string> getValidationErrors();
    };

    class ChartGenerator {
    private:
        UserService::QuotaUpdater* quotaUpdater;  // Association to UserService for decrementing quota
    public:
        ChartGenerator();
        ~ChartGenerator();
        std::string generateJson(const std::string& data, ChartType type);
    };

    class ChartRenderer {
    public:
        ChartRenderer();
        ~ChartRenderer();
        void renderToFormat(const std::string& json, ChartFormat format, const std::string& outputPath);
    };

    class ChartMetadata {
    private:
        std::string id;
        std::string userId;
        ChartType type;
        std::time_t creationDate;
        std::string highchartsJson;
    public:
        ChartMetadata();
        ~ChartMetadata();
        std::string getId() const;
        std::string getUserId() const;
        ChartType getType() const;
        std::time_t getCreationDate() const;
        std::string getHighchartsJson() const;
    };

    class ChartRepository {
    public:
        ChartRepository();
        ~ChartRepository();
        void saveMetadata(ChartMetadata* meta);
        std::vector<ChartMetadata*> getUserCharts(const std::string& userId);
        void deleteChart(const std::string& id);
    };

    class ChartStorageManager {
    private:
        ChartRenderer* renderer;
    public:
        ChartStorageManager();
        ~ChartStorageManager();
        void saveChartFiles(const std::string& id, const std::string& json);
        std::string getChartFile(const std::string& id, ChartFormat format);
        void deleteChartFiles(const std::string& id);
    };

    class ChartController {
    private:
        TemplateDownloader* templateDownloader;
        CsvUploader* csvUploader;
        CsvValidator* csvValidator;
        ChartGenerator* chartGenerator;
        ChartStorageManager* storageManager;
        ChartRepository* chartRepo;
    public:
        ChartController();
        ~ChartController();
        void downloadTemplate(ChartType type);
        void generateChart(const std::string& csvContent, ChartType type, const std::string& userId);
        std::vector<ChartMetadata*> getHistory(const std::string& userId);
        std::string downloadChart(const std::string& id, ChartFormat format);
        void deleteChart(const std::string& id);
    };
}

namespace PaymentService {
    class QuotaPackage {
    private:
        int quotas;
        double price;
    public:
        QuotaPackage();
        ~QuotaPackage();
        int getQuotas() const;
        double getPrice() const;
    };

    class Transaction {
    private:
        std::string id;
        std::string userId;
        int quotasAdded;
        double amount;
        std::time_t timestamp;
    public:
        Transaction();
        ~Transaction();
        std::string getId() const;
        std::string getUserId() const;
        int getQuotasAdded() const;
        double getAmount() const;
        std::time_t getTimestamp() const;
    };

    class TransactionRepository {
    public:
        TransactionRepository();
        ~TransactionRepository();
        void saveTransaction(Transaction* tx);
    };

    class GatewayIntegrator {
    public:
        GatewayIntegrator();
        ~GatewayIntegrator();
        bool processPayment(const std::string& userId, double amount);
    };

    class PaymentController {
    private:
        GatewayIntegrator* gateway;
        TransactionRepository* txRepo;
        UserService::QuotaUpdater* quotaUpdater;  // Association to UserService for adding quota
    public:
        PaymentController();
        ~PaymentController();
        std::vector<QuotaPackage*> getPackages();
        void initiatePurchase(const std::string& userId, int packageId);
    };
}

#endif // MYCHARTS_H