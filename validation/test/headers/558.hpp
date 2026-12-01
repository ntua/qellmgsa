#ifndef DCC_ARCHITECTURE_H
#define DCC_ARCHITECTURE_H

#include <string>
#include <vector>

namespace Data {

class PolarCoordinate {
private:
    double r_;
    double theta_;
public:
    PolarCoordinate();
    PolarCoordinate(double r, double theta);
    double getR() const;
    void setR(double r);
    double getTheta() const;
    void setTheta(double theta);
};

class CartesianCoordinate {
private:
    double x_;
    double y_;
public:
    CartesianCoordinate();
    CartesianCoordinate(double x, double y);
    double getX() const;
    void setX(double x);
    double getY() const;
    void setY(double y);
};

class CoordinateGroupEntity {
private:
    int id_;
    std::string timestamp_;
    std::string label_;
    PolarCoordinate polar_;
    CartesianCoordinate cartesian_;
public:
    CoordinateGroupEntity();
    CoordinateGroupEntity(int id, const std::string& timestamp, const std::string& label, const PolarCoordinate& polar, const CartesianCoordinate& cartesian);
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

class DatabaseConnector {
private:
    std::string host_;
    std::string user_;
    std::string password_;
    std::string database_;
    bool connected_;
public:
    DatabaseConnector(const std::string& host, const std::string& user, const std::string& password, const std::string& database);
    ~DatabaseConnector();
    bool connect();
    bool disconnect();
    bool isConnected() const;
};

class CoordinateGroupDAO {
private:
    DatabaseConnector connector_;
public:
    CoordinateGroupDAO(const std::string& host, const std::string& user, const std::string& password, const std::string& database);
    void create(CoordinateGroupEntity& entity);
    void update(const CoordinateGroupEntity& entity);
    void deleteById(int id);
    CoordinateGroupEntity findById(int id);
    std::vector<CoordinateGroupEntity> findAll();
    std::vector<CoordinateGroupEntity> findByLabel(const std::string& label);
};

} // namespace Data

namespace Business {

class CoordinateConverter {
public:
    static Data::PolarCoordinate toPolar(const Data::CartesianCoordinate& cart);
    static Data::CartesianCoordinate toCartesian(const Data::PolarCoordinate& pol);
};

class CoordinateGroupService {
private:
    Data::CoordinateGroupDAO& dao_;
public:
    CoordinateGroupService(Data::CoordinateGroupDAO& dao);
    void createCoordinateGroup(const std::string& label, bool isCartesian, double val1, double val2);
    void modifyCoordinateGroup(int id, const std::string& newLabel, bool isCartesian, double val1, double val2);
    Data::CoordinateGroupEntity getCoordinateGroupById(int id);
    std::vector<Data::CoordinateGroupEntity> viewAllCoordinateGroups();
    std::vector<Data::CoordinateGroupEntity> viewCoordinateGroupsByLabel(const std::string& label);
    void deleteCoordinateGroup(int id);
};

} // namespace Business

namespace Presentation {

class UserInterface {
private:
    Business::CoordinateGroupService& service_;
public:
    UserInterface(Business::CoordinateGroupService& service);
    void run();
    void handleCreate();
    void handleModify();
    void handleViewAll();
    void handleViewByLabel();
    void handleDelete();
};

} // namespace Presentation

#endif // DCC_ARCHITECTURE_H