#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <optional>
#include <chrono>

namespace Data {

// ---------- Value Objects / Records ----------
struct DataCartesianCoord final {
    double x{0.0};
    double y{0.0};
};

struct DataPolarCoord final {
    double r{0.0};
    double theta{0.0};
};

struct DataCoordinateGroupRecord final {
    std::int32_t id{0}; // auto-generated primary key
    std::chrono::system_clock::time_point createdAt{};
    std::string label; // unique user-defined label
    DataCartesianCoord cartesian{};
    DataPolarCoord polar{};
};

// ---------- Data Access Abstractions ----------
class DataDbConnection final {
public:
    DataDbConnection() = default;
    ~DataDbConnection() = default;

    DataDbConnection(const DataDbConnection&) = delete;
    DataDbConnection& operator=(const DataDbConnection&) = delete;

    void connectTcpIp(const std::string& host, std::uint16_t port,
                      const std::string& database,
                      const std::string& user,
                      const std::string& password);

    void disconnect();
    bool isConnected() const noexcept;

private:
    std::string m_host;
    std::uint16_t m_port{0};
    std::string m_database;
    std::string m_user;
    bool m_connected{false};
};

class DataCoordinateGroupRepository final {
public:
    explicit DataCoordinateGroupRepository(DataDbConnection& connection);
    ~DataCoordinateGroupRepository() = default;

    DataCoordinateGroupRepository(const DataCoordinateGroupRepository&) = delete;
    DataCoordinateGroupRepository& operator=(const DataCoordinateGroupRepository&) = delete;

    // Create: returns generated ID
    std::int32_t insert(const DataCoordinateGroupRecord& record);

    // Update by ID (label may change)
    bool update(const DataCoordinateGroupRecord& record);

    // Delete by ID
    bool removeById(std::int32_t id);

    // Read
    std::vector<DataCoordinateGroupRecord> fetchAll() const;
    std::optional<DataCoordinateGroupRecord> fetchById(std::int32_t id) const;
    std::vector<DataCoordinateGroupRecord> fetchByLabel(const std::string& label) const;

    // Constraints / checks
    bool labelExists(const std::string& label, std::optional<std::int32_t> excludingId = std::nullopt) const;

private:
    DataDbConnection& m_connection;
};

} // namespace Data

namespace Business {

// Forward declarations for cross-namespace dependencies
class BusinessCoordinateGroupService;

// ---------- Domain Models ----------
enum class BusinessCoordinateType : std::uint8_t {
    Cartesian = 0,
    Polar = 1
};

struct BusinessCartesianCoord final {
    double x{0.0};
    double y{0.0};
};

struct BusinessPolarCoord final {
    double r{0.0};
    double theta{0.0};
};

class BusinessCoordinateGroup final {
public:
    BusinessCoordinateGroup();
    BusinessCoordinateGroup(std::int32_t id,
                            std::chrono::system_clock::time_point createdAt,
                            std::string label,
                            BusinessCartesianCoord cartesian,
                            BusinessPolarCoord polar);

    std::int32_t id() const noexcept;
    const std::chrono::system_clock::time_point& createdAt() const noexcept;
    const std::string& label() const noexcept;
    const BusinessCartesianCoord& cartesian() const noexcept;
    const BusinessPolarCoord& polar() const noexcept;

    void setLabel(std::string label);
    void setCartesian(BusinessCartesianCoord cartesian);
    void setPolar(BusinessPolarCoord polar);

private:
    std::int32_t m_id{0};
    std::chrono::system_clock::time_point m_createdAt{};
    std::string m_label;
    BusinessCartesianCoord m_cartesian{};
    BusinessPolarCoord m_polar{};
};

// ---------- DTOs for Use Cases ----------
struct BusinessCreateGroupRequest final {
    BusinessCoordinateType sourceType{BusinessCoordinateType::Cartesian};
    std::string label;
    BusinessCartesianCoord cartesianInput{};
    BusinessPolarCoord polarInput{};
};

struct BusinessModifyGroupRequest final {
    std::int32_t id{0};
    BusinessCoordinateType sourceType{BusinessCoordinateType::Cartesian};
    std::string newLabel;
    BusinessCartesianCoord cartesianInput{};
    BusinessPolarCoord polarInput{};
};

struct BusinessGroupViewModel final {
    std::int32_t id{0};
    std::chrono::system_clock::time_point createdAt{};
    std::string label;
    BusinessCartesianCoord cartesian{};
    BusinessPolarCoord polar{};
};

// ---------- Errors / Validation ----------
enum class BusinessErrorCode : std::uint8_t {
    None = 0,
    NotConnected,
    InvalidInput,
    DuplicateLabel,
    NotFound,
    PersistenceFailure
};

class BusinessResult final {
public:
    BusinessResult();
    explicit BusinessResult(BusinessErrorCode code, std::string message = {});

    bool ok() const noexcept;
    BusinessErrorCode code() const noexcept;
    const std::string& message() const noexcept;

    static BusinessResult success();
    static BusinessResult failure(BusinessErrorCode code, std::string message);

private:
    BusinessErrorCode m_code{BusinessErrorCode::None};
    std::string m_message;
};

class BusinessValidator final {
public:
    BusinessValidator() = default;
    ~BusinessValidator() = default;

    BusinessResult validateCreate(const BusinessCreateGroupRequest& req) const;
    BusinessResult validateModify(const BusinessModifyGroupRequest& req) const;
    BusinessResult validateLabel(const std::string& label) const;

private:
    bool isFinite(double v) const noexcept;
};

// ---------- Conversion ----------
class BusinessCoordinateConverter final {
public:
    BusinessCoordinateConverter() = default;
    ~BusinessCoordinateConverter() = default;

    BusinessPolarCoord toPolar(const BusinessCartesianCoord& c) const;
    BusinessCartesianCoord toCartesian(const BusinessPolarCoord& p) const;
};

// ---------- Mapping between Business and Data ----------
class BusinessDataMapper final {
public:
    BusinessDataMapper() = default;
    ~BusinessDataMapper() = default;

    // Data -> Business
    BusinessCoordinateGroup toDomain(const Data::DataCoordinateGroupRecord& rec) const;
    BusinessGroupViewModel toViewModel(const Data::DataCoordinateGroupRecord& rec) const;

    // Business -> Data
    Data::DataCoordinateGroupRecord toRecordForInsert(const BusinessCoordinateGroup& group) const;
    Data::DataCoordinateGroupRecord toRecordForUpdate(const BusinessCoordinateGroup& group) const;
};

// ---------- Service (Use Case Orchestrator) ----------
class BusinessCoordinateGroupService final {
public:
    BusinessCoordinateGroupService(Data::DataCoordinateGroupRepository& repo,
                                   BusinessCoordinateConverter& converter,
                                   BusinessValidator& validator,
                                   BusinessDataMapper& mapper);
    ~BusinessCoordinateGroupService() = default;

    BusinessCoordinateGroupService(const BusinessCoordinateGroupService&) = delete;
    BusinessCoordinateGroupService& operator=(const BusinessCoordinateGroupService&) = delete;

    // Use Case 1: Create Coordinate Group
    BusinessResult createGroup(const BusinessCreateGroupRequest& req, std::int32_t& outCreatedId);

    // Use Case 2: Modify Coordinate Group
    BusinessResult modifyGroup(const BusinessModifyGroupRequest& req);

    // Use Case 3: View All Coordinate Groups
    BusinessResult viewAll(std::vector<BusinessGroupViewModel>& outGroups) const;

    // Use Case 4: View Coordinate Groups by Label
    BusinessResult viewByLabel(const std::string& label, std::vector<BusinessGroupViewModel>& outGroups) const;

    // Use Case 5: Delete Coordinate Group
    BusinessResult deleteById(std::int32_t id);

private:
    Data::DataCoordinateGroupRepository& m_repo;
    BusinessCoordinateConverter& m_converter;
    BusinessValidator& m_validator;
    BusinessDataMapper& m_mapper;
};

} // namespace Business

namespace Presentation {

// Forward declarations for cross-namespace dependencies
class PresentationMainWindow;
class PresentationController;

// ---------- UI Models ----------
struct PresentationCoordinateGroupItem final {
    std::int32_t id{0};
    std::string createdAtIso;
    std::string label;
    std::string cartesianText; // e.g., "(x, y)"
    std::string polarText;     // e.g., "(r, θ)"
};

// ---------- UI Utilities ----------
class PresentationInputParser final {
public:
    PresentationInputParser() = default;
    ~PresentationInputParser() = default;

    bool parseDouble(const std::string& text, double& outValue) const;
    bool parseInt32(const std::string& text, std::int32_t& outValue) const;
};

class PresentationFormatter final {
public:
    PresentationFormatter() = default;
    ~PresentationFormatter() = default;

    std::string formatCartesian(double x, double y) const;
    std::string formatPolar(double r, double theta) const;
    std::string formatTimestampIso(const std::chrono::system_clock::time_point& tp) const;
};

// ---------- Controller (GUI event handling) ----------
class PresentationController final {
public:
    PresentationController(Business::BusinessCoordinateGroupService& service,
                           PresentationInputParser& parser,
                           PresentationFormatter& formatter);
    ~PresentationController() = default;

    PresentationController(const PresentationController&) = delete;
    PresentationController& operator=(const PresentationController&) = delete;

    // Event handlers corresponding to GUI buttons
    void onAddClicked(Business::BusinessCoordinateType sourceType,
                      const std::string& label,
                      const std::string& xText,
                      const std::string& yText,
                      const std::string& rText,
                      const std::string& thetaText);

    void onUpdateClicked(const std::string& idText,
                         Business::BusinessCoordinateType sourceType,
                         const std::string& newLabel,
                         const std::string& xText,
                         const std::string& yText,
                         const std::string& rText,
                         const std::string& thetaText);

    void onViewAllClicked();
    void onViewByLabelClicked(const std::string& label);
    void onDeleteClicked(const std::string& idText);

    // View binding
    void attachView(PresentationMainWindow& view);

private:
    void showError(const std::string& message);
    void showInfo(const std::string& message);
    void renderList(const std::vector<Business::BusinessGroupViewModel>& groups);

private:
    Business::BusinessCoordinateGroupService& m_service;
    PresentationInputParser& m_parser;
    PresentationFormatter& m_formatter;
    PresentationMainWindow* m_view{nullptr};
};

// ---------- View (GUI abstraction) ----------
class PresentationMainWindow final {
public:
    PresentationMainWindow() = default;
    ~PresentationMainWindow() = default;

    PresentationMainWindow(const PresentationMainWindow&) = delete;
    PresentationMainWindow& operator=(const PresentationMainWindow&) = delete;

    // Methods the controller uses to update the UI
    void setCoordinateGroupList(const std::vector<PresentationCoordinateGroupItem>& items);
    void showMessage(const std::string& title, const std::string& message);
    void showError(const std::string& title, const std::string& message);

    // Optional: clear input fields / selection
    void clearInputs();
    void clearSelection();
};

} // namespace Presentation