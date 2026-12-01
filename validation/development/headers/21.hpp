#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <optional>
#include <chrono>

namespace Data { class DataMySqlConnection; class DataCoordinateGroupRepository; }
namespace Business { class BusinessCoordinateConverter; class BusinessCoordinateGroupService; }
namespace Presentation { class PresentationDccController; class PresentationDccViewModel; class PresentationDccGuiAdapter; }

namespace Data {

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

class DataMySqlConnection final {
public:
    DataMySqlConnection() = default;
    ~DataMySqlConnection() = default;

    DataMySqlConnection(const DataMySqlConnection&) = delete;
    DataMySqlConnection& operator=(const DataMySqlConnection&) = delete;

    void configure(std::string host, std::uint16_t port, std::string database, std::string user, std::string password);
    bool connect();
    void disconnect();
    bool isConnected() const;

private:
    std::string host_;
    std::uint16_t port_{3306};
    std::string database_;
    std::string user_;
    std::string password_;
    bool connected_{false};
};

class DataCoordinateGroupRepository final {
public:
    explicit DataCoordinateGroupRepository(DataMySqlConnection& connection);
    ~DataCoordinateGroupRepository() = default;

    DataCoordinateGroupRepository(const DataCoordinateGroupRepository&) = delete;
    DataCoordinateGroupRepository& operator=(const DataCoordinateGroupRepository&) = delete;

    // Create
    DataCoordinateGroupRecord insert(const DataCoordinateGroupRecord& record);

    // Read
    std::vector<DataCoordinateGroupRecord> findAll() const;
    std::optional<DataCoordinateGroupRecord> findById(std::int32_t id) const;
    std::vector<DataCoordinateGroupRecord> findByLabel(const std::string& label) const;
    bool labelExists(const std::string& label) const;

    // Update
    bool update(std::int32_t id, const DataCoordinateGroupRecord& newRecord);

    // Delete
    bool remove(std::int32_t id);

private:
    DataMySqlConnection& connection_;
};

} // namespace Data

namespace Business {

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

struct BusinessCoordinateGroup final {
    std::int32_t id{0};
    std::chrono::system_clock::time_point createdAt{};
    std::string label;
    BusinessCoordinateType sourceType{BusinessCoordinateType::Cartesian};
    BusinessCartesianCoord cartesian{};
    BusinessPolarCoord polar{};
};

struct BusinessCreateGroupRequest final {
    std::string label;
    BusinessCoordinateType sourceType{BusinessCoordinateType::Cartesian};
    BusinessCartesianCoord cartesian{};
    BusinessPolarCoord polar{};
};

struct BusinessUpdateGroupRequest final {
    std::int32_t id{0};
    std::string newLabel;
    BusinessCoordinateType sourceType{BusinessCoordinateType::Cartesian};
    BusinessCartesianCoord cartesian{};
    BusinessPolarCoord polar{};
};

struct BusinessValidationResult final {
    bool ok{true};
    std::string message;
};

class BusinessCoordinateConverter final {
public:
    BusinessCoordinateConverter() = default;
    ~BusinessCoordinateConverter() = default;

    BusinessPolarCoord toPolar(const BusinessCartesianCoord& cart) const;
    BusinessCartesianCoord toCartesian(const BusinessPolarCoord& polar) const;
};

class BusinessCoordinateGroupService final {
public:
    BusinessCoordinateGroupService(Data::DataCoordinateGroupRepository& repository,
                                   const BusinessCoordinateConverter& converter);
    ~BusinessCoordinateGroupService() = default;

    BusinessCoordinateGroupService(const BusinessCoordinateGroupService&) = delete;
    BusinessCoordinateGroupService& operator=(const BusinessCoordinateGroupService&) = delete;

    // Use Case 1: Create Coordinate Group
    BusinessValidationResult validateCreate(const BusinessCreateGroupRequest& request) const;
    std::optional<BusinessCoordinateGroup> createGroup(const BusinessCreateGroupRequest& request);

    // Use Case 2: Modify Coordinate Group
    BusinessValidationResult validateUpdate(const BusinessUpdateGroupRequest& request) const;
    bool updateGroup(const BusinessUpdateGroupRequest& request);

    // Use Case 3: View All Coordinate Groups
    std::vector<BusinessCoordinateGroup> getAllGroups() const;

    // Use Case 4: View Coordinate Groups by Label
    std::vector<BusinessCoordinateGroup> getGroupsByLabel(const std::string& label) const;

    // Use Case 5: Delete Coordinate Group
    bool deleteGroup(std::int32_t id);

private:
    Data::DataCoordinateGroupRepository& repository_;
    const BusinessCoordinateConverter& converter_;

    BusinessCoordinateGroup mapToDomain(const Data::DataCoordinateGroupRecord& rec) const;
    Data::DataCoordinateGroupRecord mapToRecordForInsert(const BusinessCreateGroupRequest& req,
                                                         const BusinessCartesianCoord& cart,
                                                         const BusinessPolarCoord& polar) const;
    Data::DataCoordinateGroupRecord mapToRecordForUpdate(const BusinessUpdateGroupRequest& req,
                                                         const Data::DataCoordinateGroupRecord& existing,
                                                         const BusinessCartesianCoord& cart,
                                                         const BusinessPolarCoord& polar) const;
};

} // namespace Business

namespace Presentation {

struct PresentationCoordinateGroupItem final {
    std::int32_t id{0};
    std::string createdAtIso;
    std::string label;
    std::string cartesianText; // "(x, y)"
    std::string polarText;     // "(r, theta)"
};

struct PresentationDccViewModel final {
    std::vector<PresentationCoordinateGroupItem> items;
    std::string statusMessage;
    std::string errorMessage;
};

struct PresentationCreateForm final {
    std::string label;
    Business::BusinessCoordinateType sourceType{Business::BusinessCoordinateType::Cartesian};
    double x{0.0};
    double y{0.0};
    double r{0.0};
    double theta{0.0};
};

struct PresentationUpdateForm final {
    std::int32_t id{0};
    std::string newLabel;
    Business::BusinessCoordinateType sourceType{Business::BusinessCoordinateType::Cartesian};
    double x{0.0};
    double y{0.0};
    double r{0.0};
    double theta{0.0};
};

class PresentationDccController final {
public:
    explicit PresentationDccController(Business::BusinessCoordinateGroupService& service);
    ~PresentationDccController() = default;

    PresentationDccController(const PresentationDccController&) = delete;
    PresentationDccController& operator=(const PresentationDccController&) = delete;

    // UI actions mapped to use cases
    PresentationDccViewModel onAddClicked(const PresentationCreateForm& form);
    PresentationDccViewModel onUpdateClicked(const PresentationUpdateForm& form);
    PresentationDccViewModel onViewAllClicked();
    PresentationDccViewModel onViewByLabelClicked(const std::string& label);
    PresentationDccViewModel onDeleteClicked(std::int32_t id);

private:
    Business::BusinessCoordinateGroupService& service_;

    PresentationCoordinateGroupItem toItem(const Business::BusinessCoordinateGroup& group) const;
    std::string formatCartesian(double x, double y) const;
    std::string formatPolar(double r, double theta) const;
    std::string formatTimestampIso(const std::chrono::system_clock::time_point& tp) const;
};

class PresentationDccGuiAdapter final {
public:
    explicit PresentationDccGuiAdapter(PresentationDccController& controller);
    ~PresentationDccGuiAdapter() = default;

    PresentationDccGuiAdapter(const PresentationDccGuiAdapter&) = delete;
    PresentationDccGuiAdapter& operator=(const PresentationDccGuiAdapter&) = delete;

    // Methods representing GUI event wiring (e.g., Swing button handlers in the real UI)
    void handleAdd(const PresentationCreateForm& form);
    void handleUpdate(const PresentationUpdateForm& form);
    void handleViewAll();
    void handleViewByLabel(const std::string& label);
    void handleDelete(std::int32_t id);

    // Rendering hook (GUI would bind to this)
    const PresentationDccViewModel& viewModel() const;

private:
    PresentationDccController& controller_;
    PresentationDccViewModel viewModel_{};
};

} // namespace Presentation