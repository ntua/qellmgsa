#ifndef DCC_APPLICATION_H
#define DCC_APPLICATION_H

#include <string>
#include <vector>
#include <ctime>

// Forward declarations for cross-namespace dependencies
namespace Server {
    class ServerCoordinateGroup;
    class ServerResponse;
}

namespace Client {

    // Represents Cartesian coordinates on the client side
    class ClientCartesianCoordinate {
    public:
        double x;
        double y;

        ClientCartesianCoordinate();
        ClientCartesianCoordinate(double x, double y);
        double getX() const;
        double getY() const;
        void setX(double x);
        void setY(double y);
    };

    // Represents Polar coordinates on the client side
    class ClientPolarCoordinate {
    public:
        double r;
        double theta;

        ClientPolarCoordinate();
        ClientPolarCoordinate(double r, double theta);
        double getR() const;
        double getTheta() const;
        void setR(double r);
        void setTheta(double theta);
    };

    // Represents a coordinate group as seen by the client
    class ClientCoordinateGroup {
    private:
        int id;
        std::string label;
        std::string timestamp;
        ClientCartesianCoordinate cartesian;
        ClientPolarCoordinate polar;
        std::string sourceType; // "Cartesian" or "Polar"

    public:
        ClientCoordinateGroup();
        int getId() const;
        void setId(int id);
        std::string getLabel() const;
        void setLabel(const std::string& label);
        std::string getTimestamp() const;
        void setTimestamp(const std::string& timestamp);
        ClientCartesianCoordinate getCartesian() const;
        void setCartesian(const ClientCartesianCoordinate& cartesian);
        ClientPolarCoordinate getPolar() const;
        void setPolar(const ClientPolarCoordinate& polar);
        std::string getSourceType() const;
        void setSourceType(const std::string& type);
    };

    // Converts between Cartesian and Polar on the client side for display/input validation
    class ClientCoordinateConverter {
    public:
        static ClientPolarCoordinate cartesianToPolar(const ClientCartesianCoordinate& cartesian);
        static ClientCartesianCoordinate polarToCartesian(const ClientPolarCoordinate& polar);
    };

    // Validates user input before sending to server
    class ClientInputValidator {
    public:
        static bool validateLabel(const std::string& label);
        static bool validateCartesianValues(double x, double y);
        static bool validatePolarValues(double r, double theta);
        static bool validateCoordinateGroup(const ClientCoordinateGroup& group);
    };

    // Handles network communication with the server
    class ClientNetworkManager {
    private:
        std::string serverHost;
        int serverPort;
        bool connected;

    public:
        ClientNetworkManager();
        ClientNetworkManager(const std::string& host, int port);
        bool connect();
        bool disconnect();
        bool isConnected() const;
        std::string sendRequest(const std::string& request);
        void setServerHost(const std::string& host);
        void setServerPort(int port);
        std::string getServerHost() const;
        int getServerPort() const;
    };

    // Controller that mediates between the GUI and the network layer
    class ClientController {
    private:
        ClientNetworkManager* networkManager;
        std::vector<ClientCoordinateGroup> cachedGroups;

    public:
        ClientController();
        ~ClientController();
        void setNetworkManager(ClientNetworkManager* manager);
        bool createCoordinateGroup(const std::string& label, const std::string& sourceType,
                                   double val1, double val2);
        bool modifyCoordinateGroup(int id, const std::string& newLabel,
                                   const std::string& sourceType, double val1, double val2);
        bool deleteCoordinateGroup(int id);
        std::vector<ClientCoordinateGroup> viewAllCoordinateGroups();
        std::vector<ClientCoordinateGroup> viewCoordinateGroupsByLabel(const std::string& label);
        ClientCoordinateGroup getSelectedGroup(int id);
    };

    // Main GUI window using Swing-like interface (abstract representation)
    class ClientMainWindow {
    private:
        ClientController* controller;
        std::string selectedSourceType;
        std::string labelField;
        double valueField1;
        double valueField2;
        int selectedGroupId;
        std::vector<ClientCoordinateGroup> displayedGroups;

    public:
        ClientMainWindow();
        ~ClientMainWindow();
        void setController(ClientController* controller);
        void initialize();
        void onAddButtonClicked();
        void onUpdateButtonClicked();
        void onDeleteButtonClicked();
        void onViewAllButtonClicked();
        void onFindByLabelButtonClicked();
        void onSourceTypeChanged(const std::string& type);
        void onGroupSelected(int id);
        void displayError(const std::string& message);
        void displaySuccess(const std::string& message);
        void refreshGroupList(const std::vector<ClientCoordinateGroup>& groups);
        void clearInputFields();
    };

    // Application entry point on the client side
    class ClientApplication {
    private:
        ClientMainWindow* mainWindow;
        ClientController* controller;
        ClientNetworkManager* networkManager;

    public:
        ClientApplication();
        ~ClientApplication();
        void start();
        void shutdown();
    };

} // namespace Client


namespace Server {

    // Represents Cartesian coordinates on the server side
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

    // Represents Polar coordinates on the server side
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

    // Represents a coordinate group entity stored in the database
    class ServerCoordinateGroup {
    private:
        int id;
        std::string timestamp;
        std::string label;
        ServerPolarCoordinate polar;
        ServerCartesianCoordinate cartesian;

    public:
        ServerCoordinateGroup();
        int getId() const;
        void setId(int id);
        std::string getTimestamp() const;
        void setTimestamp(const std::string& timestamp);
        std::string getLabel() const;
        void setLabel(const std::string& label);
        ServerPolarCoordinate getPolar() const;
        void setPolar(const ServerPolarCoordinate& polar);
        ServerCartesianCoordinate getCartesian() const;
        void setCartesian(const ServerCartesianCoordinate& cartesian);
    };

    // Performs coordinate conversion on the server side
    class ServerCoordinateConverter {
    public:
        static ServerPolarCoordinate cartesianToPolar(const ServerCartesianCoordinate& cartesian);
        static ServerCartesianCoordinate polarToCartesian(const ServerPolarCoordinate& polar);
    };

    // Encapsulates a response sent back to the client
    class ServerResponse {
    private:
        bool success;
        std::string message;
        std::vector<ServerCoordinateGroup> data;

    public:
        ServerResponse();
        bool isSuccess() const;
        void setSuccess(bool success);
        std::string getMessage() const;
        void setMessage(const std::string& message);
        std::vector<ServerCoordinateGroup> getData() const;
        void setData(const std::vector<ServerCoordinateGroup>& data);
        std::string serialize() const;
    };

    // Encapsulates a request received from the client
    class ServerRequest {
    private:
        std::string action;
        int groupId;
        std::string label;
        std::string sourceType;
        double value1;
        double value2;

    public:
        ServerRequest();
        std::string getAction() const;
        void setAction(const std::string& action);
        int getGroupId() const;
        void setGroupId(int id);
        std::string getLabel() const;
        void setLabel(const std::string& label);
        std::string getSourceType() const;
        void setSourceType(const std::string& type);
        double getValue1() const;
        void setValue1(double val);
        double getValue2() const;
        void setValue2(double val);
        static ServerRequest deserialize(const std::string& raw);
    };

    // Manages the MySQL database connection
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
        ServerDatabaseConnection(const std::string& host, int port,
                                 const std::string& dbName,
                                 const std::string& user,
                                 const std::string& pass);
        bool connect();
        bool disconnect();
        bool isConnected() const;
        std::string getHost() const;
        int getPort() const;
        std::string getDatabaseName() const;
    };

    // Data Access Object for CoordinateGroup CRUD operations
    class ServerCoordinateGroupDAO {
    private:
        ServerDatabaseConnection* dbConnection;

    public:
        ServerCoordinateGroupDAO();
        ~ServerCoordinateGroupDAO();
        void setDatabaseConnection(ServerDatabaseConnection* connection);
        bool insert(const ServerCoordinateGroup& group);
        bool update(int id, const ServerCoordinateGroup& group);
        bool remove(int id);
        std::vector<ServerCoordinateGroup> findAll();
        std::vector<ServerCoordinateGroup> findByLabel(const std::string& label);
        ServerCoordinateGroup findById(int id);
        bool existsById(int id);
        bool existsByLabel(const std::string& label);
    };

    // Business logic service for coordinate group operations
    class ServerCoordinateGroupService {
    private:
        ServerCoordinateGroupDAO* dao;
        ServerCoordinateConverter* converter;

    public:
        ServerCoordinateGroupService();
        ~ServerCoordinateGroupService();
        void setDAO(ServerCoordinateGroupDAO* dao);
        void setConverter(ServerCoordinateConverter* converter);
        ServerResponse createCoordinateGroup(const std::string& label,
                                             const std::string& sourceType,
                                             double val1, double val2);
        ServerResponse modifyCoordinateGroup(int id, const std::string& newLabel,
                                             const std::string& sourceType,
                                             double val1, double val2);
        ServerResponse deleteCoordinateGroup(int id);
        ServerResponse getAllCoordinateGroups();
        ServerResponse getCoordinateGroupsByLabel(const std::string& label);
    };

    // Handles incoming client requests and dispatches to the service layer
    class ServerRequestHandler {
    private:
        ServerCoordinateGroupService* service;

    public:
        ServerRequestHandler();
        ~ServerRequestHandler();
        void setService(ServerCoordinateGroupService* service);
        ServerResponse handleRequest(const ServerRequest& request);
    };

    // Listens for incoming TCP/IP connections from clients
    class ServerNetworkListener {
    private:
        int port;
        bool running;
        ServerRequestHandler* requestHandler;

    public:
        ServerNetworkListener();
        ServerNetworkListener(int port);
        ~ServerNetworkListener();
        void setRequestHandler(ServerRequestHandler* handler);
        void setPort(int port);
        int getPort() const;
        bool start();
        bool stop();
        bool isRunning() const;
        void acceptConnections();
        void handleClientConnection(int clientSocket);
    };

    // Main server application entry point
    class ServerApplication {
    private:
        ServerNetworkListener* networkListener;
        ServerRequestHandler* requestHandler;
        ServerCoordinateGroupService* service;
        ServerCoordinateGroupDAO* dao;
        ServerDatabaseConnection* dbConnection;
        ServerCoordinateConverter* converter;

    public:
        ServerApplication();
        ~ServerApplication();
        void initialize(const std::string& dbHost, int dbPort,
                        const std::string& dbName,
                        const std::string& dbUser,
                        const std::string& dbPass,
                        int listenPort);
        void start();
        void shutdown();
    };

} // namespace Server

#endif // DCC_APPLICATION_H