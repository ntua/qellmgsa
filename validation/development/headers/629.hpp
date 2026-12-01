#ifndef DCC_MVC_H
#define DCC_MVC_H

#include <string>
#include <vector>
#include <utility>

namespace Model {

class CartesianCoordinate {
private:
    double x_;
    double y_;
public:
    CartesianCoordinate(double x = 0.0, double y = 0.0);
    double getX() const;
    double getY() const;
    void setX(double x);
    void setY(double y);
};

class PolarCoordinate {
private:
    double r_;
    double theta_;
public:
    PolarCoordinate(double r = 0.0, double theta = 0.0);
    double getR() const;
    double getTheta() const;
    void setR(double r);
    void setTheta(double theta);
};

class CoordinateGroup {
private:
    int id_;
    std::string timestamp_;
    std::string label_;
    PolarCoordinate polar_;
    CartesianCoordinate cartesian_;
public:
    CoordinateGroup();
    int getId() const;
    std::string getTimestamp() const;
    std::string getLabel() const;
    const PolarCoordinate& getPolar() const;
    const CartesianCoordinate& getCartesian() const;
    void setId(int id);
    void setTimestamp(const std::string& timestamp);
    void setLabel(const std::string& label);
    void setPolar(const PolarCoordinate& polar);
    void setCartesian(const CartesianCoordinate& cartesian);
};

class CoordinateConverter {
public:
    CartesianCoordinate toCartesian(const PolarCoordinate& polar) const;
    PolarCoordinate toPolar(const CartesianCoordinate& cartesian) const;
};

class DatabaseConnection {
private:
    std::string host_;
    std::string user_;
    std::string password_;
    std::string database_;
    bool connected_;
public:
    DatabaseConnection(const std::string& host, const std::string& user, const std::string& password, const std::string& database);
    bool connect();
    void disconnect();
    bool isConnected() const;
    // Placeholder for query execution methods
    bool executeQuery(const std::string& query);
    std::vector<std::vector<std::string>> executeSelectQuery(const std::string& query);
};

class CoordinateGroupRepository {
private:
    DatabaseConnection* connection_;
public:
    CoordinateGroupRepository(DatabaseConnection* connection);
    bool create(CoordinateGroup& group);
    bool update(const CoordinateGroup& group);
    bool deleteById(int id);
    std::vector<CoordinateGroup> getAll();
    std::vector<CoordinateGroup> getByLabel(const std::string& label);
};

} // namespace Model

namespace View {

struct CoordinateInput {
    std::string label;
    bool isCartesian;
    double val1;
    double val2;
};

class DCCMainView {
public:
    virtual ~DCCMainView();
    virtual void displayGroups(const std::vector<Model::CoordinateGroup>& groups) = 0;
    virtual CoordinateInput getCreateInput() = 0;
    virtual std::pair<int, CoordinateInput> getModifyInput() = 0;
    virtual std::string getViewByLabelInput() = 0;
    virtual int getDeleteId() = 0;
    virtual void showError(const std::string& message) = 0;
    virtual void showMessage(const std::string& message) = 0;
};

} // namespace View

namespace Controller {

class DCCController {
private:
    View::DCCMainView* view_;
    Model::CoordinateGroupRepository* repository_;
    Model::CoordinateConverter* converter_;
    Model::DatabaseConnection* connection_;
public:
    DCCController(View::DCCMainView* view, Model::CoordinateGroupRepository* repository, Model::CoordinateConverter* converter, Model::DatabaseConnection* connection);
    ~DCCController();
    void createGroup();
    void modifyGroup();
    void deleteGroup();
    void viewAllGroups();
    void viewGroupsByLabel();
};

} // namespace Controller

#endif // DCC_MVC_H