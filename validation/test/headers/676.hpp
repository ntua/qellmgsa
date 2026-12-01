#ifndef MYCHARTS_ARCHITECTURE_H
#define MYCHARTS_ARCHITECTURE_H

#include <string>
#include <vector>
#include <map>
#include <ctime>

// Forward declarations for cross-namespace dependencies
namespace Data {
    class UserEntity;
    class ChartEntity;
    class TransactionEntity;
    class UserRepository;
    class ChartRepository;
    class TransactionRepository;
}

namespace Business {
    class AuthenticationService;
    class TemplateService;
    class ChartValidationService;
    class ChartGenerationService;
    class QuotaService;
    class ProfileService;
    class HistoryService;
    class PaymentGatewayInterface;
    class GoogleAuthInterface;
}

namespace Presentation {
    class AuthController;
    class TemplateController;
    class ChartController;
    class HistoryController;
    class QuotaController;
    class ProfileController;
}

namespace Data {

class UserEntity {
private:
    std::string name;
    std::string profile_picture_url;
    std::string email;
    int remaining_quota;
    std::time_t creation_timestamp;
    std::time_t last_login_timestamp;
public:
    UserEntity();
    std::string getName() const;
    void setName(const std::string& n);
    std::string getProfilePictureUrl() const;
    void setProfilePictureUrl(const std::string& url);
    std::string getEmail() const;
    void setEmail(const std::string& e);
    int getRemainingQuota() const;
    void setRemainingQuota(int q);
    std::time_t getCreationTimestamp() const;
    void setCreationTimestamp(std::time_t t);
    std::time_t getLastLoginTimestamp() const;
    void setLastLoginTimestamp(std::time_t t);
};

class ChartEntity {
private:
    std::string id;
    std::string type;
    std::time_t creation_date;
    std::string highcharts_json;
    std::map<std::string, std::string> format_paths; // e.g., "PDF" -> path
public:
    ChartEntity();
    std::string getId() const;
    void setId(const std::string& i);
    std::string getType() const;
    void setType(const std::string& t);
    std::time_t getCreationDate() const;
    void setCreationDate(std::time_t d);
    std::string getHighchartsJson() const;
    void setHighchartsJson(const std::string& json);
    std::map<std::string, std::string> getFormatPaths() const;
    void setFormatPaths(const std::map<std::string, std::string>& paths);
};

class TransactionEntity {
private:
    std::string id;
    std::string user_email;
    int quotas_purchased;
    std::time_t transaction_date;
    std::string payment_status;
public:
    TransactionEntity();
    std::string getId() const;
    void setId(const std::string& i);
    std::string getUserEmail() const;
    void setUserEmail(const std::string& e);
    int getQuotasPurchased() const;
    void setQuotasPurchased(int q);
    std::time_t getTransactionDate() const;
    void setTransactionDate(std::time_t d);
    std::string getPaymentStatus() const;
    void setPaymentStatus(const std::string& s);
};

class UserRepository {
public:
    UserRepository();
    void saveUser(const UserEntity& user);
    UserEntity getUserByEmail(const std::string& email);
    void updateQuota(const std::string& email, int new_quota);
    void updateLastLogin(const std::string& email, std::time_t timestamp);
};

class ChartRepository {
public:
    ChartRepository();
    void saveChart(const ChartEntity& chart, const std::string& user_email);
    std::vector<ChartEntity> getChartsForUser(const std::string& user_email);
    ChartEntity getChartById(const std::string& chart_id);
    void deleteChart(const std::string& chart_id);
};

class TransactionRepository {
public:
    TransactionRepository();
    void saveTransaction(const TransactionEntity& transaction);
    std::vector<TransactionEntity> getTransactionsForUser(const std::string& user_email);
};

} // namespace Data

namespace Business {

class GoogleAuthInterface {
public:
    virtual ~GoogleAuthInterface() = default;
    virtual bool authenticate(const std::string& token) = 0;
    virtual std::map<std::string, std::string> getUserInfo(const std::string& token) = 0;
};

class PaymentGatewayInterface {
public:
    virtual ~PaymentGatewayInterface() = default;
    virtual bool processPayment(const std::string& user_email, int amount, int quotas) = 0;
    virtual std::string getPaymentStatus(const std::string& transaction_id) = 0;
};

class AuthenticationService {
private:
    Data::UserRepository* user_repository;
    GoogleAuthInterface* google_auth;
public:
    AuthenticationService(Data::UserRepository* repo, GoogleAuthInterface* auth);
    bool authenticateUser(const std::string& token);
    void updateUserLogin(const std::string& email, std::time_t timestamp);
};

class TemplateService {
public:
    TemplateService();
    std::string generateTemplateCsv(const std::string& chart_type);
};

class ChartValidationService {
public:
    ChartValidationService();
    bool validateCsv(const std::string& csv_content, const std::string& chart_type, std::vector<std::string>& errors);
};

class ChartGenerationService {
private:
    Data::ChartRepository* chart_repository;
    ChartValidationService* validation_service;
public:
    ChartGenerationService(Data::ChartRepository* repo, ChartValidationService* validator);
    Data::ChartEntity generateAndSaveChart(const std::string& csv_content, const std::string& chart_type, const std::string& user_email);
};

class QuotaService {
private:
    Data::UserRepository* user_repository;
    Data::TransactionRepository* transaction_repository;
    PaymentGatewayInterface* payment_gateway;
public:
    QuotaService(Data::UserRepository* user_repo, Data::TransactionRepository* trans_repo, PaymentGatewayInterface* gateway);
    bool checkQuotaAvailable(const std::string& user_email);
    void decrementQuota(const std::string& user_email);
    bool purchaseQuotas(const std::string& user_email, int num_quotas);
};

class ProfileService {
private:
    Data::UserRepository* user_repository;
public:
    ProfileService(Data::UserRepository* repo);
    Data::UserEntity getUserProfile(const std::string& user_email);
};

class HistoryService {
private:
    Data::ChartRepository* chart_repository;
public:
    HistoryService(Data::ChartRepository* repo);
    std::vector<Data::ChartEntity> getChartHistory(const std::string& user_email);
    std::string downloadChart(const std::string& chart_id, const std::string& format);
    void deleteUserChart(const std::string& chart_id, const std::string& user_email);
};

} // namespace Business

namespace Presentation {

class AuthController {
private:
    Business::AuthenticationService* auth_service;
public:
    AuthController(Business::AuthenticationService* service);
    void handleGoogleLogin(const std::string& token);
};

class TemplateController {
private:
    Business::TemplateService* template_service;
public:
    TemplateController(Business::TemplateService* service);
    void handleDownloadTemplate(const std::string& chart_type);
};

class ChartController {
private:
    Business::ChartGenerationService* generation_service;
    Business::QuotaService* quota_service;
public:
    ChartController(Business::ChartGenerationService* gen_service, Business::QuotaService* q_service);
    void handleUploadAndGenerate(const std::string& csv_content, const std::string& chart_type, const std::string& user_email);
};

class HistoryController {
private:
    Business::HistoryService* history_service;
public:
    HistoryController(Business::HistoryService* service);
    void handleViewHistory(const std::string& user_email);
    void handleDownloadChart(const std::string& chart_id, const std::string& format);
    void handleDeleteChart(const std::string& chart_id, const std::string& user_email);
};

class QuotaController {
private:
    Business::QuotaService* quota_service;
public:
    QuotaController(Business::QuotaService* service);
    void handlePurchaseQuotas(const std::string& user_email, int num_quotas);
};

class ProfileController {
private:
    Business::ProfileService* profile_service;
public:
    ProfileController(Business::ProfileService* service);
    void handleViewProfile(const std::string& user_email);
};

} // namespace Presentation

#endif // MYCHARTS_ARCHITECTURE_H