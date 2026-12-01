#ifndef DCC_MVC_H
#define DCC_MVC_H

#include <vector>
#include <string>
#include <ctime>

namespace Model {

class ModelCartesianCoordinate {
public:
    double x;
    double y;

    ModelCartesianCoordinate(double px = 0.0, double py = 0.0);
};

class ModelPolarCoordinate {
public:
    double r;
    double theta;

    ModelPolarCoordinate(double pr = 0.0, double ptheta = 0.0);
};

class ModelCoordinateConverter {
public:
    ModelPolarCoordinate convertToPolar(const ModelCartesianCoordinate& cart) const;
    ModelCartesianCoordinate convertToCartesian(const ModelPolarCoordinate& pol) const;
};

class ModelCoordinateGroup {
private:
    int id;
    std::string label;
    std::time_t timestamp;
    ModelCartesianCoordinate cartesian;
    ModelPolarCoordinate polar;
public:
    ModelCoordinateGroup();
    int getId() const;
    const std::string& getLabel() const;
    std::time_t getTimestamp() const;
    const ModelCartesianCoordinate& getCartesian() const;
    const ModelPolarCoordinate& getPolar() const;
    void setId(int newId);
    void setLabel(const std::string& newLabel);
    void setTimestamp(std::time_t newTime);
    void setCartesian(const ModelCartesianCoordinate& cart);
    void setPolar(const ModelPolarCoordinate& pol);
};

class ModelDatabaseManager {
public:
    ModelDatabaseManager();
    ~ModelDatabaseManager();
    void storeCoordinateGroup(ModelCoordinateGroup& group);
    std::vector<ModelCoordinateGroup> retrieveAllCoordinateGroups() const;
    ModelCoordinateGroup retrieveCoordinateGroupByLabel(const std::string& label) const;
    void updateCoordinateGroup(const ModelCoordinateGroup& group);
    void deleteCoordinateGroup(int id);
};

} // namespace Model

namespace Controller {
    class ControllerApplication;
} // forward declaration

namespace View {

class ViewUserInterface {
private:
    Controller::ControllerApplication* controller;
public:
    ViewUserInterface();
    void setController(Controller::ControllerApplication* ctrl);
    void displayMainMenu();
    void displayCoordinateGroups(const std::vector<Model::ModelCoordinateGroup>& groups);
    void displayCoordinateGroup(const Model::ModelCoordinateGroup& group);
    void displayError(const std::string& message);
    std::string getStringInput(const std::string& prompt);
    double getDoubleInput(const std::string& prompt);
    Model::ModelCartesianCoordinate getCartesianInput();
    Model::ModelPolarCoordinate getPolarInput();
    std::string getLabel();
    int getGroupId();
    bool getCoordinateTypeChoice(); // true for Cartesian, false for Polar
};

} // namespace View

namespace Controller {

class ControllerApplication {
private:
    View::ViewUserInterface* view;
    Model::ModelDatabaseManager* database;
    Model::ModelCoordinateConverter* converter;
public:
    ControllerApplication(View::ViewUserInterface* v, Model::ModelDatabaseManager* db, Model::ModelCoordinateConverter* conv);
    void run();
    void createCoordinateGroup();
    void retrieveAllCoordinateGroups();
    void retrieveCoordinateGroupByLabel();
    void modifyCoordinateGroup();
    void deleteCoordinateGroup();
};

} // namespace Controller

#endif // DCC_MVC_H