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
    virtual std::string toString() const = 0;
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
    std::string toString() const override;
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
    std::string toString() const override;
};

class ServerCoordinateGroup {
private:
    int id;
    std::time_t timestamp;
    std::string label;
    std::unique_ptr<ServerCartesianCoordinate> cartesian;
    std::unique_ptr<ServerPolarCoordinate> polar;
public:
    ServerCoordinateGroup(int id, const std::string& label,
                         std::unique_ptr<ServerCartesianCoordinate> cartesian,
                         std::unique_ptr<ServerPolarCoordinate> polar);
    int getId() const;
    std::time_t getTimestamp() const;
    std::string getLabel() const;
    ServerCartesianCoordinate* getCartesian() const;
    ServerPolarCoordinate* getPolar() const;
    void setLabel(const std::string& label);
    void setCartesian(std::unique_ptr<ServerCartesianCoordinate> cartesian);
    void setPolar(std::unique_ptr<ServerPolarCoordinate> polar);
};

class ServerCoordinateConverter {
public:
    static std::unique_ptr<ServerPolarCoordinate> cartesianToPolar(const ServerCartesianCoordinate& cartesian);
    static std::unique_ptr<ServerCartesianCoordinate> polarToCartesian(const ServerPolarCoordinate& polar);
};

class ServerDatabaseManager {
public:
    bool connect();
    bool disconnect();
    bool createCoordinateGroup(std::unique_ptr<ServerCoordinateGroup> group);
    bool updateCoordinateGroup(const ServerCoordinateGroup& group);
    bool deleteCoordinateGroup(int id);
    std::vector<std::unique_ptr<ServerCoordinateGroup>> getAllCoordinateGroups();
    std::vector<std::unique_ptr<ServerCoordinateGroup>> getCoordinateGroupsByLabel(const std::string& label);
};

class ServerRequestHandler {
private:
    ServerDatabaseManager databaseManager;
public:
    ServerRequestHandler();
    bool handleCreateRequest(const std::string& label, const std::string& type,
                            double val1, double val2);
    bool handleUpdateRequest(int id, const std::string& label, const std::string& type,
                            double val1, double val2);
    bool handleDeleteRequest(int id);
    std::vector<std::unique_ptr<ServerCoordinateGroup>> handleViewAllRequest();
    std::vector<std::unique_ptr<ServerCoordinateGroup>> handleViewByLabelRequest(const std::string& label);
};

} // namespace Server

namespace Client {

class ClientCoordinateGroup;
class ClientCoordinateConverter;
class ClientGUI;
class ClientNetworkManager;

class ClientCoordinate {
public:
    virtual ~ClientCoordinate() = default;
    virtual std::string toString() const = 0;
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
    std::string toString() const override;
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
    std::string toString() const override;
};

class ClientCoordinateGroup {
private:
    int id;
    std::string label;
    std::unique_ptr<ClientCartesianCoordinate> cartesian;
    std::unique_ptr<ClientPolarCoordinate> polar;
public:
    ClientCoordinateGroup(int id, const std::string& label,
                         std::unique_ptr<ClientCartesianCoordinate> cartesian,
                         std::unique_ptr<ClientPolarCoordinate> polar);
    int getId() const;
    std::string getLabel() const;
    ClientCartesianCoordinate* getCartesian() const;
    ClientPolarCoordinate* getPolar() const;
    void setLabel(const std::string& label);
    void setCartesian(std::unique_ptr<ClientCartesianCoordinate> cartesian);
    void setPolar(std::unique_ptr<ClientPolarCoordinate> polar);
};

class ClientCoordinateConverter {
public:
    static std::unique_ptr<ClientPolarCoordinate> cartesianToPolar(const ClientCartesianCoordinate& cartesian);
    static std::unique_ptr<ClientCartesianCoordinate> polarToCartesian(const ClientPolarCoordinate& polar);
};

class ClientNetworkManager {
public:
    bool connectToServer();
    bool disconnectFromServer();
    bool sendCreateRequest(const std::string& label, const std::string& type,
                          double val1, double val2);
    bool sendUpdateRequest(int id, const std::string& label, const std::string& type,
                          double val1, double val2);
    bool sendDeleteRequest(int id);
    std::vector<std::unique_ptr<ClientCoordinateGroup>> sendViewAllRequest();
    std::vector<std::unique_ptr<ClientCoordinateGroup>> sendViewByLabelRequest(const std::string& label);
};

class ClientGUI {
private:
    ClientNetworkManager networkManager;
public:
    void showMainWindow();
    void handleCreateCoordinateGroup(const std::string& label, const std::string& type,
                                    double val1, double val2);
    void handleUpdateCoordinateGroup(int id, const std::string& label, const std::string& type,
                                    double val1, double val2);
    void handleDeleteCoordinateGroup(int id);
    void handleViewAllCoordinateGroups();
    void handleViewCoordinateGroupByLabel(const std::string& label);
};

} // namespace Client

#endif // DCC_ARCHITECTURE_H