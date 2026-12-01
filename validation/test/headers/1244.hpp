#include <string>
#include <vector>
#include <memory>
#include <map>

namespace AuthenticationService {
    class GoogleAuthHandler {
    public:
        bool authenticateUser(const std::string& token) const;
    };
}

namespace ChartService {
    enum class ChartType { BasicLine, LineWithAnnotations, BasicColumn };

    class CSVValidator {
    public:
        bool validateCSV(const std::string& csvContent, ChartType type) const;
    };

    class HighchartsGenerator {
    public:
        void generateChart(const std::string& data) const;
    };

    class ChartSaver {
    public:
        void saveChart(const std::string& chartData, const std::string& format) const;
    };
}

namespace DashboardService {
    class UserDashboard {
    public:
        void displayHistory() const;
        void addChartPreview(const std::string& previewData) const;
    };
}

namespace PaymentService {
    class PaymentGateway {
    public:
        bool processPayment(double amount) const;
    };
}

namespace ProfileService {
    class UserProfile {
    public:
        void updateLastLogin() const;
        std::string getName() const;
        std::string getEmail() const;
        std::string getProfilePicture() const;
        int getRemainingQuota() const;
        time_t getAccountCreationTime() const;
    };
}

namespace QuotaService {
    class QuotaManager {
    public:
        void chargeQuota(const std::string& userId) const;
        int getUserQuota(const std::string& userId) const;
    }
}

namespace DownloadService {
    class ChartDownloader {
    public:
        void downloadChart(const std::string& chartId, const std::string& format) const;
    };
}

namespace UserInterface {
    class GUIManager {
    public:
        void displayDashboard() const;
        void showProfileInfo() const;
        bool uploadCSV() const;
        void generateChart() const;
        void saveChart() const;
        void selectChartType() const;
        void purchaseQuota() const;
        void deleteChart() const;
    };
}