#include <string>
#include <vector>
#include <ctime>

namespace Server {

class ServerCoordinateGroup {
private:
    int id;
    std::string label;
    time_t timestamp;
    double x;
    double y;
    double r;
    double theta;
public:
    ServerCoordinateGroup();
    int getId() const;
    void setId(int newId);
    const std::string& getLabel() const;
    void setLabel(const std::string& newLabel);
    time_t getTimestamp() const;
    void setTimestamp(time_t newTimestamp);
    double getX() const;
    double getY() const;
    double getR() const;
    double getTheta() const;
    void setCartesian(double newX, double newY);
    void setPolar(double newR, double newTheta);
};

class ServerCoordinateConverter {
public:
    void updatePolarFromCartesian(ServerCoordinateGroup& group);
    void updateCartesianFromPolar(ServerCoordinateGroup& group);
};

class ServerDatabaseConnector {
private:
    std::string host;
    std::string user;
    std::string password;
    std::string database;
public:
    ServerDatabaseConnector(const std::string& h, const std::string& u, const std::string& p, const std::string& d);
    ~ServerDatabaseConnector();
};

class ServerCoordinateRepository {
private:
    ServerDatabaseConnector connector;
public:
    ServerCoordinateRepository(const std::string& h, const std::string& u, const std::string& p, const std::string& d);
    void store(ServerCoordinateGroup& group);
    ServerCoordinateGroup findByLabel(const std::string& label);
    std::vector<ServerCoordinateGroup> findAll();
    void update(const ServerCoordinateGroup& group);
    void remove(int id);
};

class ServerCoordinateService {
private:
    ServerCoordinateRepository repository;
    ServerCoordinateConverter converter;
public:
    ServerCoordinateService(const std::string& h, const std::string& u, const std::string& p, const std::string& d);
    ServerCoordinateGroup createFromCartesian(const std::string& label, double x, double y);
    ServerCoordinateGroup createFromPolar(const std::string& label, double r, double theta);
    void store(ServerCoordinateGroup& group);
    ServerCoordinateGroup retrieveByLabel(const std::string& label);
    std::vector<ServerCoordinateGroup> retrieveAll();
    void modify(const ServerCoordinateGroup& updatedGroup);
    void deleteGroup(int id);
};

} // namespace Server

namespace Client {

class ClientUserInterface {
public:
    void showMessage(const std::string& msg);
    std::string getStringInput(const std::string& prompt);
    double getDoubleInput(const std::string& prompt);
    int getIntInput(const std::string& prompt);
    void displayGroup(const Server::ServerCoordinateGroup& group);
    void displayGroups(const std::vector<Server::ServerCoordinateGroup>& groups);
};

class ClientController {
private:
    ClientUserInterface& ui;
    Server::ServerCoordinateService& service;
public:
    ClientController(ClientUserInterface& interface, Server::ServerCoordinateService& serv);
    void run();
    void handleCreate();
    void handleRetrieve();
    void handleModify();
    void handleDelete();
};

} // namespace Client