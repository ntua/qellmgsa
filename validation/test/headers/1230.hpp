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
        void purchaseQuotas(const std::string& email, int quotaAmount);
        int getQuota(const std::string& email);
    };
}

namespace Presentation {
    class UserInterface {
    public:
        void displayProfile(const Data::UserProfile& profile);
        void displayChartHistory(const std::vector<Data::ChartMetadata>& history);
        void downloadTemplate(const std::string& chartType);
        void uploadCSV();
        void showChartPreview();
        void downloadChart();
    };

    class ChartStore {
    public:
        void saveChart(const Data::ChartMetadata& chart);
        std::vector<Data::ChartMetadata> getChartsForUser(const std::string& email);
        void deleteChart(const std::string& chartId);
    };
}