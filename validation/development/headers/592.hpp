#ifndef DCC_ARCHITECTURE_H
#define DCC_ARCHITECTURE_H

#include <string>
#include <vector>

namespace Server {

class ServerCartesianCoordinate {
private:
    double x;
    double y;

public:
    ServerCartesianCoordinate(double xx = 0.0, double yy = 0.0);
    double getX() const;
    double getY() const;
    void setX(double xx);
    void setY(double yy);
};

class ServerPolarCoordinate {
private:
    double r;
    double theta;

public:
    ServerPolarCoordinate(double rr = 0.0, double th = 0.0);
    double getR() const;
    double getTheta() const;
    void setR(double rr);
    void setTheta(double th);
};

class ServerCoordinateGroup {
private:
    int id;
    std::string timestamp;
    std::string label;
    ServerPolarCoordinate polar;
    ServerCartesianCoordinate cartesian;

public:
    ServerCoordinateGroup();
    int getId() const;
    const std::string& getTimestamp() const;
    const std::string& getLabel() const;
    const ServerPolarCoordinate& getPolar() const;
    const ServerCartesianCoordinate& getCartesian() const;
    void setId(int i);
    void setTimestamp(const std::string& ts);
    void setLabel(const std::string& lbl);
    void setPolar(const ServerPolarCoordinate& p);
    void setCartesian(const ServerCartesianCoordinate& c);
};

class ServerCoordinateConverter {
public:
    ServerPolarCoordinate toPolar(const ServerCartesianCoordinate& cart) const;
    ServerCartesianCoordinate toCartesian(const ServerPolarCoordinate& pol) const;
};

class ServerDatabaseManager {
public:
    ServerDatabaseManager();
    ~ServerDatabaseManager();
    bool connect(const std::string& host, int port, const std::string& user, const std::string& password, const std::string& database);
    void disconnect();
    void insertCoordinateGroup(ServerCoordinateGroup& group);
    void updateCoordinateGroup(const ServerCoordinateGroup& group);
    void deleteCoordinateGroup(int id);
    std::vector<ServerCoordinateGroup> getAllCoordinateGroups() const;
    std::vector<ServerCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label) const;
};

class ServerCoordinateService {
private:
    ServerDatabaseManager dbManager;
    ServerCoordinateConverter converter;

public:
    ServerCoordinateService();
    void createCoordinateGroup(const std::string& label, const std::string& sourceType, double val1, double val2);
    void updateCoordinateGroup(int id, const std::string& newLabel, const std::string& sourceType, double val1, double val2);
    void deleteCoordinateGroup(int id);
    std::vector<ServerCoordinateGroup> getAllCoordinateGroups();
    std::vector<ServerCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
};

} // namespace Server

namespace Client {

class ClientServerProxy {
public:
    ClientServerProxy();
    ~ClientServerProxy();
    void createCoordinateGroup(const std::string& label, const std::string& sourceType, double val1, double val2);
    void updateCoordinateGroup(int id, const std::string& newLabel, const std::string& sourceType, double val1, double val2);
    void deleteCoordinateGroup(int id);
    std::vector<Server::ServerCoordinateGroup> getAllCoordinateGroups();
    std::vector<Server::ServerCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
};

class ClientGUI;

class ClientController {
private:
    ClientServerProxy proxy;
    ClientGUI* gui;

public:
    ClientController(ClientGUI* g);
    void onCreate(const std::string& label, const std::string& sourceType, double val1, double val2);
    void onUpdate(int id, const std::string& newLabel, const std::string& sourceType, double val1, double val2);
    void onDelete(int id);
    void onViewAll();
    void onViewByLabel(const std::string& label);
};

class ClientGUI {
private:
    ClientController* controller;

public:
    ClientGUI(ClientController* ctrl);
    void displayGroups(const std::vector<Server::ServerCoordinateGroup>& groups);
    void displayError(const std::string& message);
};

} // namespace Client

#endif // DCC_ARCHITECTURE_H