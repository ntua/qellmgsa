#ifndef DCC_ARCHITECTURE_H
#define DCC_ARCHITECTURE_H

#include <vector>
#include <string>

namespace Server {

class ServerPolarCoordinates {
private:
    double r;
    double theta;
public:
    ServerPolarCoordinates();
    ServerPolarCoordinates(double r, double theta);
    double getR() const;
    double getTheta() const;
    void setR(double r);
    void setTheta(double theta);
};

class ServerCartesianCoordinates {
private:
    double x;
    double y;
public:
    ServerCartesianCoordinates();
    ServerCartesianCoordinates(double x, double y);
    double getX() const;
    double getY() const;
    void setX(double x);
    void setY(double y);
};

class ServerCoordinateGroup {
private:
    int id;
    std::string timestamp;
    std::string label;
    ServerPolarCoordinates polar;
    ServerCartesianCoordinates cartesian;
public:
    ServerCoordinateGroup();
    ServerCoordinateGroup(int id, const std::string& timestamp, const std::string& label,
                          const ServerPolarCoordinates& polar, const ServerCartesianCoordinates& cartesian);
    int getId() const;
    std::string getTimestamp() const;
    std::string getLabel() const;
    const ServerPolarCoordinates& getPolar() const;
    const ServerCartesianCoordinates& getCartesian() const;
    void setLabel(const std::string& label);
    void setPolar(const ServerPolarCoordinates& polar);
    void setCartesian(const ServerCartesianCoordinates& cartesian);
    // No setters for id and timestamp as they are system-generated
};

class CoordinateConverter {
public:
    ServerCartesianCoordinates toCartesian(const ServerPolarCoordinates& polar) const;
    ServerPolarCoordinates toPolar(const ServerCartesianCoordinates& cartesian) const;
};

class DatabaseConnection {
private:
    std::string host;
    std::string user;
    std::string password;
    std::string database;
    // Assume internal connection handle
public:
    DatabaseConnection(const std::string& host, const std::string& user,
                       const std::string& password, const std::string& database);
    bool connect();
    bool disconnect();
    bool isConnected() const;
    // Low-level query methods if needed, but repository uses them internally
};

class CoordinateGroupRepository {
private:
    DatabaseConnection& dbConnection;
public:
    CoordinateGroupRepository(DatabaseConnection& connection);
    void insert(ServerCoordinateGroup& group);  // Sets id and timestamp
    void update(const ServerCoordinateGroup& group);
    void deleteById(int id);
    std::vector<ServerCoordinateGroup> findAll();
    std::vector<ServerCoordinateGroup> findByLabel(const std::string& label);
};

class ServerCoordinateManager {
private:
    CoordinateGroupRepository repository;
    CoordinateConverter converter;
public:
    ServerCoordinateManager(CoordinateGroupRepository& repo);
    void createGroup(const std::string& label, const std::string& type, double val1, double val2);
    void modifyGroup(int id, const std::string& newLabel, const std::string& type, double val1, double val2);
    std::vector<ServerCoordinateGroup> viewAll();
    std::vector<ServerCoordinateGroup> viewByLabel(const std::string& label);
    void deleteGroup(int id);
};

class ServerListener {
private:
    ServerCoordinateManager& manager;
    // Assume network details
public:
    ServerListener(ServerCoordinateManager& mgr);
    void startListening();
    void stopListening();
    // Handles incoming client requests and delegates to manager
};

}  // namespace Server

namespace Client {

class ClientServerProxy {
private:
    // Assume network connection details
public:
    ClientServerProxy(const std::string& serverHost, int serverPort);
    bool connect();
    bool disconnect();
    void createGroup(const std::string& label, const std::string& type, double val1, double val2);
    void modifyGroup(int id, const std::string& newLabel, const std::string& type, double val1, double val2);
    std::vector<Server::ServerCoordinateGroup> viewAll();
    std::vector<Server::ServerCoordinateGroup> viewByLabel(const std::string& label);
    void deleteGroup(int id);
};

class ClientGUI {
private:
    ClientServerProxy proxy;
    std::vector<Server::ServerCoordinateGroup> currentGroups;
public:
    ClientGUI(ClientServerProxy& prx);
    void displayGroups(const std::vector<Server::ServerCoordinateGroup>& groups);
    void showCreateDialog();
    void showModifyDialog();
    void showViewAll();
    void showViewByLabel();
    void showDeleteDialog();
    void run();  // Main event loop or similar
};

}  // namespace Client

#endif  // DCC_ARCHITECTURE_H