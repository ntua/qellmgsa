#ifndef DCC_MVC_H
#define DCC_MVC_H

#include <string>
#include <vector>

// Forward declarations are not strictly needed since declarations are ordered, but included for clarity if cross-references occur.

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
public:
    int id;
    std::string timestamp;
    std::string label;
    PolarCoordinate polar;
    CartesianCoordinate cartesian;

    CoordinateGroup();
};

class CoordinateConverter {
public:
    static PolarCoordinate toPolar(const CartesianCoordinate& cart);
    static CartesianCoordinate toCartesian(const PolarCoordinate& polar);
};

class DatabaseConnection {
private:
    std::string host;
    int port;
    std::string user;
    std::string password;
    std::string database;

public:
    DatabaseConnection();
    ~DatabaseConnection();

    bool connect(const std::string& h, int p, const std::string& u, const std::string& pw, const std::string& db);
    void disconnect();
    // Assume internal methods for querying, not exposed here.
};

class CoordinateRepository {
private:
    DatabaseConnection dbConnection;

public:
    CoordinateRepository();
    ~CoordinateRepository();

    void create(CoordinateGroup& group);
    void update(const CoordinateGroup& group);
    void deleteById(int id);
    std::vector<CoordinateGroup> getAll();
    std::vector<CoordinateGroup> getByLabel(const std::string& label);
};

} // namespace Model

namespace View {

class MainView {
public:
    virtual ~MainView() = default;

    virtual void displayGroups(const std::vector<Model::CoordinateGroup>& groups) = 0;
    virtual void showError(const std::string& message) = 0;

    // For create: returns true if input provided, sets out parameters
    virtual bool getCreateInput(std::string& label, bool& isCartesian, double& val1, double& val2) = 0;

    // For modify: returns true if input provided, sets out parameters including selected id
    virtual bool getModifyInput(int& selectedId, std::string& newLabel, bool& isCartesian, double& val1, double& val2) = 0;

    // For view by label
    virtual std::string getSearchLabel() = 0;

    // For delete
    virtual int getSelectedIdForDelete() = 0;
};

} // namespace View

namespace Controller {

class MainController {
private:
    Model::CoordinateRepository* repository;
    Model::CoordinateConverter* converter; // Though static, instance for association
    View::MainView* view;

public:
    MainController(Model::CoordinateRepository* repo, Model::CoordinateConverter* conv, View::MainView* v);
    ~MainController();

    void handleCreate();
    void handleModify();
    void handleViewAll();
    void handleViewByLabel();
    void handleDelete();
};

} // namespace Controller

#endif // DCC_MVC_H