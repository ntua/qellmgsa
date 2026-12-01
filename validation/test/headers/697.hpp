#ifndef ARCHITECTURE_H
#define ARCHITECTURE_H

#include <string>
#include <map>
#include <vector>
#include <ctime>

// Forward declarations for cross-namespace dependencies
namespace UserMicroservice {
    class UserProfile;
    class UserQuotaManager;
    class UserRepository;
}

namespace ChartMicroservice {
    class Chart;
    enum class ChartType;
}

namespace StorageMicroservice {
    class ChartSaver;
    class ChartMetadataRepository;
    class ChartRetriever;
    class ChartDeleter;
    enum class Format;
}

namespace AuthMicroservice {
    class GoogleAuthenticator {
    private:
        UserMicroservice::UserRepository* userRepository;
    public:
        bool authenticate(const std::string& token);
        std::map<std::string, std::string> getUserInfo(const std::string& token);
        void updateUserOnLogin(const std::string& token);
    };
}

namespace UserMicroservice {
    class UserProfile {
    private:
        std::string name;
        std::string picture;
        std::string email;
        int remainingQuota;
        std::time_t creationTimestamp;
        std::time_t lastLoginTimestamp;
    public:
        std::string getName() const;
        std::string getPicture() const;
        std::string getEmail() const;
        int getRemainingQuota() const;
        std::time_t getCreationTimestamp() const;
        std::time_t getLastLoginTimestamp() const;
        void setRemainingQuota(int quota);
    };

    class UserQuotaManager {
    public:
        bool hasEnoughQuota(const UserProfile* user, int amount) const;
        void deductQuota(UserProfile* user, int amount);
        void addQuota(UserProfile* user, int amount);
    };

    class UserRepository {
    public:
        void saveUser(UserProfile* user);
        UserProfile* findByEmail(const std::string& email);
        void updateLastLogin(UserProfile* user);
    };
}

namespace PaymentMicroservice {
    class PaymentGateway {
    public:
        bool processPayment(const std::string& userId, double amount);
    };

    class QuotaSeller {
    private:
        PaymentGateway* paymentGateway;
        UserMicroservice::UserQuotaManager* quotaManager;
    public:
        void sellQuotas(const std::string& userId, int quotas, double amount);
    };
}

namespace ChartMicroservice {
    enum class ChartType {
        BasicLine,
        LineWithAnnotations,
        BasicColumn
    };

    class CSVTemplate {
    private:
        ChartType type;
    public:
        std::string getTemplate() const;
    };

    class TemplateProvider {
    public:
        std::string provideTemplate(ChartType type);
    };

    class CSVUploader {
    public:
        std::string uploadCSV(const std::string& userId, ChartType type, const std::string& fileContent);
    };

    class CSVValidator {
    public:
        bool validate(const std::string& csvContent, ChartType type);
    };

    class Chart {
    private:
        std::string id;
        ChartType type;
        std::string data;
    public:
        std::string getId() const;
        ChartType getType() const;
        std::string getData() const;
    };

    class ChartGenerator {
    private:
        UserMicroservice::UserQuotaManager* quotaManager;
        StorageMicroservice::ChartSaver* chartSaver;
    public:
        Chart* generate(const std::string& userId, ChartType type, const std::string& csvContent);
    };
}

namespace StorageMicroservice {
    enum class Format {
        PDF,
        PNG,
        SVG,
        HTML
    };

    class ChartSaver {
    public:
        void save(ChartMicroservice::Chart* chart, const std::vector<Format>& formats);
    };

    class ChartRetriever {
    public:
        std::string retrieve(const std::string& chartId, Format format);
    };

    class ChartDeleter {
    public:
        void deleteChart(const std::string& chartId);
    };

    class ChartMetadataRepository {
    public:
        void storeMetadata(ChartMicroservice::Chart* chart, const std::string& userId);
        std::vector<ChartMicroservice::Chart*> getChartsForUser(const std::string& userId);
    };
}

namespace DashboardMicroservice {
    class ChartHistoryManager {
    private:
        StorageMicroservice::ChartMetadataRepository* metadataRepo;
    public:
        std::vector<ChartMicroservice::Chart*> getHistory(const std::string& userId);
    };

    class PreviewGenerator {
    private:
        StorageMicroservice::ChartRetriever* retriever;
    public:
        std::string generatePreview(const std::string& chartId);
    };

    class ChartDownloadHandler {
    private:
        StorageMicroservice::ChartRetriever* retriever;
    public:
        std::string download(const std::string& chartId, StorageMicroservice::Format format);
    };

    class ChartDeleteHandler {
    private:
        StorageMicroservice::ChartDeleter* deleter;
        StorageMicroservice::ChartMetadataRepository* metadataRepo;
    public:
        void deleteChart(const std::string& chartId);
    };

    class ProfileViewer {
    private:
        UserMicroservice::UserRepository* userRepo;
    public:
        UserMicroservice::UserProfile* getProfile(const std::string& userId);
    };

    class Dashboard {
    private:
        ChartHistoryManager* historyManager;
        PreviewGenerator* previewGen;
        ProfileViewer* profileViewer;
        ChartDownloadHandler* downloadHandler;
        ChartDeleteHandler* deleteHandler;
    public:
        void display(const std::string& userId);
    };
}

#endif // ARCHITECTURE_H