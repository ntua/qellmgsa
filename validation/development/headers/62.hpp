#pragma once

#include <string>
#include <vector>
#include <memory>
#include <optional>
#include <cstdint>

namespace Controller {
class ControllerMain;
}

namespace View {
class ViewMainWindow;
}

namespace Model {

struct ModelCartesianCoordinate {
    double x{0.0};
    double y{0.0};
};

struct ModelPolarCoordinate {
    double r{0.0};
    double theta{0.0};
};

class ModelCoordinateGroup {
private:
    int id_{0};
    std::string label_;
    std::int64_t timestampEpochMs_{0};
    ModelCartesianCoordinate cartesian_;
    ModelPolarCoordinate polar_;

public:
    ModelCoordinateGroup() = default;
    ModelCoordinateGroup(int id,
                         const std::string& label,
                         std::int64_t timestampEpochMs,
                         const ModelCartesianCoordinate& cartesian,
                         const ModelPolarCoordinate& polar);

    int getId() const;
    void setId(int id);

    const std::string& getLabel() const;
    void setLabel(const std::string& label);

    std::int64_t getTimestampEpochMs() const;
    void setTimestampEpochMs(std::int64_t timestampEpochMs);

    const ModelCartesianCoordinate& getCartesian() const;
    void setCartesian(const ModelCartesianCoordinate& cartesian);

    const ModelPolarCoordinate& getPolar() const;
    void setPolar(const ModelPolarCoordinate& polar);
};

class ModelCoordinateConverter {
public:
    ModelCoordinateConverter() = default;
    ~ModelCoordinateConverter() = default;

    ModelPolarCoordinate toPolar(const ModelCartesianCoordinate& cartesian) const;
    ModelCartesianCoordinate toCartesian(const ModelPolarCoordinate& polar) const;
};

class ModelCoordinateGroupRepository {
public:
    virtual ~ModelCoordinateGroupRepository() = default;

    virtual ModelCoordinateGroup createFromCartesian(const std::string& label,
                                                     const ModelCartesianCoordinate& cartesian) = 0;
    virtual ModelCoordinateGroup createFromPolar(const std::string& label,
                                                 const ModelPolarCoordinate& polar) = 0;

    virtual ModelCoordinateGroup saveNew(const ModelCoordinateGroup& group) = 0;
    virtual bool updateExisting(const ModelCoordinateGroup& group) = 0;
    virtual bool deleteById(int id) = 0;

    virtual std::optional<ModelCoordinateGroup> findById(int id) = 0;
    virtual std::optional<ModelCoordinateGroup> findByLabel(const std::string& label) = 0;
    virtual std::vector<ModelCoordinateGroup> findAll() = 0;
};

class ModelMySqlConnectionConfig {
private:
    std::string host_;
    int port_{3306};
    std::string database_;
    std::string username_;
    std::string password_;

public:
    ModelMySqlConnectionConfig() = default;
    ModelMySqlConnectionConfig(const std::string& host,
                               int port,
                               const std::string& database,
                               const std::string& username,
                               const std::string& password);

    const std::string& getHost() const;
    void setHost(const std::string& host);

    int getPort() const;
    void setPort(int port);

    const std::string& getDatabase() const;
    void setDatabase(const std::string& database);

    const std::string& getUsername() const;
    void setUsername(const std::string& username);

    const std::string& getPassword() const;
    void setPassword(const std::string& password);
};

class ModelMySqlCoordinateGroupRepository final : public ModelCoordinateGroupRepository {
private:
    ModelMySqlConnectionConfig config_;
    ModelCoordinateConverter converter_;

public:
    explicit ModelMySqlCoordinateGroupRepository(const ModelMySqlConnectionConfig& config);
    ~ModelMySqlCoordinateGroupRepository() override = default;

    ModelCoordinateGroup createFromCartesian(const std::string& label,
                                             const ModelCartesianCoordinate& cartesian) override;
    ModelCoordinateGroup createFromPolar(const std::string& label,
                                         const ModelPolarCoordinate& polar) override;

    ModelCoordinateGroup saveNew(const ModelCoordinateGroup& group) override;
    bool updateExisting(const ModelCoordinateGroup& group) override;
    bool deleteById(int id) override;

    std::optional<ModelCoordinateGroup> findById(int id) override;
    std::optional<ModelCoordinateGroup> findByLabel(const std::string& label) override;
    std::vector<ModelCoordinateGroup> findAll() override;

    const ModelMySqlConnectionConfig& getConfig() const;
    void setConfig(const ModelMySqlConnectionConfig& config);
};

class ModelCoordinateGroupService {
private:
    std::shared_ptr<ModelCoordinateGroupRepository> repository_;
    ModelCoordinateConverter converter_;

public:
    explicit ModelCoordinateGroupService(std::shared_ptr<ModelCoordinateGroupRepository> repository);

    ModelCoordinateGroup createGroupFromCartesian(const std::string& label,
                                                  const ModelCartesianCoordinate& cartesian);
    ModelCoordinateGroup createGroupFromPolar(const std::string& label,
                                              const ModelPolarCoordinate& polar);

    ModelCoordinateGroup storeNewGroup(const ModelCoordinateGroup& group);
    bool modifyGroup(const ModelCoordinateGroup& updatedGroup);
    bool removeGroupById(int id);

    std::optional<ModelCoordinateGroup> getGroupByLabel(const std::string& label);
    std::optional<ModelCoordinateGroup> getGroupById(int id);
    std::vector<ModelCoordinateGroup> getAllGroups();

    const std::shared_ptr<ModelCoordinateGroupRepository>& getRepository() const;
    void setRepository(std::shared_ptr<ModelCoordinateGroupRepository> repository);
};

} // namespace Model

namespace View {

class ViewCoordinateGroupFormState {
private:
    std::string label_;
    bool hasCartesian_{false};
    bool hasPolar_{false};
    double x_{0.0};
    double y_{0.0};
    double r_{0.0};
    double theta_{0.0};

public:
    ViewCoordinateGroupFormState() = default;

    const std::string& getLabel() const;
    void setLabel(const std::string& label);

    bool getHasCartesian() const;
    void setHasCartesian(bool hasCartesian);

    bool getHasPolar() const;
    void setHasPolar(bool hasPolar);

    double getX() const;
    void setX(double x);

    double getY() const;
    void setY(double y);

    double getR() const;
    void setR(double r);

    double getTheta() const;
    void setTheta(double theta);
};

class ViewCoordinateGroupListItem {
private:
    int id_{0};
    std::string label_;
    std::int64_t timestampEpochMs_{0};
    double x_{0.0};
    double y_{0.0};
    double r_{0.0};
    double theta_{0.0};

public:
    ViewCoordinateGroupListItem() = default;
    ViewCoordinateGroupListItem(int id,
                                const std::string& label,
                                std::int64_t timestampEpochMs,
                                double x,
                                double y,
                                double r,
                                double theta);

    int getId() const;
    const std::string& getLabel() const;
    std::int64_t getTimestampEpochMs() const;

    double getX() const;
    double getY() const;
    double getR() const;
    double getTheta() const;
};

class ViewMainWindow {
private:
    Controller::ControllerMain* controller_{nullptr};

public:
    ViewMainWindow() = default;
    explicit ViewMainWindow(Controller::ControllerMain* controller);

    void setController(Controller::ControllerMain* controller);
    Controller::ControllerMain* getController() const;

    ViewCoordinateGroupFormState readFormState() const;
    void writeFormState(const ViewCoordinateGroupFormState& state);

    void showAllGroups(const std::vector<ViewCoordinateGroupListItem>& items);
    void showSelectedGroup(const ViewCoordinateGroupListItem& item);

    void showStatusMessage(const std::string& message);
    void showErrorMessage(const std::string& message);

    int getSelectedGroupId() const;
};

} // namespace View

namespace Controller {

class ControllerCoordinateGroupPresenter {
public:
    ControllerCoordinateGroupPresenter() = default;
    ~ControllerCoordinateGroupPresenter() = default;

    View::ViewCoordinateGroupListItem toListItem(const Model::ModelCoordinateGroup& group) const;
    std::vector<View::ViewCoordinateGroupListItem> toListItems(const std::vector<Model::ModelCoordinateGroup>& groups) const;

    Model::ModelCartesianCoordinate toCartesian(const View::ViewCoordinateGroupFormState& state) const;
    Model::ModelPolarCoordinate toPolar(const View::ViewCoordinateGroupFormState& state) const;
};

class ControllerMain {
private:
    std::shared_ptr<Model::ModelCoordinateGroupService> service_;
    View::ViewMainWindow* view_{nullptr};
    ControllerCoordinateGroupPresenter presenter_;

public:
    explicit ControllerMain(std::shared_ptr<Model::ModelCoordinateGroupService> service);

    void setView(View::ViewMainWindow* view);
    View::ViewMainWindow* getView() const;

    const std::shared_ptr<Model::ModelCoordinateGroupService>& getService() const;
    void setService(std::shared_ptr<Model::ModelCoordinateGroupService> service);

    void onCreateFromCartesianRequested(const std::string& label, double x, double y);
    void onCreateFromPolarRequested(const std::string& label, double r, double theta);

    void onStoreNewRequested(const View::ViewCoordinateGroupFormState& state);
    void onRetrieveByLabelRequested(const std::string& label);
    void onViewAllRequested();

    void onModifyRequested(int id, const View::ViewCoordinateGroupFormState& state);
    void onDeleteRequested(int id);

    void onSelectGroupRequested(int id);
};

} // namespace Controller