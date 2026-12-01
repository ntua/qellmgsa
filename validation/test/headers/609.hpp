#pragma once

#include <string>
#include <vector>

namespace Controller {
    class CoordinateController;
}

namespace Model {

class CartesianCoordinate {
private:
    double x;
    double y;
public:
    CartesianCoordinate(double x = 0.0, double y = 0.0);
    double getX() const;
    double getY() const;
    void setX(double x);
    void setY(double y);
};

class PolarCoordinate {
private:
    double r;
    double theta;
public:
    PolarCoordinate(double r = 0.0, double theta = 0.0);
    double getR() const;
    double getTheta() const;
    void setR(double r);
    void setTheta(double theta);
};

class CoordinateConverter {
public:
    static PolarCoordinate convertToPolar(const CartesianCoordinate& cartesian);
    static CartesianCoordinate convertToCartesian(const PolarCoordinate& polar);
};

class CoordinateGroup {
private:
    int id;
    std::string label;
    std::string timestamp;
    CartesianCoordinate cartesian;
    PolarCoordinate polar;
public:
    CoordinateGroup();
    int getId() const;
    void setId(int id);
    std::string getLabel() const;
    void setLabel(const std::string& label);
    std::string getTimestamp() const;
    void setTimestamp(const std::string& timestamp);
    const CartesianCoordinate& getCartesian() const;
    void setCartesian(const CartesianCoordinate& cartesian);
    const PolarCoordinate& getPolar() const;
    void setPolar(const PolarCoordinate& polar);
};

class DatabaseManager {
public:
    DatabaseManager();
    ~DatabaseManager();
    bool connect(const std::string& host, const std::string& user, const std::string& password, const std::string& database);
    int storeCoordinateGroup(CoordinateGroup& group);
    std::vector<CoordinateGroup> retrieveAll();
    CoordinateGroup retrieveByLabel(const std::string& label);
    bool updateCoordinateGroup(const CoordinateGroup& group);
    bool deleteCoordinateGroup(int id);
};

} // namespace Model

namespace View {

class CoordinateView {
private:
    Controller::CoordinateController* controller;
public:
    CoordinateView(Controller::CoordinateController* ctrl);
    void showMainMenu();
    void promptForCoordinateInput(bool isCartesian, bool isModify);
    void promptForLabel();
    void promptForIdToDelete();
    void displayCoordinateGroups(const std::vector<Model::CoordinateGroup>& groups);
    void showMessage(const std::string& message);
};

} // namespace View

namespace Controller {

class CoordinateController {
private:
    View::CoordinateView& view;
    Model::DatabaseManager& dbManager;
public:
    CoordinateController(View::CoordinateView& view, Model::DatabaseManager& dbManager);
    void startApplication();
    void handleCreateCoordinateGroup(bool isCartesian, double val1, double val2, const std::string& label);
    void handleRetrieveAll();
    void handleRetrieveByLabel(const std::string& label);
    void handleModifyCoordinateGroup(int id, bool isCartesian, double val1, double val2, const std::string& newLabel);
    void handleDeleteCoordinateGroup(int id);
};

} // namespace Controller