#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <optional>
#include <memory>

namespace Model {

// ---- Value Objects ----
struct ModelCartesianCoord final {
    double x{0.0};
    double y{0.0};
};

struct ModelPolarCoord final {
    double r{0.0};
    double theta{0.0};
};

enum class ModelCoordType : std::uint8_t {
    Cartesian = 0,
    Polar = 1
};

// ---- Entity ----
class ModelCoordinateGroup final {
public:
    using IdType = std::int64_t;

private:
    IdType id_{0};
    std::int64_t createdAtEpochMs_{0};
    std::string label_;
    ModelCartesianCoord cartesian_{};
    ModelPolarCoord polar_{};

public:
    ModelCoordinateGroup() = default;
    ModelCoordinateGroup(IdType id,
                         std::int64_t createdAtEpochMs,
                         std::string label,
                         const ModelCartesianCoord& cartesian,
                         const ModelPolarCoord& polar);

    IdType id() const noexcept;
    std::int64_t createdAtEpochMs() const noexcept;

    const std::string& label() const noexcept;
    void setLabel(std::string label);

    const ModelCartesianCoord& cartesian() const noexcept;
    void setCartesian(const ModelCartesianCoord& c);

    const ModelPolarCoord& polar() const noexcept;
    void setPolar(const ModelPolarCoord& p);
};

// ---- Conversion Service ----
class ModelCoordinateConverter final {
public:
    ModelCoordinateConverter() = default;

    ModelPolarCoord toPolar(const ModelCartesianCoord& cartesian) const;
    ModelCartesianCoord toCartesian(const ModelPolarCoord& polar) const;
};

// ---- Persistence Abstractions ----
struct ModelDbConfig final {
    std::string host;
    std::uint16_t port{3306};
    std::string database;
    std::string username;
    std::string password;
};

class ModelDbConnection final {
private:
    ModelDbConfig config_;
    bool connected_{false};

public:
    explicit ModelDbConnection(ModelDbConfig config);

    bool connect();
    void disconnect();
    bool isConnected() const noexcept;

    const ModelDbConfig& config() const noexcept;
};

class ModelCoordinateGroupRepository final {
private:
    std::shared_ptr<ModelDbConnection> db_;

public:
    explicit ModelCoordinateGroupRepository(std::shared_ptr<ModelDbConnection> db);

    // Create: returns generated ID
    ModelCoordinateGroup::IdType insert(const ModelCoordinateGroup& group);

    // Update/Delete
    bool update(const ModelCoordinateGroup& group);
    bool removeById(ModelCoordinateGroup::IdType id);

    // Read
    std::vector<ModelCoordinateGroup> findAll() const;
    std::vector<ModelCoordinateGroup> findByLabel(const std::string& label) const;
    std::optional<ModelCoordinateGroup> findById(ModelCoordinateGroup::IdType id) const;

    bool labelExists(const std::string& label) const;
};

} // namespace Model

namespace View {

// Forward declarations for cross-namespace dependencies
class ViewMainWindow;
class ViewCoordinateGroupListView;
class ViewCoordinateGroupFormView;
class ViewMessageDialog;

} // namespace View

namespace Controller {

// Forward declarations for cross-namespace dependencies
class ControllerCoordinateGroupController;

} // namespace Controller

namespace View {

// Forward declarations (cross-namespace)
namespace Controller {
    class ControllerCoordinateGroupController;
}

// ---- DTOs used by View <-> Controller boundary ----
struct ViewCoordinateGroupRow final {
    std::int64_t id{0};
    std::string label;
    std::int64_t createdAtEpochMs{0};
    double x{0.0};
    double y{0.0};
    double r{0.0};
    double theta{0.0};
};

struct ViewCoordinateGroupFormData final {
    std::string label;
    std::uint8_t sourceType{0}; // 0=Cartesian, 1=Polar (kept view-friendly)
    double a{0.0};              // x or r
    double b{0.0};              // y or theta
};

// ---- View Interfaces / Widgets ----
class ViewMessageDialog final {
public:
    ViewMessageDialog() = default;

    void showError(const std::string& message);
    void showInfo(const std::string& message);
};

class ViewCoordinateGroupFormView final {
private:
    ViewCoordinateGroupFormData data_{};

public:
    ViewCoordinateGroupFormView() = default;

    void setFormData(const ViewCoordinateGroupFormData& data);
    ViewCoordinateGroupFormData getFormData() const;

    void clear();
};

class ViewCoordinateGroupListView final {
private:
    std::vector<ViewCoordinateGroupRow> rows_;
    std::optional<std::int64_t> selectedId_{};

public:
    ViewCoordinateGroupListView() = default;

    void setRows(const std::vector<ViewCoordinateGroupRow>& rows);
    const std::vector<ViewCoordinateGroupRow>& rows() const noexcept;

    void setSelectedId(std::optional<std::int64_t> id);
    std::optional<std::int64_t> selectedId() const noexcept;
};

class ViewMainWindow final {
private:
    std::shared_ptr<Controller::ControllerCoordinateGroupController> controller_;

    ViewCoordinateGroupFormView formView_;
    ViewCoordinateGroupListView listView_;
    ViewMessageDialog dialog_;

    std::string labelFilter_;

public:
    ViewMainWindow() = default;

    void setController(std::shared_ptr<Controller::ControllerCoordinateGroupController> controller);

    // Access to subviews
    ViewCoordinateGroupFormView& formView() noexcept;
    ViewCoordinateGroupListView& listView() noexcept;
    ViewMessageDialog& dialog() noexcept;

    // UI state
    void setLabelFilter(std::string label);
    const std::string& labelFilter() const noexcept;

    // UI event hooks (called by GUI framework)
    void onAddClicked();
    void onUpdateClicked();
    void onDeleteClicked();
    void onViewAllClicked();
    void onViewByLabelClicked();
    void onListSelectionChanged(std::optional<std::int64_t> selectedId);
};

} // namespace View

namespace Controller {

// Forward declarations for cross-namespace dependencies
namespace Model {
    class ModelCoordinateGroupRepository;
    class ModelCoordinateConverter;
    class ModelDbConnection;
    class ModelCoordinateGroup;
    struct ModelCartesianCoord;
    struct ModelPolarCoord;
    enum class ModelCoordType : std::uint8_t;
}
namespace View {
    class ViewMainWindow;
    struct ViewCoordinateGroupRow;
    struct ViewCoordinateGroupFormData;
}

// ---- Input Commands ----
struct ControllerCreateGroupCommand final {
    std::string label;
    Model::ModelCoordType sourceType{Model::ModelCoordType::Cartesian};
    double a{0.0}; // x or r
    double b{0.0}; // y or theta
};

struct ControllerUpdateGroupCommand final {
    std::int64_t id{0};
    std::string label;
    Model::ModelCoordType sourceType{Model::ModelCoordType::Cartesian};
    double a{0.0}; // x or r
    double b{0.0}; // y or theta
};

struct ControllerDeleteGroupCommand final {
    std::int64_t id{0};
};

struct ControllerFindByLabelQuery final {
    std::string label;
};

// ---- Application Service / Controller ----
class ControllerCoordinateGroupController final {
private:
    std::shared_ptr<Model::ModelCoordinateGroupRepository> repo_;
    std::shared_ptr<Model::ModelCoordinateConverter> converter_;
    View::ViewMainWindow* view_{nullptr};

public:
    ControllerCoordinateGroupController(std::shared_ptr<Model::ModelCoordinateGroupRepository> repo,
                                        std::shared_ptr<Model::ModelCoordinateConverter> converter);

    void attachView(View::ViewMainWindow* view);

    // Use cases
    void createGroup(const ControllerCreateGroupCommand& cmd);
    void updateGroup(const ControllerUpdateGroupCommand& cmd);
    void deleteGroup(const ControllerDeleteGroupCommand& cmd);
    void viewAllGroups();
    void viewGroupsByLabel(const ControllerFindByLabelQuery& query);

    // Selection helper
    void loadGroupIntoForm(std::int64_t id);

private:
    // Mapping helpers
    View::ViewCoordinateGroupRow toRow(const Model::ModelCoordinateGroup& group) const;
    ControllerCreateGroupCommand toCreateCommand(const View::ViewCoordinateGroupFormData& form) const;
    ControllerUpdateGroupCommand toUpdateCommand(std::int64_t id, const View::ViewCoordinateGroupFormData& form) const;

    // Validation helpers
    bool validateLabelUniqueForCreate(const std::string& label) const;
    bool validateLabelNonEmpty(const std::string& label) const;
    bool validateNumbersFinite(double a, double b) const;
};

// ---- Composition Root / App Bootstrap ----
class ControllerAppBootstrap final {
private:
    std::shared_ptr<Model::ModelDbConnection> db_;
    std::shared_ptr<Model::ModelCoordinateGroupRepository> repo_;
    std::shared_ptr<Model::ModelCoordinateConverter> converter_;
    std::shared_ptr<ControllerCoordinateGroupController> controller_;
    std::unique_ptr<View::ViewMainWindow> mainWindow_;

public:
    ControllerAppBootstrap() = default;

    void configureDatabase(const Model::ModelDbConfig& config);
    void build();
    View::ViewMainWindow& mainWindow() noexcept;
    std::shared_ptr<ControllerCoordinateGroupController> controller() const noexcept;
};

} // namespace Controller