#include <string>
#include <vector>
#include <memory>
#include <unordered_map>

namespace AuthService {
    class UserProfile {
    public:
        std::string name;
        std::string email;
        std::string profilePicture;
        int remainingQuota;
        std::string accountCreationTimestamp;
        std::string lastLoginTimestamp;
    };
}

namespace ChartService {
    class ChartTemplate {
    public:
        std::string type;
        std::vector<std::string> headers;
        std::vector<std::vector<std::string>> sampleData;
    };

    class GeneratedChart {
    public:
        std::string chartId;
        std::string type;
        std::string creationDate;
        std::string highchartsJson;
    };
}

namespace QuotaService {
    class QuotaPackage {
    public:
        int id;
        int amount;
        double price;
    };
}

namespace UserInterface {
    class Dashboard {
    public:
        std::vector<ChartService::GeneratedChart> charts;
    };

    class ProfileDashboard {
    public:
        AuthService::UserProfile userProfile;
    };

    class ChartGenerator {
    public:
        void uploadCSV(const std::string& filePath);
        bool validateCSV();
        void generateChart();
        void saveChart(const std::string& format);
    };

    class QuotaStore {
    public:
        void purchaseQuota(int packageId);
        std::vector<QuotaService::QuotaPackage> getPackages();
    };
}

namespace ApiGateway {
    class ApiRouter {
    public:
        void addRoute(const std::string& path, const std::string& method, std::function<void()> handler);
        void handleRequest(const std::string& requestPath, const std::string& requestMethod);
    };
}

namespace PaymentService {
    class PaymentGateway {
    public:
        bool processPayment(double amount);
    };
}

namespace GoogleAuth {
    class GoogleOAuth {
    public:
        AuthService::UserProfile authenticate(const std::string& token);
    };
}

namespace HighchartsRenderer {
    class ChartRenderer {
    public:
        std::string renderChart(const std::string& jsonData);
    };
}