#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <optional>
#include <chrono>

namespace AuthService {
  class AuthUserIdentity;
  class AuthGoogleOAuthClient;
  class AuthToken;
  class AuthSession;
  class AuthSessionRepository;
  class AuthUserRepository;
  class AuthServiceApi;
}

namespace UserService {
  class UserProfile;
  class UserQuotaAccount;
  class UserProfileRepository;
  class UserQuotaRepository;
  class UserServiceApi;
}

namespace TemplateService {
  class TemplateChartType;
  class TemplateCsvTemplate;
  class TemplateTemplateRepository;
  class TemplateGenerator;
  class TemplateServiceApi;
}

namespace ChartService {
  class ChartChartType;
  class ChartMetadata;
  class ChartHighchartsConfig;
  class ChartCsvUpload;
  class ChartValidationError;
  class ChartCsvValidator;
  class ChartHighchartsRenderer;
  class ChartPreview;
  class ChartRepository;
  class ChartHistoryQuery;
  class ChartServiceApi;
}

namespace ExportService {
  class ExportFormat;
  class ExportArtifact;
  class ExportJob;
  class ExportHighchartsExportClient;
  class ExportStorageClient;
  class ExportRepository;
  class ExportServiceApi;
}

namespace BillingService {
  class BillingQuotaPackage;
  class BillingPaymentIntent;
  class BillingTransactionRecord;
  class BillingPaymentGatewayClient;
  class BillingReceiptEmail;
  class BillingEmailClient;
  class BillingTransactionRepository;
  class BillingServiceApi;
}

namespace GatewayService {
  class GatewayApiRequest;
  class GatewayApiResponse;
  class GatewayAuthMiddleware;
  class GatewayRateLimiter;
  class GatewayRouter;
  class GatewayServiceApi;
}

// ========================= AuthService =========================
namespace AuthService {

  class AuthUserIdentity final {
  public:
    std::string googleSubjectId;
    std::string name;
    std::string email;
    std::string profilePictureUrl;

    AuthUserIdentity() = default;
    AuthUserIdentity(const std::string& subjectId,
                     const std::string& displayName,
                     const std::string& emailAddress,
                     const std::string& pictureUrl);
  };

  class AuthToken final {
  public:
    std::string accessToken;
    std::string refreshToken;
    std::chrono::system_clock::time_point expiresAt;

    AuthToken() = default;
    bool isExpired(std::chrono::system_clock::time_point now) const;
  };

  class AuthSession final {
  public:
    std::string sessionId;
    std::string userId;
    AuthToken token;
    std::chrono::system_clock::time_point createdAt;
    std::chrono::system_clock::time_point lastSeenAt;

    AuthSession() = default;
    void touch(std::chrono::system_clock::time_point now);
  };

  class AuthGoogleOAuthClient final {
  public:
    AuthGoogleOAuthClient() = default;
    ~AuthGoogleOAuthClient() = default;

    AuthUserIdentity exchangeAuthCodeForIdentity(const std::string& authCode,
                                                const std::string& redirectUri) const;

    AuthToken exchangeAuthCodeForToken(const std::string& authCode,
                                       const std::string& redirectUri) const;

    AuthUserIdentity fetchUserInfo(const AuthToken& token) const;
  };

  class AuthSessionRepository final {
  public:
    AuthSessionRepository() = default;
    ~AuthSessionRepository() = default;

    void save(const AuthSession& session);
    std::optional<AuthSession> findBySessionId(const std::string& sessionId) const;
    void deleteBySessionId(const std::string& sessionId);
  };

  class AuthUserRepository final {
  public:
    AuthUserRepository() = default;
    ~AuthUserRepository() = default;

    std::optional<std::string> findUserIdByGoogleSubjectId(const std::string& googleSubjectId) const;
    std::string createUserIfMissing(const AuthUserIdentity& identity,
                                    std::chrono::system_clock::time_point createdAt);
    void updateLastLogin(const std::string& userId, std::chrono::system_clock::time_point lastLoginAt);
  };

  class AuthServiceApi final {
  public:
    AuthServiceApi(AuthGoogleOAuthClient* oauthClient,
                   AuthSessionRepository* sessionRepo,
                   AuthUserRepository* userRepo);

    std::string loginWithGoogleAuthCode(const std::string& authCode,
                                        const std::string& redirectUri,
                                        std::chrono::system_clock::time_point now);

    void logout(const std::string& sessionId);

    std::optional<AuthSession> validateSession(const std::string& sessionId,
                                              std::chrono::system_clock::time_point now);

  private:
    AuthGoogleOAuthClient* oauthClient_;
    AuthSessionRepository* sessionRepo_;
    AuthUserRepository* userRepo_;
  };

} // namespace AuthService

// ========================= UserService =========================
namespace UserService {

  class UserProfile final {
  public:
    std::string userId;
    std::string name;
    std::string email;
    std::string profilePictureUrl;
    std::chrono::system_clock::time_point accountCreatedAt;
    std::chrono::system_clock::time_point lastLoginAt;

    UserProfile() = default;
  };

  class UserQuotaAccount final {
  public:
    std::string userId;
    std::int32_t remainingQuota;
    std::int32_t totalPurchasedQuota;

    UserQuotaAccount() = default;
    bool hasQuota() const;
    void decrementOne();
    void addQuota(std::int32_t amount);
  };

  class UserProfileRepository final {
  public:
    UserProfileRepository() = default;
    ~UserProfileRepository() = default;

    std::optional<UserProfile> findByUserId(const std::string& userId) const;
    void upsertFromAuth(const std::string& userId,
                        const std::string& name,
                        const std::string& email,
                        const std::string& profilePictureUrl,
                        std::chrono::system_clock::time_point accountCreatedAt,
                        std::chrono::system_clock::time_point lastLoginAt);
    void updateLastLogin(const std::string& userId, std::chrono::system_clock::time_point lastLoginAt);
  };

  class UserQuotaRepository final {
  public:
    UserQuotaRepository() = default;
    ~UserQuotaRepository() = default;

    std::optional<UserQuotaAccount> findByUserId(const std::string& userId) const;
    UserQuotaAccount getOrCreate(const std::string& userId);
    void save(const UserQuotaAccount& account);
  };

  class UserServiceApi final {
  public:
    UserServiceApi(UserProfileRepository* profileRepo,
                   UserQuotaRepository* quotaRepo);

    UserProfile getProfile(const std::string& userId) const;
    UserQuotaAccount getQuota(const std::string& userId) const;

    void ensureUserFromAuth(const std::string& userId,
                            const std::string& name,
                            const std::string& email,
                            const std::string& profilePictureUrl,
                            std::chrono::system_clock::time_point accountCreatedAt,
                            std::chrono::system_clock::time_point lastLoginAt);

    bool hasQuota(const std::string& userId) const;
    void decrementQuotaForChartCreation(const std::string& userId);
    void addPurchasedQuota(const std::string& userId, std::int32_t amount);

  private:
    UserProfileRepository* profileRepo_;
    UserQuotaRepository* quotaRepo_;
  };

} // namespace UserService

// ========================= TemplateService =========================
namespace TemplateService {

  class TemplateChartType final {
  public:
    enum class Kind : std::uint8_t {
      BasicLine = 0,
      LineWithAnnotations = 1,
      BasicColumn = 2
    };

    Kind kind;

    TemplateChartType() = default;
    explicit TemplateChartType(Kind k);
    std::string toString() const;
  };

  class TemplateCsvTemplate final {
  public:
    TemplateChartType chartType;
    std::vector<std::string> columnHeaders;
    std::vector<std::vector<std::string>> sampleRows;
    std::map<std::string, std::string> formattingParameters;
    std::string guidelines;

    TemplateCsvTemplate() = default;
    std::string toCsvText() const;
  };

  class TemplateTemplateRepository final {
  public:
    TemplateTemplateRepository() = default;
    ~TemplateTemplateRepository() = default;

    std::vector<TemplateChartType> listSupportedChartTypes() const;
    std::optional<TemplateCsvTemplate> findTemplateByType(const TemplateChartType& type) const;
  };

  class TemplateGenerator final {
  public:
    TemplateGenerator(TemplateTemplateRepository* repo);

    TemplateCsvTemplate generateTemplate(const TemplateChartType& type) const;

  private:
    TemplateTemplateRepository* repo_;
  };

  class TemplateServiceApi final {
  public:
    TemplateServiceApi(TemplateGenerator* generator,
                       TemplateTemplateRepository* repo);

    std::vector<TemplateChartType> getSupportedChartTypes() const;
    TemplateCsvTemplate downloadTemplate(const TemplateChartType& type) const;

  private:
    TemplateGenerator* generator_;
    TemplateTemplateRepository* repo_;
  };

} // namespace TemplateService

// ========================= ChartService =========================
namespace ChartService {

  class ChartChartType final {
  public:
    enum class Kind : std::uint8_t {
      BasicLine = 0,
      LineWithAnnotations = 1,
      BasicColumn = 2
    };

    Kind kind;

    ChartChartType() = default;
    explicit ChartChartType(Kind k);
    std::string toString() const;
  };

  class ChartHighchartsConfig final {
  public:
    std::string json; // Highcharts chart object JSON

    ChartHighchartsConfig() = default;
    explicit ChartHighchartsConfig(const std::string& jsonText);
  };

  class ChartMetadata final {
  public:
    std::string chartId;
    std::string userId;
    ChartChartType chartType;
    std::chrono::system_clock::time_point createdAt;
    ChartHighchartsConfig highchartsConfig;

    ChartMetadata() = default;
  };

  class ChartCsvUpload final {
  public:
    std::string originalFileName;
    std::string csvText;
    ChartChartType selectedChartType;

    ChartCsvUpload() = default;
  };

  class ChartValidationError final {
  public:
    std::string message;
    std::string columnName;
    std::int32_t rowIndex;

    ChartValidationError() = default;
    ChartValidationError(const std::string& msg,
                         const std::string& col,
                         std::int32_t row);
  };

  class ChartCsvValidator final {
  public:
    ChartCsvValidator() = default;
    ~ChartCsvValidator() = default;

    std::vector<ChartValidationError> validate(const ChartCsvUpload& upload,
                                              const std::vector<std::string>& expectedHeaders) const;
  };

  class ChartPreview final {
  public:
    ChartHighchartsConfig config;
    std::string previewHtmlSnippet;

    ChartPreview() = default;
  };

  class ChartHighchartsRenderer final {
  public:
    ChartHighchartsRenderer() = default;
    ~ChartHighchartsRenderer() = default;

    ChartHighchartsConfig buildHighchartsConfigFromCsv(const ChartCsvUpload& upload) const;
    ChartPreview renderPreview(const ChartHighchartsConfig& config) const;
  };

  class ChartRepository final {
  public:
    ChartRepository() = default;
    ~ChartRepository() = default;

    void saveMetadata(const ChartMetadata& metadata);
    std::optional<ChartMetadata> findByChartId(const std::string& chartId) const;
    std::vector<ChartMetadata> listByUserId(const std::string& userId) const;
    void deleteByChartId(const std::string& chartId);
  };

  class ChartHistoryQuery final {
  public:
    std::string userId;
    std::optional<std::chrono::system_clock::time_point> from;
    std::optional<std::chrono::system_clock::time_point> to;

    ChartHistoryQuery() = default;
  };

  // Forward declarations for cross-namespace dependencies
  namespace _deps {
    class UserServiceApi;
    class TemplateServiceApi;
    class ExportServiceApi;
  }

  class ChartServiceApi final {
  public:
    ChartServiceApi(ChartCsvValidator* validator,
                    ChartHighchartsRenderer* renderer,
                    ChartRepository* repo,
                    _deps::UserServiceApi* userService,
                    _deps::TemplateServiceApi* templateService,
                    _deps::ExportServiceApi* exportService);

    ChartPreview uploadCsvAndBuildPreview(const std::string& userId,
                                         const ChartCsvUpload& upload) const;

    ChartMetadata confirmAndCreateChart(const std::string& userId,
                                        const ChartHighchartsConfig& config,
                                        const ChartChartType& chartType,
                                        std::chrono::system_clock::time_point now);

    std::vector<ChartMetadata> getChartHistory(const ChartHistoryQuery& query) const;

    ChartMetadata getChart(const std::string& userId, const std::string& chartId) const;

    void deleteChart(const std::string& userId, const std::string& chartId);

  private:
    ChartCsvValidator* validator_;
    ChartHighchartsRenderer* renderer_;
    ChartRepository* repo_;
    _deps::UserServiceApi* userService_;
    _deps::TemplateServiceApi* templateService_;
    _deps::ExportServiceApi* exportService_;
  };

} // namespace ChartService

// Provide concrete forward declarations for ChartService dependencies
namespace ChartService::_deps {
  class UserServiceApi;
  class TemplateServiceApi;
  class ExportServiceApi;
}

// ========================= ExportService =========================
namespace ExportService {

  class ExportFormat final {
  public:
    enum class Kind : std::uint8_t { PDF = 0, PNG = 1, SVG = 2, HTML = 3 };
    Kind kind;

    ExportFormat() = default;
    explicit ExportFormat(Kind k);
    std::string toFileExtension() const;
    std::string toMimeType() const;
  };

  class ExportArtifact final {
  public:
    std::string artifactId;
    std::string chartId;
    std::string userId;
    ExportFormat format;
    std::string storageUrl;
    std::chrono::system_clock::time_point createdAt;

    ExportArtifact() = default;
  };

  class ExportJob final {
  public:
    std::string jobId;
    std::string chartId;
    std::string userId;
    std::vector<ExportFormat> formats;
    std::chrono::system_clock::time_point requestedAt;

    ExportJob() = default;
  };

  class ExportHighchartsExportClient final {
  public:
    ExportHighchartsExportClient() = default;
    ~ExportHighchartsExportClient() = default;

    std::vector<std::uint8_t> exportToPdf(const std::string& highchartsJson) const;
    std::vector<std::uint8_t> exportToPng(const std::string& highchartsJson) const;
    std::vector<std::uint8_t> exportToSvg(const std::string& highchartsJson) const;
    std::string exportToHtml(const std::string& highchartsJson) const;
  };

  class ExportStorageClient final {
  public:
    ExportStorageClient() = default;
    ~ExportStorageClient() = default;

    std::string putObject(const std::string& key,
                          const std::vector<std::uint8_t>& bytes,
                          const std::string& contentType);

    std::string putTextObject(const std::string& key,
                              const std::string& text,
                              const std::string& contentType);

    void deleteObjectByUrl(const std::string& url);
  };

  class ExportRepository final {
  public:
    ExportRepository() = default;
    ~ExportRepository() = default;

    void saveArtifact(const ExportArtifact& artifact);
    std::vector<ExportArtifact> listArtifactsForChart(const std::string& chartId) const;
    std::optional<ExportArtifact> findArtifact(const std::string& chartId, const ExportFormat& format) const;
    void deleteArtifactsForChart(const std::string& chartId);
  };

  class ExportServiceApi final {
  public:
    ExportServiceApi(ExportHighchartsExportClient* exporter,
                     ExportStorageClient* storage,
                     ExportRepository* repo);

    std::vector<ExportArtifact> exportAllFormats(const std::string& userId,
                                                 const std::string& chartId,
                                                 const std::string& highchartsJson,
                                                 std::chrono::system_clock::time_point now);

    ExportArtifact exportSingleFormat(const std::string& userId,
                                      const std::string& chartId,
                                      const std::string& highchartsJson,
                                      const ExportFormat& format,
                                      std::chrono::system_clock::time_point now);

    std::optional<ExportArtifact> getArtifact(const std::string& chartId, const ExportFormat& format) const;

    void deleteAllArtifactsForChart(const std::string& chartId);

  private:
    ExportHighchartsExportClient* exporter_;
    ExportStorageClient* storage_;
    ExportRepository* repo_;
  };

} // namespace ExportService

// ========================= BillingService =========================
namespace BillingService {

  class BillingQuotaPackage final {
  public:
    std::string packageId;
    std::int32_t quotaAmount;
    std::int64_t priceCents;
    std::string currency;

    BillingQuotaPackage() = default;
  };

  class BillingPaymentIntent final {
  public:
    std::string intentId;
    std::string userId;
    std::string packageId;
    std::int64_t amountCents;
    std::string currency;
    std::string status; // created/succeeded/failed
    std::chrono::system_clock::time_point createdAt;

    BillingPaymentIntent() = default;
  };

  class BillingTransactionRecord final {
  public:
    std::string transactionId;
    std::string userId;
    std::string packageId;
    std::int32_t quotaGranted;
    std::int64_t amountCents;
    std::string currency;
    std::string paymentProvider;
    std::string providerReference;
    std::string status; // succeeded/failed/canceled
    std::chrono::system_clock::time_point createdAt;

    BillingTransactionRecord() = default;
  };

  class BillingPaymentGatewayClient final {
  public:
    BillingPaymentGatewayClient() = default;
    ~BillingPaymentGatewayClient() = default;

    BillingPaymentIntent createPaymentIntent(const std::string& userId,
                                            const BillingQuotaPackage& package,
                                            const std::string& returnUrl) const;

    bool confirmPaymentSucceeded(const std::string& intentId) const;
    std::string getProviderName() const;
    std::string getProviderReference(const std::string& intentId) const;
  };

  class BillingReceiptEmail final {
  public:
    std::string toEmail;
    std::string subject;
    std::string bodyText;

    BillingReceiptEmail() = default;
  };

  class BillingEmailClient final {
  public:
    BillingEmailClient() = default;
    ~BillingEmailClient() = default;

    void sendReceipt(const BillingReceiptEmail& email) const;
  };

  class BillingTransactionRepository final {
  public:
    BillingTransactionRepository() = default;
    ~BillingTransactionRepository() = default;

    void save(const BillingTransactionRecord& record);
    std::vector<BillingTransactionRecord> listByUserId(const std::string& userId) const;
  };

  // Forward declarations for cross-namespace dependencies
  namespace _deps {
    class UserServiceApi;
  }

  class BillingServiceApi final {
  public:
    BillingServiceApi(BillingPaymentGatewayClient* gateway,
                      BillingEmailClient* emailClient,
                      BillingTransactionRepository* txRepo,
                      _deps::UserServiceApi* userService);

    std::vector<BillingQuotaPackage> listQuotaPackages() const;

    BillingPaymentIntent startPurchase(const std::string& userId,
                                       const BillingQuotaPackage& package,
                                       const std::string& returnUrl,
                                       std::chrono::system_clock::time_point now) const;

    BillingTransactionRecord finalizePurchase(const std::string& userId,
                                              const std::string& paymentIntentId,
                                              const BillingQuotaPackage& package,
                                              std::chrono::system_clock::time_point now);

  private:
    BillingPaymentGatewayClient* gateway_;
    BillingEmailClient* emailClient_;
    BillingTransactionRepository* txRepo_;
    _deps::UserServiceApi* userService_;
  };

} // namespace BillingService

namespace BillingService::_deps {
  class UserServiceApi;
}

// ========================= GatewayService =========================
namespace GatewayService {

  class GatewayApiRequest final {
  public:
    std::string path;
    std::string method;
    std::map<std::string, std::string> headers;
    std::string body;
    std::map<std::string, std::string> query;

    GatewayApiRequest() = default;
  };

  class GatewayApiResponse final {
  public:
    std::int32_t statusCode;
    std::map<std::string, std::string> headers;
    std::string body;

    GatewayApiResponse() = default;
  };

  class GatewayAuthMiddleware final {
  public:
    GatewayAuthMiddleware() = default;
    ~GatewayAuthMiddleware() = default;

    std::optional<std::string> extractSessionId(const GatewayApiRequest& request) const;
    bool isAuthorized(const std::optional<std::string>& sessionId) const;
  };

  class GatewayRateLimiter final {
  public:
    GatewayRateLimiter() = default;
    ~GatewayRateLimiter() = default;

    bool allowRequest(const std::string& key,
                      std::chrono::system_clock::time_point now) const;
  };

  // Forward declarations for cross-namespace dependencies
  namespace _deps {
    class AuthServiceApi;
    class UserServiceApi;
    class TemplateServiceApi;
    class ChartServiceApi;
    class ExportServiceApi;
    class BillingServiceApi;
  }

  class GatewayRouter final {
  public:
    GatewayRouter(_deps::AuthServiceApi* authApi,
                  _deps::UserServiceApi* userApi,
                  _deps::TemplateServiceApi* templateApi,
                  _deps::ChartServiceApi* chartApi,
                  _deps::ExportServiceApi* exportApi,
                  _deps::BillingServiceApi* billingApi,
                  GatewayAuthMiddleware* authMiddleware,
                  GatewayRateLimiter* rateLimiter);

    GatewayApiResponse route(const GatewayApiRequest& request,
                             std::chrono::system_clock::time_point now);

  private:
    _deps::AuthServiceApi* authApi_;
    _deps::UserServiceApi* userApi_;
    _deps::TemplateServiceApi* templateApi_;
    _deps::ChartServiceApi* chartApi_;
    _deps::ExportServiceApi* exportApi_;
    _deps::BillingServiceApi* billingApi_;
    GatewayAuthMiddleware* authMiddleware_;
    GatewayRateLimiter* rateLimiter_;
  };

  class GatewayServiceApi final {
  public:
    GatewayServiceApi(GatewayRouter* router);

    GatewayApiResponse handleHttpRequest(const GatewayApiRequest& request,
                                         std::chrono::system_clock::time_point now);

  private:
    GatewayRouter* router_;
  };

} // namespace GatewayService

namespace GatewayService::_deps {
  class AuthServiceApi;
  class UserServiceApi;
  class TemplateServiceApi;
  class ChartServiceApi;
  class ExportServiceApi;
  class BillingServiceApi;
}

// ========================= Cross-namespace dependency bindings (forward decls) =========================
namespace ChartService::_deps {
  class UserServiceApi final;
  class TemplateServiceApi final;
  class ExportServiceApi final;
}

namespace BillingService::_deps {
  class UserServiceApi final;
}

namespace GatewayService::_deps {
  class AuthServiceApi final;
  class UserServiceApi final;
  class TemplateServiceApi final;
  class ChartServiceApi final;
  class ExportServiceApi final;
  class BillingServiceApi final;
}

// ========================= Association notes (as types) =========================
// The following type aliases exist only to document intended associations without adding namespaces.
namespace AuthService {
  // AuthServiceApi -> AuthGoogleOAuthClient, AuthSessionRepository, AuthUserRepository
}
namespace UserService {
  // UserServiceApi -> UserProfileRepository, UserQuotaRepository
}
namespace TemplateService {
  // TemplateServiceApi -> TemplateGenerator -> TemplateTemplateRepository
}
namespace ChartService {
  // ChartServiceApi -> ChartCsvValidator, ChartHighchartsRenderer, ChartRepository
  // ChartServiceApi -> (UserServiceApi, TemplateServiceApi, ExportServiceApi) via _deps
}
namespace ExportService {
  // ExportServiceApi -> ExportHighchartsExportClient, ExportStorageClient, ExportRepository
}
namespace BillingService {
  // BillingServiceApi -> BillingPaymentGatewayClient, BillingEmailClient, BillingTransactionRepository
  // BillingServiceApi -> UserServiceApi via _deps
}
namespace GatewayService {
  // GatewayRouter -> all service APIs via _deps; uses GatewayAuthMiddleware, GatewayRateLimiter
}