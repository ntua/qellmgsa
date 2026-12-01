#pragma once

#include <string>
#include <vector>
#include <optional>
#include <cstdint>

namespace Model {

class ModelCoordinateGroup final {
public:
    // Attributes (persisted)
    int id{0};                         // auto-generated identifier
    std::string label;                 // user-defined label
    std::int64_t timestampEpochMs{0};  // assigned timestamp (epoch ms)

    // Coordinate data (both representations stored)
    double x{0.0};
    double y{0.0};
    double r{0.0};
    double theta{0.0}; // radians (convention defined by UI/service)

public:
    ModelCoordinateGroup() = default;
    ModelCoordinateGroup(int id,
                         std::string label,
                         std::int64_t timestampEpochMs,
                         double x, double y,
                         double r, double theta);

    // Convenience setters to keep both representations consistent
    void setFromCartesian(double x, double y);
    void setFromPolar(double r, double theta);

    // Validation helpers
    bool isValid() const;
};

class ModelCoordinateConverter final {
public:
    ModelCoordinateConverter() = default;

    // Conversion utilities
    void cartesianToPolar(double x, double y, double& outR, double& outTheta) const;
    void polarToCartesian(double r, double theta, double& outX, double& outY) const;
};

class ModelTimestampProvider final {
public:
    ModelTimestampProvider() = default;
    std::int64_t nowEpochMs() const;
};

class ModelCoordinateGroupRepository final {
public:
    ModelCoordinateGroupRepository() = default;
    virtual ~ModelCoordinateGroupRepository() = default;

    // CRUD
    virtual int create(ModelCoordinateGroup& inOutGroup) = 0; // assigns id + timestamp
    virtual bool update(const ModelCoordinateGroup& group) = 0;
    virtual bool removeById(int id) = 0;

    // Queries
    virtual std::optional<ModelCoordinateGroup> findByLabel(const std::string& label) = 0;
    virtual std::vector<ModelCoordinateGroup> findAll() = 0;
};

class ModelMySqlConnection final {
private:
    std::string host_;
    int port_{3306};
    std::string database_;
    std::string user_;
    std::string password_;
    bool connected_{false};

public:
    ModelMySqlConnection(std::string host,
                         int port,
                         std::string database,
                         std::string user,
                         std::string password);

    bool connect();
    void disconnect();
    bool isConnected() const;

    const std::string& host() const;
    int port() const;
    const std::string& database() const;
    const std::string& user() const;
};

class ModelMySqlCoordinateGroupRepository final : public ModelCoordinateGroupRepository {
private:
    ModelMySqlConnection* connection_{nullptr};

public:
    explicit ModelMySqlCoordinateGroupRepository(ModelMySqlConnection& connection);
    ~ModelMySqlCoordinateGroupRepository() override = default;

    int create(ModelCoordinateGroup& inOutGroup) override;
    bool update(const ModelCoordinateGroup& group) override;
    bool removeById(int id) override;

    std::optional<ModelCoordinateGroup> findByLabel(const std::string& label) override;
    std::vector<ModelCoordinateGroup> findAll() override;
};

class ModelCoordinateGroupService final {
private:
    ModelCoordinateGroupRepository* repo_{nullptr};
    ModelCoordinateConverter converter_;
    ModelTimestampProvider time_;

public:
    explicit ModelCoordinateGroupService(ModelCoordinateGroupRepository& repo);

    // Create from one representation; service converts and stores both
    ModelCoordinateGroup createFromCartesian(const std::string& label, double x, double y);
    ModelCoordinateGroup createFromPolar(const std::string& label, double r, double theta);

    // Retrieval
    std::optional<ModelCoordinateGroup> getByLabel(const std::string& label);
    std::vector<ModelCoordinateGroup> getAll();

    // Modification
    bool updateLabel(int id, const std::string& newLabel);
    bool updateFromCartesian(int id, const std::string& label, double x, double y);
    bool updateFromPolar(int id, const std::string& label, double r, double theta);

    // Deletion
    bool deleteById(int id);
};

} // namespace Model

namespace View {

// Forward declarations for cross-namespace dependencies
class ViewMainWindow;
class ViewCoordinateGroupFormPanel;
class ViewCoordinateGroupListPanel;
class ViewMessageDialog;

class ViewMainWindow final {
private:
    ViewCoordinateGroupFormPanel* formPanel_{nullptr};
    ViewCoordinateGroupListPanel* listPanel_{nullptr};

public:
    ViewMainWindow();
    ~ViewMainWindow();

    void setFormPanel(ViewCoordinateGroupFormPanel& panel);
    void setListPanel(ViewCoordinateGroupListPanel& panel);

    void show();
    void close();
};

class ViewCoordinateGroupFormPanel final {
private:
    std::string labelInput_;
    bool inputIsCartesian_{true};
    double xInput_{0.0};
    double yInput_{0.0};
    double rInput_{0.0};
    double thetaInput_{0.0};

public:
    ViewCoordinateGroupFormPanel() = default;

    // User input getters/setters
    void setLabelInput(const std::string& label);
    const std::string& getLabelInput() const;

    void setInputModeCartesian(bool isCartesian);
    bool isInputModeCartesian() const;

    void setCartesianInputs(double x, double y);
    void getCartesianInputs(double& outX, double& outY) const;

    void setPolarInputs(double r, double theta);
    void getPolarInputs(double& outR, double& outTheta) const;

    void clear();
};

class ViewCoordinateGroupListPanel final {
private:
    std::vector<std::string> rows_; // simplified display rows

public:
    ViewCoordinateGroupListPanel() = default;

    void setRows(const std::vector<std::string>& rows);
    const std::vector<std::string>& getRows() const;

    // Selection handling
    void setSelectedId(int id);
    int getSelectedId() const;

private:
    int selectedId_{0};
};

class ViewMessageDialog final {
public:
    ViewMessageDialog() = default;

    void showInfo(const std::string& message);
    void showError(const std::string& message);
    bool confirm(const std::string& question);
};

} // namespace View

namespace Controller {

// Forward declarations for cross-namespace dependencies
namespace Model {
class ModelCoordinateGroupService;
class ModelCoordinateGroup;
}
namespace View {
class ViewMainWindow;
class ViewCoordinateGroupFormPanel;
class ViewCoordinateGroupListPanel;
class ViewMessageDialog;
}

class ControllerCoordinateGroupPresenter final {
private:
    Model::ModelCoordinateGroupService* service_{nullptr};
    View::ViewCoordinateGroupFormPanel* form_{nullptr};
    View::ViewCoordinateGroupListPanel* list_{nullptr};
    View::ViewMessageDialog* dialog_{nullptr};

public:
    ControllerCoordinateGroupPresenter(Model::ModelCoordinateGroupService& service,
                                       View::ViewCoordinateGroupFormPanel& form,
                                       View::ViewCoordinateGroupListPanel& list,
                                       View::ViewMessageDialog& dialog);

    // UI event handlers
    void onCreateRequested();
    void onRefreshAllRequested();
    void onSearchByLabelRequested(const std::string& label);
    void onUpdateRequested();
    void onDeleteRequested();

    // Selection / editing
    void onListSelectionChanged(int selectedId);

private:
    // Helpers
    void renderAll();
    void renderSingle(const Model::ModelCoordinateGroup& group);
    std::string formatRow(const Model::ModelCoordinateGroup& group) const;
};

class ControllerAppBootstrap final {
private:
    // Model wiring
    Model::ModelMySqlConnection* connection_{nullptr};
    Model::ModelMySqlCoordinateGroupRepository* repository_{nullptr};
    Model::ModelCoordinateGroupService* service_{nullptr};

    // View wiring
    View::ViewMainWindow* window_{nullptr};
    View::ViewCoordinateGroupFormPanel* form_{nullptr};
    View::ViewCoordinateGroupListPanel* list_{nullptr};
    View::ViewMessageDialog* dialog_{nullptr};

    // Controller wiring
    ControllerCoordinateGroupPresenter* presenter_{nullptr};

public:
    ControllerAppBootstrap() = default;
    ~ControllerAppBootstrap();

    void configure(const std::string& host,
                   int port,
                   const std::string& database,
                   const std::string& user,
                   const std::string& password);

    void start();
    void stop();
};

} // namespace Controller