#ifndef DCC_APPLICATION_H
#define DCC_APPLICATION_H

#include <string>
#include <vector>
#include <memory>
#include <ctime>

namespace Client {

class ClientCoordinateGroup;
class ClientCoordinateConverter;
class ClientDatabaseProxy;
class ClientUserInterface;
class ClientController;

class ClientCoordinate {
public:
    virtual ~ClientCoordinate() = default;
};

class ClientCartesianCoordinate : public ClientCoordinate {
private:
    double x;
    double y;
public:
    ClientCartesianCoordinate(double x, double y);
    double getX() const;
    double getY() const;
    void setX(double x);
    void setY(double y);
};

class ClientPolarCoordinate : public ClientCoordinate {
private:
    double r;
    double theta;
public:
    ClientPolarCoordinate(double r, double theta);
    double getR() const;
    double getTheta() const;
    void setR(double r);
    void setTheta(double theta);
};

class ClientCoordinateGroup {
private:
    int id;
    std::string label;
    std::time_t timestamp;
    std::unique_ptr<ClientCartesianCoordinate> cartesian;
    std::unique_ptr<ClientPolarCoordinate> polar;
public:
    ClientCoordinateGroup(int id, const std::string& label, std::time_t timestamp,
                         std::unique_ptr<ClientCartesianCoordinate> cartesian,
                         std::unique_ptr<ClientPolarCoordinate> polar);
    int getId() const;
    std::string getLabel() const;
    std::time_t getTimestamp() const;
    ClientCartesianCoordinate* getCartesian() const;
    ClientPolarCoordinate* getPolar() const;
    void setLabel(const std::string& label);
    void setCartesian(std::unique_ptr<ClientCartesianCoordinate> cartesian);
    void setPolar(std::unique_ptr<ClientPolarCoordinate> polar);
};

class ClientCoordinateConverter {
public:
    static std::unique_ptr<ClientPolarCoordinate> toPolar(const ClientCartesianCoordinate& cartesian);
    static std::unique_ptr<ClientCartesianCoordinate> toCartesian(const ClientPolarCoordinate& polar);
};

class ClientDatabaseProxy {
public:
    virtual ~ClientDatabaseProxy() = default;
    virtual bool storeCoordinateGroup(const ClientCoordinateGroup& group) = 0;
    virtual std::vector<ClientCoordinateGroup> retrieveCoordinateGroupsByLabel(const std::string& label) = 0;
    virtual std::vector<ClientCoordinateGroup> retrieveAllCoordinateGroups() = 0;
    virtual bool updateCoordinateGroup(const ClientCoordinateGroup& group) = 0;
    virtual bool deleteCoordinateGroup(int id) = 0;
};

class ClientUserInterface {
private:
    ClientController* controller;
public:
    explicit ClientUserInterface(ClientController* controller);
    void displayCoordinateGroups(const std::vector<ClientCoordinateGroup>& groups);
    void displayMessage(const std::string& message);
    ClientCoordinateGroup getCoordinateGroupInput();
    std::string getLabelInput();
    int getIdInput();
    void run();
};

class ClientController {
private:
    ClientDatabaseProxy* databaseProxy;
public:
    explicit ClientController(ClientDatabaseProxy* databaseProxy);
    void createCoordinateGroup(const ClientCoordinateGroup& group);
    std::vector<ClientCoordinateGroup> searchCoordinateGroupsByLabel(const std::string& label);
    std::vector<ClientCoordinateGroup> viewAllCoordinateGroups();
    void updateCoordinateGroup(const ClientCoordinateGroup& group);
    void deleteCoordinateGroup(int id);
};

}

namespace Server {

class ServerDatabaseManager;
class ServerCoordinateGroup;
class ServerCoordinate;
class ServerCartesianCoordinate;
class ServerPolarCoordinate;

class ServerCoordinate {
public:
    virtual ~ServerCoordinate() = default;
};

class ServerCartesianCoordinate : public ServerCoordinate {
private:
    double x;
    double y;
public:
    ServerCartesianCoordinate(double x, double y);
    double getX() const;
    double getY() const;
    void setX(double x);
    void setY(double y);
};

class ServerPolarCoordinate : public ServerCoordinate {
private:
    double r;
    double theta;
public:
    ServerPolarCoordinate(double r, double theta);
    double getR() const;
    double getTheta() const;
    void setR(double r);
    void setTheta(double theta);
};

class ServerCoordinateGroup {
private:
    int id;
    std::string label;
    std::time_t timestamp;
    std::unique_ptr<ServerCartesianCoordinate> cartesian;
    std::unique_ptr<ServerPolarCoordinate> polar;
public:
    ServerCoordinateGroup(int id, const std::string& label, std::time_t timestamp,
                         std::unique_ptr<ServerCartesianCoordinate> cartesian,
                         std::unique_ptr<ServerPolarCoordinate> polar);
    int getId() const;
    std::string getLabel() const;
    std::time_t getTimestamp() const;
    ServerCartesianCoordinate* getCartesian() const;
    ServerPolarCoordinate* getPolar() const;
    void setLabel(const std::string& label);
    void setCartesian(std::unique_ptr<ServerCartesianCoordinate> cartesian);
    void setPolar(std::unique_ptr<ServerPolarCoordinate> polar);
};

class ServerDatabaseManager {
public:
    virtual ~ServerDatabaseManager() = default;
    virtual bool connect() = 0;
    virtual bool disconnect() = 0;
    virtual bool storeCoordinateGroup(const ServerCoordinateGroup& group) = 0;
    virtual std::vector<ServerCoordinateGroup> retrieveCoordinateGroupsByLabel(const std::string& label) = 0;
    virtual std::vector<ServerCoordinateGroup> retrieveAllCoordinateGroups() = 0;
    virtual bool updateCoordinateGroup(const ServerCoordinateGroup& group) = 0;
    virtual bool deleteCoordinateGroup(int id) = 0;
};

class ServerMySQLDatabaseManager : public ServerDatabaseManager {
public:
    bool connect() override;
    bool disconnect() override;
    bool storeCoordinateGroup(const ServerCoordinateGroup& group) override;
    std::vector<ServerCoordinateGroup> retrieveCoordinateGroupsByLabel(const std::string& label) override;
    std::vector<ServerCoordinateGroup> retrieveAllCoordinateGroups() override;
    bool updateCoordinateGroup(const ServerCoordinateGroup& group) override;
    bool deleteCoordinateGroup(int id) override;
};

class ServerDatabaseService {
private:
    ServerDatabaseManager* databaseManager;
public:
    explicit ServerDatabaseService(ServerDatabaseManager* databaseManager);
    bool storeCoordinateGroup(const ServerCoordinateGroup& group);
    std::vector<ServerCoordinateGroup> retrieveCoordinateGroupsByLabel(const std::string& label);
    std::vector<ServerCoordinateGroup> retrieveAllCoordinateGroups();
    bool updateCoordinateGroup(const ServerCoordinateGroup& group);
    bool deleteCoordinateGroup(int id);
};

}

#endif // DCC_APPLICATION_H