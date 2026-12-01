#include <string>
#include <vector>
#include <unordered_map>
#include <memory>

namespace AuthenticationService {
    class GoogleAuthHandler {
    public:
        bool authenticateUser(const std::string& token) const;
    };
}

namespace ChartTemplates {
    class TemplateRepository {
    public:
        virtual std::vector<std::string> getSupportedTemplates() const = 0;
        virtual ~TemplateRepository() = default;
    };

    class BasicLineChartTemplate : public TemplateRepository {
    public:
        std::vector<std::string> getSupportedTemplates() const override {
            return {"Basic Line"};
        }
    };

    class LineWithAnnotationsChartTemplate : public TemplateRepository {
    public:
        std::vector<std::string> getSupportedTemplates() const override {
            return {"Line with Annotations"};
        }
    };

    class BasicColumnChartTemplate : public TemplateRepository {
    public:
        std::vector<std::string> getSupportedTemplates() const override {
            return {"Basic Column"};
        }
    };
}

namespace UserManagement {
    class UserProfile {
    private:
        std::string name;
        std::string profilePictureUrl;
        std::string email;
        int remainingQuota;
        std::string accountCreationTimestamp;
        std::string lastLoginTimestamp;
    public:
        UserProfile(const std::string& name, const std::string& pictureUrl, const std::string& email);
        void updateLastLogin();
        // Getters and setters for the attributes
    };
}

namespace DataUpload {
    class CSVValidator {
    public:
        virtual bool validateCSV(const std::string& csvContent) const = 0;
        virtual ~CSVValidator() = default;
    };

    class ChartDataProcessor {
    public:
        virtual void processData(const std::string& data) = 0;
        virtual ~ChartDataProcessor() = default;
    };
}

namespace ChartGeneration {
    class HighchartsWrapper {
    public:
        virtual void generateChart(const std::string& data, const std::string& format) = 0;
        virtual ~HighchartsWrapper() = default;
    };
}

namespace StorageService {
    class FileSaver {
    public:
        virtual void saveFile(const std::string& content, const std::string& format) = 0;
        virtual ~FileSaver() = default;
    };
}

namespace DashboardUI {
    class ChartHistoryDisplay {
    public:
        virtual void displayChartPreviews() = 0;
        virtual ~ChartHistoryDisplay() = default;
    };
}

namespace QuotaManagement {
    class QuotaManager {
    public:
        virtual bool deductQuota(int amount) = 0;
        virtual int getRemainingQuota() const = 0;
        virtual ~QuotaManager() = default;
    };
}

namespace PaymentGateway {
    class PaymentProcessor {
    public:
        virtual void processPayment(double amount) = 0;
        virtual ~PaymentProcessor() = default;
    };
}

namespace ServiceLayer {
    using namespace AuthenticationService;
    using namespace ChartTemplates;
    using namespace UserManagement;
    using namespace DataUpload;
    using namespace ChartGeneration;
    using namespace StorageService;
    using namespace DashboardUI;
    using namespace QuotaManagement;
    using namespace PaymentGateway;

    class ServiceCoordinator {
    private:
        std::unique_ptr<GoogleAuthHandler> authHandler;
        std::unique_ptr<TemplateRepository> templateRepo;
        std::unique_ptr<UserProfile> userProfile;
        std::unique_ptr<CSVValidator> csvValidator;
        std::unique_ptr<ChartDataProcessor> dataProcessor;
        std::unique_ptr<HighchartsWrapper> chartGenerator;
        std::unique_ptr<FileSaver> fileSaver;
        std::unique_ptr<ChartHistoryDisplay> historyDisplay;
        std::unique_ptr<QuotaManager> quotaManager;
        std::unique_ptr<PaymentProcessor> paymentProcessor;
    public:
        ServiceCoordinator();
        void authenticateUser(const std::string& token);
        // Other methods to interact with services
    };
}