#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <optional>
#include <chrono>

namespace Data {

// ---------- Value Objects / Records (Data Tier) ----------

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

// ---------- Data Access Abstractions (Data Tier) ----------

class DataDbConnection final {
public:
    DataDbConnection() = default;
    ~DataDbConnection() = default;

    DataDbConnection(const DataDbConnection&) = delete;
    DataDbConnection& operator=(const DataDbConnection&) = delete;

    DataDbConnection(DataDbConnection&&) noexcept = default;
    DataDbConnection& operator=(DataDbConnection&&) noexcept = default;

    void connect(const std::string& host, std::uint16_t port, const std::string& database,
                 const std::string& user, const std::string& password);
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

    DataCoordinateGroupRepository(DataCoordinateGroupRepository&&) = default;
    DataCoordinateGroupRepository& operator=(DataCoordinateGroupRepository&&) = default;

    // Create
    std::int32_t insert(const DataCoordinateGroupRecord& record);

    // Read
    std::vector<DataCoordinateGroupRecord> selectAll() const;
    std::vector<DataCoordinateGroupRecord> selectByLabel(const std::string& label) const;
    std::optional<DataCoordinateGroupRecord> selectById(std::int32_t id) const;

    // Update
    bool update(std::int32_t id, const DataCoordinateGroupRecord& record);

    // Delete
    bool remove(std::int32_t id);

private:
    DataDbConnection* m_connection{nullptr};
};

} // namespace Data

namespace Business {

// Forward declarations for cross-namespace dependencies
class BusinessCoordinateGroupService;

// ---------- Domain Model (Business Tier) ----------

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
    BusinessCoordinateGroup() = default;
    BusinessCoordinateGroup(std::int32_t id,
                            std::chrono::system_clock::time_point createdAt,
                            std::string label,
                            BusinessCartesianCoord cartesian,
                            BusinessPolarCoord polar);

    std::int32_t id() const noexcept;
    std::chrono::system_clock::time_point createdAt() const noexcept;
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

// ---------- Conversion / Validation (Business Tier) ----------

class BusinessCoordinateConverter final {
public:
    BusinessCoordinateConverter() = default;
    ~BusinessCoordinateConverter() = default;

    BusinessPolarCoord toPolar(const BusinessCartesianCoord& cart) const;
    BusinessCartesianCoord toCartesian(const BusinessPolarCoord& polar) const;
};

class BusinessCoordinateGroupValidator final {
public:
    BusinessCoordinateGroupValidator() = default;
    ~BusinessCoordinateGroupValidator() = default;

    bool isLabelValid(const std::string& label) const;
    bool isCartesianValid(const BusinessCartesianCoord& cart) const;
    bool isPolarValid(const BusinessPolarCoord& polar) const;
};

// ---------- DTOs / Results (Business Tier) ----------

struct BusinessCreateGroupRequest final {
    BusinessCoordinateType sourceType{BusinessCoordinateType::Cartesian};
    std::string label;
    std::optional<BusinessCartesianCoord> cartesian;
    std::optional<BusinessPolarCoord> polar;
};

struct BusinessModifyGroupRequest final {
    std::int32_t id{0};
    BusinessCoordinateType sourceType{BusinessCoordinateType::Cartesian};
    std::string newLabel;
    std::optional<BusinessCartesianCoord> cartesian;
    std::optional<BusinessPolarCoord> polar;
};

struct BusinessOperationResult final {
    bool success{false};
    std::string message;
    std::optional<BusinessCoordinateGroup> group;
};

// ---------- Service Layer (Business Tier) ----------

// Forward declarations for Data tier dependencies (cross-namespace)
} // namespace Business
namespace Data {
class DataCoordinateGroupRepository;
} // namespace Data
namespace Business {

class BusinessCoordinateGroupService final {
public:
    BusinessCoordinateGroupService(Data::DataCoordinateGroupRepository& repository,
                                   BusinessCoordinateConverter& converter,
                                   BusinessCoordinateGroupValidator& validator);
    ~BusinessCoordinateGroupService() = default;

    BusinessCoordinateGroupService(const BusinessCoordinateGroupService&) = delete;
    BusinessCoordinateGroupService& operator=(const BusinessCoordinateGroupService&) = delete;

    BusinessCoordinateGroupService(BusinessCoordinateGroupService&&) = default;
    BusinessCoordinateGroupService& operator=(BusinessCoordinateGroupService&&) = default;

    // Use Case 1: Create Coordinate Group
    BusinessOperationResult createGroup(const BusinessCreateGroupRequest& request);

    // Use Case 2: Modify Coordinate Group
    BusinessOperationResult modifyGroup(const BusinessModifyGroupRequest& request);

    // Use Case 3: View All Coordinate Groups
    std::vector<BusinessCoordinateGroup> viewAllGroups() const;

    // Use Case 4: View Coordinate Groups by Label
    std::vector<BusinessCoordinateGroup> viewGroupsByLabel(const std::string& label) const;

    // Use Case 5: Delete Coordinate Group
    bool deleteGroup(std::int32_t id);

private:
    Data::DataCoordinateGroupRepository* m_repository{nullptr};
    BusinessCoordinateConverter* m_converter{nullptr};
    BusinessCoordinateGroupValidator* m_validator{nullptr};

private:
    BusinessCoordinateGroup mapFromRecord(const Data::DataCoordinateGroupRecord& record) const;
    Data::DataCoordinateGroupRecord mapToRecord(const BusinessCoordinateGroup& group) const;
};

} // namespace Business

namespace Presentation {

// Forward declarations for cross-namespace dependencies
} // namespace Presentation
namespace Business {
class BusinessCoordinateGroupService;
struct BusinessCreateGroupRequest;
struct BusinessModifyGroupRequest;
class BusinessCoordinateGroup;
enum class BusinessCoordinateType : std::uint8_t;
} // namespace Business
namespace Presentation {

// ---------- View Models (Presentation Tier) ----------

struct PresentationCoordinateGroupViewModel final {
    std::int32_t id{0};
    std::string createdAtIso;
    std::string label;

    double cartesianX{0.0};
    double cartesianY{0.0};

    double polarR{0.0};
    double polarTheta{0.0};
};

// ---------- UI Controller / Presenter (Presentation Tier) ----------

class PresentationDccController final {
public:
    explicit PresentationDccController(Business::BusinessCoordinateGroupService& service);
    ~PresentationDccController() = default;

    PresentationDccController(const PresentationDccController&) = delete;
    PresentationDccController& operator=(const PresentationDccController&) = delete;

    PresentationDccController(PresentationDccController&&) = default;
    PresentationDccController& operator=(PresentationDccController&&) = default;

    // UI actions corresponding to use cases
    bool onAddClicked(Business::BusinessCoordinateType sourceType,
                      const std::string& label,
                      const std::optional<double>& x,
                      const std::optional<double>& y,
                      const std::optional<double>& r,
                      const std::optional<double>& theta,
                      std::string& outMessage);

    bool onUpdateClicked(std::int32_t id,
                         Business::BusinessCoordinateType sourceType,
                         const std::string& newLabel,
                         const std::optional<double>& x,
                         const std::optional<double>& y,
                         const std::optional<double>& r,
                         const std::optional<double>& theta,
                         std::string& outMessage);

    std::vector<PresentationCoordinateGroupViewModel> onViewAllClicked() const;

    std::vector<PresentationCoordinateGroupViewModel> onViewByLabelClicked(const std::string& label) const;

    bool onDeleteClicked(std::int32_t id, std::string& outMessage);

private:
    Business::BusinessCoordinateGroupService* m_service{nullptr};

private:
    PresentationCoordinateGroupViewModel toViewModel(const Business::BusinessCoordinateGroup& group) const;
    std::string formatIso(const std::chrono::system_clock::time_point& tp) const;
};

// ---------- GUI Boundary (Presentation Tier) ----------

class PresentationDccWindow final {
public:
    explicit PresentationDccWindow(PresentationDccController& controller);
    ~PresentationDccWindow() = default;

    PresentationDccWindow(const PresentationDccWindow&) = delete;
    PresentationDccWindow& operator=(const PresentationDccWindow&) = delete;

    PresentationDccWindow(PresentationDccWindow&&) = default;
    PresentationDccWindow& operator=(PresentationDccWindow&&) = default;

    // Lifecycle
    void show();
    void close();

    // Rendering / binding hooks (conceptual; actual Swing UI exists externally)
    void refreshGroupList(const std::vector<PresentationCoordinateGroupViewModel>& groups);
    void showMessage(const std::string& message);

private:
    PresentationDccController* m_controller{nullptr};
    bool m_visible{false};
};

} // namespace Presentation