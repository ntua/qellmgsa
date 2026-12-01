#ifndef CHART_GENERATION_SYSTEM_H
#define CHART_GENERATION_SYSTEM_H

#include <string>
#include <vector>
#include <ctime>

namespace Data {

class UserEntity {
private:
    std::string name;
    std::string profilePicture;
    std::string email;
    int remainingQuota;
    std::time_t creationTimestamp;
    std::time_t lastLoginTimestamp;
public:
    std::string getName() const;
    void setName(const std::string& n);
    std::string getProfilePicture() const;
    void setProfilePicture(const std::string& p);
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
    std::string userEmail;
    std::string type;
    std::string creationDate;
    std::string pdfPath;
    std::string pngPath;
    std::string svgPath;
    std::string htmlPath;
    std::string previewPath;
public:
    std::string getId() const;
    void setId(const std::string& i);
    std::string getUserEmail() const;
    void setUserEmail(const std::string& e);
    std::string getType() const;
    void setType(const std::string& t);
    std::string getCreationDate() const;
    void setCreationDate(const std::string& d);
    std::string getPdfPath() const;
    void setPdfPath(const std::string& p);
    std::string getPngPath() const;
    void setPngPath(const std::string& p);
    std::string getSvgPath() const;
    void setSvgPath(const std::string& p);
    std::string getHtmlPath() const;
    void setHtmlPath(const std::string& p);
    std::string getPreviewPath() const;
    void setPreviewPath(const std::string& p);
};

class UserRepository {
public:
    void saveUser(const UserEntity& user);
    UserEntity getUserByEmail(const std::string& email);
    void updateUser(const UserEntity& user);
};

class ChartRepository {
public:
    void saveChart(const ChartEntity& chart);
    std::vector<ChartEntity> getChartsByUser(const std::string& email);
    void deleteChart(const std::string& id);
};

class FileStorage {
public:
    void saveFile(const std::string& path, const std::vector<char>& data);
    std::vector<char> getFile(const std::string& path);
    void deleteFile(const std::string& path);
};

} // namespace Data

namespace Business {

class AuthenticationService {
private:
    Data::UserRepository* userRepo;
public:
    bool authenticateWithGoogle(const std::string& token);
    void updateLastLogin(const std::string& email);
};

class CsvValidationService {
public:
    bool validateCsv(const std::string& csvContent, const std::string& chartType);
};

class HighchartsRenderer {
public:
    std::vector<char> renderToPdf(const std::string& chartConfig);
    std::vector<char> renderToPng(const std::string& chartConfig);
    std::vector<char> renderToSvg(const std::string& chartConfig);
    std::vector<char> renderToHtml(const std::string& chartConfig);
    std::vector<char> renderPreview(const std::string& chartConfig);
};

class ChartGenerationService {
private:
    Data::FileStorage* fileStorage;
    Data::ChartRepository* chartRepo;
    HighchartsRenderer* renderer;
public:
    Data::ChartEntity generateChart(const std::string& userEmail, const std::string& chartType, const std::string& csvContent);
};

class QuotaManagementService {
private:
    Data::UserRepository* userRepo;
public:
    bool hasQuota(const std::string& email);
    void chargeQuota(const std::string& email);
    void addQuota(const std::string& email, int amount);
};

class PaymentGatewayService {
public:
    bool processPayment(const std::string& userEmail, int quotaAmount, const std::string& paymentDetails);
};

class UserProfileService {
private:
    Data::UserRepository* userRepo;
public:
    Data::UserEntity getProfile(const std::string& email);
    void updateProfile(const Data::UserEntity& user);
};

class ChartHistoryService {
private:
    Data::ChartRepository* chartRepo;
    Data::FileStorage* fileStorage;
public:
    std::vector<Data::ChartEntity> getChartHistory(const std::string& email);
    void deleteChart(const std::string& chartId);
};

} // namespace Business

namespace Presentation {

class AuthController {
private:
    Business::AuthenticationService* authService;
    Business::UserProfileService* profileService;
public:
    void handleGoogleLogin(const std::string& token);
};

class TemplateDownloadController {
public:
    void downloadTemplate(const std::string& chartType);
};

class CsvUploadController {
private:
    Business::CsvValidationService* validator;
    Business::ChartGenerationService* generator;
    Business::QuotaManagementService* quotaService;
public:
    void uploadCsv(const std::string& userEmail, const std::string& chartType, const std::string& fileContent);
};

class DashboardController {
private:
    Business::ChartHistoryService* historyService;
public:
    void displayDashboard(const std::string& userEmail);
};

class ChartDownloadController {
private:
    Business::ChartHistoryService* historyService;
    Data::FileStorage* fileStorage;
public:
    void downloadChart(const std::string& chartId, const std::string& format);
};

class ChartDeleteController {
private:
    Business::ChartHistoryService* historyService;
public:
    void deleteChart(const std::string& chartId);
};

class ProfileController {
private:
    Business::UserProfileService* profileService;
public:
    void displayProfile(const std::string& userEmail);
};

class QuotaPurchaseController {
private:
    Business::PaymentGatewayService* paymentService;
    Business::QuotaManagementService* quotaService;
public:
    void purchaseQuota(const std::string& userEmail, int amount, const std::string& paymentDetails);
};

} // namespace Presentation

#endif // CHART_GENERATION_SYSTEM_H