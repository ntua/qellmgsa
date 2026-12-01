#ifndef DCC_APPLICATION_H
#define DCC_APPLICATION_H

#include <string>
#include <vector>
#include <ctime>

// Forward declarations for cross-namespace dependencies
namespace Server {
    class ServerCoordinateGroup;
    class ServerResponse;
    class ServerController;
}

namespace Client {

    class CartesianCoordinate {
    public:
        double x;
        double y;

        CartesianCoordinate();
        CartesianCoordinate(double x, double y);
        double getX() const;
        double getY() const;
        void setX(double x);
        void setY(double y);
    };

    class PolarCoordinate {
    public:
        double r;
        double theta;

        PolarCoordinate();
        PolarCoordinate(double r, double theta);
        double getR() const;
        double getTheta() const;
        void setR(double r);
        void setTheta(double theta);
    };

    class ClientCoordinateConverter {
    public:
        static PolarCoordinate cartesianToPolar(const CartesianCoordinate& cartesian);
        static CartesianCoordinate polarToCartesian(const PolarCoordinate& polar);
    };

    class ClientCoordinateGroup {
    private:
        int id;
        std::string label;
        CartesianCoordinate cartesian;
        PolarCoordinate polar;
        std::string timestamp;

    public:
        ClientCoordinateGroup();
        ClientCoordinateGroup(const std::string& label, const CartesianCoordinate& cartesian, const PolarCoordinate& polar);

        int getId() const;
        void setId(int id);
        std::string getLabel() const;
        void setLabel(const std::string& label);
        CartesianCoordinate getCartesian() const;
        void setCartesian(const CartesianCoordinate& cartesian);
        PolarCoordinate getPolar() const;
        void setPolar(const PolarCoordinate& polar);
        std::string getTimestamp() const;
        void setTimestamp(const std::string& timestamp);
    };

    class ClientInputPanel {
    private:
        CartesianCoordinate cartesianInput;
        PolarCoordinate polarInput;
        std::string labelInput;

    public:
        ClientInputPanel();
        CartesianCoordinate getCartesianInput() const;
        PolarCoordinate getPolarInput() const;
        std::string getLabelInput() const;
        void setCartesianInput(const CartesianCoordinate& coord);
        void setPolarInput(const PolarCoordinate& coord);
        void setLabelInput(const std::string& label);
        void clearInputs();
    };

    class ClientDisplayPanel {
    private:
        std::vector<ClientCoordinateGroup> displayedGroups;

    public:
        ClientDisplayPanel();
        void displayCoordinateGroup(const ClientCoordinateGroup& group);
        void displayAllCoordinateGroups(const std::vector<ClientCoordinateGroup>& groups);
        void clearDisplay();
        std::vector<ClientCoordinateGroup> getDisplayedGroups() const;
    };

    class ClientMainView {
    private:
        ClientInputPanel* inputPanel;
        ClientDisplayPanel* displayPanel;

    public:
        ClientMainView();
        ~ClientMainView();
        void initialize();
        ClientInputPanel* getInputPanel() const;
        ClientDisplayPanel* getDisplayPanel() const;
        void showMessage(const std::string& message);
        void showError(const std::string& error);
    };

    class ClientController {
    private:
        ClientMainView* view;
        Server::ServerController* serverController;

    public:
        ClientController(ClientMainView* view, Server::ServerController* serverController);
        ~ClientController();

        void createCoordinateGroupFromCartesian(double x, double y, const std::string& label);
        void createCoordinateGroupFromPolar(double r, double theta, const std::string& label);
        void retrieveByLabel(const std::string& label);
        void retrieveAll();
        void modifyCoordinateGroup(int id, const std::string& newLabel, double x, double y);
        void deleteCoordinateGroup(int id);
    };

} // namespace Client

namespace Server {

    class ServerCartesianCoordinate {
    public:
        double x;
        double y;

        ServerCartesianCoordinate();
        ServerCartesianCoordinate(double x, double y);
        double getX() const;
        double getY() const;
        void setX(double x);
        void setY(double y);
    };

    class ServerPolarCoordinate {
    public:
        double r;
        double theta;

        ServerPolarCoordinate();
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
        ServerCartesianCoordinate cartesian;
        ServerPolarCoordinate polar;
        std::string timestamp;

    public:
        ServerCoordinateGroup();
        ServerCoordinateGroup(int id, const std::string& label,
                              const ServerCartesianCoordinate& cartesian,
                              const ServerPolarCoordinate& polar,
                              const std::string& timestamp);

        int getId() const;
        void setId(int id);
        std::string getLabel() const;
        void setLabel(const std::string& label);
        ServerCartesianCoordinate getCartesian() const;
        void setCartesian(const ServerCartesianCoordinate& cartesian);
        ServerPolarCoordinate getPolar() const;
        void setPolar(const ServerPolarCoordinate& polar);
        std::string getTimestamp() const;
        void setTimestamp(const std::string& timestamp);
    };

    class ServerCoordinateConverter {
    public:
        static ServerPolarCoordinate cartesianToPolar(const ServerCartesianCoordinate& cartesian);
        static ServerCartesianCoordinate polarToCartesian(const ServerPolarCoordinate& polar);
    };

    class ServerResponse {
    private:
        bool success;
        std::string message;
        std::vector<ServerCoordinateGroup> data;

    public:
        ServerResponse();
        ServerResponse(bool success, const std::string& message);

        bool isSuccess() const;
        void setSuccess(bool success);
        std::string getMessage() const;
        void setMessage(const std::string& message);
        std::vector<ServerCoordinateGroup> getData() const;
        void setData(const std::vector<ServerCoordinateGroup>& data);
        void addCoordinateGroup(const ServerCoordinateGroup& group);
    };

    class DatabaseConnection {
    private:
        std::string host;
        int port;
        std::string databaseName;
        std::string username;
        std::string password;
        bool connected;

    public:
        DatabaseConnection();
        DatabaseConnection(const std::string& host, int port,
                           const std::string& databaseName,
                           const std::string& username,
                           const std::string& password);
        ~DatabaseConnection();

        bool connect();
        void disconnect();
        bool isConnected() const;
    };

    class CoordinateGroupRepository {
    private:
        DatabaseConnection* dbConnection;

    public:
        CoordinateGroupRepository(DatabaseConnection* dbConnection);
        ~CoordinateGroupRepository();

        int insertCoordinateGroup(const ServerCoordinateGroup& group);
        ServerCoordinateGroup findById(int id);
        std::vector<ServerCoordinateGroup> findByLabel(const std::string& label);
        std::vector<ServerCoordinateGroup> findAll();
        bool updateCoordinateGroup(const ServerCoordinateGroup& group);
        bool deleteCoordinateGroup(int id);
    };

    class CoordinateGroupService {
    private:
        CoordinateGroupRepository* repository;

    public:
        CoordinateGroupService(CoordinateGroupRepository* repository);
        ~CoordinateGroupService();

        ServerResponse createFromCartesian(double x, double y, const std::string& label);
        ServerResponse createFromPolar(double r, double theta, const std::string& label);
        ServerResponse getByLabel(const std::string& label);
        ServerResponse getAll();
        ServerResponse update(int id, const std::string& newLabel, double x, double y);
        ServerResponse remove(int id);
    };

    class ServerController {
    private:
        CoordinateGroupService* service;

    public:
        ServerController(CoordinateGroupService* service);
        ~ServerController();

        ServerResponse handleCreateFromCartesian(double x, double y, const std::string& label);
        ServerResponse handleCreateFromPolar(double r, double theta, const std::string& label);
        ServerResponse handleRetrieveByLabel(const std::string& label);
        ServerResponse handleRetrieveAll();
        ServerResponse handleModify(int id, const std::string& newLabel, double x, double y);
        ServerResponse handleDelete(int id);
    };

} // namespace Server

#endif // DCC_APPLICATION_H