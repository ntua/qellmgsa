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

    class ClientApplication {
    private:
        ClientMainView* mainView;
        ClientController* controller;

    public:
        ClientApplication();
        ~ClientApplication();
        void start();
        void shutdown();
    };

} // namespace Client

namespace Server {

    class ServerCoordinateGroup {
    private:
        int id;
        std::string label;
        double cartesianX;
        double cartesianY;
        double polarR;
        double polarTheta;
        std::string timestamp;

    public:
        ServerCoordinateGroup();
        ServerCoordinateGroup(const std::string& label, double x, double y, double r, double theta);

        int getId() const;
        void setId(int id);
        std::string getLabel() const;
        void setLabel(const std::string& label);
        double getCartesianX() const;
        void setCartesianX(double x);
        double getCartesianY() const;
        void setCartesianY(double y);
        double getPolarR() const;
        void setPolarR(double r);
        double getPolarTheta() const;
        void setPolarTheta(double theta);
        std::string getTimestamp() const;
        void setTimestamp(const std::string& timestamp);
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
        void addDataItem(const ServerCoordinateGroup& group);
    };

    class ServerDatabaseConnection {
    private:
        std::string host;
        int port;
        std::string databaseName;
        std::string username;
        std::string password;
        bool connected;

    public:
        ServerDatabaseConnection();
        ServerDatabaseConnection(const std::string& host, int port, const std::string& dbName,
                                 const std::string& user, const std::string& pass);
        ~ServerDatabaseConnection();

        bool connect();
        void disconnect();
        bool isConnected() const;
        std::string getHost() const;
        int getPort() const;
        std::string getDatabaseName() const;
    };

    class ServerCoordinateRepository {
    private:
        ServerDatabaseConnection* dbConnection;

    public:
        ServerCoordinateRepository(ServerDatabaseConnection* connection);
        ~ServerCoordinateRepository();

        int insertCoordinateGroup(const ServerCoordinateGroup& group);
        ServerCoordinateGroup findById(int id);
        std::vector<ServerCoordinateGroup> findByLabel(const std::string& label);
        std::vector<ServerCoordinateGroup> findAll();
        bool updateCoordinateGroup(const ServerCoordinateGroup& group);
        bool deleteCoordinateGroup(int id);
        bool existsById(int id);
    };

    class ServerCoordinateConverter {
    public:
        static void cartesianToPolar(double x, double y, double& r, double& theta);
        static void polarToCartesian(double r, double theta, double& x, double& y);
    };

    class ServerCoordinateService {
    private:
        ServerCoordinateRepository* repository;

    public:
        ServerCoordinateService(ServerCoordinateRepository* repository);
        ~ServerCoordinateService();

        ServerResponse createFromCartesian(double x, double y, const std::string& label);
        ServerResponse createFromPolar(double r, double theta, const std::string& label);
        ServerResponse getByLabel(const std::string& label);
        ServerResponse getAll();
        ServerResponse update(int id, const std::string& newLabel, double x, double y);
        ServerResponse remove(int id);
    };

    class ServerController {
    private:
        ServerCoordinateService* coordinateService;

    public:
        ServerController(ServerCoordinateService* service);
        ~ServerController();

        ServerResponse handleCreate(double x, double y, const std::string& label, bool isCartesian);
        ServerResponse handleRetrieveByLabel(const std::string& label);
        ServerResponse handleRetrieveAll();
        ServerResponse handleModify(int id, const std::string& newLabel, double x, double y);
        ServerResponse handleDelete(int id);
    };

    class ServerApplication {
    private:
        ServerDatabaseConnection* dbConnection;
        ServerCoordinateRepository* repository;
        ServerCoordinateService* service;
        ServerController* controller;

    public:
        ServerApplication();
        ~ServerApplication();

        void initialize();
        void shutdown();
        ServerController* getController() const;
    };

} // namespace Server

#endif // DCC_APPLICATION_H