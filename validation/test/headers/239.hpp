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
        std::string serverAddress;
        int serverPort;
        bool connected;

    public:
        ClientNetworkHandler();
        ClientNetworkHandler(const std::string& address, int port);
        bool connect();
        bool disconnect();
        bool isConnected() const;
        std::string sendRequest(const std::string& request);
        void setServerAddress(const std::string& address);
        void setServerPort(int port);
    };

    // Controller that orchestrates client-side operations and communicates with the server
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

    // Main GUI window using Swing-like interface (represented as a class)
    class ClientMainWindow {
    private:
        ClientController* controller;
        std::string selectedSourceType;
        std::string labelField;
        double inputField1;
        double inputField2;
        int selectedGroupId;

    public:
        ClientMainWindow();
        ~ClientMainWindow();
        void setController(ClientController* controller);
        void initialize();
        void display();
        void onAddButtonClicked();
        void onUpdateButtonClicked();
        void onDeleteButtonClicked();
        void onViewAllButtonClicked();
        void onFindByLabelButtonClicked();
        void onSourceTypeChanged(const std::string& type);
        void onGroupSelected(int id);
        void refreshCoordinateList(const std::vector<ClientCoordinateGroup>& groups);
        void showErrorMessage(const std::string& message);
        void showSuccessMessage(const std::string& message);
    };

    // Dropdown component for selecting coordinate type
    class ClientCoordinateTypeSelector {
    private:
        std::vector<std::string> options;
        int selectedIndex;

    public:
        ClientCoordinateTypeSelector();
        void addOption(const std::string& option);
        std::string getSelectedOption() const;
        void setSelectedIndex(int index);
        int getSelectedIndex() const;
    };

    // Table/list component for displaying coordinate groups
    class ClientCoordinateGroupListView {
    private:
        std::vector<ClientCoordinateGroup> displayedGroups;
        int selectedRow;

    public:
        ClientCoordinateGroupListView();
        void setGroups(const std::vector<ClientCoordinateGroup>& groups);
        std::vector<ClientCoordinateGroup> getGroups() const;
        ClientCoordinateGroup getSelectedGroup() const;
        void setSelectedRow(int row);
        int getSelectedRow() const;
        void clear();
    };

    // Entry point for the client application
    class ClientApplication {
    private:
        ClientMainWindow* mainWindow;
        ClientController* controller;
        ClientNetworkHandler* networkHandler;

    public:
        ClientApplication();
        ~ClientApplication();
        void initialize(const std::string& serverAddress, int serverPort);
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

    // Represents a coordinate group entity on the server (maps to DB record)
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

    // Represents the response sent from server to client
    class ServerResponse {
    private:
        bool success;
        std::string errorMessage;
        std::vector<ServerCoordinateGroup> data;

    public:
        ServerResponse();
        bool isSuccess() const;
        void setSuccess(bool success);
        std::string getErrorMessage() const;
        void setErrorMessage(const std::string& message);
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
        static ServerRequest deserialize(const std::string& rawData);
    };

    // Manages MySQL database connection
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
        bool connect();
        bool disconnect();
        bool isConnected() const;
        void setHost(const std::string& host);
        void setPort(int port);
        void setDatabaseName(const std::string& name);
        void setUsername(const std::string& user);
        void setPassword(const std::string& pass);
    };

    // Data Access Object for CoordinateGroup - handles all DB CRUD operations
    class ServerCoordinateGroupDAO {
    private:
        ServerDatabaseConnection* dbConnection;

    public:
        ServerCoordinateGroupDAO();
        ~ServerCoordinateGroupDAO();
        void setDatabaseConnection(ServerDatabaseConnection* connection);
        bool insert(const ServerCoordinateGroup& group);
        bool update(int id, const ServerCoordinateGroup& group);
        bool deleteById(int id);
        std::vector<ServerCoordinateGroup> findAll();
        std::vector<ServerCoordinateGroup> findByLabel(const std::string& label);
        ServerCoordinateGroup findById(int id);
        bool existsById(int id);
        bool existsByLabel(const std::string& label);
    };

    // Service layer that contains business logic for coordinate group operations
    class ServerCoordinateGroupService {
    private:
        ServerCoordinateGroupDAO* dao;
        ServerCoordinateConverter* converter;

    public:
        ServerCoordinateGroupService();
        ~ServerCoordinateGroupService();
        void setDAO(ServerCoordinateGroupDAO* dao);
        void setConverter(ServerCoordinateConverter* converter);
        ServerResponse createCoordinateGroup(const std::string& sourceType, double val1, double val2, const std::string& label);
        ServerResponse modifyCoordinateGroup(int id, const std::string& sourceType, double val1, double val2, const std::string& newLabel);
        ServerResponse deleteCoordinateGroup(int id);
        ServerResponse getAllCoordinateGroups();
        ServerResponse getCoordinateGroupsByLabel(const std::string& label);
    };

    // Validates incoming data on the server side
    class ServerInputValidator {
    public:
        static bool validateCartesianValues(double x, double y);
        static bool validatePolarValues(double r, double theta);
        static bool validateLabel(const std::string& label);
        static bool validateSourceType(const std::string& type);
    };

    // Handles incoming network requests and dispatches to the service layer
    class ServerRequestHandler {
    private:
        ServerCoordinateGroupService* service;

    public:
        ServerRequestHandler();
        ~ServerRequestHandler();
        void setService(ServerCoordinateGroupService* service);
        ServerResponse handleRequest(const ServerRequest& request);
        ServerResponse handleCreate(const ServerRequest& request);
        ServerResponse handleModify(const ServerRequest& request);
        ServerResponse handleDelete(const ServerRequest& request);
        ServerResponse handleViewAll();
        ServerResponse handleViewByLabel(const ServerRequest& request);
    };

    // Manages TCP/IP server socket and client connections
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

    // Entry point for the server application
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
        void initialize(const std::string& dbHost, int dbPort, const std::string& dbName,
                        const std::string& dbUser, const std::string& dbPass, int listenPort);
        void run();
        void shutdown();
    };

} // namespace Server

#endif // DCC_APPLICATION_H