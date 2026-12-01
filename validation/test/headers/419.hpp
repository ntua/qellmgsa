#ifndef DCC_CLASS_DIAGRAM_HPP
#define DCC_CLASS_DIAGRAM_HPP

#include <string>
#include <vector>
#include <ctime>   // For std::time_t
#include <memory>  // For std::unique_ptr

// --- Namespace Client ---
namespace Client {

    // Forward declarations for classes within the Client namespace
    class ClientRequest;
    class ClientResponse;
    class ClientCoordinateGroupData;

    // Data structures
    class ClientCartesianCoordinates {
    public:
        double x;
        double y;

        ClientCartesianCoordinates();
        ClientCartesianCoordinates(double x_val, double y_val);
        std::string toString() const;
    };

    class ClientPolarCoordinates {
    public:
        double r;
        double theta; // in radians

        ClientPolarCoordinates();
        ClientPolarCoordinates(double r_val, double theta_val);
        std::string toString() const;
    };

    class ClientCoordinateGroupData {
    public:
        int id;
        std::string label;
        std::time_t timestamp;
        ClientCartesianCoordinates cartesian;
        ClientPolarCoordinates polar;

        ClientCoordinateGroupData();
        ClientCoordinateGroupData(int id_val, const std::string& label_val, std::time_t timestamp_val,
                                 const ClientCartesianCoordinates& cartesian_val,
                                 const ClientPolarCoordinates& polar_val);
        bool isValid() const; // Client-side input validation
        std::string toString() const; // For display
    };

    // Network communication
    class ClientNetworkManager {
    public:
        ClientNetworkManager(const std::string& serverAddress, int serverPort);
        bool connectToServer();
        void disconnectFromServer();
        std::string sendRequest(const ClientRequest& request); // Sends serialized request
        std::string receiveRawResponse(); // Receives raw serialized response

    private:
        std::string serverAddress_;
        int serverPort_;
        // Socket related members (e.g., int socketFd_)
    };

    // Request/Response classes
    class ClientRequest {
    public:
        enum RequestType {
            CREATE,
            MODIFY,
            DELETE,
            VIEW_ALL,
            VIEW_BY_LABEL,
            UNKNOWN
        };

        ClientRequest(RequestType type);
        virtual ~ClientRequest() = default;
        virtual std::string serialize() const = 0; // Pure virtual for serialization
        RequestType getType() const;

    protected:
        RequestType type_;
    };

    class ClientCreateRequest : public ClientRequest {
    public:
        ClientCreateRequest(const std::string& label, const std::string& sourceType, double val1, double val2);
        std::string serialize() const override;

    private:
        std::string label_;
        std::string sourceType_; // "Cartesian" or "Polar"
        double val1_;
        double val2_;
    };

    class ClientModifyRequest : public ClientRequest {
    public:
        ClientModifyRequest(int id, const std::string& label, const std::string& sourceType, double val1, double val2);
        std::string serialize() const override;

    private:
        int id_;
        std::string label_;
        std::string sourceType_;
        double val1_;
        double val2_;
    };

    class ClientDeleteRequest : public ClientRequest {
    public:
        ClientDeleteRequest(int id);
        std::string serialize() const override;

    private:
        int id_;
    };

    class ClientViewAllRequest : public ClientRequest {
    public:
        ClientViewAllRequest();
        std::string serialize() const override;
    };

    class ClientViewLabelRequest : public ClientRequest {
    public:
        ClientViewLabelRequest(const std::string& label);
        std::string serialize() const override;

    private:
        std::string label_;
    };

    class ClientResponse {
    public:
        enum ResponseType {
            OPERATION_RESULT,
            COORDINATE_GROUP_LIST,
            ERROR,
            UNKNOWN_RESPONSE
        };

        ClientResponse(ResponseType type, bool success, const std::string& message);
        virtual ~ClientResponse() = default;
        virtual void deserialize(const std::string& rawData) = 0; // Pure virtual for deserialization
        bool isSuccess() const;
        std::string getMessage() const;
        ResponseType getType() const;

    protected:
        ResponseType type_;
        bool success_;
        std::string message_;
    };

    class ClientOperationResponse : public ClientResponse {
    public:
        ClientOperationResponse(); // Default constructor for deserialization
        ClientOperationResponse(bool success, const std::string& message, int affectedId);
        void deserialize(const std::string& rawData) override;
        int getAffectedId() const;

    private:
        int affectedId_;
    };

    class ClientCoordinateGroupListResponse : public ClientResponse {
    public:
        ClientCoordinateGroupListResponse(); // Default constructor for deserialization
        ClientCoordinateGroupListResponse(bool success, const std::string& message, const std::vector<ClientCoordinateGroupData>& groups);
        void deserialize(const std::string& rawData) override;
        const std::vector<ClientCoordinateGroupData>& getCoordinateGroups() const;

    private:
        std::vector<ClientCoordinateGroupData> groups_;
    };

    // Client application logic
    class ClientController {
    public:
        ClientController(ClientNetworkManager* networkManager);
        ~ClientController();

        void createCoordinateGroup(const std::string& label, const std::string& sourceType, double val1, double val2);
        void modifyCoordinateGroup(int id, const std::string& label, const std::string& sourceType, double val1, double val2);
        void deleteCoordinateGroup(int id);
        void viewAllCoordinateGroups();
        void viewCoordinateGroupsByLabel(const std::string& label);

        // Methods to simulate GUI interaction/display
        void displayMessage(const std::string& message) const;
        void displayCoordinateGroups(const std::vector<ClientCoordinateGroupData>& groups) const;

    private:
        ClientNetworkManager* networkManager_; // Association
        std::unique_ptr<ClientResponse> sendAndReceive(const ClientRequest& request);
    };

    class ClientApp {
    public:
        ClientApp();
        void run();

    private:
        ClientNetworkManager networkManager_; // Composition
        ClientController controller_; // Composition
    };

} // namespace Client

// --- Namespace Server ---
namespace Server {

    // Forward declarations for classes within the Server namespace
    class ServerRequest;
    class ServerResponse;
    class ServerCoordinateGroupData;

    // Data structures
    class ServerCartesianCoordinates {
    public:
        double x;
        double y;

        ServerCartesianCoordinates();
        ServerCartesianCoordinates(double x_val, double y_val);
        std::string toString() const;
    };

    class ServerPolarCoordinates {
    public:
        double r;
        double theta; // in radians

        ServerPolarCoordinates();
        ServerPolarCoordinates(double r_val, double theta_val);
        std::string toString() const;
    };

    class ServerCoordinateGroupData {
    public:
        int id;
        std::string label;
        std::time_t timestamp;
        ServerCartesianCoordinates cartesian;
        ServerPolarCoordinates polar;

        ServerCoordinateGroupData();
        ServerCoordinateGroupData(int id_val, const std::string& label_val, std::time_t timestamp_val,
                                 const ServerCartesianCoordinates& cartesian_val,
                                 const ServerPolarCoordinates& polar_val);
    };

    // Network communication
    class ServerNetworkManager {
    public:
        ServerNetworkManager(int listenPort);
        bool startListening();
        int acceptClientConnection(); // Returns client socket descriptor
        void closeClientConnection(int clientSocket);

    private:
        int listenPort_;
        // Socket related members (e.g., int listenSocketFd_)
    };

    class ServerClientSession {
    public:
        ServerClientSession(int clientSocket);
        std::string receiveRawData(); // Receives raw serialized request
        void sendRawData(const std::string& rawData); // Sends raw serialized response

    private:
        int clientSocket_;
    };

    // Request/Response classes (server-side interpretation)
    class ServerRequest {
    public:
        enum RequestType {
            CREATE,
            MODIFY,
            DELETE,
            VIEW_ALL,
            VIEW_BY_LABEL,
            UNKNOWN
        };

        ServerRequest(RequestType type);
        virtual ~ServerRequest() = default;
        virtual void deserialize(const std::string& rawData) = 0; // Pure virtual for deserialization
        RequestType getType() const;

    protected:
        RequestType type_;
    };

    class ServerCreateRequest : public ServerRequest {
    public:
        ServerCreateRequest(); // Default constructor for deserialization
        void deserialize(const std::string& rawData) override;
        const std::string& getLabel() const;
        const std::string& getSourceType() const;
        double getVal1() const;
        double getVal2() const;

    private:
        std::string label_;
        std::string sourceType_;
        double val1_;
        double val2_;
    };

    class ServerModifyRequest : public ServerRequest {
    public:
        ServerModifyRequest();
        void deserialize(const std::string& rawData) override;
        int getId() const;
        const std::string& getLabel() const;
        const std::string& getSourceType() const;
        double getVal1() const;
        double getVal2() const;

    private:
        int id_;
        std::string label_;
        std::string sourceType_;
        double val1_;
        double val2_;
    };

    class ServerDeleteRequest : public ServerRequest {
    public:
        ServerDeleteRequest();
        void deserialize(const std::string& rawData) override;
        int getId() const;

    private:
        int id_;
    };

    class ServerViewAllRequest : public ServerRequest {
    public:
        ServerViewAllRequest();
        void deserialize(const std::string& rawData) override;
    };

    class ServerViewLabelRequest : public ServerRequest {
    public:
        ServerViewLabelRequest();
        void deserialize(const std::string& rawData) override;
        const std::string& getLabel() const;

    private:
        std::string label_;
    };

    class ServerResponse {
    public:
        enum ResponseType {
            OPERATION_RESULT,
            COORDINATE_GROUP_LIST,
            ERROR,
            UNKNOWN_RESPONSE
        };

        ServerResponse(ResponseType type, bool success, const std::string& message);
        virtual ~ServerResponse() = default;
        virtual std::string serialize() const = 0; // Pure virtual for serialization
        bool isSuccess() const;
        const std::string& getMessage() const;
        ResponseType getType() const;

    protected:
        ResponseType type_;
        bool success_;
        std::string message_;
    };

    class ServerOperationResponse : public ServerResponse {
    public:
        ServerOperationResponse(bool success, const std::string& message, int affectedId);
        std::string serialize() const override;

    private:
        int affectedId_;
    };

    class ServerCoordinateGroupListResponse : public ServerResponse {
    public:
        ServerCoordinateGroupListResponse(bool success, const std::string& message, const std::vector<ServerCoordinateGroupData>& groups);
        std::string serialize() const override;

    private:
        std::vector<ServerCoordinateGroupData> groups_;
    };

    // Core logic components
    class ServerCoordinateConverter {
    public:
        static ServerPolarCoordinates toPolar(const ServerCartesianCoordinates& cartesian);
        static ServerCartesianCoordinates toCartesian(const ServerPolarCoordinates& polar);
    };

    class ServerDatabaseManager {
    public:
        ServerDatabaseManager(const std::string& dbHost, const std::string& dbUser,
                              const std::string& dbPass, const std::string& dbName);
        bool connect();
        void disconnect();
        int insertCoordinateGroup(ServerCoordinateGroupData& group); // Returns ID
        bool updateCoordinateGroup(const ServerCoordinateGroupData& group);
        bool deleteCoordinateGroup(int id);
        std::vector<ServerCoordinateGroupData> getAllCoordinateGroups();
        std::vector<ServerCoordinateGroupData> getCoordinateGroupsByLabel(const std::string& label);

    private:
        std::string dbHost_;
        std::string dbUser_;
        std::string dbPass_;
        std::string dbName_;
        // Database connection handle (e.g., MYSQL* connection_)
    };

    class ServerBusinessLogic {
    public:
        ServerBusinessLogic(ServerDatabaseManager* dbManager);
        ~ServerBusinessLogic();

        std::unique_ptr<ServerCoordinateGroupData> processCreate(const std::string& label, const std::string& sourceType, double val1, double val2);
        bool processModify(int id, const std::string& label, const std::string& sourceType, double val1, double val2);
        bool processDelete(int id);
        std::vector<ServerCoordinateGroupData> processViewAll();
        std::vector<ServerCoordinateGroupData> processViewByLabel(const std::string& label);

    private:
        ServerDatabaseManager* dbManager_; // Association
        // ServerCoordinateConverter is used via static methods, no direct association needed
    };

    class ServerRequestHandler {
    public:
        ServerRequestHandler(ServerBusinessLogic* businessLogic);
        ~ServerRequestHandler();

        std::unique_ptr<ServerResponse> handleRequest(const ServerRequest& request);

    private:
        ServerBusinessLogic* businessLogic_; // Association
    };

    class ServerApp {
    public:
        ServerApp(int listenPort, const std::string& dbHost, const std::string& dbUser,
                  const std::string& dbPass, const std::string& dbName);
        void run();

    private:
        ServerNetworkManager networkManager_; // Composition
        ServerDatabaseManager dbManager_; // Composition
        // ServerCoordinateConverter is static, no composition needed
        ServerBusinessLogic businessLogic_; // Composition
        ServerRequestHandler requestHandler_; // Composition
    };

} // namespace Server

#endif // DCC_CLASS_DIAGRAM_HPP