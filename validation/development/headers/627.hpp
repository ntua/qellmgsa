#include <string>
#include <vector>
#include <utility>

namespace Model {

enum class CoordinateType { Cartesian, Polar };

class PolarCoordinate {
private:
    double r;
    double theta;
public:
    PolarCoordinate();
    PolarCoordinate(double r, double theta);
    double getR() const;
    double getTheta() const;
    void setR(double r);
    void setTheta(double theta);
};

class CartesianCoordinate {
private:
    double x;
    double y;
public:
    CartesianCoordinate();
    CartesianCoordinate(double x, double y);
    double getX() const;
    double getY() const;
    void setX(double x);
    void setY(double y);
};

class CoordinateConverter {
public:
    static CartesianCoordinate toCartesian(const PolarCoordinate& polar);
    static PolarCoordinate toPolar(const CartesianCoordinate& cartesian);
};

class CoordinateGroup {
private:
    int id;
    std::string timestamp;
    std::string label;
    PolarCoordinate polar;
    CartesianCoordinate cartesian;
public:
    CoordinateGroup();
    CoordinateGroup(const std::string& label, const PolarCoordinate& polar, const CartesianCoordinate& cartesian);
    int getId() const;
    void setId(int id);
    std::string getTimestamp() const;
    void setTimestamp(const std::string& timestamp);
    std::string getLabel() const;
    void setLabel(const std::string& label);
    PolarCoordinate getPolar() const;
    void setPolar(const PolarCoordinate& polar);
    CartesianCoordinate getCartesian() const;
    void setCartesian(const CartesianCoordinate& cartesian);
};

class DatabaseConnection {
private:
    std::string host;
    std::string user;
    std::string password;
    std::string database;
    bool connected;
public:
    DatabaseConnection(const std::string& host, const std::string& user, const std::string& password, const std::string& database);
    bool connect();
    void disconnect();
    bool isConnected() const;
};

class CoordinateGroupRepository {
private:
    DatabaseConnection* connection;
public:
    CoordinateGroupRepository(DatabaseConnection* connection);
    void create(CoordinateGroup& group);
    void update(const CoordinateGroup& group);
    void deleteGroup(int id);
    std::vector<CoordinateGroup> findAll();
    std::vector<CoordinateGroup> findByLabel(const std::string& label);
};

} // namespace Model

namespace View {
class MainView;
} // namespace View

namespace Controller {
class MainController;
} // namespace Controller

namespace View {

class MainView {
private:
    Controller::MainController* controller;
public:
    MainView();
    ~MainView();
    void setController(Controller::MainController* ctrl);
    void show();
    Model::CoordinateType getCoordinateType() const;
    std::pair<double, double> getCoordinateValues() const;
    std::string getLabelInput() const;
    std::string getSearchLabel() const;
    int getSelectedGroupId() const;
    void displayGroups(const std::vector<Model::CoordinateGroup>& groups);
    void displayError(const std::string& message);
    void clearInputs();
};

} // namespace View

namespace Controller {

class MainController {
private:
    View::MainView* view;
    Model::CoordinateGroupRepository* repository;
public:
    MainController(View::MainView* view, Model::CoordinateGroupRepository* repository);
    ~MainController();
    void onCreate();
    void onModify();
    void onViewAll();
    void onViewByLabel();
    void onDelete();
};

} // namespace Controller