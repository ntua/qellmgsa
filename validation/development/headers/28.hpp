#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <optional>
#include <chrono>

namespace Data {

// -------------------- Value Objects / Records --------------------

enum class CoordinateType : std::uint8_t {
    Cartesian = 0,
    Polar = 1
};

struct CartesianCoord {
    double x{};
    double y{};
};

struct PolarCoord {
    double r{};
    double theta{};
};

struct CoordinateGroupRecord {
    std::int32_t id{};
    std::chrono::system_clock::time_point createdAt{};
    std::string label;
    CartesianCoord cartesian;
    PolarCoord polar;
};

// -------------------- Data Access Abstractions --------------------

class MySqlConnectionConfig final {
public:
    std::string host;
    std::uint16_t port{3306};
    std::string database;
    std::string username;
    std::string password;
};

class MySqlTcpConnection final {
public:
    explicit MySqlTcpConnection(const MySqlConnectionConfig& config);
    ~MySqlTcpConnection();

    MySqlTcpConnection(const MySqlTcpConnection&) = delete;
    MySqlTcpConnection& operator=(const MySqlTcpConnection&) = delete;

    MySqlTcpConnection(MySqlTcpConnection&&) noexcept;
    MySqlTcpConnection& operator=(MySqlTcpConnection&&) noexcept;

    bool isOpen() const;
    void open();
    void close();

private:
    MySqlConnectionConfig config_;
    bool open_{false};
};

class CoordinateGroupRepository final {
public:
    explicit CoordinateGroupRepository(MySqlTcpConnection& connection);

    // Create
    std::int32_t insert(const CoordinateGroupRecord& record);

    // Read
    std::vector<CoordinateGroupRecord> findAll() const;
    std::vector<CoordinateGroupRecord> findByLabel(const std::string& label) const;
    std::optional<CoordinateGroupRecord> findById(std::int32_t id) const;

    // Update
    bool update(const CoordinateGroupRecord& record);

    // Delete
    bool removeById(std::int32_t id);

private:
    MySqlTcpConnection& connection_;
};

} // namespace Data

namespace Business {

// Forward declarations for cross-namespace dependencies
class CoordinateGroupService;
struct CoordinateGroupModel;

} // namespace Business

namespace Presentation {

// Forward declarations for cross-namespace dependencies
class DccSwingGuiController;

} // namespace Presentation

namespace Business {

// Forward declarations for cross-namespace dependencies
namespace Data {
    class CoordinateGroupRepository;
}

struct CoordinateGroupModel {
    std::int32_t id{};
    std::chrono::system_clock::time_point createdAt{};
    std::string label;
    Data::CartesianCoord cartesian;
    Data::PolarCoord polar;
};

struct CreateCoordinateGroupRequest {
    Data::CoordinateType sourceType{Data::CoordinateType::Cartesian};
    std::string label;
    Data::CartesianCoord cartesianInput;
    Data::PolarCoord polarInput;
};

struct ModifyCoordinateGroupRequest {
    std::int32_t id{};
    Data::CoordinateType sourceType{Data::CoordinateType::Cartesian};
    std::string newLabel;
    Data::CartesianCoord cartesianInput;
    Data::PolarCoord polarInput;
};

class CoordinateValidator final {
public:
    bool isLabelValid(const std::string& label) const;
    bool isCartesianValid(const Data::CartesianCoord& c) const;
    bool isPolarValid(const Data::PolarCoord& p) const;
};

class CoordinateConverter final {
public:
    Data::PolarCoord toPolar(const Data::CartesianCoord& cart) const;
    Data::CartesianCoord toCartesian(const Data::PolarCoord& polar) const;
};

class CoordinateGroupService final {
public:
    CoordinateGroupService(Data::CoordinateGroupRepository& repository,
                           const CoordinateConverter& converter,
                           const CoordinateValidator& validator);

    // Use Case 1: Create
    CoordinateGroupModel createGroup(const CreateCoordinateGroupRequest& request);

    // Use Case 2: Modify
    CoordinateGroupModel modifyGroup(const ModifyCoordinateGroupRequest& request);

    // Use Case 3: View All
    std::vector<CoordinateGroupModel> viewAllGroups() const;

    // Use Case 4: View by Label
    std::vector<CoordinateGroupModel> viewGroupsByLabel(const std::string& label) const;

    // Use Case 5: Delete
    bool deleteGroupById(std::int32_t id);

private:
    Data::CoordinateGroupRepository& repository_;
    const CoordinateConverter& converter_;
    const CoordinateValidator& validator_;
};

} // namespace Business

namespace Presentation {

// Forward declarations for cross-namespace dependencies
namespace Business {
    class CoordinateGroupService;
    struct CreateCoordinateGroupRequest;
    struct ModifyCoordinateGroupRequest;
    struct CoordinateGroupModel;
}

struct UiCoordinateGroupRow {
    std::int32_t id{};
    std::string createdAtIso;
    std::string label;
    std::string cartesianText; // "(x, y)"
    std::string polarText;     // "(r, theta)"
};

class UiInputParser final {
public:
    bool tryParseDouble(const std::string& text, double& out) const;
    bool tryParseInt32(const std::string& text, std::int32_t& out) const;
};

class UiFormatter final {
public:
    std::string formatCartesian(const Data::CartesianCoord& c) const;
    std::string formatPolar(const Data::PolarCoord& p) const;
    std::string formatTimestampIso(const std::chrono::system_clock::time_point& tp) const;

    UiCoordinateGroupRow toRow(const Business::CoordinateGroupModel& model) const;
    std::vector<UiCoordinateGroupRow> toRows(const std::vector<Business::CoordinateGroupModel>& models) const;
};

class UiErrorPresenter final {
public:
    void showError(const std::string& message) const;
};

class DccSwingGuiController final {
public:
    DccSwingGuiController(Business::CoordinateGroupService& service,
                          const UiInputParser& parser,
                          const UiFormatter& formatter,
                          const UiErrorPresenter& errorPresenter);

    // Event handlers mapped to GUI buttons/controls
    void onAddClicked(Data::CoordinateType sourceType,
                      const std::string& labelText,
                      const std::string& xOrRText,
                      const std::string& yOrThetaText);

    void onUpdateClicked(const std::string& idText,
                         Data::CoordinateType sourceType,
                         const std::string& newLabelText,
                         const std::string& xOrRText,
                         const std::string& yOrThetaText);

    std::vector<UiCoordinateGroupRow> onViewAllClicked();

    std::vector<UiCoordinateGroupRow> onViewByLabelClicked(const std::string& labelText);

    bool onDeleteClicked(const std::string& idText);

private:
    Business::CoordinateGroupService& service_;
    const UiInputParser& parser_;
    const UiFormatter& formatter_;
    const UiErrorPresenter& errorPresenter_;
};

} // namespace Presentation

// -------------------- Associations (as comments) --------------------
// Data::CoordinateGroupRepository --> Data::MySqlTcpConnection (association, uses)
// Business::CoordinateGroupService --> Data::CoordinateGroupRepository (association, uses)
// Business::CoordinateGroupService --> Business::CoordinateConverter (association, uses)
// Business::CoordinateGroupService --> Business::CoordinateValidator (association, uses)
// Presentation::DccSwingGuiController --> Business::CoordinateGroupService (association, uses)
// Presentation::DccSwingGuiController --> Presentation::UiInputParser (association, uses)
// Presentation::DccSwingGuiController --> Presentation::UiFormatter (association, uses)
// Presentation::DccSwingGuiController --> Presentation::UiErrorPresenter (association, uses)