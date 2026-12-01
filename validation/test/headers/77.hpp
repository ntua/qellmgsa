#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <optional>
#include <memory>

namespace Model {

// ---------- Value Objects ----------
class ModelCartesianCoord final {
public:
    double x{0.0};
    double y{0.0};

    ModelCartesianCoord() = default;
    ModelCartesianCoord(double xVal, double yVal);
};

class ModelPolarCoord final {
public:
    double r{0.0};
    double theta{0.0}; // radians or degrees as chosen by UI; stored consistently by app policy

    ModelPolarCoord() = default;
    ModelPolarCoord(double rVal, double thetaVal);
};

enum class ModelCoordSourceType : std::uint8_t {
    Cartesian = 0,
    Polar = 1
};

// ---------- Entity ----------
class ModelCoordinateGroup final {
private:
    std::int32_t id_{0};                 // auto-generated primary key
    std::string timestampIso8601_;       // assigned at creation time
    std::string label_;                  // unique user-defined label
    ModelCartesianCoord cart_;
    ModelPolarCoord polar_;

public:
    ModelCoordinateGroup() = default;
    ModelCoordinateGroup(std::int32_t id,
                         std::string timestampIso8601,
                         std::string label,
                         const ModelCartesianCoord& cart,
                         const ModelPolarCoord& polar);

    std::int32_t id() const;
    const std::string& timestampIso8601() const;
    const std::string& label() const;
    const ModelCartesianCoord& cartesian() const;
    const ModelPolarCoord& polar() const;

    void setLabel(const std::string& newLabel);
    void setCartesian(const ModelCartesianCoord& cart);
    void setPolar(const ModelPolarCoord& polar);
};

// ---------- Domain Services ----------
class ModelCoordinateConverter final {
public:
    ModelCoordinateConverter() = default;

    ModelPolarCoord toPolar(const ModelCartesianCoord& cart) const;
    ModelCartesianCoord toCartesian(const ModelPolarCoord& polar) const;
};

class ModelValidationService final {
public:
    ModelValidationService() = default;

    bool isNonEmptyLabel(const std::string& label) const;
    bool isValidCartesian(const ModelCartesianCoord& cart) const;
    bool isValidPolar(const ModelPolarCoord& polar) const;
};

// ---------- Persistence Abstractions ----------
class ModelDbConnection final {
private:
    std::string host_;
    std::uint16_t port_{0};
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

class ModelCoordinateGroupRepository final {
private:
    ModelDbConnection& db_;

public:
    explicit ModelCoordinateGroupRepository(ModelDbConnection& db);

    // Create
    ModelCoordinateGroup insertNew(const std::string& label,
                                   ModelCoordSourceType sourceType,
                                   const std::optional<ModelCartesianCoord>& cartIn,
                                   const std::optional<ModelPolarCoord>& polarIn,
                                   const ModelCoordinateConverter& converter);

    // Update
    bool updateExisting(std::int32_t id,
                        const std::string& newLabel,
                        ModelCoordSourceType sourceType,
                        const std::optional<ModelCartesianCoord>& cartIn,
                        const std::optional<ModelPolarCoord>& polarIn,
                        const ModelCoordinateConverter& converter);

    // Read
    std::vector<ModelCoordinateGroup> fetchAll() const;
    std::vector<ModelCoordinateGroup> fetchByLabel(const std::string& label) const;
    std::optional<ModelCoordinateGroup> fetchById(std::int32_t id) const;

    // Delete
    bool removeById(std::int32_t id);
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
class ControllerAppController;

} // namespace Controller

namespace View {

// ---------- View Models / DTOs for UI ----------
class ViewCoordinateGroupRow final {
public:
    std::int32_t id{0};
    std::string timestampIso8601;
    std::string label;
    double x{0.0};
    double y{0.0};
    double r{0.0};
    double theta{0.0};

    ViewCoordinateGroupRow() = default;
};

class ViewCoordinateGroupFormData final {
public:
    std::string label;
    bool sourceIsCartesian{true};
    double x{0.0};
    double y{0.0};
    double r{0.0};
    double theta{0.0};

    ViewCoordinateGroupFormData() = default;
};

// ---------- View Interfaces ----------
class ViewIMainWindow {
public:
    virtual ~ViewIMainWindow() = default;

    virtual void setController(Controller::ControllerAppController* controller) = 0;

    virtual void show() = 0;

    virtual ViewCoordinateGroupFormData readForm() const = 0;
    virtual std::string readLabelFilter() const = 0;
    virtual std::optional<std::int32_t> selectedGroupId() const = 0;

    virtual void setGroupList(const std::vector<ViewCoordinateGroupRow>& rows) = 0;
    virtual void clearGroupList() = 0;

    virtual void showError(const std::string& message) = 0;
    virtual void showInfo(const std::string& message) = 0;
};

class ViewIMessageDialog {
public:
    virtual ~ViewIMessageDialog() = default;
    virtual void showError(const std::string& message) = 0;
    virtual void showInfo(const std::string& message) = 0;
};

// ---------- Concrete Views (GUI placeholders) ----------
class ViewMainWindow final : public ViewIMainWindow {
private:
    Controller::ControllerAppController* controller_{nullptr};
    std::vector<ViewCoordinateGroupRow> rows_;

public:
    ViewMainWindow() = default;
    ~ViewMainWindow() override = default;

    void setController(Controller::ControllerAppController* controller) override;

    void show() override;

    ViewCoordinateGroupFormData readForm() const override;
    std::string readLabelFilter() const override;
    std::optional<std::int32_t> selectedGroupId() const override;

    void setGroupList(const std::vector<ViewCoordinateGroupRow>& rows) override;
    void clearGroupList() override;

    void showError(const std::string& message) override;
    void showInfo(const std::string& message) override;
};

class ViewMessageDialog final : public ViewIMessageDialog {
public:
    ViewMessageDialog() = default;
    ~ViewMessageDialog() override = default;

    void showError(const std::string& message) override;
    void showInfo(const std::string& message) override;
};

class ViewCoordinateGroupListView final {
private:
    std::vector<ViewCoordinateGroupRow> rows_;

public:
    ViewCoordinateGroupListView() = default;

    void setRows(const std::vector<ViewCoordinateGroupRow>& rows);
    void clear();
    const std::vector<ViewCoordinateGroupRow>& rows() const;
};

class ViewCoordinateGroupFormView final {
private:
    ViewCoordinateGroupFormData data_;

public:
    ViewCoordinateGroupFormView() = default;

    void setData(const ViewCoordinateGroupFormData& data);
    ViewCoordinateGroupFormData data() const;
};

} // namespace View

namespace Controller {

// Forward declarations for Model dependencies
} // namespace Controller

namespace Controller {

// ---------- Application Controller ----------
class ControllerAppController final {
private:
    View::ViewIMainWindow& view_;

    Model::ModelDbConnection& db_;
    Model::ModelCoordinateGroupRepository& repo_;
    Model::ModelCoordinateConverter converter_;
    Model::ModelValidationService validator_;

    std::vector<Model::ModelCoordinateGroup> lastLoaded_;

    View::ViewCoordinateGroupRow mapToRow(const Model::ModelCoordinateGroup& group) const;

public:
    ControllerAppController(View::ViewIMainWindow& view,
                            Model::ModelDbConnection& db,
                            Model::ModelCoordinateGroupRepository& repo);

    // Lifecycle
    void onAppStart();

    // Use case handlers (triggered by UI actions)
    void onAddRequested();
    void onUpdateRequested();
    void onViewAllRequested();
    void onViewByLabelRequested();
    void onDeleteRequested();

    // Helpers
    void refreshAll();
};

} // namespace Controller