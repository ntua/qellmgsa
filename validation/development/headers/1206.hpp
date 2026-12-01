#include <string>
#include <vector>
#include <memory>
#include <unordered_map>

namespace Data {
    class UserProfile {
    public:
        std::string name;
        std::string profilePictureUrl;
        std::string email;
        int remainingQuota;
        std::string accountCreationTimestamp;
        std::string lastLoginTimestamp;
    };

    class ChartTemplate {
    public:
        std::string type;
        std::string description;
    };

    class CsvFile {
    public:
        std::vector<std::vector<std::string>> data;
        std::unordered_map<int, std::string> headers;
    };
}

namespace Business {
    class UserAuthentication {
    public:
        bool authenticateUser(const std::string& email);
    };

    class ChartGenerator {
    public:
        Data::CsvFile validateAndPrepareData(const Data::CsvFile& csvFile) const;
        void generateChart(const Data::CsvFile& preparedData, const std::string& chartType) const;
    };

    class QuotaManager {
    public:
        bool chargeQuota(int userId);
        int getRemainingQuota(int userId) const;
    };

    class ChartSaver {
    public:
        void saveChartAsPdf(const std::string& chartId, const std::string& content) const;
        void saveChartAsPng(const std::string& chartId, const std::string& content) const;
        void saveChartAsSvg(const std::string& chartId, const std::string& content) const;
        void saveChartAsHtml(const std::string& chartId, const std::string& content) const;
    };

    class ChartRepository {
    public:
        void storeChart(const std::string& chartId, const std::string& content);
        std::string getChart(const std::string& chartId) const;
        std::vector<std::string> getAllCharts() const;
    };
}

namespace Presentation {
    class Dashboard {
    public:
        void displayUserCharts(int userId) const;
    };

    class ProfileManager {
    public:
        Data::UserProfile getUserProfile(int userId) const;
        void updateLastLoginTimestamp(int userId);
    };
}