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
        int numberOfQuotas;
        double price;
    };
}

namespace UserInterface {
    class Dashboard {
    public:
        std::vector<ChartService::GeneratedChart> chartHistory;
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
        void purchaseQuotas(int numberOfQuotas);
        int getRemainingQuota() const;
    };
}

namespace PaymentGateway {
    class PaymentProcessor {
    public:
        bool processPayment(double amount);
    };
}

namespace ApiGateway {
    class ApiRouter {
    public:
        void addRoute(const std::string& path, const std::function<void()>& handler);
        void handleRequest(const std::string& requestPath);
    };
}

namespace ServiceLayer {
    class AuthManager {
    public:
        bool authenticateUser();
    };

    class ChartRenderer {
    public:
        void renderChartPreview();
    };

    class QuotaManager {
    public:
        void updateQuota(int numberOfQuotas);
    };
}