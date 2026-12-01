#include <string>
#include <vector>
#include <map>
#include <ctime>

using namespace std;

namespace UserMS {

class UserMS_User {
private:
    string name;
    string profilePicture;
    string email;
    int remainingQuota;
    time_t creationTimestamp;
    time_t lastLoginTimestamp;
public:
    const string& getName() const;
    const string& getProfilePicture() const;
    const string& getEmail() const;
    int getRemainingQuota() const;
    time_t getCreationTimestamp() const;
    time_t getLastLoginTimestamp() const;
    void setRemainingQuota(int quota);
    void setLastLoginTimestamp(time_t timestamp);
};

class UserMS_Repository {
public:
    void save(UserMS_User* user);
    UserMS_User* findByEmail(const string& email);
    void update(UserMS_User* user);
};

class UserMS_Service {
private:
    UserMS_Repository* repository;
public:
    UserMS_User* getUser(const string& email);
    void updateLastLogin(const string& email);
    int getQuota(const string& email);
    void adjustQuota(const string& email, int delta);
    void createUser(const string& name, const string& picture, const string& email);
};

class UserMS_Controller {
private:
    UserMS_Service* service;
public:
    void handleGetProfile(const string& email);
    void handleUpdateProfile(const string& email);
};

}

namespace ChartStorageMS {

class ChartStorageMS_StoredChart {
private:
    string id;
    string type;
    string preview;
    map<string, string> filePaths; // keys: pdf, png, svg, html
    time_t creationTime;
    UserMS::UserMS_User* owner;
public:
    const string& getId() const;
    const string& getType() const;
    const string& getPreview() const;
    const map<string, string>& getFilePaths() const;
    time_t getCreationTime() const;
    UserMS::UserMS_User* getOwner() const;
    void setPreview(const string& prev);
};

class ChartStorageMS_Repository {
public:
    void save(ChartStorageMS_StoredChart* chart);
    vector<ChartStorageMS_StoredChart*> findByUser(const string& userEmail);
    void remove(const string& chartId);
    string getFilePath(const string& chartId, const string& format);
};

class ChartStorageMS_Service {
private:
    ChartStorageMS_Repository* repository;
public:
    void storeChart(ChartStorageMS_StoredChart* chart);
    vector<ChartStorageMS_StoredChart*> getUserCharts(const string& userEmail);
    void deleteChart(const string& chartId);
    string downloadChart(const string& chartId, const string& format);
};

class ChartStorageMS_Controller {
private:
    ChartStorageMS_Service* service;
public:
    void handleDownloadRequest(const string& chartId, const string& format);
    void handleDeleteRequest(const string& chartId);
};

}

namespace PaymentMS {

class PaymentMS_Payment {
private:
    string id;
    double amount;
    int quotas;
    time_t timestamp;
    UserMS::UserMS_User* user;
public:
    const string& getId() const;
    double getAmount() const;
    int getQuotas() const;
    time_t getTimestamp() const;
    UserMS::UserMS_User* getUser() const;
};

class PaymentMS_Repository {
public:
    void save(PaymentMS_Payment* payment);
    vector<PaymentMS_Payment*> findByUser(const string& userEmail);
};

class PaymentMS_Gateway {
public:
    bool processPayment(const string& userEmail, double amount, const string& paymentDetails);
};

class PaymentMS_Service {
private:
    PaymentMS_Repository* repository;
    PaymentMS_Gateway* gateway;
    UserMS::UserMS_Service* userService;
public:
    void purchaseQuotas(const string& userEmail, int numQuotas, const string& paymentDetails);
};

class PaymentMS_Controller {
private:
    PaymentMS_Service* service;
public:
    void handlePurchaseRequest(const string& userEmail, int numQuotas, const string& paymentDetails);
};

}

namespace AuthMS {

class AuthMS_Service {
private:
    UserMS::UserMS_Service* userService;
public:
    UserMS::UserMS_User* authenticateWithGoogle(const string& code);
    void logout(const string& token);
};

class AuthMS_Controller {
private:
    AuthMS_Service* service;
public:
    void handleAuthenticationRequest(const string& code);
};

}

namespace ChartGenMS {

class ChartGenMS_Template {
private:
    string type;
    string csvStructure;
public:
    const string& getType() const;
    const string& getCsvStructure() const;
};

class ChartGenMS_Chart {
private:
    string type;
    string csvData;
    UserMS::UserMS_User* owner;
public:
    const string& getType() const;
    const string& getCsvData() const;
    UserMS::UserMS_User* getOwner() const;
};

class ChartGenMS_CSVValidator {
public:
    bool validate(const string& csvContent, const string& templateType);
    string getValidationErrors(const string& csvContent, const string& templateType);
};

class ChartGenMS_HighchartsGenerator {
public:
    ChartStorageMS::ChartStorageMS_StoredChart* generateChart(const string& csvData, const string& type);
};

class ChartGenMS_Service {
private:
    ChartGenMS_CSVValidator* validator;
    ChartGenMS_HighchartsGenerator* generator;
    UserMS::UserMS_Service* userService;
    ChartStorageMS::ChartStorageMS_Service* storageService;
public:
    string getTemplate(const string& type);
    bool uploadAndValidate(const string& csvData, const string& type);
    void generateAndSaveChart(const string& userEmail, const string& csvData, const string& type);
};

class ChartGenMS_Controller {
private:
    ChartGenMS_Service* service;
public:
    void handleTemplateDownload(const string& type);
    void handleCsvUpload(const string& userEmail, const string& csvData, const string& type);
};

}

namespace DashboardMS {

class DashboardMS_Service {
private:
    UserMS::UserMS_Service* userService;
    ChartStorageMS::ChartStorageMS_Service* storageService;
public:
    vector<ChartStorageMS::ChartStorageMS_StoredChart*> getChartHistory(const string& userEmail);
    UserMS::UserMS_User* getUserProfile(const string& userEmail);
    int getRemainingQuota(const string& userEmail);
    void deleteChart(const string& chartId);
};

class DashboardMS_Controller {
private:
    DashboardMS_Service* service;
public:
    void handleDashboardRequest(const string& userEmail);
    void handleChartDelete(const string& chartId);
};

}