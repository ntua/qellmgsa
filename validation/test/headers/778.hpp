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
    static std::unique_ptr<ServerCartesianCoordinate> polarToCartesian(const ServerPolarCoordinate& polar);
    static std::unique_ptr<ServerPolarCoordinate> cartesianToPolar(const ServerCartesianCoordinate& cartesian);
};

class ServerDatabaseManager {
public:
    bool connect();
    bool disconnect();
    bool createCoordinateGroup(std::unique_ptr<ServerCoordinateGroup> group);
    std::unique_ptr<ServerCoordinateGroup> readCoordinateGroup(int id);
    std::vector<std::unique_ptr<ServerCoordinateGroup>> readAllCoordinateGroups();
    std::vector<std::unique_ptr<ServerCoordinateGroup>> readCoordinateGroupsByLabel(const std::string& label);
    bool updateCoordinateGroup(std::unique_ptr<ServerCoordinateGroup> group);
    bool deleteCoordinateGroup(int id);
};

class ServerRequestHandler {
public:
    std::string handleCreateRequest(const std::string& label, const std::string& type,
                                   double val1, double val2);
    std::string handleModifyRequest(int id, const std::string& label, const std::string& type,
                                   double val1, double val2);
    std::string handleViewAllRequest();
    std::string handleViewByLabelRequest(const std::string& label);
    std::string handleDeleteRequest(int id);
};

} // namespace Server

namespace Client {

class ClientCoordinateGroupView;
class ClientMainWindow;
class ClientCoordinateInputPanel;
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

class ClientCoordinateInputPanel {
public:
    void showCartesianInput();
    void showPolarInput();
    std::string getLabelInput() const;
    std::pair<double, double> getCartesianInput() const;
    std::pair<double, double> getPolarInput() const;
    std::string getSelectedType() const;
};

class ClientCoordinateGroupView {
public:
    void displayCoordinateGroup(const ClientCoordinateGroup& group);
    void displayCoordinateGroups(const std::vector<ClientCoordinateGroup>& groups);
    void clearDisplay();
};

class ClientNetworkManager {
public:
    bool connectToServer();
    bool disconnectFromServer();
    std::string sendCreateRequest(const std::string& label, const std::string& type,
                                 double val1, double val2);
    std::string sendModifyRequest(int id, const std::string& label, const std::string& type,
                                 double val1, double val2);
    std::string sendViewAllRequest();
    std::string sendViewByLabelRequest(const std::string& label);
    std::string sendDeleteRequest(int id);
    std::vector<ClientCoordinateGroup> parseCoordinateGroups(const std::string& response);
};

class ClientMainWindow {
private:
    ClientCoordinateInputPanel inputPanel;
    ClientCoordinateGroupView groupView;
    ClientNetworkManager networkManager;
public:
    void initialize();
    void handleCreateButton();
    void handleModifyButton();
    void handleViewAllButton();
    void handleViewByLabelButton();
    void handleDeleteButton();
    void handleSelectionChange(int selectedId);
};

} // namespace Client

#endif // DCC_ARCHITECTURE_H