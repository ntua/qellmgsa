#ifndef MYCHARTS_H
#define MYCHARTS_H

#include <string>
#include <vector>
#include <ctime>

namespace Data {

class UserProfileEntity {
private:
    std::string email;
    std::string name;
    std::string picture;
    int remaining_quota;
    std::time_t creation_timestamp;
    std::time_t last_login_timestamp;
public:
    UserProfileEntity();
    std::string getEmail() const;
    void setEmail(const std::string& val);
    std::string getName() const;
    void setName(const std::string& val);
    std::string getPicture() const;
    void setPicture(const std::string& val);
    int getRemainingQuota() const;
    void setRemainingQuota(int val);
    std::time_t getCreationTimestamp() const;
    void setCreationTimestamp(std::time_t val);
    std::time_t getLastLoginTimestamp() const;
    void setLastLoginTimestamp(std::time_t val);
};

class ChartMetadataEntity {
private:
    std::string id;
    std::string type;
    std::time_t creation_date;
    std::string highcharts_json;
    std::string user_email;
public:
    ChartMetadataEntity();
    std::string getId() const;
    void setId(const std::string& val);
    std::string getType() const;
    void setType(const std::string& val);
    std::time_t getCreationDate() const;
    void setCreationDate(std::time_t val);
    std::string getHighchartsJson() const;
    void setHighchartsJson(const std::string& val);
    std::string getUserEmail() const;
    void setUserEmail(const std::string& val);
};

class QuotaTransactionEntity {
private:
    std::string id;
    std::string user_email;
    int amount;
    std::time_t transaction_date;
    bool payment_success;
public:
    QuotaTransactionEntity();
    std::string getId() const;
    void setId(const std::string& val);
    std::string getUserEmail() const;
    void setUserEmail(const std::string& val);
    int getAmount() const;
    void setAmount(int val);
    std::time_t getTransactionDate() const;
    void setTransactionDate(std::time_t val);
    bool getPaymentSuccess() const;
    void setPaymentSuccess(bool val);
};

class UserProfileRepository {
public:
    UserProfileRepository();
    UserProfileEntity* getUserByEmail(const std::string& email);
    void saveUser(UserProfileEntity* user);
    void updateUser(UserProfileEntity* user);
};

class ChartMetadataRepository {
public:
    ChartMetadataRepository();
    ChartMetadataEntity* getChartById(const std::string& id);
    std::vector<ChartMetadataEntity*> getChartsByUserEmail(const std::string& email);
    void saveChart(ChartMetadataEntity* chart);
    void deleteChart(const std::string& id);
};

class QuotaTransactionRepository {
public:
    QuotaTransactionRepository();
    void saveTransaction(QuotaTransactionEntity* transaction);
    std::vector<QuotaTransactionEntity*> getTransactionsByUserEmail(const std::string& email);
};

class ChartFileStorage {
public:
    ChartFileStorage();
    void saveChartFile(const std::string& chart_id, const std::string& format, const std::string& data);
    std::string getChartFile(const std::string& chart_id, const std::string& format);
    void deleteChartFiles(const std::string& chart_id);
};

} // namespace Data

namespace Business {

enum ChartType {
    BASIC_LINE,
    LINE_WITH_ANNOTATIONS,
    BASIC_COLUMN
};

enum FormatType {
    PDF,
    PNG,
    SVG,
    HTML
};

class AuthenticationBusiness {
private:
    Data::UserProfileRepository* userRepo;
public:
    AuthenticationBusiness(Data::UserProfileRepository* repo);
    Data::UserProfileEntity* authenticateWithGoogle(const std::string& token);
    void updateLastLogin(const std::string& email);
};

class TemplateBusiness {
public:
    TemplateBusiness();
    std::string generateTemplate(ChartType type);
};

class CsvValidationBusiness {
public:
    CsvValidationBusiness();
    bool validateCsv(const std::string& csv_data, ChartType type, std::string& error_message);
};

class ChartGenerationBusiness {
private:
    Data::ChartMetadataRepository* chartRepo;
    Data::ChartFileStorage* fileStorage;
    CsvValidationBusiness* validator;
    QuotaManagementBusiness* quotaManager;
public:
    ChartGenerationBusiness(Data::ChartMetadataRepository* crepo, Data::ChartFileStorage* storage, CsvValidationBusiness* val, QuotaManagementBusiness* qm);
    Data::ChartMetadataEntity* generateAndSaveChart(const std::string& user_email, const std::string& csv_data, ChartType type);
    void exportChartToFormats(const std::string& chart_id, const std::string& highcharts_json);
};

class QuotaManagementBusiness {
private:
    Data::UserProfileRepository* userRepo;
    Data::QuotaTransactionRepository* transRepo;
    PaymentProcessingBusiness* paymentProcessor;
    EmailService* emailService;
public:
    QuotaManagementBusiness(Data::UserProfileRepository* urepo, Data::QuotaTransactionRepository* trepo, PaymentProcessingBusiness* pp, EmailService* es);
    void purchaseQuota(const std::string& user_email, int amount);
    void decrementQuota(const std::string& user_email);
    int getRemainingQuota(const std::string& user_email);
};

class PaymentProcessingBusiness {
public:
    PaymentProcessingBusiness();
    bool processPayment(const std::string& user_email, int amount, const std::string& payment_details);
};

class ProfileBusiness {
private:
    Data::UserProfileRepository* userRepo;
public:
    ProfileBusiness(Data::UserProfileRepository* repo);
    Data::UserProfileEntity* getProfile(const std::string& user_email);
};

class ChartHistoryBusiness {
private:
    Data::ChartMetadataRepository* chartRepo;
    Data::ChartFileStorage* fileStorage;
public:
    ChartHistoryBusiness(Data::ChartMetadataRepository* crepo, Data::ChartFileStorage* storage);
    std::vector<Data::ChartMetadataEntity*> getUserCharts(const std::string& user_email);
    std::string downloadChart(const std::string& chart_id, FormatType format);
    void deleteChart(const std::string& chart_id);
};

class EmailService {
public:
    EmailService();
    void sendConfirmationEmail(const std::string& email, const std::string& receipt);
};

} // namespace Business

namespace Presentation {

class AuthPresenter {
private:
    Business::AuthenticationBusiness* authBusiness;
public:
    AuthPresenter(Business::AuthenticationBusiness* ab);
    void handleGoogleLogin(const std::string& token);
};

class TemplatePresenter {
private:
    Business::TemplateBusiness* templateBusiness;
public:
    TemplatePresenter(Business::TemplateBusiness* tb);
    void handleDownloadTemplate(Business::ChartType type);
};

class ChartUploadPresenter {
private:
    Business::ChartGenerationBusiness* chartGenBusiness;
public:
    ChartUploadPresenter(Business::ChartGenerationBusiness* cgb);
    void handleUploadAndGenerate(const std::string& user_email, const std::string& csv_file, Business::ChartType type);
};

class HistoryPresenter {
private:
    Business::ChartHistoryBusiness* historyBusiness;
public:
    HistoryPresenter(Business::ChartHistoryBusiness* hb);
    void handleViewHistory(const std::string& user_email);
    void handleDownloadChart(const std::string& chart_id, Business::FormatType format);
    void handleDeleteChart(const std::string& chart_id);
};

class QuotaPurchasePresenter {
private:
    Business::QuotaManagementBusiness* quotaBusiness;
public:
    QuotaPurchasePresenter(Business::QuotaManagementBusiness* qb);
    void handlePurchaseQuota(const std::string& user_email, int amount, const std::string& payment_details);
};

class ProfilePresenter {
private:
    Business::ProfileBusiness* profileBusiness;
public:
    ProfilePresenter(Business::ProfileBusiness* pb);
    void handleViewProfile(const std::string& user_email);
};

} // namespace Presentation

#endif // MYCHARTS_H