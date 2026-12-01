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
    class AuthenticationService {
    public:
        bool authenticateUser(const std::string& googleToken);
    };

    class ChartGeneratorService {
    public:
        Data::ChartMetadata generateChart(const std::string& csvData, const std::string& chartType);
    };

    class QuotaManager {
    public:
        bool purchaseQuotas(int numberOfQuotas);
        int getRemainingQuota();
    };
}

namespace Presentation {
    class UserInterface {
    public:
        void displayDashboard(const Data::UserProfile& profile, const std::vector<Data::ChartMetadata>& charts);
        void displayProfileInfo(const Data::UserProfile& profile);
        void displayChartPreview(const Data::ChartMetadata& chart);
        bool uploadCSV();
    };
}