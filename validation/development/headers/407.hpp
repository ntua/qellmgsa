#pragma once

#include <string>
#include <vector>
#include <memory> // For std::unique_ptr

// No explicit cross-namespace forward declarations are needed as client and server
// communicate via serialized strings, not direct object references across namespaces.

namespace Client {

// Forward declarations for classes within the Client namespace
class ClientCartesianCoordinate;
class ClientPolarCoordinate;
class ClientCoordinateGroup;
class ClientNetworkCommunicator;
class ClientRequestFormatter;
class ClientResponseProcessor;
class ClientAppController;
class ClientApp;

/**
 * @brief Represents Cartesian coordinates (x, y) on the client side.
 */
class ClientCartesianCoordinate {
public:
    ClientCartesianCoordinate(double x, double y);

    double getX() const;
    double getY() const;

    void setX(double x);
    void setY(double y);

private:
    double m_x;
    double m_y;
};

/**
 * @brief Represents Polar coordinates (r, theta) on the client side.
 */
class ClientPolarCoordinate {
public:
    ClientPolarCoordinate(double r, double theta);

    double getR() const;
    double getTheta() const;

    void setR(double r);
    void setTheta(double theta);

private:
    double m_r;
    double m_theta;
};

/**
 * @brief Represents a complete coordinate group on the client side,
 *        including both Cartesian and Polar forms, a label, ID, and timestamp.
 */
class ClientCoordinateGroup {
public:
    // Constructor for groups retrieved from the server (with ID and timestamp)
    ClientCoordinateGroup(int id, const std::string& label, const std::string& timestamp,
                          const ClientCartesianCoordinate& cartesian,
                          const ClientPolarCoordinate& polar);

    // Constructor for new groups created by the client (ID and timestamp assigned by server)
    ClientCoordinateGroup(const std::string& label,
                          const ClientCartesianCoordinate& cartesian,
                          const ClientPolarCoordinate& polar);

    int getId() const;
    const std::string& getLabel() const;
    const std::string& getTimestamp() const;
    const ClientCartesianCoordinate& getCartesian() const;
    const ClientPolarCoordinate& getPolar() const;

    void setId(int id);
    void setLabel(const std::string& label);
    void setTimestamp(const std::string& timestamp);
    void setCartesian(const ClientCartesianCoordinate& cartesian);
    void setPolar(const ClientPolarCoordinate& polar);

private:
    int m_id;
    std::string m_label;
    std::string m_timestamp;
    ClientCartesianCoordinate m_cartesian;
    ClientPolarCoordinate m_polar;
};

/**
 * @brief Manages network communication for the client, handling connection,
 *        sending requests, and receiving responses.
 */
class ClientNetworkCommunicator {
public:
    ClientNetworkCommunicator();
    ~ClientNetworkCommunicator();

    bool connectToServer(const std::string& host, int port);
    void disconnectFromServer();
    std::string sendAndReceive(const std::string& requestData);

private:
    // Placeholder for internal network socket/connection details
    int m_socketFd;
    bool m_isConnected;
};

/**
 * @brief Formats client-side data into serialized request strings suitable for the server.
 */
class ClientRequestFormatter {
public:
    static std::string formatCreateGroupRequest(const std::string& label,
                                                const ClientCartesianCoordinate* cartesian,
                                                const ClientPolarCoordinate* polar);
    static std::string formatModifyGroupRequest(int id, const std::string& newLabel,
                                                const ClientCartesianCoordinate* newCartesian,
                                                const ClientPolarCoordinate* newPolar);
    static std::string formatDeleteGroupRequest(int id);
    static std::string formatViewAllGroupsRequest();
    static std::string formatViewGroupsByLabelRequest(const std::string& label);
};

/**
 * @brief Processes serialized response strings received from the server into client-side data structures.
 */
class ClientResponseProcessor {
public:
    static bool parseSuccessResponse(const std::string& response);
    static std::string parseErrorMessage(const std::string& response);
    static std::vector<ClientCoordinateGroup> parseCoordinateGroupList(const std::string& response);
    static ClientCoordinateGroup parseSingleCoordinateGroup(const std::string& response);
};

/**
 * @brief Handles the application logic on the client side, orchestrating network communication
 *        and data processing based on user actions (from the conceptual GUI).
 */
class ClientAppController {
public:
    ClientAppController(const std::string& serverHost, int serverPort);

    bool createCoordinateGroup(const std::string& label,
                               const ClientCartesianCoordinate* cartesian,
                               const ClientPolarCoordinate* polar);
    bool modifyCoordinateGroup(int id, const std::string& newLabel,
                               const ClientCartesianCoordinate* newCartesian,
                               const ClientPolarCoordinate* newPolar);
    bool deleteCoordinateGroup(int id);
    std::vector<ClientCoordinateGroup> viewAllCoordinateGroups();
    std::vector<ClientCoordinateGroup> viewCoordinateGroupsByLabel(const std::string& label);

private:
    ClientNetworkCommunicator m_networkCommunicator;
};

/**
 * @brief The main client application class, responsible for initialization and running the client.
 */
class ClientApp {
public:
    ClientApp(const std::string& serverHost, int serverPort);
    void start();

private:
    ClientAppController m_controller;
};

} // namespace Client

namespace Server {

// Forward declarations for classes within the Server namespace
class ServerCartesianCoordinate;
class ServerPolarCoordinate;
class ServerCoordinateGroup;
class ServerCoordinateTransformer;
class ServerDatabaseGateway;
class ServerRequestProcessor;
class ServerNetworkListener;
class ServerApp;

/**
 * @brief Represents Cartesian coordinates (x, y) on the server side.
 */
class ServerCartesianCoordinate {
public:
    ServerCartesianCoordinate(double x, double y);

    double getX() const;
    double getY() const;

    void setX(double x);
    void setY(double y);

private:
    double m_x;
    double m_y;
};

/**
 * @brief Represents Polar coordinates (r, theta) on the server side.
 */
class ServerPolarCoordinate {
public:
    ServerPolarCoordinate(double r, double theta);

    double getR() const;
    double getTheta() const;

    void setR(double r);
    void setTheta(double theta);

private:
    double m_r;
    double m_theta;
};

/**
 * @brief Represents a complete coordinate group on the server side,
 *        including both Cartesian and Polar forms, a label, ID, and timestamp.
 */
class ServerCoordinateGroup {
public:
    // Constructor for groups retrieved from the database (with ID and timestamp)
    ServerCoordinateGroup(int id, const std::string& label, const std::string& timestamp,
                          const ServerCartesianCoordinate& cartesian,
                          const ServerPolarCoordinate& polar);

    // Constructor for new groups created from client requests (ID and timestamp assigned by DB)
    ServerCoordinateGroup(const std::string& label,
                          const ServerCartesianCoordinate& cartesian,
                          const ServerPolarCoordinate& polar);

    int getId() const;
    const std::string& getLabel() const;
    const std::string& getTimestamp() const;
    const ServerCartesianCoordinate& getCartesian() const;
    const ServerPolarCoordinate& getPolar() const;

    void setId(int id);
    void setLabel(const std::string& label);
    void setTimestamp(const std::string& timestamp);
    void setCartesian(const ServerCartesianCoordinate& cartesian);
    void setPolar(const ServerPolarCoordinate& polar);

private:
    int m_id;
    std::string m_label;
    std::string m_timestamp;
    ServerCartesianCoordinate m_cartesian;
    ServerPolarCoordinate m_polar;
};

/**
 * @brief Provides static methods for converting between Cartesian and Polar coordinate systems.
 */
class ServerCoordinateTransformer {
public:
    static ServerPolarCoordinate convertCartesianToPolar(const ServerCartesianCoordinate& cartesian);
    static ServerCartesianCoordinate convertPolarToCartesian(const ServerPolarCoordinate& polar);
};

/**
 * @brief Manages all interactions with the MySQL database for CoordinateGroup entities.
 */
class ServerDatabaseGateway {
public:
    ServerDatabaseGateway();
    ~ServerDatabaseGateway();

    bool connect(const std::string& host, const std::string& user,
                 const std::string& password, const std::string& dbName);
    void disconnect();

    // Inserts a new group and returns its auto-generated ID
    int insertCoordinateGroup(const ServerCoordinateGroup& group);
    bool updateCoordinateGroup(const ServerCoordinateGroup& group);
    bool deleteCoordinateGroup(int id);
    std::vector<ServerCoordinateGroup> getAllCoordinateGroups();
    std::vector<ServerCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
    std::unique_ptr<ServerCoordinateGroup> getCoordinateGroupById(int id); // Returns nullptr if not found

private:
    // Placeholder for database connection handle (e.g., MYSQL* for MySQL C API)
    void* m_dbConnection;
    bool m_isConnected;
};

/**
 * @brief Processes incoming serialized requests from clients, applies business logic,
 *        and generates serialized responses.
 */
class ServerRequestProcessor {
public:
    ServerRequestProcessor();

    std::string processRequest(const std::string& requestData);

private:
    ServerDatabaseGateway m_dbGateway;
};

/**
 * @brief Manages network listening for incoming client connections and handles data exchange.
 */
class ServerNetworkListener {
public:
    ServerNetworkListener(int port);
    ~ServerNetworkListener();

    void startListening();
    void stopListening();

private:
    void handleClientConnection(int clientSocket);

    int m_port;
    int m_serverSocketFd;
    bool m_isListening;
    ServerRequestProcessor m_requestProcessor;
};

/**
 * @brief The main server application class, responsible for initialization and running the server.
 */
class ServerApp {
public:
    ServerApp(int port);
    void run();

private:
    ServerNetworkListener m_networkListener;
};

} // namespace Server