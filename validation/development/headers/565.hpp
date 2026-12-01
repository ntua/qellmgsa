#ifndef DCC_ARCHITECTURE_H
#define DCC_ARCHITECTURE_H

#include <vector>
#include <string>

namespace Data {

class CartesianCoordinate {
public:
    CartesianCoordinate(double x, double y);
    double getX() const;
    double getY() const;
    void setX(double x);
    void setY(double y);
private:
    double x_;
    double y_;
};

class PolarCoordinate {
public:
    PolarCoordinate(double r, double theta);
    double getR() const;
    double getTheta() const;
    void setR(double r);
    void setTheta(double theta);
private:
    double r_;
    double theta_;
};

class CoordinateGroupEntity {
public:
    CoordinateGroupEntity();
    int getId() const;
    void setId(int id);
    std::string getTimestamp() const;
    void setTimestamp(const std::string& ts);
    std::string getLabel() const;
    void setLabel(const std::string& label);
    PolarCoordinate getPolar() const;
    void setPolar(const PolarCoordinate& polar);
    CartesianCoordinate getCartesian() const;
    void setCartesian(const CartesianCoordinate& cartesian);
private:
    int id_;
    std::string timestamp_;
    std::string label_;
    PolarCoordinate polar_;
    CartesianCoordinate cartesian_;
};

class DatabaseConnection {
public:
    DatabaseConnection();
    ~DatabaseConnection();
    bool connect(const std::string& host, int port, const std::string& user, const std::string& pass, const std::string& db);
    void disconnect();
private:
    // Implementation details omitted
};

class CoordinateGroupRepository {
public:
    CoordinateGroupRepository();
    void create(CoordinateGroupEntity& group);
    void update(const CoordinateGroupEntity& group);
    void deleteById(int id);
    std::vector<CoordinateGroupEntity> findAll();
    std::vector<CoordinateGroupEntity> findByLabel(const std::string& label);
private:
    DatabaseConnection connection_;
};

} // namespace Data

namespace Business {

class CoordinateConverter {
public:
    Data::PolarCoordinate convertToPolar(const Data::CartesianCoordinate& cartesian) const;
    Data::CartesianCoordinate convertToCartesian(const Data::PolarCoordinate& polar) const;
};

class CoordinateGroupService {
public:
    CoordinateGroupService();
    void createGroup(const std::string& type, double val1, double val2, const std::string& label);
    void modifyGroup(int id, const std::string& type, double val1, double val2, const std::string& newLabel);
    void deleteGroup(int id);
    std::vector<Data::CoordinateGroupEntity> getAllGroups();
    std::vector<Data::CoordinateGroupEntity> getGroupsByLabel(const std::string& label);
private:
    Data::CoordinateGroupRepository repository_;
    CoordinateConverter converter_;
};

} // namespace Business

namespace Presentation {

class MainGUI {
public:
    MainGUI();
    ~MainGUI();
    void run();
private:
    void handleAdd();
    void handleUpdate();
    void handleViewAll();
    void handleViewByLabel();
    void handleDelete();
    Business::CoordinateGroupService service_;
    int selectedGroupId_;
};

} // namespace Presentation

#endif // DCC_ARCHITECTURE_H