#pragma once

#include <string>
#include <vector>
#include <ctime>

namespace Model {

class CartesianCoordinate {
public:
    CartesianCoordinate(float x, float y);
    float getX() const;
    float getY() const;
    void setX(float x);
    void setY(float y);
private:
    float x;
    float y;
};

class PolarCoordinate {
public:
    PolarCoordinate(float r, float theta);
    float getR() const;
    float getTheta() const;
    void setR(float r);
    void setTheta(float theta);
private:
    float r;
    float theta;
};

class CoordinateGroup {
public:
    CoordinateGroup();
    int getId() const;
    void setId(int id);
    std::string getLabel() const;
    void setLabel(const std::string& label);
    std::time_t getTimestamp() const;
    void setTimestamp(std::time_t ts);
    const CartesianCoordinate& getCartesian() const;
    void setCartesian(const CartesianCoordinate& cart);
    const PolarCoordinate& getPolar() const;
    void setPolar(const PolarCoordinate& polar);
private:
    int id;
    std::string label;
    std::time_t timestamp;
    CartesianCoordinate cartesian;
    PolarCoordinate polar;
};

class CoordinateConverter {
public:
    static PolarCoordinate convertToPolar(const CartesianCoordinate& cart);
    static CartesianCoordinate convertToCartesian(const PolarCoordinate& polar);
};

class DatabaseManager {
public:
    DatabaseManager();
    ~DatabaseManager();
    void storeCoordinateGroup(CoordinateGroup& group);
    std::vector<CoordinateGroup> retrieveAllCoordinateGroups() const;
    CoordinateGroup retrieveCoordinateGroupByLabel(const std::string& label) const;
    void updateCoordinateGroup(const CoordinateGroup& group);
    void deleteCoordinateGroup(int id);
};

} // namespace Model

namespace View {

class CoordinateView {
public:
    CoordinateView();
    void displayMainMenu();
    int getUserChoice();
    std::string getLabelInput();
    Model::CartesianCoordinate getCartesianInput();
    Model::PolarCoordinate getPolarInput();
    int getCoordinateTypeChoice();
    void displayCoordinateGroup(const Model::CoordinateGroup& group);
    void displayAllCoordinateGroups(const std::vector<Model::CoordinateGroup>& groups);
    void displayErrorMessage(const std::string& msg);
    void displaySuccessMessage(const std::string& msg);
    Model::CoordinateGroup getUpdatedGroup(const Model::CoordinateGroup& existing);
    int getIdToDelete();
    std::string getLabelForRetrieval();
};

} // namespace View

namespace Controller {

class CoordinateController {
public:
    CoordinateController(Model::DatabaseManager& db, View::CoordinateView& vw);
    void runApplication();
private:
    void handleCreate();
    void handleRetrieveAll();
    void handleRetrieveByLabel();
    void handleModify();
    void handleDelete();
    Model::DatabaseManager& database;
    View::CoordinateView& view;
};

} // namespace Controller