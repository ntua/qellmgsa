#ifndef DCC_ARCHITECTURE_H
#define DCC_ARCHITECTURE_H

#include <string>
#include <vector>
#include <utility>

namespace Client {

class ClientUserInterface;
class ClientController;

class ClientCoordinateGroup {
public:
    ClientCoordinateGroup();

    int getId() const;
    std::string getTimestamp() const;
    std::string getLabel() const;
    double getPolarR() const;
    double getPolarTheta() const;
    double getCartX() const;
    double getCartY() const;

    void setId(int id);
    void setTimestamp(std::string ts);
    void setLabel(std::string lbl);
    void setPolar(double r, double theta);
    void setCartesian(double x, double y);

private:
    int id_;
    std::string timestamp_;
    std::string label_;
    double polar_r_;
    double polar_theta_;
    double cart_x_;
    double cart_y_;
};

class ClientNetworkClient {
public:
    ClientNetworkClient(std::string serverAddr, int port);

    bool connect();
    std::string createGroup(std::string type, double v1, double v2, std::string label);
    std::string modifyGroup(int id, std::string type, double v1, double v2, std::string label);
    std::string deleteGroup(int id);
    std::vector<ClientCoordinateGroup> viewAll();
    std::vector<ClientCoordinateGroup> viewByLabel(std::string label);

private:
    std::string serverAddress_;
    int port_;
};

class ClientController {
public:
    ClientController(ClientUserInterface* ui, ClientNetworkClient* network);

    void createGroup(std::string type, double v1, double v2, std::string label);
    void modifyGroup(int id, std::string type, double v1, double v2, std::string label);
    void deleteGroup(int id);
    void viewAll();
    void viewByLabel(std::string label);

private:
    ClientUserInterface* ui_;
    ClientNetworkClient* network_;
};

class ClientUserInterface {
public:
    ClientUserInterface(ClientController* ctrl);

    void init();
    void displayGroups(const std::vector<ClientCoordinateGroup>& groups);
    void displayError(std::string msg);
    void displaySuccess(std::string msg);

private:
    ClientController* controller_;
};

} // namespace Client

namespace Server {

class ServerCoordinateGroup {
public:
    ServerCoordinateGroup();

    int getId() const;
    std::string getTimestamp() const;
    std::string getLabel() const;
    double getPolarR() const;
    double getPolarTheta() const;
    double getCartX() const;
    double getCartY() const;

    void setId(int id);
    void setTimestamp(std::string ts);
    void setLabel(std::string lbl);
    void setPolar(double r, double theta);
    void setCartesian(double x, double y);

private:
    int id_;
    std::string timestamp_;
    std::string label_;
    double polar_r_;
    double polar_theta_;
    double cart_x_;
    double cart_y_;
};

class ServerCoordinateConverter {
public:
    std::pair<double, double> convertToPolar(double x, double y);
    std::pair<double, double> convertToCartesian(double r, double theta);
};

class ServerDatabaseHandler {
public:
    ServerDatabaseHandler(std::string dbHost, std::string user, std::string pass, std::string dbName);

    bool connect();
    int insertCoordinateGroup(const ServerCoordinateGroup& group);
    bool updateCoordinateGroup(const ServerCoordinateGroup& group);
    bool deleteCoordinateGroup(int id);
    std::vector<ServerCoordinateGroup> getAllCoordinateGroups();
    std::vector<ServerCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);

private:
    std::string dbHost_;
    std::string user_;
    std::string pass_;
    std::string dbName_;
};

class ServerCoordinateService {
public:
    ServerCoordinateService(ServerDatabaseHandler* db, ServerCoordinateConverter* converter);

    std::string processCreate(std::string type, double v1, double v2, std::string label);
    std::string processModify(int id, std::string type, double v1, double v2, std::string label);
    std::string processDelete(int id);
    std::vector<ServerCoordinateGroup> processViewAll();
    std::vector<ServerCoordinateGroup> processViewByLabel(std::string label);

private:
    ServerDatabaseHandler* db_;
    ServerCoordinateConverter* converter_;

    std::string getCurrentTimestamp();
};

class ServerNetworkServer {
public:
    ServerNetworkServer(int port, ServerCoordinateService* service);

    void start();

private:
    int port_;
    ServerCoordinateService* service_;
};

} // namespace Server

#endif // DCC_ARCHITECTURE_H