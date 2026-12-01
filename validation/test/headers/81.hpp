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
    double theta{0.0}; // radians or degrees as agreed by UI; stored as provided
};

// ---------- Entity ----------
class ModelCoordinateGroup final {
public:
    using Id = std::int64_t;

private:
    Id id_{0};
    std::string timestampIso8601_;
    std::string label_;
    ModelCartesianCoord cartesian_;
    ModelPolarCoord polar_;

public:
    ModelCoordinateGroup() = default;
    ModelCoordinateGroup(Id id,
                         std::string timestampIso8601,
                         std::string label,
                         const ModelCartesianCoord& cartesian,
                         const ModelPolarCoord& polar);

    Id getId() const;
    const std::string& getTimestampIso8601() const;

    const std::string& getLabel() const;
    void setLabel(const std::string& label);

    const ModelCartesianCoord& getCartesian() const;
    void setCartesian(const ModelCartesianCoord& cartesian);

    const ModelPolarCoord& getPolar() const;
    void setPolar(const ModelPolarCoord& polar);
};

// ---------- Domain Services ----------
enum class ModelCoordType : std::uint8_t {
    Cartesian = 0,
    Polar = 1
};

class ModelCoordinateConverter final {
public:
    ModelCoordinateConverter() = default;

    ModelPolarCoord toPolar(const ModelCartesianCoord& cartesian) const;
    ModelCartesianCoord toCartesian(const ModelPolarCoord& polar) const;
};

class ModelInputValidator final {
public:
    ModelInputValidator() = default;

    bool isLabelValid(const std::string& label) const;
    bool isCartesianValid(const ModelCartesianCoord& cartesian) const;
    bool isPolarValid(const ModelPolarCoord& polar) const;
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

    const std::string& getHost() const;
    std::uint16_t getPort() const;
    const std::string& getDatabase() const;
};

class ModelCoordinateGroupRepository final {
private:
    std::shared_ptr<ModelDbConnection> db_;

public:
    explicit ModelCoordinateGroupRepository(std::shared_ptr<ModelDbConnection> db);

    bool isReady() const;

    ModelCoordinateGroup::Id insert(const ModelCoordinateGroup& group);
    bool update(const ModelCoordinateGroup& group);
    bool removeById(ModelCoordinateGroup::Id id);

    std::vector<ModelCoordinateGroup> findAll() const;
    std::vector<ModelCoordinateGroup> findByLabel(const std::string& label) const;
    std::optional<ModelCoordinateGroup> findById(ModelCoordinateGroup::Id id) const;
};

} // namespace Model

namespace View {

// Forward declarations for cross-namespace dependencies
class ViewMainWindow;
class ViewCoordinateGroupListPanel;
class ViewCoordinateGroupFormPanel;
class ViewMessageDialog;

enum class ViewCoordTypeSelection : std::uint8_t {
    Cartesian = 0,
    Polar = 1
};

// View-only DTO for display
struct ViewCoordinateGroupRow final {
    std::int64_t id{0};
    std::string timestampIso8601;
    std::string label;
    double x{0.0};
    double y{0.0};
    double r{0.0};
    double theta{0.0};
};

class ViewMainWindow final {
private:
    std::unique_ptr<ViewCoordinateGroupFormPanel> formPanel_;
    std::unique_ptr<ViewCoordinateGroupListPanel> listPanel_;
    std::unique_ptr<ViewMessageDialog> messageDialog_;

public:
    ViewMainWindow();
    ~ViewMainWindow();

    ViewCoordinateGroupFormPanel& formPanel();
    ViewCoordinateGroupListPanel& listPanel();
    ViewMessageDialog& messageDialog();

    void show();
    void close();
};

class ViewCoordinateGroupFormPanel final {
private:
    ViewCoordTypeSelection selectedType_{ViewCoordTypeSelection::Cartesian};
    std::string label_;
    double x_{0.0};
    double y_{0.0};
    double r_{0.0};
    double theta_{0.0};

public:
    ViewCoordinateGroupFormPanel() = default;

    void setSelectedType(ViewCoordTypeSelection type);
    ViewCoordTypeSelection getSelectedType() const;

    void setLabel(const std::string& label);
    const std::string& getLabel() const;

    void setCartesian(double x, double y);
    void getCartesian(double& x, double& y) const;

    void setPolar(double r, double theta);
    void getPolar(double& r, double& theta) const;

    void clear();
};

class ViewCoordinateGroupListPanel final {
private:
    std::vector<ViewCoordinateGroupRow> rows_;
    std::optional<std::int64_t> selectedId_;

public:
    ViewCoordinateGroupListPanel() = default;

    void setRows(const std::vector<ViewCoordinateGroupRow>& rows);
    const std::vector<ViewCoordinateGroupRow>& getRows() const;

    void setSelectedId(std::optional<std::int64_t> id);
    std::optional<std::int64_t> getSelectedId() const;

    void clearSelection();
};

class ViewMessageDialog final {
public:
    ViewMessageDialog() = default;

    void showError(const std::string& message);
    void showInfo(const std::string& message);
};

} // namespace View

namespace Controller {

// Forward declarations for cross-namespace dependencies
namespace Model {
class ModelCoordinateConverter;
class ModelInputValidator;
class ModelCoordinateGroupRepository;
class ModelCoordinateGroup;
struct ModelCartesianCoord;
struct ModelPolarCoord;
enum class ModelCoordType : std::uint8_t;
} // namespace Model

namespace View {
class ViewMainWindow;
class ViewCoordinateGroupFormPanel;
class ViewCoordinateGroupListPanel;
class ViewMessageDialog;
struct ViewCoordinateGroupRow;
enum class ViewCoordTypeSelection : std::uint8_t;
} // namespace View

// Controller-level DTO for create/modify requests
struct ControllerCoordinateGroupRequest final {
    std::string label;
    Model::ModelCoordType sourceType{Model::ModelCoordType::Cartesian};
    Model::ModelCartesianCoord cartesian;
    Model::ModelPolarCoord polar;
};

class ControllerCoordinateGroupPresenter final {
public:
    ControllerCoordinateGroupPresenter() = default;

    View::ViewCoordinateGroupRow toRow(const Model::ModelCoordinateGroup& group) const;
    std::vector<View::ViewCoordinateGroupRow> toRows(const std::vector<Model::ModelCoordinateGroup>& groups) const;
};

class ControllerCoordinateGroupController final {
private:
    std::shared_ptr<Model::ModelCoordinateGroupRepository> repo_;
    std::shared_ptr<Model::ModelCoordinateConverter> converter_;
    std::shared_ptr<Model::ModelInputValidator> validator_;
    std::shared_ptr<ControllerCoordinateGroupPresenter> presenter_;

    View::ViewMainWindow* mainWindow_{nullptr};

public:
    ControllerCoordinateGroupController(std::shared_ptr<Model::ModelCoordinateGroupRepository> repo,
                                        std::shared_ptr<Model::ModelCoordinateConverter> converter,
                                        std::shared_ptr<Model::ModelInputValidator> validator,
                                        std::shared_ptr<ControllerCoordinateGroupPresenter> presenter);

    void bind(View::ViewMainWindow& window);

    // Use Case 1: Create Coordinate Group
    void onAddRequested(const ControllerCoordinateGroupRequest& request);

    // Use Case 2: Modify Coordinate Group
    void onUpdateRequested(std::int64_t id, const ControllerCoordinateGroupRequest& request);

    // Use Case 3: View All Coordinate Groups
    void onViewAllRequested();

    // Use Case 4: View Coordinate Groups by Label
    void onViewByLabelRequested(const std::string& label);

    // Use Case 5: Delete Coordinate Group
    void onDeleteRequested(std::int64_t id);

private:
    bool ensureDbReadyOrShowError() const;
    bool validateRequestOrShowError(const ControllerCoordinateGroupRequest& request) const;

    Model::ModelCoordinateGroup buildGroupForInsert(const ControllerCoordinateGroupRequest& request) const;
    Model::ModelCoordinateGroup buildGroupForUpdate(std::int64_t id, const ControllerCoordinateGroupRequest& request) const;

    void refreshListAll();
    void showRows(const std::vector<Model::ModelCoordinateGroup>& groups);
};

} // namespace Controller