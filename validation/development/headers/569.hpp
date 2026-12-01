#pragma once

#include <string>
#include <vector>

namespace Business {

class PolarCoordinate {
private:
    double r;
    double theta;
public:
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
    CartesianCoordinate(double x, double y);
    double getX() const;
    double getY() const;
    void setX(double x);
    void setY(double y);
};

class CoordinateGroup {
private:
    int id;
    std::string timestamp;
    std::string label;
    PolarCoordinate polar;
    CartesianCoordinate cartesian;
public:
    CoordinateGroup(const std::string& label, const PolarCoordinate& polar, const CartesianCoordinate& cartesian);
    CoordinateGroup(int id, const std::string& timestamp, const std::string& label, const PolarCoordinate& polar, const CartesianCoordinate& cartesian);
    int getId() const;
    std::string getTimestamp() const;
    std::string getLabel() const;
    PolarCoordinate getPolar() const;
    CartesianCoordinate getCartesian() const;
    void setId(int id);
    void setTimestamp(const std::string& timestamp);
    void setLabel(const std::string& label);
    void setPolar(const PolarCoordinate& polar);
    void setCartesian(const CartesianCoordinate& cartesian);
};

class CoordinateConverter {
public:
    CartesianCoordinate convertToCartesian(const PolarCoordinate& polar) const;
    PolarCoordinate convertToPolar(const CartesianCoordinate& cartesian) const;
};

} // namespace Business

namespace Data {

class DatabaseConnection {
private:
    std::string host;
    std::string user;
    std::string password;
    std::string database;
public:
    DatabaseConnection(const std::string& host, const std::string& user, const std::string& password, const std::string& database);
    ~DatabaseConnection();
    void connect();
    void disconnect();
};

class CoordinateRepository {
private:
    DatabaseConnection* connection;
public:
    CoordinateRepository(DatabaseConnection* connection);
    int create(Business::CoordinateGroup& group);
    void update(const Business::CoordinateGroup& group);
    void deleteById(int id);
    std::vector<Business::CoordinateGroup> findAll();
    std::vector<Business::CoordinateGroup> findByLabel(const std::string& label);
};

} // namespace Data

namespace Business {

class CoordinateService {
private:
    Data::CoordinateRepository* repository;
    CoordinateConverter converter;
public:
    CoordinateService(Data::CoordinateRepository* repository);
    void createCoordinateGroup(const std::string& label, const std::string& sourceType, double val1, double val2);
    void modifyCoordinateGroup(int id, const std::string& newLabel, const std::string& sourceType, double val1, double val2);
    std::vector<CoordinateGroup> getAllCoordinateGroups();
    std::vector<CoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
    void deleteCoordinateGroup(int id);
};

} // namespace Business

namespace Presentation {

class CoordinateGUI {
private:
    Business::CoordinateService* service;
public:
    CoordinateGUI(Business::CoordinateService* service);
    void displayInterface();
    void onCreateButtonPressed();
    void onModifyButtonPressed();
    void onViewAllButtonPressed();
    void onViewByLabelButtonPressed();
    void onDeleteButtonPressed();
};

} // namespace Presentation