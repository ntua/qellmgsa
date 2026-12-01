#include <string>
#include <vector>
#include <memory>

namespace Data {
    class UserProfile {
    public:
        std::string name;
        std::string email;
        int remainingQuota;
        std::string accountCreationTimestamp;
        std::string lastLoginTimestamp;
        std::string profilePictureUrl;
    };

    class ChartMetadata {
    public:
        std::string chartId;
        std::string type;
        std::string creationDate;
        std::string highchartsJson;
    };
}

namespace Business {
    class UserService {
    public:
        Data::UserProfile getUserProfile(const std::string& email);
        void updateQuota(const std::string& email, int newQuota);
    };

    class ChartGenerator {
    public:
        Data::ChartMetadata generateChart(const std::vector<std::string>& data);
    };

    class QuotaService {
    public:
        bool purchaseQuotas(const std::string& email, int quotaAmount);
    };
}

namespace Presentation {
    class UserInterface {
    public:
        void displayProfile(const Data::UserProfile& profile);
        void displayChartPreview(const Data::ChartMetadata& chart);
        void promptForUpload();
        void showQuotaPurchaseOptions();
    };

    class ChartDownloader {
    public:
        void downloadChart(const Data::ChartMetadata& chart, const std::string& format);
    }
}