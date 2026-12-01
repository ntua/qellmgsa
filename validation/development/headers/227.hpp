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

    // Handles input validation on the client side
    class ClientInputValidator {
    public:
        static bool validateCartesianInput(double x, double y);
        static bool validatePolarInput(double r, double theta);
        static bool validateLabel(const std::string& label);
        static bool validateCoordinateGroup(const ClientCoordinateGroup& group);
    };

    // Handles network communication from client to server
    class ClientNetworkHandler {
    private:
        std::string serverHost;
        int serverPort;
        bool connected;

    public:
        ClientNetworkHandler();
        ClientNetworkHandler(const std::string& host, int port);
        bool connect();
        bool disconnect();
        bool isConnected() const;
        std::string sendRequest(const std::string& request);
        void setServerHost(const std::string& host);
        void setServerPort(int port);
    };

    // Controller that manages client-side operations and communicates with the server
    class ClientController {
    private:
        ClientNetworkHandler* networkHandler;
        std::vector<ClientCoordinateGroup> cachedGroups;

    public:
        ClientController();
        ~ClientController();
        void setNetworkHandler(ClientNetworkHandler* handler);
        bool createCoordinateGroup(const std::string& sourceType, double val1, double val2, const std::string& label);
        bool modifyCoordinateGroup(int id, const std::string& sourceType, double val1, double val2, const std::string& newLabel);
        bool deleteCoordinateGroup(int id);
        std::vector<ClientCoordinateGroup> viewAllCoordinateGroups();
        std::vector<ClientCoordinateGroup> viewCoordinateGroupsByLabel(const std::string& label);
    };

    // Main GUI window of the application
    class ClientMainWindow {
    private:
        ClientController* controller;

    public:
        ClientMainWindow();
        ~ClientMainWindow();
        void initialize();
        void setController(ClientController* controller);
        void displayCoordinateGroups(const std::vector<ClientCoordinateGroup>& groups);
        void displayErrorMessage(const std::string& message);
        void displaySuccessMessage(const std::string& message);
        void show();
        void close();
    };

    // Panel for creating coordinate groups
    class ClientCreatePanel {
    private:
        ClientController* controller;
        std::string selectedSourceType;
        std::string labelField;
        double valueField1;
        double valueField2;

    public:
        ClientCreatePanel();
        void setController(ClientController* controller);
        void onSourceTypeSelected(const std::string& type);
        void onAddButtonClicked();
        void clearFields();
    };

    // Panel for modifying coordinate groups
    class ClientModifyPanel {
    private:
        ClientController* controller;
        int selectedGroupId;
        std::string selectedSourceType;
        std::string newLabelField;
        double newValueField1;
        double newValueField2;

    public:
        ClientModifyPanel();
        void setController(ClientController* controller);
        void onGroupSelected(int groupId);
        void onSourceTypeSelected(const std::string& type);
        void onUpdateButtonClicked();
        void clearFields();
    };

    // Panel for viewing and deleting coordinate groups
    class ClientViewPanel {
    private:
        ClientController* controller;
        std::vector<ClientCoordinateGroup> displayedGroups;
        int selectedGroupId;
        std::string searchLabel;

    public:
        ClientViewPanel();
        void setController(ClientController* controller);
        void onViewAllButtonClicked();
        void onFindByLabelButtonClicked();
        void onDeleteButtonClicked();
        void onGroupSelected(int groupId);
        void setSearchLabel(const std::string& label);
        void refreshDisplay(const std::vector<ClientCoordinateGroup>& groups);
    };

    // Application entry point on the client side
    class ClientApplication {
    private:
        ClientMainWindow* mainWindow;
        ClientController* controller;
        ClientNetworkHandler* networkHandler;
        ClientCreatePanel* createPanel;
        ClientModifyPanel* modifyPanel;
        ClientViewPanel* viewPanel;

    public:
        ClientApplication();
        ~ClientApplication();
        void initialize(const std::string& serverHost, int serverPort);
        void run();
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

    // Converts between Cartesian and Polar on the server side
    class ServerCoordinateConverter {
    public:
        static ServerPolarCoordinate cartesianToPolar(const ServerCartesianCoordinate& cartesian);
        static ServerCartesianCoordinate polarToCartesian(const ServerPolarCoordinate& polar);
    };

    // Represents a response sent from server to client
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

    // Represents a request received from the client
    class ServerRequest {
    private:
        std::string action;
        int groupId;
        std::string sourceType;
        double value1;
        double value2;
        std::string label;

    public:
        ServerRequest();
        std::string getAction() const;
        void setAction(const std::string& action);
        int getGroupId() const;
        void setGroupId(int id);
        std::string getSourceType() const;
        void setSourceType(const std::string& type);
        double getValue1() const;
        void setValue1(double val);
        double getValue2() const;
        void setValue2(double val);
        std::string getLabel() const;
        void setLabel(const std::string& label);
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
        void* connectionHandle; // opaque handle to MySQL connection

    public:
        ServerDatabaseConnection();
        ~ServerDatabaseConnection();
        void setHost(const std::string& host);
        void setPort(int port);
        void setDatabaseName(const std::string& name);
        void setUsername(const std::string& username);
        void setPassword(const std::string& password);
        bool connect();
        bool disconnect();
        bool isConnected() const;
        void* getConnectionHandle() const;
    };

    // Data Access Object for coordinate group CRUD operations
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

    // Validates data on the server side
    class ServerDataValidator {
    public:
        static bool validateLabel(const std::string& label);
        static bool validateCartesianValues(double x, double y);
        static bool validatePolarValues(double r, double theta);
        static bool validateSourceType(const std::string& type);
    };

    // Service layer that handles business logic
    class ServerCoordinateService {
    private:
        ServerCoordinateGroupDAO* dao;
        ServerCoordinateConverter* converter;

    public:
        ServerCoordinateService();
        ~ServerCoordinateService();
        void setDAO(ServerCoordinateGroupDAO* dao);
        void setConverter(ServerCoordinateConverter* converter);
        ServerResponse createCoordinateGroup(const std::string& sourceType, double val1, double val2, const std::string& label);
        ServerResponse modifyCoordinateGroup(int id, const std::string& sourceType, double val1, double val2, const std::string& newLabel);
        ServerResponse deleteCoordinateGroup(int id);
        ServerResponse getAllCoordinateGroups();
        ServerResponse getCoordinateGroupsByLabel(const std::string& label);
    };

    // Handles incoming client requests and dispatches to the service
    class ServerRequestHandler {
    private:
        ServerCoordinateService* coordinateService;

    public:
        ServerRequestHandler();
        ~ServerRequestHandler();
        void setCoordinateService(ServerCoordinateService* service);
        ServerResponse handleRequest(const ServerRequest& request);
    };

    // Manages TCP/IP network connections from clients
    class ServerNetworkListener {
    private:
        int listenPort;
        bool running;
        ServerRequestHandler* requestHandler;

    public:
        ServerNetworkListener();
        ~ServerNetworkListener();
        void setPort(int port);
        void setRequestHandler(ServerRequestHandler* handler);
        bool start();
        bool stop();
        bool isRunning() const;
        void acceptConnections();
        std::string processClientMessage(const std::string& rawMessage);
    };

    // Main server application entry point
    class ServerApplication {
    private:
        ServerDatabaseConnection* dbConnection;
        ServerCoordinateGroupDAO* dao;
        ServerCoordinateConverter* converter;
        ServerCoordinateService* coordinateService;
        ServerRequestHandler* requestHandler;
        ServerNetworkListener* networkListener;

    public:
        ServerApplication();
        ~ServerApplication();
        void initialize(const std::string& dbHost, int dbPort, const std::string& dbName,
                        const std::string& dbUser, const std::string& dbPassword, int listenPort);
        void run();
        void shutdown();
    };

} // namespace Server

#endif // DCC_APPLICATION_H