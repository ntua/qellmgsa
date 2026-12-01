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
    std::int64_t id{0}; // auto-generated primary key
    std::chrono::system_clock::time_point createdAt{};
    std::string label; // unique user-defined label
    DataCartesianCoord cartesian{};
    DataPolarCoord polar{};
};

// ---------- Persistence Abstractions ----------
class DataDbConnection final {
public:
    DataDbConnection() = default;
    ~DataDbConnection() = default;

    DataDbConnection(const DataDbConnection&) = delete;
    DataDbConnection& operator=(const DataDbConnection&) = delete;

    DataDbConnection(DataDbConnection&&) noexcept = default;
    DataDbConnection& operator=(DataDbConnection&&) noexcept = default;

    void configureTcpIp(const std::string& host, std::uint16_t port);
    void configureCredentials(const std::string& user, const std::string& password);
    void configureDatabase(const std::string& databaseName);

    bool connect();
    void disconnect();
    bool isConnected() const;

private:
    std::string host_;
    std::uint16_t port_{0};
    std::string user_;
    std::string password_;
    std::string databaseName_;
    bool connected_{false};
};

class DataCoordinateGroupRepository final {
public:
    explicit DataCoordinateGroupRepository(DataDbConnection& connection);
    ~DataCoordinateGroupRepository() = default;

    // Create
    DataCoordinateGroupRecord insert(const DataCoordinateGroupRecord& record);

    // Read
    std::vector<DataCoordinateGroupRecord> findAll() const;
    std::optional<DataCoordinateGroupRecord> findById(std::int64_t id) const;
    std::vector<DataCoordinateGroupRecord> findByLabel(const std::string& label) const;

    // Update
    bool update(std::int64_t id, const DataCoordinateGroupRecord& newRecord);

    // Delete
    bool remove(std::int64_t id);

private:
    DataDbConnection& connection_;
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
    BusinessCoordinateGroup(std::int64_t id,
                            std::chrono::system_clock::time_point createdAt,
                            std::string label,
                            BusinessCartesianCoord cartesian,
                            BusinessPolarCoord polar);

    std::int64_t id() const;
    std::chrono::system_clock::time_point createdAt() const;
    const std::string& label() const;
    const BusinessCartesianCoord& cartesian() const;
    const BusinessPolarCoord& polar() const;

    void setLabel(const std::string& label);
    void setCartesian(const BusinessCartesianCoord& cartesian);
    void setPolar(const BusinessPolarCoord& polar);

private:
    std::int64_t id_{0};
    std::chrono::system_clock::time_point createdAt_{};
    std::string label_;
    BusinessCartesianCoord cartesian_{};
    BusinessPolarCoord polar_{};
};

// ---------- DTOs / Requests ----------
struct BusinessCreateGroupRequest final {
    BusinessCoordinateType sourceType{BusinessCoordinateType::Cartesian};
    std::string label;
    double a{0.0}; // x or r
    double b{0.0}; // y or theta
};

struct BusinessModifyGroupRequest final {
    std::int64_t id{0};
    BusinessCoordinateType sourceType{BusinessCoordinateType::Cartesian};
    std::string newLabel;
    double a{0.0}; // x or r
    double b{0.0}; // y or theta
};

// ---------- Conversion ----------
class BusinessCoordinateConverter final {
public:
    BusinessCoordinateConverter() = default;
    ~BusinessCoordinateConverter() = default;

    BusinessPolarCoord toPolar(const BusinessCartesianCoord& cart) const;
    BusinessCartesianCoord toCartesian(const BusinessPolarCoord& polar) const;
};

// ---------- Validation / Errors ----------
class BusinessInputValidator final {
public:
    BusinessInputValidator() = default;
    ~BusinessInputValidator() = default;

    bool isLabelValid(const std::string& label) const;
    bool isCartesianValid(const BusinessCartesianCoord& cart) const;
    bool isPolarValid(const BusinessPolarCoord& polar) const;
};

class BusinessServiceError final {
public:
    BusinessServiceError() = default;
    explicit BusinessServiceError(std::string message);

    const std::string& message() const;

private:
    std::string message_;
};

// ---------- Service Layer ----------
class BusinessCoordinateGroupService final {
public:
    BusinessCoordinateGroupService(Data::DataCoordinateGroupRepository& repository,
                                   BusinessCoordinateConverter& converter,
                                   BusinessInputValidator& validator);
    ~BusinessCoordinateGroupService() = default;

    // Use Case 1: Create Coordinate Group
    std::optional<BusinessCoordinateGroup> createGroup(const BusinessCreateGroupRequest& request,
                                                      std::optional<BusinessServiceError>& errorOut);

    // Use Case 2: Modify Coordinate Group
    bool modifyGroup(const BusinessModifyGroupRequest& request,
                     std::optional<BusinessServiceError>& errorOut);

    // Use Case 3: View All Coordinate Groups
    std::vector<BusinessCoordinateGroup> viewAllGroups(std::optional<BusinessServiceError>& errorOut) const;

    // Use Case 4: View Coordinate Groups by Label
    std::vector<BusinessCoordinateGroup> viewGroupsByLabel(const std::string& label,
                                                           std::optional<BusinessServiceError>& errorOut) const;

    // Use Case 5: Delete Coordinate Group
    bool deleteGroup(std::int64_t id, std::optional<BusinessServiceError>& errorOut);

private:
    Data::DataCoordinateGroupRepository& repository_;
    BusinessCoordinateConverter& converter_;
    BusinessInputValidator& validator_;

    BusinessCoordinateGroup mapFromRecord(const Data::DataCoordinateGroupRecord& record) const;
    Data::DataCoordinateGroupRecord mapToRecordForInsert(const BusinessCoordinateGroup& group) const;
    Data::DataCoordinateGroupRecord mapToRecordForUpdate(const BusinessCoordinateGroup& group) const;
};

} // namespace Business

namespace Presentation {

// Forward declarations for cross-namespace dependencies
class PresentationMainWindow;
class PresentationController;

// ---------- View Models ----------
struct PresentationCoordinateGroupViewModel final {
    std::int64_t id{0};
    std::string createdAtIso; // formatted timestamp for UI
    std::string label;

    // Display-friendly values
    double x{0.0};
    double y{0.0};
    double r{0.0};
    double theta{0.0};
};

struct PresentationStatusMessage final {
    bool isError{false};
    std::string text;
};

// ---------- Controller ----------
class PresentationController final {
public:
    explicit PresentationController(Business::BusinessCoordinateGroupService& service);
    ~PresentationController() = default;

    // UI actions corresponding to use cases
    PresentationStatusMessage onAddClicked(Business::BusinessCoordinateType sourceType,
                                          const std::string& label,
                                          double a,
                                          double b);

    PresentationStatusMessage onUpdateClicked(std::int64_t id,
                                             Business::BusinessCoordinateType sourceType,
                                             const std::string& newLabel,
                                             double a,
                                             double b);

    std::vector<PresentationCoordinateGroupViewModel> onViewAllClicked(PresentationStatusMessage& statusOut) const;

    std::vector<PresentationCoordinateGroupViewModel> onViewByLabelClicked(const std::string& label,
                                                                           PresentationStatusMessage& statusOut) const;

    PresentationStatusMessage onDeleteClicked(std::int64_t id);

private:
    Business::BusinessCoordinateGroupService& service_;

    PresentationCoordinateGroupViewModel toViewModel(const Business::BusinessCoordinateGroup& group) const;
    std::string formatIsoTime(std::chrono::system_clock::time_point tp) const;
};

// ---------- GUI Shell (Swing in SRS; represented as abstract UI boundary here) ----------
class PresentationMainWindow final {
public:
    explicit PresentationMainWindow(PresentationController& controller);
    ~PresentationMainWindow() = default;

    void show();
    void close();

    // Methods representing UI events wiring (no implementation here)
    void bindAddAction();
    void bindUpdateAction();
    void bindViewAllAction();
    void bindViewByLabelAction();
    void bindDeleteAction();

    // Methods representing UI rendering
    void renderGroupList(const std::vector<PresentationCoordinateGroupViewModel>& groups);
    void renderStatus(const PresentationStatusMessage& status);

private:
    PresentationController& controller_;
};

} // namespace Presentation