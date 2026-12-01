#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <optional>
#include <chrono>

namespace AuthService {
class AuthGoogleOAuthClient;
class AuthTokenService;
class AuthSession;
class AuthUserIdentity;
class AuthUserRepository;
class AuthController;
class AuthServiceFacade;
}

namespace UserService {
class UserProfile;
class UserQuotaAccount;
class UserProfileRepository;
class UserQuotaRepository;
class UserQuotaPolicy;
class UserQuotaService;
class UserProfileService;
class UserController;
}

namespace TemplateService {
class TemplateChartType;
class TemplateFieldSpec;
class TemplateSchema;
class TemplateRepository;
class TemplateServiceFacade;
class TemplateController;
}

namespace CsvService {
class CsvUpload;
class CsvRow;
class CsvCell;
class CsvParser;
class CsvValidator;
class CsvValidationResult;
class CsvController;
}

namespace ChartService {
class ChartRequest;
class ChartOptions;
class ChartDataSet;
class ChartPreview;
class ChartRendererHighcharts;
class ChartExportFormat;
class ChartArtifact;
class ChartController;
class ChartServiceFacade;
}

namespace StorageService {
class StorageObjectKey;
class StorageObjectMetadata;
class StorageBinaryObject;
class StorageRepository;
class StorageSignedUrlService;
class StorageController;
}

namespace DashboardService {
class DashboardItem;
class DashboardHistory;
class DashboardRepository;
class DashboardServiceFacade;
class DashboardController;
}

namespace BillingService {
class BillingPaymentGatewayClient;
class BillingPaymentIntent;
class BillingInvoice;
class BillingQuotaPack;
class BillingTransaction;
class BillingRepository;
class BillingServiceFacade;
class BillingController;
}

namespace AuthService {

enum class AuthProviderType : std::uint8_t {
    Google = 1
};

class AuthUserIdentity final {
public:
    std::string providerUserId;
    AuthProviderType providerType{AuthProviderType::Google};
    std::string email;
    std::string displayName;
    std::string profilePictureUrl;
};

class AuthSession final {
public:
    std::string sessionId;
    std::string userId;
    std::string accessToken;
    std::string refreshToken;
    std::chrono::system_clock::time_point issuedAt{};
    std::chrono::system_clock::time_point expiresAt{};
    std::chrono::system_clock::time_point lastSeenAt{};
};

class AuthGoogleOAuthClient final {
public:
    std::string GetAuthorizationUrl(const std::string& redirectUri, const std::string& state) const;
    AuthUserIdentity ExchangeCodeForIdentity(const std::string& authorizationCode, const std::string& redirectUri) const;
};

class AuthTokenService final {
public:
    std::string IssueAccessToken(const std::string& userId, std::chrono::seconds ttl) const;
    std::string IssueRefreshToken(const std::string& userId, std::chrono::seconds ttl) const;
    bool ValidateAccessToken(const std::string& accessToken) const;
    std::string ExtractUserId(const std::string& accessToken) const;
};

class AuthUserRepository final {
public:
    std::optional<std::string> FindInternalUserIdByProvider(const AuthUserIdentity& identity) const;
    std::string CreateInternalUser(const AuthUserIdentity& identity) const;
    void UpdateLastLogin(const std::string& userId, std::chrono::system_clock::time_point ts) const;
};

class AuthServiceFacade final {
public:
    AuthServiceFacade(AuthGoogleOAuthClient* oauthClient,
                      AuthTokenService* tokenService,
                      AuthUserRepository* userRepo);

    AuthSession AuthenticateWithGoogle(const std::string& authorizationCode, const std::string& redirectUri);
    bool ValidateSession(const std::string& accessToken) const;
    std::string GetUserIdFromAccessToken(const std::string& accessToken) const;

private:
    AuthGoogleOAuthClient* oauthClient_{};
    AuthTokenService* tokenService_{};
    AuthUserRepository* userRepo_{};
};

class AuthController final {
public:
    explicit AuthController(AuthServiceFacade* authFacade);

    std::string GetGoogleLoginUrl(const std::string& redirectUri, const std::string& state) const;
    AuthSession CallbackGoogle(const std::string& authorizationCode, const std::string& redirectUri);
    bool Validate(const std::string& accessToken) const;

private:
    AuthServiceFacade* authFacade_{};
};

} // namespace AuthService

namespace UserService {

class UserProfile final {
public:
    std::string userId;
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
    std::chrono::system_clock::time_point updatedAt{};
};

class UserProfileRepository final {
public:
    std::optional<UserProfile> GetByUserId(const std::string& userId) const;
    void UpsertFromAuthIdentity(const std::string& userId,
                               const std::string& name,
                               const std::string& email,
                               const std::string& profilePictureUrl,
                               std::chrono::system_clock::time_point createdAt,
                               std::chrono::system_clock::time_point lastLoginAt) const;
    void UpdateLastLogin(const std::string& userId, std::chrono::system_clock::time_point ts) const;
};

class UserQuotaRepository final {
public:
    std::optional<UserQuotaAccount> GetByUserId(const std::string& userId) const;
    void InitializeIfMissing(const std::string& userId, std::int64_t initialQuota) const;
    bool TryConsumeQuota(const std::string& userId, std::int64_t amount) const;
    void AddQuota(const std::string& userId, std::int64_t amount) const;
};

class UserQuotaPolicy final {
public:
    std::int64_t ChartCreationCost() const;
    bool CanCreateChart(std::int64_t remainingQuota) const;
};

class UserQuotaService final {
public:
    UserQuotaService(UserQuotaRepository* quotaRepo, UserQuotaPolicy* quotaPolicy);

    void EnsureAccount(const std::string& userId);
    bool ChargeForChartCreation(const std::string& userId);
    void CreditPurchasedQuota(const std::string& userId, std::int64_t amount);
    std::int64_t GetRemainingQuota(const std::string& userId) const;

private:
    UserQuotaRepository* quotaRepo_{};
    UserQuotaPolicy* quotaPolicy_{};
};

class UserProfileService final {
public:
    UserProfileService(UserProfileRepository* profileRepo, UserQuotaService* quotaService);

    UserProfile GetProfile(const std::string& userId) const;
    void SyncFromAuth(const std::string& userId,
                      const std::string& name,
                      const std::string& email,
                      const std::string& profilePictureUrl,
                      std::chrono::system_clock::time_point createdAt,
                      std::chrono::system_clock::time_point lastLoginAt);

private:
    UserProfileRepository* profileRepo_{};
    UserQuotaService* quotaService_{};
};

class UserController final {
public:
    UserController(UserProfileService* profileService, UserQuotaService* quotaService);

    UserProfile GetMyProfile(const std::string& userId) const;
    std::int64_t GetMyRemainingQuota(const std::string& userId) const;

private:
    UserProfileService* profileService_{};
    UserQuotaService* quotaService_{};
};

} // namespace UserService

namespace TemplateService {

enum class TemplateChartType : std::uint8_t {
    BasicLine = 1,
    LineWithAnnotations = 2,
    BasicColumn = 3
};

enum class TemplateFieldSpec : std::uint8_t {
    String = 1,
    Number = 2,
    Date = 3,
    Boolean = 4
};

class TemplateSchema final {
public:
    TemplateChartType chartType{TemplateChartType::BasicLine};
    std::vector<std::string> headerColumns;
    std::vector<TemplateFieldSpec> columnTypes;
    std::vector<bool> mandatoryColumns;
    std::string csvTemplateContent;
};

class TemplateRepository final {
public:
    TemplateSchema GetSchema(TemplateChartType type) const;
    std::vector<TemplateChartType> ListSupportedTypes() const;
};

class TemplateServiceFacade final {
public:
    explicit TemplateServiceFacade(TemplateRepository* repo);

    TemplateSchema GetTemplateSchema(TemplateChartType type) const;
    std::string DownloadCsvTemplate(TemplateChartType type) const;
    std::vector<TemplateChartType> GetSupportedChartTypes() const;

private:
    TemplateRepository* repo_{};
};

class TemplateController final {
public:
    explicit TemplateController(TemplateServiceFacade* svc);

    std::string DownloadTemplate(TemplateChartType type) const;
    std::vector<TemplateChartType> ListSupported() const;

private:
    TemplateServiceFacade* svc_{};
};

} // namespace TemplateService

namespace CsvService {

class CsvCell final {
public:
    std::string raw;
};

class CsvRow final {
public:
    std::vector<CsvCell> cells;
};

class CsvUpload final {
public:
    std::string uploadId;
    std::string originalFileName;
    std::string contentType;
    std::vector<CsvRow> rows;
};

class CsvValidationResult final {
public:
    bool ok{false};
    std::vector<std::string> errors;
    std::vector<std::string> warnings;
};

class CsvParser final {
public:
    CsvUpload Parse(const std::string& fileName, const std::string& contentType, const std::string& bytes) const;
};

class CsvValidator final {
public:
    CsvValidationResult ValidateAgainstTemplate(const CsvUpload& upload,
                                               const TemplateService::TemplateSchema& schema) const;
};

class CsvController final {
public:
    CsvController(CsvParser* parser, CsvValidator* validator);

    CsvUpload UploadAndParse(const std::string& fileName, const std::string& contentType, const std::string& bytes) const;
    CsvValidationResult Validate(const CsvUpload& upload, const TemplateService::TemplateSchema& schema) const;

private:
    CsvParser* parser_{};
    CsvValidator* validator_{};
};

} // namespace CsvService

namespace ChartService {

enum class ChartExportFormat : std::uint8_t {
    PDF = 1,
    PNG = 2,
    SVG = 3,
    HTML = 4
};

class ChartOptions final {
public:
    TemplateService::TemplateChartType chartType{TemplateService::TemplateChartType::BasicLine};
    std::string title;
    std::string xAxisLabel;
    std::string yAxisLabel;
    bool showLegend{true};
};

class ChartDataSet final {
public:
    std::vector<std::string> categories;
    std::vector<std::string> seriesNames;
    std::vector<std::vector<double>> seriesValues;
    std::vector<std::string> annotations;
};

class ChartRequest final {
public:
    std::string requestId;
    std::string userId;
    ChartOptions options;
    ChartDataSet data;
    std::chrono::system_clock::time_point requestedAt{};
};

class ChartPreview final {
public:
    std::string previewSvg;
    std::string thumbnailPng;
};

class ChartArtifact final {
public:
    std::string chartId;
    std::string userId;
    TemplateService::TemplateChartType chartType{TemplateService::TemplateChartType::BasicLine};
    std::string title;
    std::map<ChartExportFormat, StorageService::StorageObjectKey> storedObjects;
    ChartPreview preview;
    std::chrono::system_clock::time_point createdAt{};
    bool deleted{false};
};

class ChartRendererHighcharts final {
public:
    std::string BuildHighchartsHtml(const ChartRequest& request) const;
    std::string RenderSvg(const ChartRequest& request) const;
    std::string RenderPng(const ChartRequest& request) const;
    std::string RenderPdf(const ChartRequest& request) const;
};

class ChartServiceFacade final {
public:
    ChartServiceFacade(ChartRendererHighcharts* renderer);

    ChartArtifact GenerateArtifacts(const ChartRequest& request,
                                   const std::vector<ChartExportFormat>& formats) const;

private:
    ChartRendererHighcharts* renderer_{};
};

class ChartController final {
public:
    explicit ChartController(ChartServiceFacade* chartFacade);

    ChartArtifact CreateChart(const ChartRequest& request,
                             const std::vector<ChartExportFormat>& formats) const;

private:
    ChartServiceFacade* chartFacade_{};
};

} // namespace ChartService

namespace StorageService {

class StorageObjectKey final {
public:
    std::string bucket;
    std::string path;
};

class StorageObjectMetadata final {
public:
    std::string contentType;
    std::int64_t contentLength{0};
    std::chrono::system_clock::time_point createdAt{};
};

class StorageBinaryObject final {
public:
    StorageObjectKey key;
    StorageObjectMetadata metadata;
    std::string bytes;
};

class StorageRepository final {
public:
    StorageObjectKey PutObject(const std::string& userId,
                               const std::string& logicalName,
                               const std::string& contentType,
                               const std::string& bytes) const;
    std::optional<StorageBinaryObject> GetObject(const StorageObjectKey& key) const;
    void DeleteObject(const StorageObjectKey& key) const;
};

class StorageSignedUrlService final {
public:
    std::string CreateDownloadUrl(const StorageObjectKey& key, std::chrono::seconds ttl) const;
};

class StorageController final {
public:
    StorageController(StorageRepository* repo, StorageSignedUrlService* signedUrlSvc);

    StorageObjectKey Save(const std::string& userId,
                          const std::string& logicalName,
                          const std::string& contentType,
                          const std::string& bytes) const;
    std::string GetDownloadUrl(const StorageObjectKey& key, std::chrono::seconds ttl) const;
    void Remove(const StorageObjectKey& key) const;

private:
    StorageRepository* repo_{};
    StorageSignedUrlService* signedUrlSvc_{};
};

} // namespace StorageService

namespace DashboardService {

class DashboardItem final {
public:
    std::string chartId;
    std::string userId;
    TemplateService::TemplateChartType chartType{TemplateService::TemplateChartType::BasicLine};
    std::string title;
    ChartService::ChartPreview preview;
    std::chrono::system_clock::time_point createdAt{};
    bool deleted{false};
};

class DashboardHistory final {
public:
    std::string userId;
    std::vector<DashboardItem> items;
};

class DashboardRepository final {
public:
    void UpsertItem(const DashboardItem& item) const;
    DashboardHistory ListByUser(const std::string& userId, std::int32_t limit, std::int32_t offset) const;
    void MarkDeleted(const std::string& userId, const std::string& chartId) const;
};

class DashboardServiceFacade final {
public:
    explicit DashboardServiceFacade(DashboardRepository* repo);

    void RecordChartCreated(const DashboardItem& item);
    DashboardHistory GetHistory(const std::string& userId, std::int32_t limit, std::int32_t offset) const;
    void RecordChartDeleted(const std::string& userId, const std::string& chartId);

private:
    DashboardRepository* repo_{};
};

class DashboardController final {
public:
    explicit DashboardController(DashboardServiceFacade* svc);

    DashboardHistory GetMyDashboard(const std::string& userId, std::int32_t limit, std::int32_t offset) const;

private:
    DashboardServiceFacade* svc_{};
};

} // namespace DashboardService

namespace BillingService {

enum class BillingTransaction : std::uint8_t {
    Created = 1,
    Authorized = 2,
    Captured = 3,
    Failed = 4,
    Refunded = 5
};

class BillingQuotaPack final {
public:
    std::string sku;
    std::int64_t quotaAmount{0};
    std::int64_t priceCents{0};
    std::string currency;
};

class BillingPaymentIntent final {
public:
    std::string intentId;
    std::string userId;
    BillingQuotaPack pack;
    BillingTransaction status{BillingTransaction::Created};
    std::string gatewayReference;
    std::chrono::system_clock::time_point createdAt{};
};

class BillingInvoice final {
public:
    std::string invoiceId;
    std::string userId;
    std::int64_t amountCents{0};
    std::string currency;
    BillingTransaction status{BillingTransaction::Created};
    std::chrono::system_clock::time_point createdAt{};
};

class BillingPaymentGatewayClient final {
public:
    std::string CreateCheckoutSession(const std::string& userId,
                                     std::int64_t amountCents,
                                     const std::string& currency,
                                     const std::string& successUrl,
                                     const std::string& cancelUrl) const;
    BillingTransaction GetPaymentStatus(const std::string& gatewayReference) const;
};

class BillingRepository final {
public:
    void SavePaymentIntent(const BillingPaymentIntent& intent) const;
    std::optional<BillingPaymentIntent> GetPaymentIntent(const std::string& intentId) const;
    void UpdatePaymentStatus(const std::string& intentId, BillingTransaction status) const;

    void SaveInvoice(const BillingInvoice& invoice) const;
};

class BillingServiceFacade final {
public:
    BillingServiceFacade(BillingPaymentGatewayClient* gatewayClient,
                         BillingRepository* repo);

    BillingPaymentIntent CreateQuotaPurchase(const std::string& userId,
                                             const BillingQuotaPack& pack,
                                             const std::string& successUrl,
                                             const std::string& cancelUrl);
    BillingTransaction RefreshPaymentStatus(const std::string& intentId);
    std::optional<BillingQuotaPack> GetQuotaPackBySku(const std::string& sku) const;

private:
    BillingPaymentGatewayClient* gatewayClient_{};
    BillingRepository* repo_{};
};

class BillingController final {
public:
    explicit BillingController(BillingServiceFacade* svc);

    BillingPaymentIntent StartPurchase(const std::string& userId,
                                       const std::string& sku,
                                       const std::string& successUrl,
                                       const std::string& cancelUrl);
    BillingTransaction PollStatus(const std::string& intentId);

private:
    BillingServiceFacade* svc_{};
};

} // namespace BillingService