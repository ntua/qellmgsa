#ifndef DCC_ARCHITECTURE_H
#define DCC_ARCHITECTURE_H

#include <string>
#include <vector>

namespace Business {

class CartesianCoordinate {
private:
    double x;
    double y;

public:
    CartesianCoordinate(double x, double y);
    double getX() const;
    double getY() const;
    void setX(double val);
    void setY(double val);
};

class PolarCoordinate {
private:
    double r;
    double theta;

public:
    PolarCoordinate(double r, double theta);
    double getR() const;
    double getTheta() const;
    void setR(double val);
    void setTheta(double val);
};

class CoordinateGroup {
private:
    int id;
    std::string label;
    std::string timestamp;
    CartesianCoordinate cartesian;
    PolarCoordinate polar;

public:
    CoordinateGroup(const std::string& label, const CartesianCoordinate& cartesian, const PolarCoordinate& polar);
    int getId() const;
    void setId(int val);
    std::string getLabel() const;
    void setLabel(const std::string& val);
    std::string getTimestamp() const;
    void setTimestamp(const std::string& val);
    CartesianCoordinate getCartesian() const;
    void setCartesian(const CartesianCoordinate& val);
    PolarCoordinate getPolar() const;
    void setPolar(const PolarCoordinate& val);
};

} // namespace Business

namespace Data {

class DatabaseConnection {
public:
    DatabaseConnection(const std::string& host, const std::string& user, const std::string& pass, const std::string& db);
    ~DatabaseConnection();
};

class CoordinateRepository {
private:
    DatabaseConnection* connection;

public:
    CoordinateRepository(DatabaseConnection* conn);
    ~CoordinateRepository();
    int storeCoordinateGroup(Business::CoordinateGroup& group);
    std::vector<Business::CoordinateGroup> getAllCoordinateGroups() const;
    std::vector<Business::CoordinateGroup> getCoordinateGroupsByLabel(const std::string& label) const;
    Business::CoordinateGroup getCoordinateGroupById(int id) const;
    void updateCoordinateGroup(const Business::CoordinateGroup& group);
    void deleteCoordinateGroup(int id);
};

} // namespace Data

namespace Business {

class CoordinateConverter {
public:
    static PolarCoordinate toPolar(const CartesianCoordinate& cart);
    static CartesianCoordinate toCartesian(const PolarCoordinate& pol);
};

class CoordinateService {
private:
    Data::CoordinateRepository* repository;

public:
    CoordinateService(Data::CoordinateRepository* repo);
    ~CoordinateService();
    CoordinateGroup createFromCartesian(const std::string& label, double x, double y);
    CoordinateGroup createFromPolar(const std::string& label, double r, double theta);
    std::vector<CoordinateGroup> retrieveAll();
    std::vector<CoordinateGroup> retrieveByLabel(const std::string& label);
    CoordinateGroup retrieveById(int id);
    void modifyCoordinateGroup(const CoordinateGroup& updatedGroup);
    void deleteCoordinateGroup(int id);
    static std::string getCurrentTimestamp();
};

} // namespace Business

namespace Presentation {

class UserInterface {
private:
    Business::CoordinateService* service;

public:
    UserInterface(Business::CoordinateService* svc);
    ~UserInterface();
    void run();
    void handleCreate();
    void handleRetrieve();
    void handleModify();
    void handleDelete();
};

} // namespace Presentation

#endif // DCC_ARCHITECTURE_H