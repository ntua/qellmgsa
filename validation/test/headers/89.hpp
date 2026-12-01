#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <optional>
#include <memory>

namespace Controller {
class ControllerCoordinateGroupManager;
}

namespace Model {

// ---- Value Objects ----
struct ModelCartesianCoordinate final {
    double x{0.0};
    double y{0.0};
};

struct ModelPolarCoordinate final {
    double r{0.0};
    double theta{0.0};
};

enum class ModelCoordinateType : std::uint8_t {
    Cartesian = 0,
    Polar = 1
};

// ---- Entity ----
class ModelCoordinateGroup final {
public:
    using Id = std::int32_t;

private:
    Id id_{0};
    std::string timestampIso8601_;
    std::string label_;
    ModelCartesianCoordinate cartesian_{};
    ModelPolarCoordinate polar_{};

public:
    ModelCoordinateGroup() = default;
    ModelCoordinateGroup(Id id,
                         std::string timestampIso8601,
                         std::string label,
                         const ModelCartesianCoordinate& cartesian,
                         const ModelPolarCoordinate& polar);

    // Identity / metadata
    Id getId() const;
    const std::string& getTimestampIso8601() const;

    // Label
    const std::string& getLabel() const;
    void setLabel(const std::string& label);

    // Coordinates
    const ModelCartesianCoordinate& getCartesian() const;
    const ModelPolarCoordinate& getPolar() const;
    void setCartesian(const ModelCartesianCoordinate& cartesian);
    void setPolar(const ModelPolarCoordinate& polar);
};

// ---- Conversion Service ----
class ModelCoordinateConverter final {
public:
    ModelCartesianCoordinate toCartesian(const ModelPolarCoordinate& polar) const;
    ModelPolarCoordinate toPolar(const ModelCartesianCoordinate& cartesian) const;
};

// ---- Validation ----
class ModelCoordinateGroupValidator final {
public:
    bool isValidLabel(const std::string& label) const;
    bool isValidCartesian(const ModelCartesianCoordinate& cartesian) const;
    bool isValidPolar(const ModelPolarCoordinate& polar) const;
};

// ---- Persistence Ports ----
class ModelDbConnection final {
private:
    std::string host_;
    std::uint16_t port_{0};
    std::string database_;
    std::string username_;
    std::string password_;
    bool connected_{false};

public:
    ModelDbConnection() = default;
    ModelDbConnection(std::string host,
                      std::uint16_t port,
                      std::string database,
                      std::string username,
                      std::string password);

    bool connect();
    void disconnect();
    bool isConnected() const;

    const std::string& getHost() const;
    std::uint16_t getPort() const;
    const std::string& getDatabase() const;
};

class ModelCoordinateGroupRepository final {
private:
    ModelDbConnection& connection_;

public:
    explicit ModelCoordinateGroupRepository(ModelDbConnection& connection);

    // CRUD
    ModelCoordinateGroup::Id insert(const ModelCoordinateGroup& group);
    bool update(const ModelCoordinateGroup& group);
    bool removeById(ModelCoordinateGroup::Id id);

    // Queries
    std::vector<ModelCoordinateGroup> findAll() const;
    std::vector<ModelCoordinateGroup> findByLabel(const std::string& label) const;
    std::optional<ModelCoordinateGroup> findById(ModelCoordinateGroup::Id id) const;
};

} // namespace Model

namespace View {

// ---- View Models / DTOs ----
struct ViewCoordinateGroupRow final {
    std::int32_t id{0};
    std::string timestampIso8601;
    std::string label;
    double cartesianX{0.0};
    double cartesianY{0.0};
    double polarR{0.0};
    double polarTheta{0.0};
};

// ---- View Interface ----
class ViewDccGui final {
private:
    Controller::ControllerCoordinateGroupManager* controller_{nullptr};

public:
    ViewDccGui() = default;

    // Wiring
    void bindController(Controller::ControllerCoordinateGroupManager& controller);

    // User input accessors (as if read from GUI fields)
    std::string readLabelField() const;
    std::string readSearchLabelField() const;
    Model::ModelCoordinateType readSourceCoordinateType() const;
    double readCartesianXField() const;
    double readCartesianYField() const;
    double readPolarRField() const;
    double readPolarThetaField() const;
    std::int32_t readSelectedGroupId() const;

    // Rendering / feedback
    void showCoordinateGroups(const std::vector<ViewCoordinateGroupRow>& rows);
    void showEmptyList();
    void showErrorMessage(const std::string& message);
    void showInfoMessage(const std::string& message);

    // GUI event hooks (called by GUI framework)
    void onAddClicked();
    void onUpdateClicked();
    void onDeleteClicked();
    void onViewAllClicked();
    void onViewByLabelClicked();
};

} // namespace View

namespace Controller {

// ---- Controller ----
class ControllerCoordinateGroupManager final {
private:
    View::ViewDccGui& view_;
    Model::ModelCoordinateGroupRepository& repository_;
    Model::ModelCoordinateConverter& converter_;
    Model::ModelCoordinateGroupValidator& validator_;

    View::ViewCoordinateGroupRow mapToRow(const Model::ModelCoordinateGroup& group) const;
    std::vector<View::ViewCoordinateGroupRow> mapToRows(const std::vector<Model::ModelCoordinateGroup>& groups) const;

public:
    ControllerCoordinateGroupManager(View::ViewDccGui& view,
                                     Model::ModelCoordinateGroupRepository& repository,
                                     Model::ModelCoordinateConverter& converter,
                                     Model::ModelCoordinateGroupValidator& validator);

    // Use cases
    void createCoordinateGroup(Model::ModelCoordinateType sourceType,
                               const std::string& label,
                               const Model::ModelCartesianCoordinate& cartesianInput,
                               const Model::ModelPolarCoordinate& polarInput);

    void modifyCoordinateGroup(Model::ModelCoordinateGroup::Id id,
                               Model::ModelCoordinateType sourceType,
                               const std::string& newLabel,
                               const Model::ModelCartesianCoordinate& cartesianInput,
                               const Model::ModelPolarCoordinate& polarInput);

    void deleteCoordinateGroup(Model::ModelCoordinateGroup::Id id);

    void viewAllCoordinateGroups();
    void viewCoordinateGroupsByLabel(const std::string& label);
};

} // namespace Controller