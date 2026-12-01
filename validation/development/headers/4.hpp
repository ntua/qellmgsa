#pragma once

#include <string>
#include <vector>
#include <memory>
#include <optional>
#include <cstdint>

namespace Data {

// ---------- Entities / DTOs ----------
class DataCoordinateGroupRecord final {
public:
    int id{0};                       // auto-generated identifier
    std::string label;               // user-defined label
    std::int64_t timestampUtc{0};     // assigned timestamp (e.g., epoch seconds)

    double x{0.0};
    double y{0.0};
    double r{0.0};
    double theta{0.0};               // radians (convention defined by business layer)

    DataCoordinateGroupRecord() = default;
    DataCoordinateGroupRecord(int id,
                              std::string label,
                              std::int64_t timestampUtc,
                              double x, double y,
                              double r, double theta);
};

// ---------- Data Access Abstractions ----------
class DataCoordinateGroupRepository final {
public:
    virtual ~DataCoordinateGroupRepository() = default;

    virtual int create(DataCoordinateGroupRecord& record) = 0; // returns generated id; may set timestamp
    virtual bool update(const DataCoordinateGroupRecord& record) = 0;
    virtual bool removeById(int id) = 0;

    virtual std::optional<DataCoordinateGroupRecord> findById(int id) = 0;
    virtual std::optional<DataCoordinateGroupRecord> findByLabel(const std::string& label) = 0;
    virtual std::vector<DataCoordinateGroupRecord> findAll() = 0;
};

// ---------- MySQL Infrastructure ----------
class DataMySqlConnection final {
public:
    DataMySqlConnection() = default;
    DataMySqlConnection(std::string host,
                        int port,
                        std::string database,
                        std::string user,
                        std::string password);

    void open();
    void close();
    bool isOpen() const;

    const std::string& host() const;
    int port() const;
    const std::string& database() const;
    const std::string& user() const;

private:
    std::string m_host;
    int m_port{3306};
    std::string m_database;
    std::string m_user;
    std::string m_password;
    bool m_open{false};
};

class DataMySqlCoordinateGroupRepository final : public DataCoordinateGroupRepository {
public:
    explicit DataMySqlCoordinateGroupRepository(std::shared_ptr<DataMySqlConnection> connection);
    ~DataMySqlCoordinateGroupRepository() override = default;

    int create(DataCoordinateGroupRecord& record) override;
    bool update(const DataCoordinateGroupRecord& record) override;
    bool removeById(int id) override;

    std::optional<DataCoordinateGroupRecord> findById(int id) override;
    std::optional<DataCoordinateGroupRecord> findByLabel(const std::string& label) override;
    std::vector<DataCoordinateGroupRecord> findAll() override;

private:
    std::shared_ptr<DataMySqlConnection> m_connection;
};

} // namespace Data

namespace Business {

// Forward declarations for cross-namespace dependencies
} // namespace Business

namespace Presentation {
// Forward declarations for cross-namespace dependencies
} // namespace Presentation

namespace Business {

// Forward declarations (cross-namespace)
namespace Data {
class DataCoordinateGroupRepository;
class DataCoordinateGroupRecord;
} // namespace Data

// ---------- Domain Models ----------
class BusinessCartesianCoord final {
public:
    double x{0.0};
    double y{0.0};

    BusinessCartesianCoord() = default;
    BusinessCartesianCoord(double x, double y);
};

class BusinessPolarCoord final {
public:
    double r{0.0};
    double theta{0.0}; // radians

    BusinessPolarCoord() = default;
    BusinessPolarCoord(double r, double theta);
};

class BusinessCoordinateGroup final {
public:
    int id{0};
    std::string label;
    std::int64_t timestampUtc{0};

    BusinessCartesianCoord cartesian;
    BusinessPolarCoord polar;

    BusinessCoordinateGroup() = default;
    BusinessCoordinateGroup(int id,
                            std::string label,
                            std::int64_t timestampUtc,
                            const BusinessCartesianCoord& cartesian,
                            const BusinessPolarCoord& polar);
};

// ---------- Conversion ----------
class BusinessCoordinateConverter final {
public:
    BusinessCoordinateConverter() = default;

    BusinessPolarCoord toPolar(const BusinessCartesianCoord& cart) const;
    BusinessCartesianCoord toCartesian(const BusinessPolarCoord& pol) const;
};

// ---------- Validation ----------
class BusinessCoordinateValidator final {
public:
    BusinessCoordinateValidator() = default;

    bool isValidLabel(const std::string& label) const;
    bool isValidCartesian(const BusinessCartesianCoord& cart) const;
    bool isValidPolar(const BusinessPolarCoord& pol) const;
};

// ---------- Application Service (Use Cases) ----------
class BusinessCoordinateGroupService final {
public:
    BusinessCoordinateGroupService(std::shared_ptr<Data::DataCoordinateGroupRepository> repository,
                                   BusinessCoordinateConverter converter,
                                   BusinessCoordinateValidator validator);

    // Create: provide either cartesian or polar; service converts to the other.
    BusinessCoordinateGroup createFromCartesian(const std::string& label, const BusinessCartesianCoord& cart);
    BusinessCoordinateGroup createFromPolar(const std::string& label, const BusinessPolarCoord& pol);

    // Retrieve
    std::optional<BusinessCoordinateGroup> getByLabel(const std::string& label);
    std::vector<BusinessCoordinateGroup> getAll();

    // Modify (update label and/or coordinates; service ensures both representations are consistent)
    bool updateFromCartesian(int id, const std::string& newLabel, const BusinessCartesianCoord& cart);
    bool updateFromPolar(int id, const std::string& newLabel, const BusinessPolarCoord& pol);

    // Delete
    bool deleteById(int id);

private:
    std::shared_ptr<Data::DataCoordinateGroupRepository> m_repository;
    BusinessCoordinateConverter m_converter;
    BusinessCoordinateValidator m_validator;

private:
    BusinessCoordinateGroup mapToDomain(const Data::DataCoordinateGroupRecord& record) const;
    Data::DataCoordinateGroupRecord mapToRecord(const BusinessCoordinateGroup& group) const;
};

} // namespace Business

namespace Presentation {

// Forward declarations (cross-namespace)
namespace Business {
class BusinessCoordinateGroupService;
class BusinessCoordinateGroup;
class BusinessCartesianCoord;
class BusinessPolarCoord;
} // namespace Business

// ---------- View Models ----------
class PresentationCoordinateGroupViewModel final {
public:
    int id{0};
    std::string label;
    std::string timestampText;

    double x{0.0};
    double y{0.0};
    double r{0.0};
    double theta{0.0};

    PresentationCoordinateGroupViewModel() = default;
};

// ---------- UI Abstractions (Swing-backed in actual frontend) ----------
class PresentationCoordinateGroupView final {
public:
    virtual ~PresentationCoordinateGroupView() = default;

    virtual void showMessage(const std::string& text) = 0;
    virtual void showError(const std::string& text) = 0;

    virtual void setGroups(const std::vector<PresentationCoordinateGroupViewModel>& groups) = 0;
    virtual void setSelectedGroup(const PresentationCoordinateGroupViewModel& group) = 0;

    virtual std::string getInputLabel() const = 0;

    // Inputs for either coordinate type
    virtual bool hasCartesianInput() const = 0;
    virtual double getInputX() const = 0;
    virtual double getInputY() const = 0;

    virtual bool hasPolarInput() const = 0;
    virtual double getInputR() const = 0;
    virtual double getInputTheta() const = 0;

    virtual int getSelectedGroupId() const = 0;
};

// ---------- Controller / Presenter ----------
class PresentationCoordinateGroupController final {
public:
    PresentationCoordinateGroupController(std::shared_ptr<PresentationCoordinateGroupView> view,
                                          std::shared_ptr<Business::BusinessCoordinateGroupService> service);

    // UI actions
    void onCreateRequested();
    void onRefreshAllRequested();
    void onSearchByLabelRequested(const std::string& label);
    void onSelectGroupRequested(int id);
    void onUpdateRequested();
    void onDeleteRequested();

private:
    std::shared_ptr<PresentationCoordinateGroupView> m_view;
    std::shared_ptr<Business::BusinessCoordinateGroupService> m_service;

private:
    PresentationCoordinateGroupViewModel toViewModel(const Business::BusinessCoordinateGroup& group) const;
    std::vector<PresentationCoordinateGroupViewModel> toViewModels(const std::vector<Business::BusinessCoordinateGroup>& groups) const;
};

// ---------- Application Composition Root ----------
class PresentationDccApplication final {
public:
    PresentationDccApplication() = default;

    void run();

    void setView(std::shared_ptr<PresentationCoordinateGroupView> view);
    void setController(std::shared_ptr<PresentationCoordinateGroupController> controller);

private:
    std::shared_ptr<PresentationCoordinateGroupView> m_view;
    std::shared_ptr<PresentationCoordinateGroupController> m_controller;
};

} // namespace Presentation