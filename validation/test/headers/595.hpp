#ifndef ARCHITECTURE_H
#define ARCHITECTURE_H

#include <string>
#include <vector>

namespace Client {

class ClientCartesianCoordinate {
private:
    double x;
    double y;
public:
    ClientCartesianCoordinate();
    ClientCartesianCoordinate(double x, double y);
    double getX() const;
    double getY() const;
    void setX(double x);
    void setY(double y);
};

class ClientPolarCoordinate {
private:
    double r;
    double theta;
public:
    ClientPolarCoordinate();
    ClientPolarCoordinate(double r, double theta);
    double getR() const;
    double getTheta() const;
    void setR(double r);
    void setTheta(double theta);
};

class ClientCoordinateGroup {
private:
    int id;
    std::string timestamp;
    std::string label;
    ClientPolarCoordinate polar;
    ClientCartesianCoordinate cartesian;
public:
    ClientCoordinateGroup();
    ClientCoordinateGroup(int i, const std::string& t, const std::string& l, const ClientPolarCoordinate& p, const ClientCartesianCoordinate& c);
    int getId() const;
    const std::string& getTimestamp() const;
    const std::string& getLabel() const;
    const ClientPolarCoordinate& getPolar() const;
    const ClientCartesianCoordinate& getCartesian() const;
};

class ClientUserInterface {
public:
    virtual ~ClientUserInterface();
    virtual void displayError(const std::string& message) = 0;
    virtual void displayGroups(const std::vector<ClientCoordinateGroup>& groups) = 0;
};

class ClientCommunicator {
private:
    std::string serverAddress;
public:
    ClientCommunicator();
    ClientCommunicator(const std::string& serverAddr);
    bool sendCreateRequest(const std::string& type, double val1, double val2, const std::string& label);
    bool sendModifyRequest(int groupId, const std::string& type, double val1, double val2, const std::string& newLabel);
    std::vector<ClientCoordinateGroup> sendViewAllRequest();
    std::vector<ClientCoordinateGroup> sendViewByLabelRequest(const std::string& label);
    bool sendDeleteRequest(int groupId);
};

class ClientController {
private:
    ClientUserInterface* ui;
    ClientCommunicator* communicator;
public:
    ClientController();
    ClientController(ClientUserInterface* interface, ClientCommunicator* comm);
    ~ClientController();
    void onCreateButtonPressed(const std::string& type, double val1, double val2, const std::string& label);
    void onModifyButtonPressed(int selectedId, const std::string& type, double val1, double val2, const std::string& newLabel);
    void onViewAllButtonPressed();
    void onViewByLabelButtonPressed(const std::string& label);
    void onDeleteButtonPressed(int selectedId);
};

} // namespace Client

namespace Server {

class ServerCartesianCoordinate {
private:
    double x;
    double y;
public:
    ServerCartesianCoordinate();
    ServerCartesianCoordinate(double x, double y);
    double getX() const;
    double getY() const;
    void setX(double x);
    void setY(double y);
    ServerPolarCoordinate toPolar() const;
};

class ServerPolarCoordinate {
private:
    double r;
    double theta;
public:
    ServerPolarCoordinate();
    ServerPolarCoordinate(double r, double theta);
    double getR() const;
    double getTheta() const;
    void setR(double r);
    void setTheta(double theta);
    ServerCartesianCoordinate toCartesian() const;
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
    ServerCoordinateGroup(int i, const std::string& t, const std::string& l, const ServerPolarCoordinate& p, const ServerCartesianCoordinate& c);
    int getId() const;
    const std::string& getTimestamp() const;
    const std::string& getLabel() const;
    const ServerPolarCoordinate& getPolar() const;
    const ServerCartesianCoordinate& getCartesian() const;
    void setLabel(const std::string& l);
};

class ServerDatabaseManager {
public:
    ServerDatabaseManager();
    ~ServerDatabaseManager();
    bool connect(const std::string& host, const std::string& user, const std::string& pass, const std::string& dbname);
    int createCoordinateGroup(ServerCoordinateGroup& group);
    bool updateCoordinateGroup(int id, const ServerCoordinateGroup& group);
    bool deleteCoordinateGroup(int id);
    std::vector<ServerCoordinateGroup> getAllCoordinateGroups();
    std::vector<ServerCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
};

class ServerRequestHandler {
private:
    ServerDatabaseManager* db;
public:
    ServerRequestHandler();
    ServerRequestHandler(ServerDatabaseManager* database);
    ~ServerRequestHandler();
    bool createGroup(const std::string& type, double val1, double val2, const std::string& label);
    bool modifyGroup(int id, const std::string& type, double val1, double val2, const std::string& newLabel);
    std::vector<ServerCoordinateGroup> getAllGroups();
    std::vector<ServerCoordinateGroup> getGroupsByLabel(const std::string& label);
    bool deleteGroup(int id);
};

} // namespace Server

#endif // ARCHITECTURE_H