#ifndef DCC_APPLICATION_H
#define DCC_APPLICATION_H

#include <string>
#include <vector>
#include <memory>
#include <ctime>

namespace Client {

class ClientCoordinateGroup;
class ClientCoordinateConverter;
class ClientDatabaseManagerProxy;
class ClientUserInterface;
class ClientCoordinateDisplay;
class ClientCoordinateInputHandler;
class ClientMainController;

class ClientCoordinateGroup {
private:
    int id;
    std::string label;
    std::time_t timestamp;
    double cartesianX;
    double cartesianY;
    double polarR;
    double polarTheta;

public:
    ClientCoordinateGroup(int id, const std::string& label, std::time_t timestamp,
                         double x, double y, double r, double theta);
    int getId() const;
    std::string getLabel() const;
    std::time_t getTimestamp() const;
    double getCartesianX() const;
    double getCartesianY() const;
    double getPolarR() const;
    double getPolarTheta() const;
    void setLabel(const std::string& newLabel);
    void setCartesianCoordinates(double x, double y);
    void setPolarCoordinates(double r, double theta);
};

class ClientCoordinateConverter {
public:
    static void convertCartesianToPolar(double x, double y, double& r, double& theta);
    static void convertPolarToCartesian(double r, double theta, double& x, double& y);
};

class ClientDatabaseManagerProxy {
public:
    virtual ~ClientDatabaseManagerProxy() = default;
    virtual int createCoordinateGroup(const std::string& label, double x, double y) = 0;
    virtual int createCoordinateGroupPolar(const std::string& label, double r, double theta) = 0;
    virtual std::vector<ClientCoordinateGroup> retrieveCoordinateGroupsByLabel(const std::string& label) = 0;
    virtual std::vector<ClientCoordinateGroup> retrieveAllCoordinateGroups() = 0;
    virtual bool updateCoordinateGroup(int id, const std::string& label, double x, double y) = 0;
    virtual bool updateCoordinateGroupPolar(int id, const std::string& label, double r, double theta) = 0;
    virtual bool deleteCoordinateGroup(int id) = 0;
};

class ClientUserInterface {
private:
    ClientMainController* controller;

public:
    explicit ClientUserInterface(ClientMainController* controller);
    void displayMainMenu();
    void displayCoordinateGroup(const ClientCoordinateGroup& group);
    void displayCoordinateGroups(const std::vector<ClientCoordinateGroup>& groups);
    void showMessage(const std::string& message);
    std::string getUserInput(const std::string& prompt);
    void start();
};

class ClientCoordinateDisplay {
public:
    static void displayCartesian(double x, double y);
    static void displayPolar(double r, double theta);
    static void displayGroupDetails(const ClientCoordinateGroup& group);
};

class ClientCoordinateInputHandler {
public:
    static bool getCartesianInput(double& x, double& y);
    static bool getPolarInput(double& r, double& theta);
    static std::string getLabelInput();
    static int getGroupIdInput();
};

class ClientMainController {
private:
    ClientDatabaseManagerProxy* dbManager;

public:
    explicit ClientMainController(ClientDatabaseManagerProxy* manager);
    void createCoordinateGroup();
    void createCoordinateGroupPolar();
    void retrieveGroupsByLabel();
    void retrieveAllGroups();
    void modifyCoordinateGroup();
    void deleteCoordinateGroup();
    void setDatabaseManager(ClientDatabaseManagerProxy* manager);
};

} // namespace Client

namespace Server {

class ServerDatabaseManager;
class ServerCoordinateGroup;
class ServerDatabaseConnection;

class ServerCoordinateGroup {
private:
    int id;
    std::string label;
    std::time_t timestamp;
    double cartesianX;
    double cartesianY;
    double polarR;
    double polarTheta;

public:
    ServerCoordinateGroup(int id, const std::string& label, std::time_t timestamp,
                         double x, double y, double r, double theta);
    int getId() const;
    std::string getLabel() const;
    std::time_t getTimestamp() const;
    double getCartesianX() const;
    double getCartesianY() const;
    double getPolarR() const;
    double getPolarTheta() const;
    void setLabel(const std::string& newLabel);
    void setCartesianCoordinates(double x, double y);
    void setPolarCoordinates(double r, double theta);
};

class ServerDatabaseConnection {
public:
    virtual ~ServerDatabaseConnection() = default;
    virtual bool connect() = 0;
    virtual bool disconnect() = 0;
    virtual bool executeQuery(const std::string& query) = 0;
    virtual bool executeQueryWithResults(const std::string& query, std::vector<std::vector<std::string>>& results) = 0;
};

class ServerDatabaseManager {
private:
    ServerDatabaseConnection* dbConnection;

public:
    explicit ServerDatabaseManager(ServerDatabaseConnection* connection);
    int createCoordinateGroup(const std::string& label, double x, double y);
    int createCoordinateGroupPolar(const std::string& label, double r, double theta);
    std::vector<ServerCoordinateGroup> retrieveCoordinateGroupsByLabel(const std::string& label);
    std::vector<ServerCoordinateGroup> retrieveAllCoordinateGroups();
    bool updateCoordinateGroup(int id, const std::string& label, double x, double y);
    bool updateCoordinateGroupPolar(int id, const std::string& label, double r, double theta);
    bool deleteCoordinateGroup(int id);
    void setDatabaseConnection(ServerDatabaseConnection* connection);
};

} // namespace Server

#endif // DCC_APPLICATION_H