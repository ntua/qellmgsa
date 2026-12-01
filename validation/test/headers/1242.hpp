#include <string>
#include <vector>
#include <unordered_map>
#include <memory>

namespace AuthenticationService {
    class UserAuth {
    public:
        bool authenticate(const std::string& token) const;
    };
}

namespace ChartTemplateService {
    class Template {
    public:
        virtual ~Template() = default;
        virtual void download() const = 0;
    };

    class LineChartTemplate : public Template {
    public:
        void download() const override;
    };

    class ColumnChartTemplate : public Template {
    public:
        void download() const override;
    };

    class AnnotatedLineChartTemplate : public Template {
    public:
        void download() const override;
    };
}

namespace CSVUploadService {
    class CSVValidator {
    public:
        bool validate(const std::string& csvContent) const;
    };

    class CSVParser {
    public:
        std::vector<std::unordered_map<std::string, std::string>> parse(const std::string& csvContent) const;
    };
}

namespace ChartGenerationService {
    class HighchartsGenerator {
    public:
        std::string generateChart(const std::vector<std::unordered_map<std::string, std::string>>& data) const;
    };
}

namespace StorageService {
    class FileSaver {
    public:
        void saveToPDF(const std::string& content, const std::string& fileName) const;
        void saveToPNG(const std::string& content, const std::string& fileName) const;
        void saveToSVG(const std::string& content, const std::string& fileName) const;
        void saveToHTML(const std::string& content, const std::string& fileName) const;
    };
}

namespace DashboardService {
    class ChartHistory {
    public:
        void addChart(const std::string& chartId);
        std::vector<std::string> getCharts() const;
    };
}

namespace QuotaManagementService {
    class UserQuota {
    public:
        bool hasAvailableQuota() const;
        void useQuota();
        void addQuota(int amount);
    };

    class PaymentGateway {
    public:
        bool processPayment(const std::string& userId, int amount) const;
    };
}

namespace UserProfileService {
    class UserProfile {
    public:
        std::string name;
        std::string profilePictureUrl;
        std::string email;
        int remainingQuota;
        time_t accountCreationTimestamp;
        time_t lastLoginTimestamp;
    };
}

namespace APIGateway {
    class APIRouter {
    public:
        void addRoute(const std::string& path, const std::function<void()>& handler);
        void handleRequest(const std::string& request) const;
    private:
        std::unordered_map<std::string, std::function<void()>> routes;
    };
}