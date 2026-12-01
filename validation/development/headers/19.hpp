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

// ---------- Persistence Abstractions (Data Tier) ----------

class DataDbConnection final {
public:
    DataDbConnection() = default;
    ~DataDbConnection() = default;

    DataDbConnection(const DataDbConnection&) = delete;
    DataDbConnection& operator=(const DataDbConnection&) = delete;

    DataDbConnection(DataDbConnection&&) noexcept = default;
    DataDbConnection& operator=(DataDbConnection&&) noexcept = default;

    void connect(const std::string& host,
                 std::uint16_t port,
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

    std::int32_t insert(const DataCoordinateGroupRecord& record);
    bool update(const DataCoordinateGroupRecord& record);
    bool removeById(std::int32_t id);

    std::vector<DataCoordinateGroupRecord> fetchAll() const;
    std::vector<DataCoordinateGroupRecord> fetchByLabel(const std::string& label) const;
    std::optional<DataCoordinateGroupRecord> fetchById(std::int32_t id) const;

private:
    DataDbConnection& m_connection;
};

} // namespace Data

namespace Business {

// Forward declarations for cross-namespace dependencies
class BusinessCoordinateGroupService;

enum class BusinessCoordType : std::uint8_t {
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
    const std::chrono::system_clock::time_point& createdAt() const noexcept;

    const std::string& label() const noexcept;
    void setLabel(std::string label);

    const BusinessCartesianCoord& cartesian() const noexcept;
    void setCartesian(BusinessCartesianCoord c);

    const BusinessPolarCoord& polar() const noexcept;
    void setPolar(BusinessPolarCoord p);

private:
    std::int32_t m_id{0};
    std::chrono::system_clock::time_point m_createdAt{};
    std::string m_label;
    BusinessCartesianCoord m_cartesian{};
    BusinessPolarCoord m_polar{};
};

class BusinessCoordinateConverter final {
public:
    BusinessCoordinateConverter() = default;
    ~BusinessCoordinateConverter() = default;

    BusinessCartesianCoord toCartesian(const BusinessPolarCoord& polar) const;
    BusinessPolarCoord toPolar(const BusinessCartesianCoord& cartesian) const;
};

class BusinessInputValidator final {
public:
    BusinessInputValidator() = default;
    ~BusinessInputValidator() = default;

    bool isLabelValid(const std::string& label) const;
    bool isCartesianValid(const BusinessCartesianCoord& c) const;
    bool isPolarValid(const BusinessPolarCoord& p) const;
};

class BusinessCoordinateGroupMapper final {
public:
    BusinessCoordinateGroupMapper() = default;
    ~BusinessCoordinateGroupMapper() = default;

    // Data <-> Business mapping
    BusinessCoordinateGroup toDomain(const Data::DataCoordinateGroupRecord& record) const;
    Data::DataCoordinateGroupRecord toRecord(const BusinessCoordinateGroup& group) const;
};

class BusinessCoordinateGroupService final {
public:
    BusinessCoordinateGroupService(Data::DataCoordinateGroupRepository& repository,
                                   BusinessCoordinateConverter& converter,
                                   BusinessInputValidator& validator,
                                   BusinessCoordinateGroupMapper& mapper);
    ~BusinessCoordinateGroupService() = default;

    // Use Case 1: Create Coordinate Group
    BusinessCoordinateGroup createGroup(BusinessCoordType sourceType,
                                        const std::string& label,
                                        const std::optional<BusinessCartesianCoord>& cartesianInput,
                                        const std::optional<BusinessPolarCoord>& polarInput);

    // Use Case 2: Modify Coordinate Group
    BusinessCoordinateGroup modifyGroup(std::int32_t id,
                                        BusinessCoordType sourceType,
                                        const std::string& newLabel,
                                        const std::optional<BusinessCartesianCoord>& cartesianInput,
                                        const std::optional<BusinessPolarCoord>& polarInput);

    // Use Case 3: View All Coordinate Groups
    std::vector<BusinessCoordinateGroup> viewAllGroups() const;

    // Use Case 4: View Coordinate Groups by Label
    std::vector<BusinessCoordinateGroup> viewGroupsByLabel(const std::string& label) const;

    // Use Case 5: Delete Coordinate Group
    bool deleteGroup(std::int32_t id);

private:
    Data::DataCoordinateGroupRepository& m_repository;
    BusinessCoordinateConverter& m_converter;
    BusinessInputValidator& m_validator;
    BusinessCoordinateGroupMapper& m_mapper;
};

} // namespace Business

namespace Presentation {

// Forward declarations for cross-namespace dependencies
class PresentationMainWindow;
class PresentationController;

struct PresentationCoordinateGroupViewModel final {
    std::int32_t id{0};
    std::string createdAtIso8601;
    std::string label;

    // Display-ready values
    double cartesianX{0.0};
    double cartesianY{0.0};
    double polarR{0.0};
    double polarTheta{0.0};
};

class PresentationViewModelMapper final {
public:
    PresentationViewModelMapper() = default;
    ~PresentationViewModelMapper() = default;

    PresentationCoordinateGroupViewModel toViewModel(const Business::BusinessCoordinateGroup& group) const;
    std::vector<PresentationCoordinateGroupViewModel> toViewModels(const std::vector<Business::BusinessCoordinateGroup>& groups) const;

private:
    std::string formatTimestampIso8601(const std::chrono::system_clock::time_point& tp) const;
};

class PresentationMainWindow final {
public:
    PresentationMainWindow() = default;
    ~PresentationMainWindow() = default;

    void setController(PresentationController* controller);

    // UI event hooks (invoked by GUI widgets)
    void onAddClicked();
    void onUpdateClicked();
    void onViewAllClicked();
    void onViewByLabelClicked();
    void onDeleteClicked();

    // UI data accessors (read user inputs)
    Business::BusinessCoordType selectedSourceType() const;
    std::string inputLabel() const;
    std::string inputNewLabel() const;

    std::optional<Business::BusinessCartesianCoord> inputCartesian() const;
    std::optional<Business::BusinessPolarCoord> inputPolar() const;

    std::optional<std::int32_t> selectedGroupId() const;
    std::string inputSearchLabel() const;

    // UI rendering (write outputs)
    void showGroups(const std::vector<PresentationCoordinateGroupViewModel>& groups);
    void showError(const std::string& message);
    void showInfo(const std::string& message);

private:
    PresentationController* m_controller{nullptr};
};

class PresentationController final {
public:
    PresentationController(PresentationMainWindow& window,
                           Business::BusinessCoordinateGroupService& service,
                           PresentationViewModelMapper& mapper);
    ~PresentationController() = default;

    // Called by PresentationMainWindow event hooks
    void handleAdd();
    void handleUpdate();
    void handleViewAll();
    void handleViewByLabel();
    void handleDelete();

private:
    PresentationMainWindow& m_window;
    Business::BusinessCoordinateGroupService& m_service;
    PresentationViewModelMapper& m_mapper;
};

} // namespace Presentation