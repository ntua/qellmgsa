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
    public:
        int id;
        std::string label;
        std::string timestamp;
        ClientCartesianCoordinate cartesian;
        ClientPolarCoordinate polar;

        ClientCoordinateGroup();
        int getId() const;
        void setId(int id);
        std::string getLabel() const;
        void setLabel(const std::string& label);
        std::string getTimestamp() const;
        void setTimestamp(const std::string& timestamp);
        ClientCartesianCoordinate getCartesian() const;
        void setCartesian(const ClientCartesianCoordinate& coord);
        ClientPolarCoordinate getPolar() const;
        void setPolar(const ClientPolarCoordinate& coord);
    };

    // Converts between Cartesian and Polar on the client side for display/input purposes
    class ClientCoordinateConverter {
    public:
        static ClientPolarCoordinate cartesianToPolar(const ClientCartesianCoordinate& cartesian);
        static ClientCartesianCoordinate polarToCartesian(const ClientPolarCoordinate& polar);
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
        std::string getServerAddress() const;
        int getServerPort() const;
    };

    // Controller that mediates between the GUI and the network layer
    class ClientController {
    private:
        ClientNetworkHandler* networkHandler;

    public:
        ClientController();
        ClientController(ClientNetworkHandler* handler);
        ~ClientController();

        bool createCoordinateGroup(const std::string& label, const std::string& sourceType,
                                   double value1, double value2);
        bool modifyCoordinateGroup(int id, const std::string& newLabel,
                                   const std::string& sourceType,
                                   double value1, double value2);
        bool deleteCoordinateGroup(int id);
        std::vector<ClientCoordinateGroup> viewAllCoordinateGroups();
        std::vector<ClientCoordinateGroup> viewCoordinateGroupsByLabel(const std::string& label);

        void setNetworkHandler(ClientNetworkHandler* handler);
    };

    // Represents the main GUI window of the application
    class ClientMainWindow {
    private:
        ClientController* controller;

    public:
        ClientMainWindow();
        ClientMainWindow(ClientController* controller);
        ~ClientMainWindow();

        void initialize();
        void show();
        void close();

        void onAddButtonClicked();
        void onUpdateButtonClicked();
        void onDeleteButtonClicked();
        void onViewAllButtonClicked();
        void onFindByLabelButtonClicked();

        void displayCoordinateGroups(const std::vector<ClientCoordinateGroup>& groups);
        void displayErrorMessage(const std::string& message);
        void displaySuccessMessage(const std::string& message);

        void setController(ClientController* controller);

        std::string getSelectedCoordinateType() const;
        std::string getLabelInput() const;
        double getCoordinateValue1() const;
        double getCoordinateValue2() const;
        int getSelectedGroupId() const;
    };

    // Dropdown/combo box panel for selecting coordinate type
    class ClientCoordinateTypeSelector {
    private:
        std::string selectedType; // "Cartesian" or "Polar"

    public:
        ClientCoordinateTypeSelector();
        std::string getSelectedType() const;
        void setSelectedType(const std::string& type);
    };

    // Panel for inputting coordinate values
    class ClientCoordinateInputPanel {
    private:
        double field1; // x or r
        double field2; // y or theta
        std::string label;
        std::string coordinateType;

    public:
        ClientCoordinateInputPanel();
        double getField1() const;
        double getField2() const;
        std::string getLabel() const;
        std::string getCoordinateType() const;
        void setField1(double value);
        void setField2(double value);
        void setLabel(const std::string& label);
        void setCoordinateType(const std::string& type);
        bool validateInputs() const;
    };

    // Panel/table for displaying coordinate group lists
    class ClientCoordinateListPanel {
    private:
        std::vector<ClientCoordinateGroup> displayedGroups;
        int selectedIndex;

    public:
        ClientCoordinateListPanel();
        void setGroups(const std::vector<ClientCoordinateGroup>& groups);
        std::vector<ClientCoordinateGroup> getGroups() const;
        int getSelectedIndex() const;
        void setSelectedIndex(int index);
        ClientCoordinateGroup getSelectedGroup() const;
        void clearList();
    };

    // Application entry point on the client side
    class ClientApplication {
    private:
        ClientMainWindow* mainWindow;
        ClientController* controller;
        ClientNetworkHandler* networkHandler;

    public:
        ClientApplication();
        ~ClientApplication();
        void start();
        void stop();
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

    // Represents a coordinate group entity on the server/database side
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
        ~ServerDatabaseConnection();

        bool connect();
        bool disconnect();
        bool isConnected() const;

        void setHost(const std::string& host);
        void setPort(int port);
        void setDatabaseName(const std::string& name);
        void setUsername(const std::string& user);
        void setPassword(const std::string& pass);

        std::string getHost() const;
        int getPort() const;
        std::string getDatabaseName() const;
    };

    // Data Access Object for coordinate group CRUD operations
    class ServerCoordinateGroupDAO {
    private:
        ServerDatabaseConnection* dbConnection;

    public:
        ServerCoordinateGroupDAO();
        ServerCoordinateGroupDAO(ServerDatabaseConnection* connection);
        ~ServerCoordinateGroupDAO();

        bool insert(const ServerCoordinateGroup& group);
        bool update(int id, const ServerCoordinateGroup& group);
        bool remove(int id);
        ServerCoordinateGroup findById(int id) const;
        std::vector<ServerCoordinateGroup> findByLabel(const std::string& label) const;
        std::vector<ServerCoordinateGroup> findAll() const;
        bool existsById(int id) const;
        bool existsByLabel(const std::string& label) const;

        void setDatabaseConnection(ServerDatabaseConnection* connection);
    };

    // Encapsulates a server response to the client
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

    // Encapsulates a client request received by the server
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
        void setValue1(double value);
        double getValue2() const;
        void setValue2(double value);
        static ServerRequest deserialize(const std::string& raw);
    };

    // Validates input data on the server side
    class ServerInputValidator {
    public:
        static bool validateLabel(const std::string& label);
        static bool validateCartesianValues(double x, double y);
        static bool validatePolarValues(double r, double theta);
        static bool validateCoordinateType(const std::string& type);
    };

    // Business logic controller that processes requests
    class ServerCoordinateGroupService {
    private:
        ServerCoordinateGroupDAO* dao;
        ServerCoordinateConverter* converter;

    public:
        ServerCoordinateGroupService();
        ServerCoordinateGroupService(ServerCoordinateGroupDAO* dao);
        ~ServerCoordinateGroupService();

        ServerResponse createCoordinateGroup(const std::string& label,
                                             const std::string& sourceType,
                                             double value1, double value2);
        ServerResponse modifyCoordinateGroup(int id, const std::string& newLabel,
                                             const std::string& sourceType,
                                             double value1, double value2);
        ServerResponse deleteCoordinateGroup(int id);
        ServerResponse getAllCoordinateGroups();
        ServerResponse getCoordinateGroupsByLabel(const std::string& label);

        void setDAO(ServerCoordinateGroupDAO* dao);
    };

    // Handles incoming client connections and dispatches requests
    class ServerRequestHandler {
    private:
        ServerCoordinateGroupService* service;

    public:
        ServerRequestHandler();
        ServerRequestHandler(ServerCoordinateGroupService* service);
        ~ServerRequestHandler();

        ServerResponse handleRequest(const ServerRequest& request);
        void setService(ServerCoordinateGroupService* service);
    };

    // Listens for TCP/IP connections from clients
    class ServerNetworkListener {
    private:
        int port;
        bool running;
        ServerRequestHandler* requestHandler;

    public:
        ServerNetworkListener();
        ServerNetworkListener(int port, ServerRequestHandler* handler);
        ~ServerNetworkListener();

        bool start();
        bool stop();
        bool isRunning() const;
        void setPort(int port);
        int getPort() const;
        void setRequestHandler(ServerRequestHandler* handler);
    };

    // Main server application entry point
    class ServerApplication {
    private:
        ServerNetworkListener* networkListener;
        ServerRequestHandler* requestHandler;
        ServerCoordinateGroupService* service;
        ServerCoordinateGroupDAO* dao;
        ServerDatabaseConnection* dbConnection;

    public:
        ServerApplication();
        ~ServerApplication();
        void initialize();
        void start();
        void stop();
    };

} // namespace Server

#endif // DCC_APPLICATION_H