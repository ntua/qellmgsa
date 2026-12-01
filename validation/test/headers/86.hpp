#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <optional>
#include <memory>

namespace Model {

// ---------- Value Objects ----------
struct ModelCartesianCoord final {
    double x{0.0};
    double y{0.0};
};

struct ModelPolarCoord final {
    double r{0.0};
    double theta{0.0}; // radians (convention chosen by application)
};

enum class ModelCoordType : std::uint8_t {
    Cartesian = 0,
    Polar = 1
};

// ---------- Entity ----------
class ModelCoordinateGroup final {
public:
    using Id = std::int32_t;

private:
    Id id_{0};
    std::string timestampIso8601_; // assigned at creation time
    std::string label_;            // unique user-defined label
    ModelCartesianCoord cartesian_{};
    ModelPolarCoord polar_{};

public:
    ModelCoordinateGroup() = default;
    ModelCoordinateGroup(Id id,
                         std::string timestampIso8601,
                         std::string label,
                         const ModelCartesianCoord& cartesian,
                         const ModelPolarCoord& polar);

    Id id() const;
    const std::string& timestampIso8601() const;
    const std::string& label() const;
    const ModelCartesianCoord& cartesian() const;
    const ModelPolarCoord& polar() const;

    void setLabel(const std::string& label);
    void setCartesian(const ModelCartesianCoord& cartesian);
    void setPolar(const ModelPolarCoord& polar);
};

// ---------- Conversion Service ----------
class ModelCoordinateConverter final {
public:
    ModelCoordinateConverter() = default;

    ModelPolarCoord toPolar(const ModelCartesianCoord& cartesian) const;
    ModelCartesianCoord toCartesian(const ModelPolarCoord& polar) const;
};

// ---------- Persistence Contracts ----------
class ModelDbConnection final {
private:
    std::string host_;
    std::uint16_t port_{3306};
    std::string database_;
    std::string user_;
    std::string password_;
    bool connected_{false};

public:
    ModelDbConnection() = default;
    ModelDbConnection(std::string host,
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

class ModelCoordinateGroupRepository {
public:
    virtual ~ModelCoordinateGroupRepository() = default;

    virtual bool isConnected() const = 0;

    virtual ModelCoordinateGroup::Id insert(const ModelCoordinateGroup& group) = 0;
    virtual bool update(const ModelCoordinateGroup& group) = 0;
    virtual bool removeById(ModelCoordinateGroup::Id id) = 0;

    virtual std::vector<ModelCoordinateGroup> findAll() const = 0;
    virtual std::vector<ModelCoordinateGroup> findByLabel(const std::string& label) const = 0;
    virtual std::optional<ModelCoordinateGroup> findById(ModelCoordinateGroup::Id id) const = 0;
};

class ModelMySqlCoordinateGroupRepository final : public ModelCoordinateGroupRepository {
private:
    std::shared_ptr<ModelDbConnection> connection_;

public:
    explicit ModelMySqlCoordinateGroupRepository(std::shared_ptr<ModelDbConnection> connection);
    ~ModelMySqlCoordinateGroupRepository() override = default;

    bool isConnected() const override;

    ModelCoordinateGroup::Id insert(const ModelCoordinateGroup& group) override;
    bool update(const ModelCoordinateGroup& group) override;
    bool removeById(ModelCoordinateGroup::Id id) override;

    std::vector<ModelCoordinateGroup> findAll() const override;
    std::vector<ModelCoordinateGroup> findByLabel(const std::string& label) const override;
    std::optional<ModelCoordinateGroup> findById(ModelCoordinateGroup::Id id) const override;
};

// ---------- Application Service (Model layer) ----------
class ModelCoordinateGroupService final {
private:
    std::shared_ptr<ModelCoordinateGroupRepository> repo_;
    ModelCoordinateConverter converter_;

public:
    explicit ModelCoordinateGroupService(std::shared_ptr<ModelCoordinateGroupRepository> repo);

    bool isConnected() const;

    ModelCoordinateGroup createGroup(ModelCoordType sourceType,
                                    const ModelCartesianCoord& cartesianInput,
                                    const ModelPolarCoord& polarInput,
                                    const std::string& label);

    bool modifyGroup(ModelCoordinateGroup::Id id,
                     ModelCoordType sourceType,
                     const ModelCartesianCoord& cartesianInput,
                     const ModelPolarCoord& polarInput,
                     const std::string& newLabel);

    bool deleteGroup(ModelCoordinateGroup::Id id);

    std::vector<ModelCoordinateGroup> viewAllGroups() const;
    std::vector<ModelCoordinateGroup> viewGroupsByLabel(const std::string& label) const;
};

} // namespace Model

namespace View {

// Forward declarations (cross-namespace)
class ViewMainWindow;
class ViewCoordinateGroupListView;
class ViewCoordinateGroupFormView;
class ViewMessageDialog;

// ---------- View Contracts ----------
class ViewIUserActions {
public:
    virtual ~ViewIUserActions() = default;

    virtual void onAddRequested() = 0;
    virtual void onUpdateRequested() = 0;
    virtual void onDeleteRequested() = 0;
    virtual void onViewAllRequested() = 0;
    virtual void onViewByLabelRequested() = 0;
    virtual void onSelectionChanged() = 0;
};

// ---------- View Models / DTOs (View layer) ----------
struct ViewCoordinateGroupRow final {
    std::int32_t id{0};
    std::string timestampIso8601;
    std::string label;
    double x{0.0};
    double y{0.0};
    double r{0.0};
    double theta{0.0};
};

enum class ViewCoordType : std::uint8_t {
    Cartesian = 0,
    Polar = 1
};

struct ViewCoordinateGroupFormData final {
    ViewCoordType sourceType{ViewCoordType::Cartesian};
    std::string label;
    double x{0.0};
    double y{0.0};
    double r{0.0};
    double theta{0.0};
    std::optional<std::int32_t> selectedId;
    std::string labelFilter;
};

// ---------- Concrete Views ----------
class ViewCoordinateGroupFormView final {
private:
    ViewCoordinateGroupFormData data_{};

public:
    ViewCoordinateGroupFormView() = default;

    void setFormData(const ViewCoordinateGroupFormData& data);
    ViewCoordinateGroupFormData formData() const;

    void clearInputs();
};

class ViewCoordinateGroupListView final {
private:
    std::vector<ViewCoordinateGroupRow> rows_{};
    std::optional<std::int32_t> selectedId_{};

public:
    ViewCoordinateGroupListView() = default;

    void setRows(const std::vector<ViewCoordinateGroupRow>& rows);
    const std::vector<ViewCoordinateGroupRow>& rows() const;

    void setSelectedId(std::optional<std::int32_t> id);
    std::optional<std::int32_t> selectedId() const;

    void clear();
};

class ViewMessageDialog final {
public:
    ViewMessageDialog() = default;

    void showError(const std::string& message);
    void showInfo(const std::string& message);
};

class ViewMainWindow final {
private:
    ViewCoordinateGroupFormView formView_;
    ViewCoordinateGroupListView listView_;
    ViewMessageDialog dialog_;
    ViewIUserActions* actions_{nullptr}; // non-owning

public:
    ViewMainWindow() = default;

    void bindActions(ViewIUserActions* actions);

    ViewCoordinateGroupFormView& formView();
    ViewCoordinateGroupListView& listView();
    ViewMessageDialog& dialog();

    const ViewCoordinateGroupFormView& formView() const;
    const ViewCoordinateGroupListView& listView() const;
    const ViewMessageDialog& dialog() const;

    void render();
};

} // namespace View

namespace Controller {

// Forward declarations (cross-namespace)
} // namespace Controller

namespace Controller {

// Cross-namespace forward declarations
namespace Model {
    class ModelCoordinateGroupService;
    class ModelCoordinateGroup;
}
namespace View {
    class ViewMainWindow;
    struct ViewCoordinateGroupRow;
    struct ViewCoordinateGroupFormData;
    enum class ViewCoordType : std::uint8_t;
    class ViewIUserActions;
}

// ---------- Mapping / Validation ----------
class ControllerInputValidator final {
public:
    ControllerInputValidator() = default;

    bool validateLabel(const std::string& label, std::string& errorOut) const;
    bool validateCartesian(double x, double y, std::string& errorOut) const;
    bool validatePolar(double r, double theta, std::string& errorOut) const;
};

class ControllerViewModelMapper final {
public:
    ControllerViewModelMapper() = default;

    View::ViewCoordinateGroupRow toRow(const Model::ModelCoordinateGroup& group) const;
    std::vector<View::ViewCoordinateGroupRow> toRows(const std::vector<Model::ModelCoordinateGroup>& groups) const;

    Model::ModelCoordType toModelCoordType(View::ViewCoordType type) const;
};

// ---------- Main Controller ----------
class ControllerAppController final : public View::ViewIUserActions {
private:
    std::shared_ptr<Model::ModelCoordinateGroupService> service_;
    View::ViewMainWindow* window_{nullptr}; // non-owning

    ControllerInputValidator validator_{};
    ControllerViewModelMapper mapper_{};

    void refreshAll();
    std::optional<std::int32_t> currentSelectedId() const;

public:
    ControllerAppController(std::shared_ptr<Model::ModelCoordinateGroupService> service,
                            View::ViewMainWindow* window);

    // View::ViewIUserActions
    void onAddRequested() override;
    void onUpdateRequested() override;
    void onDeleteRequested() override;
    void onViewAllRequested() override;
    void onViewByLabelRequested() override;
    void onSelectionChanged() override;
};

} // namespace Controller