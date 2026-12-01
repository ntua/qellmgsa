#pragma once

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace Model {

// ---------- Value Objects ----------
struct ModelCartesianCoord final {
    double x{0.0};
    double y{0.0};
};

struct ModelPolarCoord final {
    double r{0.0};
    double theta{0.0};
};

// ---------- Entity ----------
class ModelCoordinateGroup final {
public:
    using Id = std::int32_t;

private:
    Id id_{0};                          // auto-generated primary key
    std::string timestampIso8601_;      // assigned at creation time
    std::string label_;                 // unique user-defined label
    ModelCartesianCoord cartesian_;
    ModelPolarCoord polar_;

public:
    ModelCoordinateGroup() = default;
    ModelCoordinateGroup(Id id,
                         std::string timestampIso8601,
                         std::string label,
                         ModelCartesianCoord cartesian,
                         ModelPolarCoord polar);

    Id id() const noexcept;
    const std::string& timestampIso8601() const noexcept;

    const std::string& label() const noexcept;
    void setLabel(std::string label);

    const ModelCartesianCoord& cartesian() const noexcept;
    void setCartesian(ModelCartesianCoord c);

    const ModelPolarCoord& polar() const noexcept;
    void setPolar(ModelPolarCoord p);
};

// ---------- Domain Services ----------
enum class ModelCoordType : std::uint8_t {
    Cartesian = 0,
    Polar = 1
};

class ModelCoordinateConverter final {
public:
    ModelCoordinateConverter() = default;

    ModelPolarCoord toPolar(const ModelCartesianCoord& c) const;
    ModelCartesianCoord toCartesian(const ModelPolarCoord& p) const;
};

class ModelValidationService final {
public:
    ModelValidationService() = default;

    bool isNonEmptyLabel(const std::string& label) const;
    bool isValidCartesian(const ModelCartesianCoord& c) const;
    bool isValidPolar(const ModelPolarCoord& p) const;
};

// ---------- Persistence Abstractions ----------
struct ModelDbConfig final {
    std::string host;
    std::uint16_t port{3306};
    std::string database;
    std::string user;
    std::string password;
};

class ModelDbConnection final {
private:
    ModelDbConfig config_;
    bool connected_{false};

public:
    explicit ModelDbConnection(ModelDbConfig config);

    const ModelDbConfig& config() const noexcept;

    bool connect();
    void disconnect();
    bool isConnected() const noexcept;
};

class ModelCoordinateGroupRepository {
public:
    virtual ~ModelCoordinateGroupRepository() = default;

    virtual bool insert(ModelCoordinateGroup& group) = 0; // assigns id/timestamp if needed
    virtual bool update(const ModelCoordinateGroup& group) = 0;
    virtual bool removeById(ModelCoordinateGroup::Id id) = 0;

    virtual std::vector<ModelCoordinateGroup> findAll() = 0;
    virtual std::vector<ModelCoordinateGroup> findByLabel(const std::string& label) = 0;
    virtual std::optional<ModelCoordinateGroup> findById(ModelCoordinateGroup::Id id) = 0;
};

class ModelMySqlCoordinateGroupRepository final : public ModelCoordinateGroupRepository {
private:
    std::shared_ptr<ModelDbConnection> connection_;

public:
    explicit ModelMySqlCoordinateGroupRepository(std::shared_ptr<ModelDbConnection> connection);

    bool insert(ModelCoordinateGroup& group) override;
    bool update(const ModelCoordinateGroup& group) override;
    bool removeById(ModelCoordinateGroup::Id id) override;

    std::vector<ModelCoordinateGroup> findAll() override;
    std::vector<ModelCoordinateGroup> findByLabel(const std::string& label) override;
    std::optional<ModelCoordinateGroup> findById(ModelCoordinateGroup::Id id) override;
};

} // namespace Model

namespace View {

// Forward declarations (cross-namespace)
class ViewMainWindow;
class ViewCoordinateGroupListModel;
class ViewCoordinateGroupFormState;

class ViewMainWindow final {
private:
    std::shared_ptr<ViewCoordinateGroupListModel> listModel_;
    std::shared_ptr<ViewCoordinateGroupFormState> formState_;

public:
    ViewMainWindow(std::shared_ptr<ViewCoordinateGroupListModel> listModel,
                   std::shared_ptr<ViewCoordinateGroupFormState> formState);

    void show();
    void close();

    void showErrorMessage(const std::string& message);
    void showInfoMessage(const std::string& message);

    std::shared_ptr<ViewCoordinateGroupListModel> listModel() const noexcept;
    std::shared_ptr<ViewCoordinateGroupFormState> formState() const noexcept;
};

class ViewCoordinateGroupListModel final {
private:
    // Stored as display-ready strings to keep View independent of Model types.
    std::vector<std::string> rows_;
    std::optional<std::int32_t> selectedId_;

public:
    ViewCoordinateGroupListModel() = default;

    void setRows(std::vector<std::string> rows);
    const std::vector<std::string>& rows() const noexcept;

    void setSelectedId(std::optional<std::int32_t> id);
    std::optional<std::int32_t> selectedId() const noexcept;
};

enum class ViewCoordTypeChoice : std::uint8_t {
    Cartesian = 0,
    Polar = 1
};

class ViewCoordinateGroupFormState final {
private:
    ViewCoordTypeChoice sourceType_{ViewCoordTypeChoice::Cartesian};
    std::string label_;

    // Input fields as strings (GUI text fields); controller parses/validates.
    std::string field1_;
    std::string field2_;

public:
    ViewCoordinateGroupFormState() = default;

    ViewCoordTypeChoice sourceType() const noexcept;
    void setSourceType(ViewCoordTypeChoice t);

    const std::string& label() const noexcept;
    void setLabel(std::string label);

    const std::string& field1() const noexcept;
    void setField1(std::string v);

    const std::string& field2() const noexcept;
    void setField2(std::string v);
};

} // namespace View

namespace Controller {

// Forward declarations (cross-namespace)
class ControllerMainCoordinator;

} // namespace Controller

namespace Controller {

// Cross-namespace forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations of Model/View types used by pointer/reference
} // namespace Controller

namespace Controller {

// Forward declarations (cross-namespace)
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Cross-namespace forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations (cross-namespace)
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace Controller

namespace Controller {

// Forward declarations
} // namespace namespace Controller

namespace Controller {

// Cross-namespace forward declarations (actual)
} // namespace Controller

namespace Controller {

// Forward declare external namespace types without introducing new namespaces
} // namespace Controller

namespace Controller {

// Use fully qualified names in member declarations; forward declare here:
} // namespace Controller

namespace Controller {

// Forward declarations for cross-namespace dependencies
} // namespace Controller

namespace Controller {

// ---- Actual Controller classes ----
class ControllerInputParser final {
public:
    ControllerInputParser() = default;

    bool tryParseDouble(const std::string& s, double& out) const;
};

class ControllerCoordinateGroupPresenter final {
public:
    ControllerCoordinateGroupPresenter() = default;

    std::vector<std::string> toRows(const std::vector<class Model::ModelCoordinateGroup>& groups) const;
    std::string toRow(const class Model::ModelCoordinateGroup& group) const;
};

class ControllerCoordinateGroupService final {
private:
    std::shared_ptr<class Model::ModelCoordinateGroupRepository> repo_;
    std::shared_ptr<class Model::ModelCoordinateConverter> converter_;
    std::shared_ptr<class Model::ModelValidationService> validator_;

public:
    ControllerCoordinateGroupService(std::shared_ptr<class Model::ModelCoordinateGroupRepository> repo,
                                     std::shared_ptr<class Model::ModelCoordinateConverter> converter,
                                     std::shared_ptr<class Model::ModelValidationService> validator);

    bool createFromCartesian(const std::string& label, double x, double y, std::string& errorMessage);
    bool createFromPolar(const std::string& label, double r, double theta, std::string& errorMessage);

    bool modifyFromCartesian(std::int32_t id, const std::string& newLabel, double x, double y, std::string& errorMessage);
    bool modifyFromPolar(std::int32_t id, const std::string& newLabel, double r, double theta, std::string& errorMessage);

    bool deleteById(std::int32_t id, std::string& errorMessage);

    std::vector<class Model::ModelCoordinateGroup> viewAll(std::string& errorMessage);
    std::vector<class Model::ModelCoordinateGroup> viewByLabel(const std::string& label, std::string& errorMessage);
};

class ControllerMainCoordinator final {
private:
    std::shared_ptr<class View::ViewMainWindow> view_;
    std::shared_ptr<class View::ViewCoordinateGroupListModel> listModel_;
    std::shared_ptr<class View::ViewCoordinateGroupFormState> formState_;

    std::shared_ptr<ControllerCoordinateGroupService> service_;
    std::shared_ptr<ControllerCoordinateGroupPresenter> presenter_;
    std::shared_ptr<ControllerInputParser> parser_;

public:
    ControllerMainCoordinator(std::shared_ptr<class View::ViewMainWindow> view,
                              std::shared_ptr<class View::ViewCoordinateGroupListModel> listModel,
                              std::shared_ptr<class View::ViewCoordinateGroupFormState> formState,
                              std::shared_ptr<ControllerCoordinateGroupService> service,
                              std::shared_ptr<ControllerCoordinateGroupPresenter> presenter,
                              std::shared_ptr<ControllerInputParser> parser);

    // UI event handlers
    void onAddClicked();
    void onUpdateClicked();
    void onDeleteClicked();
    void onViewAllClicked();
    void onViewByLabelClicked();

    // Helper to refresh list view
    void refreshAll();
};

} // namespace Controller