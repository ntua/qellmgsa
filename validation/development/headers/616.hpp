#ifndef DCC_H
#define DCC_H

#include <vector>
#include <string>

namespace View {
class DCCView;
}

namespace Controller {
class DCCController;
}

namespace Model {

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
    void setId(int id);
    std::string getTimestamp() const;
    void setTimestamp(const std::string& timestamp);
    std::string getLabel() const;
    void setLabel(const std::string& label);
    const PolarCoordinate& getPolar() const;
    void setPolar(const PolarCoordinate& polar);
    const CartesianCoordinate& getCartesian() const;
    void setCartesian(const CartesianCoordinate& cartesian);
};

class CoordinateConverter {
public:
    static PolarCoordinate convertToPolar(const CartesianCoordinate& cartesian);
    static CartesianCoordinate convertToCartesian(const PolarCoordinate& polar);
};

class CoordinateRepository {
private:
    void* connection_;
public:
    CoordinateRepository(const std::string& host, const std::string& user, const std::string& pass, const std::string& db);
    ~CoordinateRepository();
    void createGroup(CoordinateGroup& group);
    void updateGroup(const CoordinateGroup& group);
    void deleteGroup(int id);
    std::vector<CoordinateGroup> getAllGroups() const;
    std::vector<CoordinateGroup> getGroupsByLabel(const std::string& label) const;
};

} // namespace Model

namespace View {

class DCCView {
private:
    Controller::DCCController* controller_;
public:
    DCCView(Controller::DCCController* controller);
    ~DCCView();
    void displayGroups(const std::vector<Model::CoordinateGroup>& groups);
    void showError(const std::string& message);
    void showCreateForm();
    void showModifyForm(const Model::CoordinateGroup& group);
    std::string getLabel() const;
    std::string getCoordinateType() const;
    double getCoordinateValue1() const;
    double getCoordinateValue2() const;
    std::string getSearchLabel() const;
    int getSelectedGroupId() const;
};

} // namespace View

namespace Controller {

class DCCController {
private:
    Model::CoordinateRepository* repository_;
    View::DCCView* view_;
public:
    DCCController(Model::CoordinateRepository* repository, View::DCCView* view);
    ~DCCController();
    void handleCreate();
    void handleUpdate();
    void handleDelete();
    void handleViewAll();
    void handleViewByLabel();
};

} // namespace Controller

#endif // DCC_H