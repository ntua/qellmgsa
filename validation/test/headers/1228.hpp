#include <string>
#include <vector>
#include <memory>
#include <map>

namespace Data {
    class UserProfile {
    public:
        std::string name;
        std::string email;
        int remainingQuota;
        std::string accountCreationTimestamp;
        std::string lastLoginTimestamp;
    };

    class ChartMetadata {
    public:
        int chartId;
        std::string type;
        std::string creationDate;
        std::string highchartsJson;
    };
}

namespace Business {
    class UserService {
    public:
        Data::UserProfile getUserProfile(const std::string& email) const;
        void updateQuota(const std::string& email, int newQuota);
    };

    class ChartGenerator {
    public:
        Data::ChartMetadata generateChart(const std::string& csvData, const std::string& chartType) const;
    };

    class QuotaService {
    public:
        bool purchaseQuotas(const std::string& email, int quotaAmount);
    };
}

namespace Presentation {
    class UserInterface {
    public:
        void displayProfile(const Data::UserProfile& profile) const;
        void displayChartPreview(const Data::ChartMetadata& chartMeta) const;
        void downloadChart(const Data::ChartMetadata& chartMeta, const std::string& format) const;
        void showQuotaPurchaseOptions() const;
    };

    class ChartUploader {
    public:
        bool uploadCSV(const std::string& csvData, const std::string& chartType);
    };
}