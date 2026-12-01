#ifndef DCC_H
#define DCC_H

#include <string>
#include <vector>
#include <ctime>

namespace Server {

class ServerCartesianCoordinate {
private:
    double x;
    double y;
public:
    ServerCartesianCoordinate(double x_val = 0.0, double y_val = 0.0);
    double getX() const;
    double getY() const;
    void setX(double x_val);
    void setY(double y_val);
};

class ServerPolarCoordinate {
private:
    double r;
    double theta;
public:
    ServerPolarCoordinate(double r_val = 0.0, double theta_val = 0.0);
    double getR() const;
    double getTheta() const;
    void setR(double r_val);
    void setTheta(double theta_val);
};

class ServerCoordinateGroup {
private:
    int id;
    std::string label;
    std::time_t timestamp;
    ServerCartesianCoordinate cartesian;
    ServerPolarCoordinate polar;
public:
    ServerCoordinateGroup();
    int getId() const;
    void setId(int id_val);
    std::string getLabel() const;
    void setLabel(const std::string& label_val);
    std::time_t getTimestamp() const;
    void setTimestamp(std::time_t timestamp_val);
    ServerCartesianCoordinate getCartesian() const;
    void setCartesian(const ServerCartesianCoordinate& cart);
    ServerPolarCoordinate getPolar() const;
    void setPolar(const ServerPolarCoordinate& pol);
};

class ServerDatabaseManager {
private:
    void* connection;
public:
    ServerDatabaseManager();
    ~ServerDatabaseManager();
    bool connect(const std::string& host, const std::string& user, const std::string& pass, const std::string& db);
    void disconnect();
    int insertGroup(ServerCoordinateGroup& group);
    bool updateGroup(const ServerCoordinateGroup& group);
    bool deleteGroup(int id);
    std::vector<ServerCoordinateGroup> getAllGroups();
    std::vector<ServerCoordinateGroup> getGroupsByLabel(const std::string& label);
};

class ServerService {
private:
    ServerDatabaseManager dbManager;
public:
    ServerService();
    int createGroup(ServerCoordinateGroup& group);
    bool updateGroup(const ServerCoordinateGroup& group);
    bool deleteGroup(int id);
    std::vector<ServerCoordinateGroup> getAllGroups();
    std::vector<ServerCoordinateGroup> getGroupsByLabel(const std::string& label);
};

} // namespace Server

namespace Client {

class ClientCoordinateConverter {
public:
    ClientCoordinateConverter();
    Server::ServerPolarCoordinate convertCartesianToPolar(const Server::ServerCartesianCoordinate& cart) const;
    Server::ServerCartesianCoordinate convertPolarToCartesian(const Server::ServerPolarCoordinate& pol) const;
};

class ClientController {
private:
    Server::ServerService& serverService;
    ClientCoordinateConverter converter;
public:
    ClientController(Server::ServerService& service);
    Server::ServerPolarCoordinate convertToPolar(const Server::ServerCartesianCoordinate& cart) const;
    Server::ServerCartesianCoordinate convertToCartesian(const Server::ServerPolarCoordinate& pol) const;
    int storeGroup(Server::ServerCoordinateGroup& group);
    bool updateGroup(const Server::ServerCoordinateGroup& group);
    bool deleteGroup(int id);
    std::vector<Server::ServerCoordinateGroup> getAllGroups();
    std::vector<Server::ServerCoordinateGroup> getGroupsByLabel(const std::string& label);
};

class ClientUI {
private:
    ClientController& controller;
public:
    ClientUI(ClientController& ctrl);
    void start();
    void handleCreate();
    void handleViewAll();
    void handleViewByLabel();
    void handleModify();
    void handleDelete();
};

} // namespace Client

#endif // DCC_H