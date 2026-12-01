#include <string>
#include <vector>

namespace Server {

struct Cartesian {
    double x;
    double y;
};

struct Polar {
    double r;
    double theta;
};

class ServerCoordinateConverter {
public:
    static Polar toPolar(const Cartesian& c);
    static Cartesian toCartesian(const Polar& p);
};

class ServerCoordinateGroup {
private:
    int id;
    std::string label;
    std::string timestamp;
    Cartesian cartesian;
    Polar polar;
public:
    ServerCoordinateGroup(const Cartesian& c, const std::string& lbl);
    ServerCoordinateGroup(const Polar& p, const std::string& lbl);
    int getId() const;
    std::string getLabel() const;
    std::string getTimestamp() const;
    Cartesian getCartesian() const;
    Polar getPolar() const;
    void setLabel(const std::string& lbl);
    void setCartesian(const Cartesian& c);
    void setPolar(const Polar& p);
};

class ServerDatabaseManager {
public:
    ServerDatabaseManager();
    ~ServerDatabaseManager();
    int insertCoordinateGroup(ServerCoordinateGroup& group);
    std::vector<ServerCoordinateGroup> retrieveByLabel(const std::string& label);
    std::vector<ServerCoordinateGroup> retrieveAll();
    bool updateCoordinateGroup(const ServerCoordinateGroup& group);
    bool deleteCoordinateGroup(int id);
};

class ServerCoordinateService {
private:
    ServerDatabaseManager db;
public:
    int createAndStoreGroup(const Cartesian& c, const std::string& label);
    int createAndStoreGroup(const Polar& p, const std::string& label);
    std::vector<ServerCoordinateGroup> getByLabel(const std::string& label);
    std::vector<ServerCoordinateGroup> getAll();
    bool updateGroup(const ServerCoordinateGroup& group);
    bool deleteGroup(int id);
};

} // namespace Server

namespace Client {

class ClientUserInterface {
public:
    void displayMenu();
    std::string getUserInputLabel();
    Server::Cartesian getCartesianInput();
    Server::Polar getPolarInput();
    void displayCoordinateGroups(const std::vector<Server::ServerCoordinateGroup>& groups);
    void displayError(const std::string& msg);
};

class ClientController {
private:
    ClientUserInterface ui;
    Server::ServerCoordinateService* service;
public:
    ClientController(Server::ServerCoordinateService* srv);
    void run();
};

} // namespace Client