#ifndef DCC_ARCH_H
#define DCC_ARCH_H

#include <string>
#include <vector>

namespace Server {

class CartesianCoordinate {
public:
    double x;
    double y;

    CartesianCoordinate(double xx = 0.0, double yy = 0.0);
};

class PolarCoordinate {
public:
    double r;
    double theta;

    PolarCoordinate(double rr = 0.0, double th = 0.0);
};

class CoordinateGroup {
public:
    int id;
    std::string label;
    std::string timestamp;
    CartesianCoordinate cartesian;
    PolarCoordinate polar;

    CoordinateGroup();
    CoordinateGroup(const std::string& lbl, const CartesianCoordinate& c, const PolarCoordinate& p);
};

class CoordinateConverter {
public:
    PolarCoordinate convertToPolar(const CartesianCoordinate& cart) const;
    CartesianCoordinate convertToCartesian(const PolarCoordinate& pol) const;
};

class DatabaseManager {
public:
    void store(CoordinateGroup& group);
    std::vector<CoordinateGroup> getAll();
    std::vector<CoordinateGroup> getByLabel(const std::string& label);
    CoordinateGroup getById(int id);
    void update(const CoordinateGroup& group);
    void remove(int id);
};

class DCCServer {
private:
    DatabaseManager dbManager;
    CoordinateConverter converter;

public:
    int createFromCartesian(double x, double y, const std::string& label);
    int createFromPolar(double r, double theta, const std::string& label);
    std::vector<CoordinateGroup> retrieveAll();
    std::vector<CoordinateGroup> searchByLabel(const std::string& label);
    void updateCartesian(int id, double x, double y);
    void updatePolar(int id, double r, double theta);
    void updateLabel(int id, const std::string& newLabel);
    void deleteCoordinateGroup(int id);
};

} // namespace Server

namespace Client {

class DCCClient;

class UserInterface {
private:
    DCCClient* client;

public:
    UserInterface(DCCClient* c);
    void initUI();
    void displayGroups(const std::vector<Server::CoordinateGroup>& groups);
    void displayMessage(const std::string& msg);
};

class DCCClient {
private:
    Server::DCCServer* server;
    UserInterface* ui;

public:
    DCCClient(Server::DCCServer* s);
    void start();
    void handleCreate();
    void handleRetrieveAll();
    void handleSearch();
    void handleModify();
    void handleDelete();
};

} // namespace Client

#endif // DCC_ARCH_H