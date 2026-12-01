#pragma once

#include <vector>
#include <string>

namespace Model {
    class ModelPolarCoordinate;
    class ModelCartesianCoordinate;
    class ModelCoordinateGroup;
}

namespace Controller {
    class ControllerApplication;
}

namespace Model {

class ModelPolarCoordinate {
private:
    double r;
    double theta;

public:
    ModelPolarCoordinate(double r, double theta);

    double getR() const;
    double getTheta() const;
};

class ModelCartesianCoordinate {
private:
    double x;
    double y;

public:
    ModelCartesianCoordinate(double x, double y);

    double getX() const;
    double getY() const;
};

class ModelCoordinateGroup {
private:
    int id;
    std::string timestamp;
    std::string label;
    ModelPolarCoordinate polar;
    ModelCartesianCoordinate cartesian;

public:
    ModelCoordinateGroup(int id, const std::string& timestamp, const std::string& label, const ModelPolarCoordinate& polar, const ModelCartesianCoordinate& cartesian);

    int getId() const;
    std::string getTimestamp() const;
    std::string getLabel() const;
    const ModelPolarCoordinate& getPolar() const;
    const ModelCartesianCoordinate& getCartesian() const;
};

class ModelCoordinateConverter {
public:
    static ModelCartesianCoordinate toCartesian(const ModelPolarCoordinate& polar);
    static ModelPolarCoordinate toPolar(const ModelCartesianCoordinate& cartesian);
};

class ModelDatabaseConnection {
private:
    std::string host;
    std::string user;
    std::string password;
    std::string database;

public:
    ModelDatabaseConnection(const std::string& host, const std::string& user, const std::string& password, const std::string& database);

    bool connect();
    void disconnect();
    bool isConnected() const;
};

class ModelCoordinateGroupRepository {
private:
    ModelDatabaseConnection* connection;

public:
    ModelCoordinateGroupRepository(ModelDatabaseConnection* connection);

    std::vector<ModelCoordinateGroup> findAll();
    std::vector<ModelCoordinateGroup> findByLabel(const std::string& label);
    ModelCoordinateGroup getById(int id);
    ModelCoordinateGroup insert(const std::string& label, const ModelPolarCoordinate& polar, const ModelCartesianCoordinate& cartesian);
    void update(const ModelCoordinateGroup& group);
    void remove(int id);
};

} // namespace Model

namespace View {

class ViewApplication {
private:
    Controller::ControllerApplication* controller;

public:
    ViewApplication();

    void setController(Controller::ControllerApplication* ctrl);
    void displayGroups(const std::vector<Model::ModelCoordinateGroup>& groups);
    void showError(const std::string& message);
    std::string getInputLabel() const;
    std::string getInputType() const;
    double getInputValue1() const;
    double getInputValue2() const;
    std::string getSearchLabel() const;
    int getSelectedId() const;
    void populateForModify(const Model::ModelCoordinateGroup& group);
};

} // namespace View

namespace Controller {

class ControllerApplication {
private:
    View::ViewApplication* view;
    Model::ModelCoordinateGroupRepository* repository;

public:
    ControllerApplication(View::ViewApplication* view, Model::ModelCoordinateGroupRepository* repository);

    void onCreate();
    void onModify();
    void onViewAll();
    void onViewByLabel();
    void onDelete();
};

} // namespace Controller