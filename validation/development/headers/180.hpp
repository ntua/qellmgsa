#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <map>
#include <optional>
#include <chrono>

namespace AuthService {

enum class AuthProvider : std::uint8_t { Google = 0 };

struct AuthGoogleProfileDTO final {
  std::string googleSubjectId;
  std::string name;
  std::string email;
  std::string profilePictureUrl;
};

struct AuthSessionDTO final {
  std::string sessionId;
  std::string userId;
  std::string accessToken;
  std::chrono::system_clock::time_point issuedAt;
  std::chrono::system_clock::time_point expiresAt;
};

class AuthGoogleOAuthClient final {
public:
  AuthGoogleOAuthClient() = default;
  ~AuthGoogleOAuthClient() = default;

  AuthGoogleProfileDTO fetchProfileFromIdToken(const std::string& idToken) const;
  bool verifyIdToken(const std::string& idToken) const;
};

class AuthTokenService final {
public:
  AuthTokenService() = default;
  ~AuthTokenService() = default;

  AuthSessionDTO createSession(const std::string& userId) const;
  bool validateSession(const std::string& sessionId) const;
  void revokeSession(const std::string& sessionId) const;
};

class AuthUserIdentityRepository final {
public:
  AuthUserIdentityRepository() = default;
  ~AuthUserIdentityRepository() = default;

  std::optional<std::string> findUserIdByGoogleSubject(const std::string& googleSubjectId) const;
  std::string upsertIdentity(const AuthGoogleProfileDTO& profile) const;
};

class AuthController final {
public:
  AuthController() = default;
  ~AuthController() = default;

  AuthSessionDTO loginWithGoogleIdToken(const std::string& idToken) const;
  void logout(const std::string& sessionId) const;
  bool validate(const std::string& sessionId) const;
};

} // namespace AuthService

namespace UserService {

struct UserProfileDTO final {
  std::string userId;
  std::string name;
  std::string email;
  std::string profilePictureUrl;
  std::int32_t remainingQuota;
  std::chrono::system_clock::time_point createdAt;
  std::chrono::system_clock::time_point lastLoginAt;
};

class UserProfileEntity final {
public:
  UserProfileEntity() = default;
  ~UserProfileEntity() = default;

  std::string userId;
  std::string name;
  std::string email;
  std::string profilePictureUrl;
  std::int32_t remainingQuota{0};
  std::chrono::system_clock::time_point createdAt{};
  std::chrono::system_clock::time_point lastLoginAt{};
};

class UserProfileRepository final {
public:
  UserProfileRepository() = default;
  ~UserProfileRepository() = default;

  std::optional<UserProfileEntity> findByUserId(const std::string& userId) const;
  void save(const UserProfileEntity& entity) const;
  void updateLastLogin(const std::string& userId, std::chrono::system_clock::time_point ts) const;
};

class UserQuotaPolicy final {
public:
  UserQuotaPolicy() = default;
  ~UserQuotaPolicy() = default;

  bool canConsume(const UserProfileEntity& user, std::int32_t amount) const;
};

class UserQuotaService final {
public:
  UserQuotaService() = default;
  ~UserQuotaService() = default;

  bool hasQuota(const std::string& userId) const;
  void decrementQuota(const std::string& userId, std::int32_t amount) const;
  void incrementQuota(const std::string& userId, std::int32_t amount) const;
  std::int32_t getRemainingQuota(const std::string& userId) const;
};

class UserProfileService final {
public:
  UserProfileService() = default;
  ~UserProfileService() = default;

  UserProfileDTO getProfile(const std::string& userId) const;
  void upsertFromGoogle(const std::string& userId,
                        const std::string& name,
                        const std::string& email,
                        const std::string& profilePictureUrl) const;
};

class UserController final {
public:
  UserController() = default;
  ~UserController() = default;

  UserProfileDTO getMyProfile(const std::string& userId) const;
  std::int32_t getMyRemainingQuota(const std::string& userId) const;
};

} // namespace UserService

namespace ChartService {

enum class ChartType : std::uint8_t {
  BasicLine = 0,
  LineWithAnnotations = 1,
  BasicColumn = 2
};

enum class ExportFormat : std::uint8_t { PDF = 0, PNG = 1, SVG = 2, HTML = 3 };

struct ChartTemplateDTO final {
  ChartType type;
  std::string fileName;
  std::string csvContent;
};

struct ChartPreviewDTO final {
  ChartType type;
  std::string highchartsJson;
};

struct ChartExportArtifactDTO final {
  ExportFormat format;
  std::string artifactId;
  std::string downloadUrl;
};

struct ChartMetadataDTO final {
  std::string chartId;
  std::string userId;
  ChartType type;
  std::chrono::system_clock::time_point createdAt;
  std::string highchartsJson;
  std::vector<ChartExportArtifactDTO> artifacts;
};

struct ChartHistoryItemDTO final {
  std::string chartId;
  ChartType type;
  std::chrono::system_clock::time_point createdAt;
  std::string previewUrl;
};

struct CsvValidationErrorDTO final {
  std::string message;
  std::size_t rowIndex{0};
  std::size_t columnIndex{0};
  std::string columnName;
};

struct CsvValidationResultDTO final {
  bool ok{false};
  std::vector<CsvValidationErrorDTO> errors;
};

class ChartCsvTemplateCatalog final {
public:
  ChartCsvTemplateCatalog() = default;
  ~ChartCsvTemplateCatalog() = default;

  bool isSupported(ChartType type) const;
  ChartTemplateDTO getTemplate(ChartType type) const;
};

class ChartCsvParser final {
public:
  ChartCsvParser() = default;
  ~ChartCsvParser() = default;

  std::vector<std::vector<std::string>> parse(const std::string& csvContent) const;
};

class ChartCsvValidator final {
public:
  ChartCsvValidator() = default;
  ~ChartCsvValidator() = default;

  CsvValidationResultDTO validate(ChartType type, const std::string& csvContent) const;
};

class ChartHighchartsConfigBuilder final {
public:
  ChartHighchartsConfigBuilder() = default;
  ~ChartHighchartsConfigBuilder() = default;

  std::string buildHighchartsJson(ChartType type, const std::string& csvContent) const;
};

class ChartHighchartsRendererGateway final {
public:
  ChartHighchartsRendererGateway() = default;
  ~ChartHighchartsRendererGateway() = default;

  std::string renderToSvg(const std::string& highchartsJson) const;
  std::string renderToPng(const std::string& highchartsJson) const;
  std::string renderToPdf(const std::string& highchartsJson) const;
  std::string renderToHtml(const std::string& highchartsJson) const;
};

class ChartExportService final {
public:
  ChartExportService() = default;
  ~ChartExportService() = default;

  std::vector<ChartExportArtifactDTO> exportAll(const std::string& chartId,
                                                const std::string& highchartsJson) const;
  ChartExportArtifactDTO exportOne(const std::string& chartId,
                                   const std::string& highchartsJson,
                                   ExportFormat format) const;
};

class ChartArtifactStorage final {
public:
  ChartArtifactStorage() = default;
  ~ChartArtifactStorage() = default;

  std::string storeArtifact(const std::string& chartId, ExportFormat format, const std::string& bytes) const;
  std::string getDownloadUrl(const std::string& artifactId) const;
  void deleteArtifactsForChart(const std::string& chartId) const;
};

class ChartMetadataRepository final {
public:
  ChartMetadataRepository() = default;
  ~ChartMetadataRepository() = default;

  std::string create(const ChartMetadataDTO& meta) const;
  std::optional<ChartMetadataDTO> findByChartId(const std::string& chartId) const;
  std::vector<ChartHistoryItemDTO> listByUserId(const std::string& userId) const;
  void deleteByChartId(const std::string& chartId) const;
  void attachArtifacts(const std::string& chartId, const std::vector<ChartExportArtifactDTO>& artifacts) const;
};

class ChartServiceFacade final {
public:
  ChartServiceFacade() = default;
  ~ChartServiceFacade() = default;

  ChartTemplateDTO downloadTemplate(ChartType type) const;
  CsvValidationResultDTO validateCsv(ChartType type, const std::string& csvContent) const;
  ChartPreviewDTO generatePreview(ChartType type, const std::string& csvContent) const;

  ChartMetadataDTO createChartAndExportAll(const std::string& userId,
                                           ChartType type,
                                           const std::string& csvContent) const;

  std::vector<ChartHistoryItemDTO> getHistory(const std::string& userId) const;
  std::optional<ChartMetadataDTO> getChart(const std::string& userId, const std::string& chartId) const;

  ChartExportArtifactDTO getDownload(const std::string& userId,
                                     const std::string& chartId,
                                     ExportFormat format) const;

  void deleteChart(const std::string& userId, const std::string& chartId) const;
};

class ChartController final {
public:
  ChartController() = default;
  ~ChartController() = default;

  ChartTemplateDTO getTemplate(ChartType type) const;
  CsvValidationResultDTO validate(ChartType type, const std::string& csvContent) const;
  ChartPreviewDTO preview(ChartType type, const std::string& csvContent) const;

  ChartMetadataDTO create(const std::string& userId, ChartType type, const std::string& csvContent) const;
  std::vector<ChartHistoryItemDTO> history(const std::string& userId) const;
  ChartExportArtifactDTO download(const std::string& userId, const std::string& chartId, ExportFormat format) const;
  void remove(const std::string& userId, const std::string& chartId) const;
};

} // namespace ChartService

namespace BillingService {

enum class PaymentProvider : std::uint8_t { Stripe = 0, PayPal = 1 };

enum class PaymentStatus : std::uint8_t { Pending = 0, Succeeded = 1, Failed = 2, Canceled = 3 };

struct QuotaPackageDTO final {
  std::string packageId;
  std::int32_t quotaAmount{0};
  std::int64_t priceCents{0};
  std::string currency;
};

struct PaymentIntentDTO final {
  std::string paymentIntentId;
  std::string userId;
  std::string packageId;
  std::int64_t amountCents{0};
  std::string currency;
  PaymentProvider provider{PaymentProvider::Stripe};
  PaymentStatus status{PaymentStatus::Pending};
  std::chrono::system_clock::time_point createdAt;
};

struct BillingTransactionDTO final {
  std::string transactionId;
  std::string userId;
  std::string paymentIntentId;
  std::string packageId;
  std::int32_t quotaGranted{0};
  std::int64_t amountCents{0};
  std::string currency;
  PaymentStatus status{PaymentStatus::Pending};
  std::chrono::system_clock::time_point createdAt;
};

class BillingQuotaCatalog final {
public:
  BillingQuotaCatalog() = default;
  ~BillingQuotaCatalog() = default;

  std::vector<QuotaPackageDTO> listPackages() const;
  std::optional<QuotaPackageDTO> findPackage(const std::string& packageId) const;
};

class BillingPaymentGatewayClient final {
public:
  BillingPaymentGatewayClient() = default;
  ~BillingPaymentGatewayClient() = default;

  PaymentIntentDTO createPaymentIntent(const std::string& userId,
                                       const QuotaPackageDTO& pkg,
                                       PaymentProvider provider) const;

  PaymentStatus verifyPayment(const std::string& paymentIntentId) const;
};

class BillingTransactionRepository final {
public:
  BillingTransactionRepository() = default;
  ~BillingTransactionRepository() = default;

  std::string create(const BillingTransactionDTO& tx) const;
  void updateStatus(const std::string& transactionId, PaymentStatus status) const;
  std::optional<BillingTransactionDTO> findByPaymentIntentId(const std::string& paymentIntentId) const;
};

class BillingReceiptEmailSender final {
public:
  BillingReceiptEmailSender() = default;
  ~BillingReceiptEmailSender() = default;

  void sendReceipt(const std::string& email, const BillingTransactionDTO& tx) const;
};

class BillingQuotaGrantPublisher final {
public:
  BillingQuotaGrantPublisher() = default;
  ~BillingQuotaGrantPublisher() = default;

  void publishQuotaGranted(const std::string& userId, std::int32_t quotaAmount, const std::string& transactionId) const;
};

class BillingServiceFacade final {
public:
  BillingServiceFacade() = default;
  ~BillingServiceFacade() = default;

  std::vector<QuotaPackageDTO> listQuotaPackages() const;
  PaymentIntentDTO startPurchase(const std::string& userId,
                                 const std::string& packageId,
                                 PaymentProvider provider) const;

  BillingTransactionDTO confirmPurchase(const std::string& userId,
                                        const std::string& paymentIntentId) const;
};

class BillingController final {
public:
  BillingController() = default;
  ~BillingController() = default;

  std::vector<QuotaPackageDTO> packages() const;
  PaymentIntentDTO createCheckout(const std::string& userId,
                                  const std::string& packageId,
                                  PaymentProvider provider) const;

  BillingTransactionDTO confirm(const std::string& userId, const std::string& paymentIntentId) const;
};

} // namespace BillingService

namespace ApiGateway {

class ApiGatewayAuthClient;
class ApiGatewayUserClient;
class ApiGatewayChartClient;
class ApiGatewayBillingClient;

struct ApiGatewayRequestContext final {
  std::string sessionId;
  std::string userId;
  bool authenticated{false};
};

class ApiGatewayAuthClient final {
public:
  ApiGatewayAuthClient() = default;
  ~ApiGatewayAuthClient() = default;

  bool validateSession(const std::string& sessionId) const;
  std::string loginWithGoogle(const std::string& idToken) const;
  void logout(const std::string& sessionId) const;
};

class ApiGatewayUserClient final {
public:
  ApiGatewayUserClient() = default;
  ~ApiGatewayUserClient() = default;

  UserService::UserProfileDTO getProfile(const std::string& userId) const;
  std::int32_t getRemainingQuota(const std::string& userId) const;
  void decrementQuota(const std::string& userId, std::int32_t amount) const;
};

class ApiGatewayChartClient final {
public:
  ApiGatewayChartClient() = default;
  ~ApiGatewayChartClient() = default;

  ChartService::ChartTemplateDTO getTemplate(ChartService::ChartType type) const;
  ChartService::CsvValidationResultDTO validate(ChartService::ChartType type, const std::string& csvContent) const;
  ChartService::ChartPreviewDTO preview(ChartService::ChartType type, const std::string& csvContent) const;

  ChartService::ChartMetadataDTO createChart(const std::string& userId,
                                             ChartService::ChartType type,
                                             const std::string& csvContent) const;

  std::vector<ChartService::ChartHistoryItemDTO> history(const std::string& userId) const;

  ChartService::ChartExportArtifactDTO download(const std::string& userId,
                                                const std::string& chartId,
                                                ChartService::ExportFormat format) const;

  void remove(const std::string& userId, const std::string& chartId) const;
};

class ApiGatewayBillingClient final {
public:
  ApiGatewayBillingClient() = default;
  ~ApiGatewayBillingClient() = default;

  std::vector<BillingService::QuotaPackageDTO> packages() const;
  BillingService::PaymentIntentDTO createCheckout(const std::string& userId,
                                                  const std::string& packageId,
                                                  BillingService::PaymentProvider provider) const;
  BillingService::BillingTransactionDTO confirm(const std::string& userId, const std::string& paymentIntentId) const;
};

class ApiGatewayRequestAuthenticator final {
public:
  ApiGatewayRequestAuthenticator() = default;
  ~ApiGatewayRequestAuthenticator() = default;

  ApiGatewayRequestContext authenticate(const std::string& sessionId) const;
};

class ApiGatewayChartOrchestrator final {
public:
  ApiGatewayChartOrchestrator() = default;
  ~ApiGatewayChartOrchestrator() = default;

  ChartService::ChartMetadataDTO createChartWithQuotaEnforcement(const std::string& userId,
                                                                 ChartService::ChartType type,
                                                                 const std::string& csvContent) const;
};

class ApiGatewayRouter final {
public:
  ApiGatewayRouter() = default;
  ~ApiGatewayRouter() = default;

  std::string routeLoginGoogle(const std::string& idToken) const;
  void routeLogout(const std::string& sessionId) const;

  ChartService::ChartTemplateDTO routeTemplate(const std::string& sessionId, ChartService::ChartType type) const;
  ChartService::CsvValidationResultDTO routeValidate(const std::string& sessionId,
                                                     ChartService::ChartType type,
                                                     const std::string& csvContent) const;
  ChartService::ChartPreviewDTO routePreview(const std::string& sessionId,
                                             ChartService::ChartType type,
                                             const std::string& csvContent) const;

  ChartService::ChartMetadataDTO routeCreateChart(const std::string& sessionId,
                                                  ChartService::ChartType type,
                                                  const std::string& csvContent) const;

  std::vector<ChartService::ChartHistoryItemDTO> routeHistory(const std::string& sessionId) const;

  ChartService::ChartExportArtifactDTO routeDownload(const std::string& sessionId,
                                                     const std::string& chartId,
                                                     ChartService::ExportFormat format) const;

  void routeDeleteChart(const std::string& sessionId, const std::string& chartId) const;

  UserService::UserProfileDTO routeMyProfile(const std::string& sessionId) const;

  std::vector<BillingService::QuotaPackageDTO> routeQuotaPackages(const std::string& sessionId) const;
  BillingService::PaymentIntentDTO routeStartPurchase(const std::string& sessionId,
                                                      const std::string& packageId,
                                                      BillingService::PaymentProvider provider) const;
  BillingService::BillingTransactionDTO routeConfirmPurchase(const std::string& sessionId,
                                                             const std::string& paymentIntentId) const;
};

} // namespace ApiGateway