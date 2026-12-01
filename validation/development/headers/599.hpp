#include <string>
#include <vector>

namespace Client {

class ClientPolarCoordinate {
private:
    double r;
    double theta;
public:
    ClientPolarCoordinate(double r_val = 0.0, double theta_val = 0.0);
    double getR() const;
    double getTheta() const;
    void setR(double r_val);
    void setTheta(double theta_val);
};

class ClientCartesianCoordinate {
private:
    double x;
    double y;
public:
    ClientCartesianCoordinate(double x_val = 0.0, double y_val = 0.0);
    double getX() const;
    double getY() const;
    void setX(double x_val);
    void setY(double y_val);
};

class ClientCoordinateGroup {
private:
    int id;
    std::string timestamp;
    std::string label;
    ClientCartesianCoordinate cartesian;
    ClientPolarCoordinate polar;
public:
    ClientCoordinateGroup();
    int getId() const;
    std::string getTimestamp() const;
    std::string getLabel() const;
    const ClientCartesianCoordinate& getCartesian() const;
    const ClientPolarCoordinate& getPolar() const;
    void setId(int id_val);
    void setTimestamp(const std::string& ts);
    void setLabel(const std::string& lbl);
    void setCartesian(const ClientCartesianCoordinate& c);
    void setPolar(const ClientPolarCoordinate& p);
};

class ClientCommunicator {
public:
    ClientCommunicator();
    bool connect(const std::string& host, int port);
    bool createCoordinateGroup(const std::string& sourceType, double val1, double val2, const std::string& label);
    bool modifyCoordinateGroup(int id, const std::string& sourceType, double val1, double val2, const std::string& newLabel);
    std::vector<ClientCoordinateGroup> viewAllCoordinateGroups();
    std::vector<ClientCoordinateGroup> viewCoordinateGroupsByLabel(const std::string& label);
    bool deleteCoordinateGroup(int id);
};

class ClientUI {
private:
    ClientCommunicator& communicator;
public:
    ClientUI(ClientCommunicator& comm);
    void display();
    void handleCreate();
    void handleModify();
    void handleViewAll();
    void handleViewByLabel();
    void handleDelete();
};

class ClientApplication {
private:
    ClientCommunicator communicator;
    ClientUI ui;
public:
    ClientApplication();
    void run();
};

} // namespace Client

namespace Server {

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

class ServerCoordinateGroup {
private:
    int id;
    std::string timestamp;
    std::string label;
    ServerCartesianCoordinate cartesian;
    ServerPolarCoordinate polar;
public:
    ServerCoordinateGroup();
    int getId() const;
    std::string getTimestamp() const;
    std::string getLabel() const;
    const ServerCartesianCoordinate& getCartesian() const;
    const ServerPolarCoordinate& getPolar() const;
    void setId(int id_val);
    void setTimestamp(const std::string& ts);
    void setLabel(const std::string& lbl);
    void setCartesian(const ServerCartesianCoordinate& c);
    void setPolar(const ServerPolarCoordinate& p);
};

class ServerCoordinateConverter {
public:
    ServerCartesianCoordinate convertToCartesian(const ServerPolarCoordinate& polar) const;
    ServerPolarCoordinate convertToPolar(const ServerCartesianCoordinate& cart) const;
};

class ServerDatabaseManager {
public:
    ServerDatabaseManager();
    ~ServerDatabaseManager();
    void insertCoordinateGroup(ServerCoordinateGroup& group);
    bool updateCoordinateGroup(const ServerCoordinateGroup& group);
    bool deleteCoordinateGroup(int id);
    std::vector<ServerCoordinateGroup> getAllCoordinateGroups();
    std::vector<ServerCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
    ServerCoordinateGroup getCoordinateGroupById(int id);
};

class ServerRequestHandler {
private:
    ServerDatabaseManager& db;
    ServerCoordinateConverter converter;
public:
    ServerRequestHandler(ServerDatabaseManager& database);
    bool handleCreate(const std::string& sourceType, double val1, double val2, const std::string& label);
    bool handleModify(int id, const std::string& sourceType, double val1, double val2, const std::string& newLabel);
    std::vector<ServerCoordinateGroup> handleViewAll();
    std::vector<ServerCoordinateGroup> handleViewByLabel(const std::string& label);
    bool handleDelete(int id);
};

class ServerApplication {
private:
    ServerDatabaseManager db;
    ServerRequestHandler handler;
public:
    ServerApplication();
    void run(int port);
};

} // namespace Server