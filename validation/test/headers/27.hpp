#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <optional>
#include <chrono>

namespace Data {

// ---------- Value Objects (Data Tier) ----------
struct DataCartesianCoord final {
    double x{0.0};
    double y{0.0};
};

struct DataPolarCoord final {
    double r{0.0};
    double theta{0.0};
};

// ---------- Persistence Model (Data Tier) ----------
class DataCoordinateGroupRecord final {
public:
    using Id = std::int64_t;
    using Timestamp = std::chrono::system_clock::time_point;

private:
    Id id_{0};
    Timestamp createdAt_{};
    std::string label_{};
    DataCartesianCoord cart_{};
    DataPolarCoord polar_{};

public:
    DataCoordinateGroupRecord() = default;
    DataCoordinateGroupRecord(Id id,
                              Timestamp createdAt,
                              std::string label,
                              DataCartesianCoord cart,
                              DataPolarCoord polar);

    Id id() const;
    const Timestamp& createdAt() const;
    const std::string& label() const;
    const DataCartesianCoord& cartesian() const;
    const DataPolarCoord& polar() const;

    void setLabel(std::string label);
    void setCartesian(DataCartesianCoord cart);
    void setPolar(DataPolarCoord polar);
};

// ---------- Data Access Abstractions (Data Tier) ----------
class DataDbConnection final {
private:
    std::string host_;
    std::uint16_t port_{0};
    std::string database_;
    std::string user_;
    std::string password_;
    bool connected_{false};

public:
    DataDbConnection(std::string host,
                     std::uint16_t port,
                     std::string database,
                     std::string user,
                     std::string password);

    bool connect();
    void disconnect();
    bool isConnected() const;

    const std::string& host() const;
    std::uint16_t port() const;
    const std::string& database() const;
};

class DataCoordinateGroupRepository final {
private:
    DataDbConnection& connection_;

public:
    explicit DataCoordinateGroupRepository(DataDbConnection& connection);

    // Create
    DataCoordinateGroupRecord::Id insert(const DataCoordinateGroupRecord& record);

    // Read
    std::vector<DataCoordinateGroupRecord> findAll() const;
    std::vector<DataCoordinateGroupRecord> findByLabel(const std::string& label) const;
    std::optional<DataCoordinateGroupRecord> findById(DataCoordinateGroupRecord::Id id) const;

    // Update
    bool update(const DataCoordinateGroupRecord& record);

    // Delete
    bool removeById(DataCoordinateGroupRecord::Id id);
};

} // namespace Data

namespace Business {

// Forward declarations for cross-namespace dependencies
class BusinessCoordinateGroupService;
class BusinessInputValidator;
class BusinessCoordinateConverter;

// ---------- Business Domain Model (Business Tier) ----------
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
    using Id = std::int64_t;
    using Timestamp = std::chrono::system_clock::time_point;

private:
    Id id_{0};
    Timestamp createdAt_{};
    std::string label_{};
    BusinessCartesianCoord cart_{};
    BusinessPolarCoord polar_{};

public:
    BusinessCoordinateGroup() = default;
    BusinessCoordinateGroup(Id id,
                            Timestamp createdAt,
                            std::string label,
                            BusinessCartesianCoord cart,
                            BusinessPolarCoord polar);

    Id id() const;
    const Timestamp& createdAt() const;
    const std::string& label() const;
    const BusinessCartesianCoord& cartesian() const;
    const BusinessPolarCoord& polar() const;

    void setLabel(std::string label);
    void setCartesian(BusinessCartesianCoord cart);
    void setPolar(BusinessPolarCoord polar);
};

// ---------- DTOs / Requests (Business Tier) ----------
class BusinessCreateGroupRequest final {
private:
    BusinessCoordinateType sourceType_{BusinessCoordinateType::Cartesian};
    std::string label_{};
    BusinessCartesianCoord cartInput_{};
    BusinessPolarCoord polarInput_{};

public:
    BusinessCreateGroupRequest() = default;

    BusinessCoordinateType sourceType() const;
    const std::string& label() const;
    const BusinessCartesianCoord& cartesianInput() const;
    const BusinessPolarCoord& polarInput() const;

    void setSourceType(BusinessCoordinateType type);
    void setLabel(std::string label);
    void setCartesianInput(BusinessCartesianCoord cart);
    void setPolarInput(BusinessPolarCoord polar);
};

class BusinessModifyGroupRequest final {
private:
    BusinessCoordinateGroup::Id id_{0};
    BusinessCoordinateType sourceType_{BusinessCoordinateType::Cartesian};
    std::string newLabel_{};
    BusinessCartesianCoord cartInput_{};
    BusinessPolarCoord polarInput_{};

public:
    BusinessModifyGroupRequest() = default;

    BusinessCoordinateGroup::Id id() const;
    BusinessCoordinateType sourceType() const;
    const std::string& newLabel() const;
    const BusinessCartesianCoord& cartesianInput() const;
    const BusinessPolarCoord& polarInput() const;

    void setId(BusinessCoordinateGroup::Id id);
    void setSourceType(BusinessCoordinateType type);
    void setNewLabel(std::string label);
    void setCartesianInput(BusinessCartesianCoord cart);
    void setPolarInput(BusinessPolarCoord polar);
};

// ---------- Business Services (Business Tier) ----------
class BusinessCoordinateConverter final {
public:
    BusinessCoordinateConverter() = default;

    BusinessPolarCoord toPolar(const BusinessCartesianCoord& cart) const;
    BusinessCartesianCoord toCartesian(const BusinessPolarCoord& polar) const;
};

class BusinessInputValidator final {
public:
    BusinessInputValidator() = default;

    bool isValidLabel(const std::string& label) const;
    bool isValidCartesian(const BusinessCartesianCoord& cart) const;
    bool isValidPolar(const BusinessPolarCoord& polar) const;
};

class BusinessCoordinateGroupMapper final {
public:
    BusinessCoordinateGroupMapper() = default;

    // Map between Business model and Data record
    Data::DataCoordinateGroupRecord toDataRecord(const BusinessCoordinateGroup& group) const;
    BusinessCoordinateGroup toBusinessGroup(const Data::DataCoordinateGroupRecord& record) const;
};

class BusinessCoordinateGroupService final {
private:
    Data::DataCoordinateGroupRepository& repository_;
    BusinessCoordinateConverter converter_;
    BusinessInputValidator validator_;
    BusinessCoordinateGroupMapper mapper_;

public:
    explicit BusinessCoordinateGroupService(Data::DataCoordinateGroupRepository& repository);

    // Use Case 1: Create
    std::optional<BusinessCoordinateGroup> createGroup(const BusinessCreateGroupRequest& request);

    // Use Case 2: Modify
    std::optional<BusinessCoordinateGroup> modifyGroup(const BusinessModifyGroupRequest& request);

    // Use Case 3: View All
    std::vector<BusinessCoordinateGroup> viewAllGroups() const;

    // Use Case 4: View By Label
    std::vector<BusinessCoordinateGroup> viewGroupsByLabel(const std::string& label) const;

    // Use Case 5: Delete
    bool deleteGroup(BusinessCoordinateGroup::Id id);
};

} // namespace Business

namespace Presentation {

// Forward declarations for cross-namespace dependencies
class PresentationMainWindow;
class PresentationController;
class PresentationFormModel;
class PresentationListModel;
class PresentationMessageDialog;

// ---------- Presentation Models (Presentation Tier) ----------
class PresentationFormModel final {
private:
    Business::BusinessCoordinateType sourceType_{Business::BusinessCoordinateType::Cartesian};
    std::string label_{};
    std::string xText_{};
    std::string yText_{};
    std::string rText_{};
    std::string thetaText_{};

public:
    PresentationFormModel() = default;

    Business::BusinessCoordinateType sourceType() const;
    const std::string& label() const;

    const std::string& xText() const;
    const std::string& yText() const;
    const std::string& rText() const;
    const std::string& thetaText() const;

    void setSourceType(Business::BusinessCoordinateType type);
    void setLabel(std::string label);

    void setXText(std::string x);
    void setYText(std::string y);
    void setRText(std::string r);
    void setThetaText(std::string theta);
};

class PresentationListItem final {
private:
    std::int64_t id_{0};
    std::string label_{};
    std::string createdAtText_{};
    std::string cartText_{};
    std::string polarText_{};

public:
    PresentationListItem() = default;
    PresentationListItem(std::int64_t id,
                         std::string label,
                         std::string createdAtText,
                         std::string cartText,
                         std::string polarText);

    std::int64_t id() const;
    const std::string& label() const;
    const std::string& createdAtText() const;
    const std::string& cartText() const;
    const std::string& polarText() const;
};

class PresentationListModel final {
private:
    std::vector<PresentationListItem> items_;

public:
    PresentationListModel() = default;

    const std::vector<PresentationListItem>& items() const;
    void setItems(std::vector<PresentationListItem> items);
    void clear();
};

// ---------- Presentation Utilities (Presentation Tier) ----------
class PresentationMessageDialog final {
public:
    PresentationMessageDialog() = default;

    void showError(const std::string& message) const;
    void showInfo(const std::string& message) const;
};

class PresentationInputParser final {
public:
    PresentationInputParser() = default;

    std::optional<double> parseDouble(const std::string& text) const;
};

// ---------- Controller + View (Presentation Tier) ----------
class PresentationController final {
private:
    Business::BusinessCoordinateGroupService& service_;
    PresentationInputParser parser_;
    PresentationMessageDialog dialog_;

public:
    explicit PresentationController(Business::BusinessCoordinateGroupService& service);

    // UI actions corresponding to use cases
    void onAddRequested(const PresentationFormModel& form, PresentationListModel& listModel);
    void onUpdateRequested(std::int64_t selectedId, const PresentationFormModel& form, PresentationListModel& listModel);
    void onViewAllRequested(PresentationListModel& listModel);
    void onViewByLabelRequested(const std::string& label, PresentationListModel& listModel);
    void onDeleteRequested(std::int64_t selectedId, PresentationListModel& listModel);
};

class PresentationMainWindow final {
private:
    PresentationController& controller_;
    PresentationFormModel formModel_;
    PresentationListModel listModel_;

public:
    explicit PresentationMainWindow(PresentationController& controller);

    // Simulated GUI lifecycle hooks
    void show();
    void refreshList();

    // Access to models (for binding in a real GUI)
    PresentationFormModel& formModel();
    PresentationListModel& listModel() ;
    const PresentationFormModel& formModel() const;
    const PresentationListModel& listModel() const;
};

} // namespace Presentation

// ---------- Cross-namespace association notes (expressed via member references) ----------
// Presentation::PresentationController --> Business::BusinessCoordinateGroupService (uses)
// Business::BusinessCoordinateGroupService --> Data::DataCoordinateGroupRepository (uses)
// Data::DataCoordinateGroupRepository --> Data::DataDbConnection (has-a reference)