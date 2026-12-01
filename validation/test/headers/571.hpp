#pragma once

#include <string>
#include <vector>

namespace Server {

struct CartesianCoordinate {
    double x;
    double y;
};

struct PolarCoordinate {
    double r;
    double theta;
};

class CoordinateConverter {
public:
    PolarCoordinate toPolar(const CartesianCoordinate& cart) const;
    CartesianCoordinate toCartesian(const PolarCoordinate& pol) const;
};

class CoordinateGroup {
private:
    int id;
    std::string label;
    std::string timestamp;
    CartesianCoordinate cartesian;
    PolarCoordinate polar;

public:
    int getId() const;
    std::string getLabel() const;
    std::string getTimestamp() const;
    CartesianCoordinate getCartesian() const;
    PolarCoordinate getPolar() const;

    void setLabel(const std::string& l);
    void setCartesian(const CartesianCoordinate& c);
    void setPolar(const PolarCoordinate& p);
};

class DatabaseConnector {
private:
    std::string host;
    std::string user;
    std::string password;
    std::string database;

public:
    DatabaseConnector(const std::string& h, const std::string& u, const std::string& p, const std::string& d);
    void connect();
    void disconnect();
};

class CoordinateDAO {
private:
    DatabaseConnector* connector;

public:
    CoordinateDAO(DatabaseConnector* conn);
    void store(CoordinateGroup& group);
    CoordinateGroup retrieveByLabel(const std::string& label);
    std::vector<CoordinateGroup> retrieveAll();
    void update(const CoordinateGroup& group);
    void deleteGroup(int id);
};

class CoordinateService {
private:
    CoordinateConverter* converter;
    CoordinateDAO* dao;

public:
    CoordinateService(CoordinateConverter* conv, CoordinateDAO* d);
    CoordinateGroup createFromCartesian(const std::string& label, double x, double y);
    CoordinateGroup createFromPolar(const std::string& label, double r, double theta);
    void storeGroup(CoordinateGroup& group);
    CoordinateGroup retrieveByLabel(const std::string& label);
    std::vector<CoordinateGroup> retrieveAll();
    void updateGroup(const CoordinateGroup& group);
    void deleteGroup(int id);
    CoordinateConverter* getConverter();
};

} // namespace Server

namespace Client {

class UserInterface {
public:
    void showMenu();
    std::string getLabelInput();
    int getInputChoice();
    Server::CartesianCoordinate getCartesianInput();
    Server::PolarCoordinate getPolarInput();
    void displayGroup(const Server::CoordinateGroup& group);
    void displayAll(const std::vector<Server::CoordinateGroup>& groups);
    std::string getTimestamp() const; // For potential client-side use
};

class Controller {
private:
    UserInterface* ui;
    ::Server::CoordinateService* service;

public:
    Controller(UserInterface* u, ::Server::CoordinateService* s);
    void start();
    void handleCreate();
    void handleRetrieve();
    void handleModify();
    void handleDelete();
};

} // namespace Client