#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <map>
#include <optional>
#include <chrono>

namespace AuthService {
class AuthGoogleOAuthClient;
class AuthTokenService;
class AuthSession;
class AuthUserIdentity;
class AuthController;
} // namespace AuthService

namespace UserService {
class UserProfile;
class UserQuotaAccount;
class UserProfileController;
class UserQuotaPolicy;
class UserRepository;
class UserQuotaRepository;
} // namespace UserService

namespace TemplateService {
class TemplateChartType;
class TemplateCsvTemplate;
class TemplateTemplateGenerator;
class TemplateController;
} // namespace TemplateService

namespace ChartService {
class ChartChartType;
class ChartCsvUpload;
class ChartCsvValidator;
class ChartValidationError;
class ChartHighchartsSpec;
class ChartHighchartsRenderer;
class ChartExportFormat;
class ChartExportArtifact;
class ChartExportService;
class ChartMetadata;
class ChartPreview;
class ChartController;
class ChartRepository;
class ChartStorage;
} // namespace ChartService

namespace BillingService {
class BillingQuotaPackage;
class BillingPaymentRequest;
class BillingPaymentResult;
class BillingPaymentGatewayClient;
class BillingTransactionRecord;
class BillingReceiptEmail;
class BillingEmailService;
class BillingController;
class BillingTransactionRepository;
} // namespace BillingService

namespace DashboardService {
class DashboardChartSummary;
class DashboardChartHistory;
class DashboardProfileView;
class DashboardController;
} // namespace DashboardService

// ========================= AuthService =========================
namespace AuthService {

class AuthUserIdentity final {
public:
  std::string googleSubjectId;
  std::string name;
  std::string email;
  std::string profilePictureUrl;
};

class AuthSession final {
public:
  std::string sessionId;
  std::string accessToken;
  std::string refreshToken;
  std::chrono::system_clock::time_point issuedAt{};
  std::chrono::system_clock::time_point expiresAt{};
  AuthUserIdentity identity;
};

class AuthGoogleOAuthClient final {
public:
  std::string getAuthorizationUrl(const std::string& redirectUri, const std::string& state) const;
  AuthUserIdentity exchangeCodeForIdentity(const std::string& authorizationCode, const std::string& redirectUri) const;
};

class AuthTokenService final {
public:
  std::string mintAccessToken(const AuthUserIdentity& identity) const;
  bool validateAccessToken(const std::string& accessToken) const;
  AuthUserIdentity parseIdentity(const std::string& accessToken) const;
};

class AuthController final {
public:
  AuthSession loginWithGoogleAuthorizationCode(const std::string& authorizationCode, const std::string& redirectUri);
  bool validateSession(const std::string& accessToken) const;
  AuthUserIdentity getIdentityFromToken(const std::string& accessToken) const;

private:
  AuthGoogleOAuthClient* oauthClient{nullptr};
  AuthTokenService* tokenService{nullptr};
};

} // namespace AuthService

// ========================= UserService =========================
namespace UserService {

class UserProfile final {
public:
  std::string userId; // internal id (may map to googleSubjectId)
  std::string name;
  std::string email;
  std::string profilePictureUrl;
  std::chrono::system_clock::time_point createdAt{};
  std::chrono::system_clock::time_point lastLoginAt{};
};

class UserQuotaAccount final {
public:
  std::string userId;
  std::int64_t remainingQuota{0};
  std::int64_t lifetimePurchasedQuota{0};
  std::chrono::system_clock::time_point updatedAt{};
};

class UserQuotaPolicy final {
public:
  bool hasQuota(const UserQuotaAccount& account) const;
  void decrement(UserQuotaAccount& account, std::int64_t amount) const;
  void increment(UserQuotaAccount& account, std::int64_t amount) const;
};

class UserRepository final {
public:
  std::optional<UserProfile> findByUserId(const std::string& userId) const;
  std::optional<UserProfile> findByEmail(const std::string& email) const;
  UserProfile upsertFromGoogleIdentity(const std::string& userId,
                                      const std::string& name,
                                      const std::string& email,
                                      const std::string& profilePictureUrl,
                                      const std::chrono::system_clock::time_point& lastLoginAt);
};

class UserQuotaRepository final {
public:
  std::optional<UserQuotaAccount> findByUserId(const std::string& userId) const;
  UserQuotaAccount ensureAccountExists(const std::string& userId);
  void save(const UserQuotaAccount& account);
};

class UserProfileController final {
public:
  UserProfile getMyProfile(const std::string& userId) const;
  UserQuotaAccount getMyQuota(const std::string& userId) const;
  void updateLastLogin(const std::string& userId, const std::chrono::system_clock::time_point& ts);

private:
  UserRepository* userRepo{nullptr};
  UserQuotaRepository* quotaRepo{nullptr};
};

} // namespace UserService

// ========================= TemplateService =========================
namespace TemplateService {

class TemplateChartType final {
public:
  enum class Value : std::uint8_t {
    BasicLine = 0,
    LineWithAnnotations = 1,
    BasicColumn = 2
  };

  Value value{Value::BasicLine};
};

class TemplateCsvTemplate final {
public:
  TemplateChartType chartType;
  std::vector<std::string> headers;
  std::vector<std::vector<std::string>> sampleRows;
  std::map<std::string, std::string> guidelines; // e.g., formatting parameters
  std::string toCsvText() const;
};

class TemplateTemplateGenerator final {
public:
  TemplateCsvTemplate generateTemplate(const TemplateChartType& type) const;
};

class TemplateController final {
public:
  TemplateCsvTemplate downloadTemplate(const TemplateChartType& type) const;

private:
  TemplateTemplateGenerator* generator{nullptr};
};

} // namespace TemplateService

// ========================= ChartService =========================
namespace ChartService {

class ChartChartType final {
public:
  enum class Value : std::uint8_t {
    BasicLine = 0,
    LineWithAnnotations = 1,
    BasicColumn = 2
  };

  Value value{Value::BasicLine};
};

class ChartExportFormat final {
public:
  enum class Value : std::uint8_t { PDF = 0, PNG = 1, SVG = 2, HTML = 3 };
  Value value{Value::PNG};
};

class ChartCsvUpload final {
public:
  std::string originalFileName;
  std::string csvText;
  ChartChartType selectedChartType;
  std::chrono::system_clock::time_point uploadedAt{};
};

class ChartValidationError final {
public:
  std::string field;
  std::string message;
  std::size_t rowIndex{0};
  std::size_t columnIndex{0};
};

class ChartCsvValidator final {
public:
  std::vector<ChartValidationError> validate(const ChartCsvUpload& upload) const;

private:
  bool validateHeaders(const ChartCsvUpload& upload, std::vector<ChartValidationError>& errors) const;
  bool validateDataTypes(const ChartCsvUpload& upload, std::vector<ChartValidationError>& errors) const;
  bool validateMandatoryFields(const ChartCsvUpload& upload, std::vector<ChartValidationError>& errors) const;
};

class ChartHighchartsSpec final {
public:
  std::string json; // Highcharts JSON chart object
};

class ChartPreview final {
public:
  ChartHighchartsSpec spec;
  std::string previewHtml; // rendered preview snippet
};

class ChartHighchartsRenderer final {
public:
  ChartPreview renderPreview(const ChartCsvUpload& upload) const;
  ChartHighchartsSpec buildSpec(const ChartCsvUpload& upload) const;
};

class ChartExportArtifact final {
public:
  ChartExportFormat format;
  std::string storageKey;     // path/key in object storage
  std::string contentType;    // e.g., application/pdf
  std::uint64_t sizeBytes{0};
  std::chrono::system_clock::time_point createdAt{};
};

class ChartStorage final {
public:
  std::string putObject(const std::string& key, const std::string& bytes, const std::string& contentType);
  std::string getSignedDownloadUrl(const std::string& key, std::chrono::seconds ttl) const;
  void deleteObject(const std::string& key);
};

class ChartExportService final {
public:
  std::vector<ChartExportArtifact> exportAllFormats(const ChartHighchartsSpec& spec,
                                                   const std::string& chartId,
                                                   const std::string& userId);

  ChartExportArtifact exportOne(const ChartHighchartsSpec& spec,
                               const std::string& chartId,
                               const std::string& userId,
                               const ChartExportFormat& format);

private:
  ChartStorage* storage{nullptr};
};

class ChartMetadata final {
public:
  std::string chartId;
  std::string userId;
  ChartChartType chartType;
  std::chrono::system_clock::time_point createdAt{};
  ChartHighchartsSpec highchartsSpec;
  std::vector<ChartExportArtifact> artifacts;
};

class ChartRepository final {
public:
  void save(const ChartMetadata& metadata);
  std::optional<ChartMetadata> findByChartId(const std::string& chartId) const;
  std::vector<ChartMetadata> listByUserId(const std::string& userId) const;
  void deleteByChartId(const std::string& chartId);
};

class ChartController final {
public:
  // Validate + preview (no quota decrement here; quota checked by caller or via integration)
  std::vector<ChartValidationError> validateCsv(const ChartCsvUpload& upload) const;
  ChartPreview generatePreview(const ChartCsvUpload& upload) const;

  // Confirm preview -> persist + export artifacts
  ChartMetadata confirmAndCreateChart(const std::string& userId, const ChartCsvUpload& upload);

  // History / download / delete
  std::vector<ChartMetadata> listMyCharts(const std::string& userId) const;
  std::string getDownloadUrl(const std::string& userId,
                             const std::string& chartId,
                             const ChartExportFormat& format,
                             std::chrono::seconds ttl) const;
  void deleteChart(const std::string& userId, const std::string& chartId);

private:
  ChartCsvValidator* validator{nullptr};
  ChartHighchartsRenderer* renderer{nullptr};
  ChartExportService* exporter{nullptr};
  ChartRepository* repo{nullptr};
};

} // namespace ChartService

// ========================= BillingService =========================
namespace BillingService {

class BillingQuotaPackage final {
public:
  std::string packageId;
  std::string displayName;
  std::int64_t quotaAmount{0};
  std::int64_t priceCents{0};
  std::string currency; // e.g., "USD"
};

class BillingPaymentRequest final {
public:
  std::string userId;
  std::string packageId;
  std::int64_t amountCents{0};
  std::string currency;
  std::string returnUrl;
  std::string cancelUrl;
};

class BillingPaymentResult final {
public:
  bool success{false};
  std::string gatewayTransactionId;
  std::string failureReason;
  std::chrono::system_clock::time_point processedAt{};
};

class BillingPaymentGatewayClient final {
public:
  std::string createCheckoutSession(const BillingPaymentRequest& request) const;
  BillingPaymentResult verifyAndCapture(const std::string& gatewaySessionId) const;
};

class BillingTransactionRecord final {
public:
  std::string transactionId;
  std::string userId;
  std::string packageId;
  std::int64_t quotaAmount{0};
  std::int64_t amountCents{0};
  std::string currency;
  std::string gatewayTransactionId;
  bool success{false};
  std::chrono::system_clock::time_point createdAt{};
};

class BillingTransactionRepository final {
public:
  void save(const BillingTransactionRecord& record);
  std::vector<BillingTransactionRecord> listByUserId(const std::string& userId) const;
};

class BillingReceiptEmail final {
public:
  std::string toEmail;
  std::string subject;
  std::string bodyText;
};

class BillingEmailService final {
public:
  void sendReceipt(const BillingReceiptEmail& email) const;
};

class BillingController final {
public:
  std::vector<BillingQuotaPackage> listQuotaPackages() const;
  std::string startPurchase(const BillingPaymentRequest& request);
  BillingTransactionRecord finalizePurchase(const std::string& userId,
                                           const std::string& gatewaySessionId);

private:
  BillingPaymentGatewayClient* gateway{nullptr};
  BillingTransactionRepository* txRepo{nullptr};
  BillingEmailService* emailService{nullptr};
};

} // namespace BillingService

// ========================= DashboardService =========================
namespace DashboardService {

// Cross-namespace forward declarations for dependencies used as pointers/references only.
} // namespace DashboardService

namespace DashboardService {

class DashboardChartSummary final {
public:
  std::string chartId;
  std::string chartType;
  std::chrono::system_clock::time_point createdAt{};
  std::string previewUrl; // thumbnail/preview link
};

class DashboardChartHistory final {
public:
  std::string userId;
  std::vector<DashboardChartSummary> charts;
};

class DashboardProfileView final {
public:
  std::string name;
  std::string email;
  std::string profilePictureUrl;
  std::int64_t remainingQuota{0};
  std::chrono::system_clock::time_point createdAt{};
  std::chrono::system_clock::time_point lastLoginAt{};
};

class DashboardController final {
public:
  DashboardProfileView getMyProfileView(const std::string& accessToken) const;
  DashboardChartHistory getMyChartHistory(const std::string& accessToken) const;

  // Convenience endpoints for UI actions
  std::string downloadChart(const std::string& accessToken,
                            const std::string& chartId,
                            const std::string& format) const;
  void deleteChart(const std::string& accessToken, const std::string& chartId) const;

private:
  // Auth
  AuthService::AuthController* authController{nullptr};

  // User
  UserService::UserProfileController* userProfileController{nullptr};

  // Chart
  ChartService::ChartController* chartController{nullptr};
};

} // namespace DashboardService