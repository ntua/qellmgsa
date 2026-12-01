#ifndef DCC_ARCHITECTURE_H
#define DCC_ARCHITECTURE_H

#include <string>
#include <vector>
#include <memory>
#include <ctime>

namespace Server {

class ServerCoordinateGroup;
class ServerDatabaseManager;
class ServerCoordinateConverter;
class ServerRequestHandler;

class ServerCoordinate {
public:
    virtual ~ServerCoordinate() = default;
};

class ServerCartesianCoordinate : public ServerCoordinate {
public:
    ServerCartesianCoordinate(double x, double y);
    double getX() const;
    double getY() const;
private:
    double x_;
    double y_;
};

class ServerPolarCoordinate : public ServerCoordinate {
public:
    ServerPolarCoordinate(double r, double theta);
    double getR() const;
    double getTheta() const;
private:
    double r_;
    double theta_;
};

class ServerCoordinateGroup {
public:
    ServerCoordinateGroup(int id, const std::string& label,
                         std::unique_ptr<ServerCoordinate> cartesian,
                         std::unique_ptr<ServerCoordinate> polar,
                         time_t timestamp);
    int getId() const;
    std::string getLabel() const;
    const ServerCoordinate* getCartesian() const;
    const ServerCoordinate* getPolar() const;
    time_t getTimestamp() const;
private:
    int id_;
    std::string label_;
    std::unique_ptr<ServerCoordinate> cartesian_;
    std::unique_ptr<ServerCoordinate> polar_;
    time_t timestamp_;
};

class ServerCoordinateConverter {
public:
    static std::unique_ptr<ServerCoordinate> convertCartesianToPolar(const ServerCartesianCoordinate& cartesian);
    static std::unique_ptr<ServerCoordinate> convertPolarToCartesian(const ServerPolarCoordinate& polar);
};

class ServerDatabaseManager {
public:
    bool connect(const std::string& host, const std::string& user,
                 const std::string& password, const std::string& database);
    bool disconnect();
    bool createCoordinateGroup(const ServerCoordinateGroup& group);
    bool updateCoordinateGroup(const ServerCoordinateGroup& group);
    bool deleteCoordinateGroup(int id);
    std::vector<ServerCoordinateGroup> getAllCoordinateGroups();
    std::vector<ServerCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
private:
    // Database connection details would be stored here
};

class ServerRequestHandler {
public:
    ServerRequestHandler(ServerDatabaseManager& dbManager);
    bool handleCreateRequest(const std::string& label,
                            std::unique_ptr<ServerCoordinate> sourceCoord,
                            bool isCartesian);
    bool handleUpdateRequest(int id, const std::string& label,
                            std::unique_ptr<ServerCoordinate> sourceCoord,
                            bool isCartesian);
    bool handleDeleteRequest(int id);
    std::vector<ServerCoordinateGroup> handleViewAllRequest();
    std::vector<ServerCoordinateGroup> handleViewByLabelRequest(const std::string& label);
private:
    ServerDatabaseManager& dbManager_;
};

} // namespace Server

namespace Client {

class ClientCoordinateGroup;
class ClientCoordinateConverter;
class ClientGUI;
class ClientNetworkManager;
class ClientApplication;

class ClientCoordinate {
public:
    virtual ~ClientCoordinate() = default;
    virtual std::string toString() const = 0;
};

class ClientCartesianCoordinate : public ClientCoordinate {
public:
    ClientCartesianCoordinate(double x, double y);
    double getX() const;
    double getY() const;
    std::string toString() const override;
private:
    double x_;
    double y_;
};

class ClientPolarCoordinate : public ClientCoordinate {
public:
    ClientPolarCoordinate(double r, double theta);
    double getR() const;
    double getTheta() const;
    std::string toString() const override;
private:
    double r_;
    double theta_;
};

class ClientCoordinateGroup {
public:
    ClientCoordinateGroup(int id, const std::string& label,
                         std::unique_ptr<ClientCoordinate> cartesian,
                         std::unique_ptr<ClientCoordinate> polar,
                         time_t timestamp);
    int getId() const;
    std::string getLabel() const;
    const ClientCoordinate* getCartesian() const;
    const ClientCoordinate* getPolar() const;
    time_t getTimestamp() const;
    std::string toString() const;
private:
    int id_;
    std::string label_;
    std::unique_ptr<ClientCoordinate> cartesian_;
    std::unique_ptr<ClientCoordinate> polar_;
    time_t timestamp_;
};

class ClientCoordinateConverter {
public:
    static std::unique_ptr<ClientCoordinate> convertCartesianToPolar(const ClientCartesianCoordinate& cartesian);
    static std::unique_ptr<ClientCoordinate> convertPolarToCartesian(const ClientPolarCoordinate& polar);
};

class ClientNetworkManager {
public:
    bool connectToServer(const std::string& host, int port);
    bool disconnectFromServer();
    bool sendCreateRequest(const std::string& label,
                          const ClientCoordinate& sourceCoord,
                          bool isCartesian);
    bool sendUpdateRequest(int id, const std::string& label,
                          const ClientCoordinate& sourceCoord,
                          bool isCartesian);
    bool sendDeleteRequest(int id);
    std::vector<ClientCoordinateGroup> sendViewAllRequest();
    std::vector<ClientCoordinateGroup> sendViewByLabelRequest(const std::string& label);
private:
    // Network connection details would be stored here
};

class ClientGUI {
public:
    ClientGUI(ClientApplication& app);
    void showMainWindow();
    void showCreateDialog();
    void showModifyDialog(int id);
    void showViewAllDialog();
    void showViewByLabelDialog();
    void showErrorMessage(const std::string& message);
private:
    ClientApplication& app_;
};

class ClientApplication {
public:
    ClientApplication();
    void run();
    bool createCoordinateGroup(const std::string& label,
                              const ClientCoordinate& sourceCoord,
                              bool isCartesian);
    bool modifyCoordinateGroup(int id, const std::string& label,
                              const ClientCoordinate& sourceCoord,
                              bool isCartesian);
    bool deleteCoordinateGroup(int id);
    std::vector<ClientCoordinateGroup> viewAllCoordinateGroups();
    std::vector<ClientCoordinateGroup> viewCoordinateGroupsByLabel(const std::string& label);
private:
    ClientNetworkManager networkManager_;
    ClientGUI gui_;
};

} // namespace Client

#endif // DCC_ARCHITECTURE_H