#include <string>
#include <vector>
// No other includes needed for declarations only.
// <memory> for smart pointers if chosen, but raw pointers are fine for diagram.
// <chrono> for timestamp if chosen, but string is simpler for diagram.

// Forward declarations for cross-namespace dependencies.
// These are necessary when a class in one namespace refers to a class in another namespace.
namespace Server {
    class ServerCartesianCoordinate;
    class ServerPolarCoordinate;
    class ServerCoordinateGroup;
    class ServerRequest;  // Base request class
    class ServerResponse; // Base response class
    // Enums are not classes, so they don't require forward declarations.
} // namespace Server

namespace Client {
    class ClientCartesianCoordinate;
    class ClientPolarCoordinate;
    class ClientCoordinateGroup;
    class ClientRequest;  // Base request class
    class ClientResponse; // Base response class
    class ClientCommunicationManager;
} // namespace Client

// Enums defining the communication protocol and data types.
// Placed in the Server namespace as the server is the authoritative source
// for defining the application's protocol. Client classes will refer to these
// using the `Server::` prefix.
namespace Server {
    enum class CoordinateType {
        CARTESIAN,
        POLAR
    };

    enum class RequestType {
        CREATE_GROUP,
        MODIFY_GROUP,
        DELETE_GROUP,
        VIEW_ALL_GROUPS,
        VIEW_GROUP_BY_LABEL
    };

    enum class ResponseType {
        OPERATION_SUCCESS,
        OPERATION_ERROR,
        COORDINATE_GROUP_LIST
    };
} // namespace Server

namespace Client {

    // --- Data Structures for Client-side representation ---
    class ClientCartesianCoordinate {
    public:
        double x;
        double y;

        ClientCartesianCoordinate(double x_val, double y_val);
    };

    class ClientPolarCoordinate {
    public:
        double r;
        double theta; // Angle in radians

        ClientPolarCoordinate(double r_val, double theta_val);
    };

    class ClientCoordinateGroup {
    public:
        int id;
        std::string label;
        std::string timestamp; // Timestamp as string for simplicity
        ClientCartesianCoordinate cartesian;
        ClientPolarCoordinate polar;

        ClientCoordinateGroup(int id_val, const std::string& label_val, const std::string& timestamp_val,
                              const ClientCartesianCoordinate& cartesian_val, const ClientPolarCoordinate& polar_val);
    };

    // --- Request Objects sent from Client to Server ---
    class ClientRequest {
    public:
        Server::RequestType type; // Uses Server's enum for protocol definition
        ClientRequest(Server::RequestType req_type);
        virtual ~ClientRequest() = default; // Virtual destructor for base class
    };

    class ClientCreateGroupRequest : public ClientRequest {
    public:
        std::string label;
        Server::CoordinateType sourceType;
        ClientCartesianCoordinate* cartesianData; // Pointer, null if sourceType is Polar
        ClientPolarCoordinate* polarData;         // Pointer, null if sourceType is Cartesian

        ClientCreateGroupRequest(const std::string& label_val, Server::CoordinateType src_type,
                                 ClientCartesianCoordinate* cart_data, ClientPolarCoordinate* polar_data);
        ~ClientCreateGroupRequest(); // Manages dynamically allocated coordinate data
    };

    class ClientModifyGroupRequest : public ClientRequest {
    public:
        int groupId;
        std::string newLabel;
        Server::CoordinateType newSourceType;
        ClientCartesianCoordinate* newCartesianData; // Pointer, null if newSourceType is Polar
        ClientPolarCoordinate* newPolarData;         // Pointer, null if newSourceType is Cartesian

        ClientModifyGroupRequest(int group_id, const std::string& new_label, Server::CoordinateType new_src_type,
                                 ClientCartesianCoordinate* new_cart_data, ClientPolarCoordinate* new_polar_data);
        ~ClientModifyGroupRequest(); // Manages dynamically allocated coordinate data
    };

    class ClientDeleteGroupRequest : public ClientRequest {
    public:
        int groupId;
        ClientDeleteGroupRequest(int group_id);
    };

    class ClientViewGroupRequest : public ClientRequest {
    public:
        std::string labelFilter; // Used for VIEW_GROUP_BY_LABEL. Empty for VIEW_ALL_GROUPS.
        bool viewAll;            // True for VIEW_ALL_GROUPS, false for VIEW_GROUP_BY_LABEL.

        ClientViewGroupRequest(const std::string& label_filter, bool view_all);
    };

    // --- Response Objects received by Client from Server ---
    class ClientResponse {
    public:
        Server::ResponseType type; // Uses Server's enum for protocol definition
        bool success;
        std::string message;

        ClientResponse(Server::ResponseType resp_type, bool success_val, const std::string& msg);
        virtual ~ClientResponse() = default; // Virtual destructor for base class
    };

    class ClientOperationResponse : public ClientResponse {
    public:
        ClientOperationResponse(bool success_val, const std::string& msg);
    };

    class ClientGroupListResponse : public ClientResponse {
    public:
        std::vector<ClientCoordinateGroup> groups;

        ClientGroupListResponse(bool success_val, const std::string& msg,
                                const std::vector<ClientCoordinateGroup>& group_list);
    };

    // --- Core Client Logic Classes ---
    class ClientCommunicationManager {
    public:
        ClientCommunicationManager(const std::string& server_address, int port);
        // Sends a request and returns a dynamically allocated ClientResponse.
        // Caller is responsible for deleting the returned ClientResponse pointer.
        ClientResponse* sendRequest(const ClientRequest& request);
    private:
        std::string serverAddress;
        int serverPort;
        // Internal network connection details (e.g., socket) would be here
    };

    class ClientApplicationController {
    public:
        ClientApplicationController(ClientCommunicationManager* comm_manager); // Aggregation

        ClientOperationResponse createCoordinateGroup(const std::string& label, Server::CoordinateType sourceType,
                                                      ClientCartesianCoordinate* cartesianData, ClientPolarCoordinate* polarData);
        ClientOperationResponse modifyCoordinateGroup(int groupId, const std::string& newLabel, Server::CoordinateType newSourceType,
                                                      ClientCartesianCoordinate* newCartesianData, ClientPolarCoordinate* newPolarData);
        ClientOperationResponse deleteCoordinateGroup(int groupId);
        ClientGroupListResponse viewAllCoordinateGroups();
        ClientGroupListResponse viewCoordinateGroupbyLabel(const std::string& label);

    private:
        ClientCommunicationManager* communicationManager; // Manages communication with the server
    };

} // namespace Client

namespace Server {

    // --- Data Structures for Server-side representation ---
    class ServerCartesianCoordinate {
    public:
        double x;
        double y;

        ServerCartesianCoordinate(double x_val, double y_val);
    };

    class ServerPolarCoordinate {
    public:
        double r;
        double theta; // Angle in radians

        ServerPolarCoordinate(double r_val, double theta_val);
    };

    class ServerCoordinateGroup {
    public:
        int id;
        std::string label;
        std::string timestamp; // Timestamp as string for simplicity
        ServerCartesianCoordinate cartesian;
        ServerPolarCoordinate polar;

        ServerCoordinateGroup(int id_val, const std::string& label_val, const std::string& timestamp_val,
                              const ServerCartesianCoordinate& cartesian_val, const ServerPolarCoordinate& polar_val);
        // Setter methods for modification
        void setLabel(const std::string& new_label);
        void setCartesian(const ServerCartesianCoordinate& new_cartesian);
        void setPolar(const ServerPolarCoordinate& new_polar);
    };

    // --- Request Objects received by Server from Client ---
    class ServerRequest {
    public:
        RequestType type;
        ServerRequest(RequestType req_type);
        virtual ~ServerRequest() = default; // Virtual destructor for base class
    };

    class ServerCreateGroupRequest : public ServerRequest {
    public:
        std::string label;
        CoordinateType sourceType;
        ServerCartesianCoordinate* cartesianData; // Pointer, null if sourceType is Polar
        ServerPolarCoordinate* polarData;         // Pointer, null if sourceType is Cartesian

        ServerCreateGroupRequest(const std::string& label_val, CoordinateType src_type,
                                 ServerCartesianCoordinate* cart_data, ServerPolarCoordinate* polar_data);
        ~ServerCreateGroupRequest(); // Manages dynamically allocated coordinate data
    };

    class ServerModifyGroupRequest : public ServerRequest {
    public:
        int groupId;
        std::string newLabel;
        CoordinateType newSourceType;
        ServerCartesianCoordinate* newCartesianData; // Pointer, null if newSourceType is Polar
        ServerPolarCoordinate* newPolarData;         // Pointer, null if newSourceType is Cartesian

        ServerModifyGroupRequest(int group_id, const std::string& new_label, CoordinateType new_src_type,
                                 ServerCartesianCoordinate* new_cart_data, ServerPolarCoordinate* new_polar_data);
        ~ServerModifyGroupRequest(); // Manages dynamically allocated coordinate data
    };

    class ServerDeleteGroupRequest : public ServerRequest {
    public:
        int groupId;
        ServerDeleteGroupRequest(int group_id);
    };

    class ServerViewGroupRequest : public ServerRequest {
    public:
        std::string labelFilter; // Used for VIEW_GROUP_BY_LABEL. Empty for VIEW_ALL_GROUPS.
        bool viewAll;            // True for VIEW_ALL_GROUPS, false for VIEW_GROUP_BY_LABEL.

        ServerViewGroupRequest(const std::string& label_filter, bool view_all);
    };

    // --- Response Objects sent from Server to Client ---
    class ServerResponse {
    public:
        ResponseType type;
        bool success;
        std::string message;

        ServerResponse(ResponseType resp_type, bool success_val, const std::string& msg);
        virtual ~ServerResponse() = default; // Virtual destructor for base class
    };

    class ServerOperationResponse : public ServerResponse {
    public:
        ServerOperationResponse(bool success_val, const std::string& msg);
    };

    class ServerGroupListResponse : public ServerResponse {
    public:
        std::vector<ServerCoordinateGroup> groups;

        ServerGroupListResponse(bool success_val, const std::string& msg,
                                const std::vector<ServerCoordinateGroup>& group_list);
    };

    // --- Core Server Logic Classes ---
    class ServerCoordinateConverter {
    public:
        ServerCartesianCoordinate toCartesian(const ServerPolarCoordinate& polar);
        ServerPolarCoordinate toPolar(const ServerCartesianCoordinate& cartesian);
    };

    class ServerDatabaseManager {
    public:
        ServerDatabaseManager(const std::string& connection_string);
        bool connect();
        void disconnect();
        int insertGroup(const ServerCoordinateGroup& group); // Returns new ID
        bool updateGroup(const ServerCoordinateGroup& group);
        bool deleteGroup(int id);
        std::vector<ServerCoordinateGroup> getAllGroups();
        std::vector<ServerCoordinateGroup> getGroupsByLabel(const std::string& label);
    private:
        std::string dbConnectionString;
        // Internal database connection handle (e.g., MySQL C++ Connector object)
    };

    class ServerRequestHandler {
    public:
        ServerRequestHandler(ServerDatabaseManager* db_manager, ServerCoordinateConverter* converter); // Aggregation
        // Handles an incoming request and returns a dynamically allocated ServerResponse.
        // Caller is responsible for deleting the returned ServerResponse pointer.
        ServerResponse* handleRequest(const ServerRequest& request);
    private:
        ServerDatabaseManager* databaseManager;     // Interacts with the database
        ServerCoordinateConverter* coordinateConverter; // Performs coordinate conversions
    };

    class ServerNetworkListener {
    public:
        ServerNetworkListener(int port, ServerRequestHandler* handler); // Aggregation
        void startListening();
        void stopListening();
    private:
        int listenPort;
        ServerRequestHandler* requestHandler; // Processes requests received from the network
        // Internal network socket details and thread management would be here
    };

    class ServerApplication {
    public:
        ServerApplication(int port, const std::string& db_connection_string);
        void run();
    private:
        ServerDatabaseManager databaseManager;       // Composition
        ServerCoordinateConverter coordinateConverter; // Composition
        ServerRequestHandler requestHandler;         // Composition (uses dbManager and converter)
        ServerNetworkListener networkListener;       // Composition (uses requestHandler)
    };

} // namespace Server