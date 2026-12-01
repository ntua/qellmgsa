#include <string>
#include <vector>

// Forward declarations for cross-namespace dependencies
namespace Data {
    class CoordinateGroupDAO;
}

namespace Business {

class CartesianCoordinate {
public:
    double x;
    double y;

    CartesianCoordinate(double x_val = 0.0, double y_val = 0.0) : x(x_val), y(y_val) {}
};

class PolarCoordinate {
public:
    double r;
    double theta;

    PolarCoordinate(double r_val = 0.0, double theta_val = 0.0) : r(r_val), theta(theta_val) {}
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
    int getId() const;
    void setId(int newId);
    std::string getTimestamp() const;
    void setTimestamp(const std::string& newTimestamp);
    std::string getLabel() const;
    void setLabel(const std::string& newLabel);
    PolarCoordinate getPolar() const;
    void setPolar(const PolarCoordinate& newPolar);
    CartesianCoordinate getCartesian() const;
    void setCartesian(const CartesianCoordinate& newCartesian);
};

class CoordinateConverter {
public:
    static PolarCoordinate toPolar(const CartesianCoordinate& cart);
    static CartesianCoordinate toCartesian(const PolarCoordinate& pol);
};

class CoordinateGroupService {
private:
    Data::CoordinateGroupDAO* dao;

public:
    CoordinateGroupService(Data::CoordinateGroupDAO* dao_ptr);
    bool createCoordinateGroup(CoordinateGroup& group, const std::string& sourceType, double val1, double val2);
    bool modifyCoordinateGroup(int id, const std::string& newLabel, const std::string& sourceType, double val1, double val2);
    bool deleteCoordinateGroup(int id);
    std::vector<CoordinateGroup> viewAllCoordinateGroups();
    std::vector<CoordinateGroup> viewCoordinateGroupsByLabel(const std::string& label);
};

} // namespace Business

namespace Data {

class DBConnection {
private:
    // Implementation details hidden
public:
    DBConnection();
    ~DBConnection();
    bool connect(const std::string& host, const std::string& user, const std::string& pass, const std::string& db);
    bool disconnect();
};

class CoordinateGroupDAO {
private:
    DBConnection* connection;

public:
    CoordinateGroupDAO(DBConnection* conn);
    bool insert(Business::CoordinateGroup& group);
    bool update(const Business::CoordinateGroup& group);
    bool deleteById(int id);
    std::vector<Business::CoordinateGroup> findAll();
    std::vector<Business::CoordinateGroup> findByLabel(const std::string& label);
};

} // namespace Data

namespace Presentation {

class MainGUI {
private:
    Business::CoordinateGroupService* service;
    // Abstract GUI components (e.g., buttons, fields)

public:
    MainGUI(Business::CoordinateGroupService* serv);
    void display();
    void handleCreate();
    void handleModify();
    void handleViewAll();
    void handleViewByLabel();
    void handleDelete();
};

} // namespace Presentation