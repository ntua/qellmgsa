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

    // Converts between Cartesian and Polar on the client side before sending
    class ClientCoordinateConverter {
    public:
        static ClientPolarCoordinate cartesianToPolar(const ClientCartesianCoordinate& cartesian);
        static ClientCartesianCoordinate polarToCartesian(const ClientPolarCoordinate& polar);
    };

    // Handles validation of user input on the client side
    class ClientInputValidator {
    public:
        static bool validateCoordinateValues(const std::string& val1, const std::string& val2);
        static bool validateLabel(const std::string& label);
        static bool validateCoordinateType(const std::string& type);
    };

    // Manages network communication from client to server
    class ClientNetworkManager {
    public:
        ClientNetworkManager();
        ~ClientNetworkManager();

        bool connectToServer(const std::string& host, int port);
        void disconnect();
        bool isConnected() const;

        bool sendCreateRequest(const ClientCoordinateGroup& group);
        bool sendModifyRequest(const ClientCoordinateGroup& group);
        bool sendDeleteRequest(int groupId);
        std::vector<ClientCoordinateGroup> sendViewAllRequest();
        std::vector<ClientCoordinateGroup> sendViewByLabelRequest(const std::string& label);

    private:
        std::string serverHost;
        int serverPort;
        bool connected;
    };

    // Controller that mediates between the GUI and the network layer
    class ClientController {
    public:
        ClientController();
        ~ClientController();

        void initialize(const std::string& serverHost, int serverPort);

        bool createCoordinateGroup(const std::string& coordinateType,
                                   const std::string& value1,
                                   const std::string& value2,
                                   const std::string& label);

        bool modifyCoordinateGroup(int groupId,
                                   const std::string& coordinateType,
                                   const std::string& value1,
                                   const std::string& value2,
                                   const std::string& newLabel);

        bool deleteCoordinateGroup(int groupId);

        std::vector<ClientCoordinateGroup> viewAllCoordinateGroups();
        std::vector<ClientCoordinateGroup> viewCoordinateGroupsByLabel(const std::string& label);

        std::string getLastError() const;

    private:
        ClientNetworkManager* networkManager;
        std::string lastError;
    };

    // Main GUI window using Swing-like interface (abstracted for C++ header)
    class ClientMainWindow {
    public:
        ClientMainWindow();
        ~ClientMainWindow();

        void initialize();
        void show();
        void close();

        void setController(ClientController* controller);

    private:
        ClientController* controller;

        // GUI action handlers
        void onAddButtonClicked();
        void onUpdateButtonClicked();
        void onDeleteButtonClicked();
        void onViewAllButtonClicked();
        void onFindByLabelButtonClicked();

        void displayError(const std::string& message);
        void displayCoordinateGroups(const std::vector<ClientCoordinateGroup>& groups);
        void clearInputFields();
    };

    // Dropdown model for coordinate type selection
    class ClientCoordinateTypeSelector {
    public:
        enum CoordinateType {
            CARTESIAN,
            POLAR
        };

        ClientCoordinateTypeSelector();
        CoordinateType getSelectedType() const;
        void setSelectedType(CoordinateType type);

    private:
        CoordinateType selectedType;
    };

    // Table/list model for displaying coordinate groups in the GUI
    class ClientCoordinateGroupTableModel {
    public:
        ClientCoordinateGroupTableModel();
        ~ClientCoordinateGroupTableModel();

        void setData(const std::vector<ClientCoordinateGroup>& groups);
        int getRowCount() const;
        int getColumnCount() const;
        std::string getValueAt(int row, int column) const;
        std::string getColumnName(int column) const;
        ClientCoordinateGroup getGroupAtRow(int row) const;
        void clear();

    private:
        std::vector<ClientCoordinateGroup> data;
    };

    // Application entry point on the client side
    class ClientApplication {
    public:
        ClientApplication();
        ~ClientApplication();

        void run(const std::string& serverHost, int serverPort);
        void shutdown();

    private:
        ClientMainWindow* mainWindow;
        ClientController* controller;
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
    public:
        int id;
        std::string timestamp;
        std::string label;
        ServerPolarCoordinate polar;
        ServerCartesianCoordinate cartesian;

        ServerCoordinateGroup();
        ~ServerCoordinateGroup();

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
    public:
        enum StatusCode {
            SUCCESS,
            ERROR_INVALID_INPUT,
            ERROR_NOT_FOUND,
            ERROR_DATABASE,
            ERROR_DUPLICATE_LABEL
        };

        ServerResponse();
        ~ServerResponse();

        StatusCode getStatus() const;
        void setStatus(StatusCode status);
        std::string getMessage() const;
        void setMessage(const std::string& message);
        std::vector<ServerCoordinateGroup> getData() const;
        void setData(const std::vector<ServerCoordinateGroup>& data);

    private:
        StatusCode status;
        std::string message;
        std::vector<ServerCoordinateGroup> data;
    };

    // Represents a request received by the server from a client
    class ServerRequest {
    public:
        enum RequestType {
            CREATE,
            MODIFY,
            DELETE,
            VIEW_ALL,
            VIEW_BY_LABEL
        };

        ServerRequest();
        ~ServerRequest();

        RequestType getType() const;
        void setType(RequestType type);
        int getGroupId() const;
        void setGroupId(int id);
        std::string getLabel() const;
        void setLabel(const std::string& label);
        std::string getCoordinateType() const;
        void setCoordinateType(const std::string& type);
        double getValue1() const;
        void setValue1(double val);
        double getValue2() const;
        void setValue2(double val);

    private:
        RequestType type;
        int groupId;
        std::string label;
        std::string coordinateType;
        double value1;
        double value2;
    };

    // Manages the MySQL database connection
    class ServerDatabaseConnection {
    public:
        ServerDatabaseConnection();
        ~ServerDatabaseConnection();

        bool connect(const std::string& host, int port,
                     const std::string& database,
                     const std::string& username,
                     const std::string& password);
        void disconnect();
        bool isConnected() const;
        void* getConnection() const;

    private:
        std::string dbHost;
        int dbPort;
        std::string dbName;
        std::string dbUser;
        std::string dbPassword;
        bool connected;
        void* connectionHandle;
    };

    // Data Access Object for CoordinateGroup - handles all DB operations
    class ServerCoordinateGroupDAO {
    public:
        ServerCoordinateGroupDAO();
        ~ServerCoordinateGroupDAO();

        void setDatabaseConnection(ServerDatabaseConnection* dbConnection);

        bool insert(const ServerCoordinateGroup& group);
        bool update(const ServerCoordinateGroup& group);
        bool deleteById(int id);
        std::vector<ServerCoordinateGroup> findAll();
        std::vector<ServerCoordinateGroup> findByLabel(const std::string& label);
        ServerCoordinateGroup findById(int id);
        bool existsById(int id);
        bool existsByLabel(const std::string& label);

    private:
        ServerDatabaseConnection* dbConnection;
    };

    // Validates data on the server side before processing
    class ServerDataValidator {
    public:
        static bool validateCoordinateValues(double val1, double val2, const std::string& type);
        static bool validateLabel(const std::string& label);
        static bool validateGroupId(int id);
    };

    // Business logic service for coordinate group operations
    class ServerCoordinateGroupService {
    public:
        ServerCoordinateGroupService();
        ~ServerCoordinateGroupService();

        void setDAO(ServerCoordinateGroupDAO* dao);

        ServerResponse createCoordinateGroup(const std::string& coordinateType,
                                             double value1, double value2,
                                             const std::string& label);

        ServerResponse modifyCoordinateGroup(int groupId,
                                             const std::string& coordinateType,
                                             double value1, double value2,
                                             const std::string& newLabel);

        ServerResponse deleteCoordinateGroup(int groupId);
        ServerResponse getAllCoordinateGroups();
        ServerResponse getCoordinateGroupsByLabel(const std::string& label);

    private:
        ServerCoordinateGroupDAO* dao;
    };

    // Handles incoming client requests and dispatches to the service layer
    class ServerRequestHandler {
    public:
        ServerRequestHandler();
        ~ServerRequestHandler();

        void setService(ServerCoordinateGroupService* service);
        ServerResponse handleRequest(const ServerRequest& request);

    private:
        ServerCoordinateGroupService* service;

        ServerResponse handleCreate(const ServerRequest& request);
        ServerResponse handleModify(const ServerRequest& request);
        ServerResponse handleDelete(const ServerRequest& request);
        ServerResponse handleViewAll(const ServerRequest& request);
        ServerResponse handleViewByLabel(const ServerRequest& request);
    };

    // Manages TCP/IP network connections and listens for client connections
    class ServerNetworkListener {
    public:
        ServerNetworkListener();
        ~ServerNetworkListener();

        bool startListening(int port);
        void stopListening();
        bool isListening() const;

        void setRequestHandler(ServerRequestHandler* handler);

    private:
        int listenPort;
        bool listening;
        ServerRequestHandler* requestHandler;

        void acceptConnections();
        void handleClientConnection(int clientSocket);
    };

    // Main server application that initializes and runs all server components
    class ServerApplication {
    public:
        ServerApplication();
        ~ServerApplication();

        bool initialize(const std::string& dbHost, int dbPort,
                        const std::string& dbName,
                        const std::string& dbUser,
                        const std::string& dbPassword,
                        int serverPort);

        void run();
        void shutdown();

    private:
        ServerDatabaseConnection* dbConnection;
        ServerCoordinateGroupDAO* dao;
        ServerCoordinateGroupService* service;
        ServerRequestHandler* requestHandler;
        ServerNetworkListener* networkListener;
    };

} // namespace Server

#endif // DCC_APPLICATION_H