#ifndef DCC_ARCHITECTURE_H
#define DCC_ARCHITECTURE_H

#include <vector>
#include <string>

// Forward declarations for cross-namespace dependencies
namespace Controller { class ApplicationController; }
namespace Model { class CoordinateGroup; }

namespace Model {

class CartesianCoordinate {
public:
    double x;
    double y;

    CartesianCoordinate(double x_val = 0.0, double y_val = 0.0);
};

class PolarCoordinate {
public:
    double r;
    double theta;

    PolarCoordinate(double r_val = 0.0, double theta_val = 0.0);
};

class CoordinateGroup {
private:
    int id;
    std::string timestamp;
    std::string label;
    CartesianCoordinate cartesian;
    PolarCoordinate polar;

public:
    CoordinateGroup();
    CoordinateGroup(const std::string& lbl, const CartesianCoordinate& c, const PolarCoordinate& p);

    int getId() const;
    std::string getTimestamp() const;
    std::string getLabel() const;
    CartesianCoordinate getCartesian() const;
    PolarCoordinate getPolar() const;

    void setId(int new_id);
    void setTimestamp(const std::string& ts);
    void setLabel(const std::string& lbl);
    void setCartesian(const CartesianCoordinate& c);
    void setPolar(const PolarCoordinate& p);
};

class CoordinateConverter {
public:
    PolarCoordinate toPolar(const CartesianCoordinate& cart) const;
    CartesianCoordinate toCartesian(const PolarCoordinate& pol) const;
};

class DatabaseManager {
private:
    // Private members for connection handling would go here

public:
    DatabaseManager();
    ~DatabaseManager();

    bool connect(const std::string& host, const std::string& user, const std::string& pass, const std::string& db_name);

    void insertCoordinateGroup(CoordinateGroup& group);
    void updateCoordinateGroup(const CoordinateGroup& group);
    void deleteCoordinateGroup(int id);
    std::vector<CoordinateGroup> getAllCoordinateGroups();
    std::vector<CoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
};

} // namespace Model

namespace View {

class ApplicationView {
private:
    Controller::ApplicationController* controller;

public:
    ApplicationView();

    void setController(Controller::ApplicationController* ctrl);

    void displayGroups(const std::vector<Model::CoordinateGroup>& groups);
    void displayError(const std::string& message);
};

} // namespace View

namespace Controller {

class ApplicationController {
private:
    Model::DatabaseManager* db_manager;
    Model::CoordinateConverter* converter;
    View::ApplicationView* view;

public:
    ApplicationController(Model::DatabaseManager* db, Model::CoordinateConverter* conv, View::ApplicationView* v);

    void handleCreateCoordinateGroup();
    void handleModifyCoordinateGroup();
    void handleViewAllCoordinateGroups();
    void handleViewCoordinateGroupByLabel();
    void handleDeleteCoordinateGroup();
};

} // namespace Controller

#endif // DCC_ARCHITECTURE_H