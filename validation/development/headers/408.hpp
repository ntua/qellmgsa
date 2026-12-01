#ifndef DCC_CLASS_DIAGRAM_HPP
#define DCC_CLASS_DIAGRAM_HPP

#include <string>
#include <vector>
#include <cmath> // For mathematical functions like sqrt, atan2, M_PI used in coordinate conversion

// Forward declarations for classes within their respective namespaces.
// No cross-namespace class forward declarations are needed because client and server
// communicate via serialized data (e.g., std::string representing JSON/XML),
// not directly via C++ class types across the network boundary.

namespace Server {
    // Data structures
    struct ServerCartesianCoordinate;
    struct ServerPolarCoordinate;
    class ServerCoordinateGroup;

    // Core components
    class ServerCoordinateConverter;
    class ServerDatabaseManager;
    class ServerBusinessLogic;
    class ServerApplication;
}

namespace Client {
    // Data structures
    struct ClientCartesianCoordinate;
    struct ClientPolarCoordinate;
    class ClientCoordinateGroupDisplayData;

    // Core components
    class ClientNetworkManager;
    class ClientController;
}

// Definitions for Server-side classes
namespace Server {

    // Represents Cartesian coordinates (x, y)
    struct ServerCartesianCoordinate {
        double x;
        double y;
    };

    // Represents Polar coordinates (r, theta)
    struct ServerPolarCoordinate {
        double r;
        double theta; // Angle in radians
    };

    // Represents a complete coordinate group stored in the system
    class ServerCoordinateGroup {
    public:
        int id; // Auto-generated unique primary key
        std::string timestamp; // Automatically assigned date and time of creation (e.g., ISO 8601 format)
        std::string label; // Unique user-defined label
        ServerCartesianCoordinate cartesian;
        ServerPolarCoordinate polar;

        ServerCoordinateGroup(); // Default constructor
        ServerCoordinateGroup(int id, const std::string& timestamp, const std::string& label,
                              const ServerCartesianCoordinate& cartesian, const ServerPolarCoordinate& polar);
    };

    // Handles conversion between Cartesian and Polar coordinate formats
    class ServerCoordinateConverter {
    public:
        ServerPolarCoordinate cartesianToPolar(const ServerCartesianCoordinate& cartesian);
        ServerCartesianCoordinate polarToCartesian(const ServerPolarCoordinate& polar);
    };

    // Manages all interactions with the MySQL database
    class ServerDatabaseManager {
    public:
        void connect(const std::string& dbHost, const std::string& dbUser, const std::string& dbPass, const std::string& dbName);
        void disconnect();
        int insertGroup(const ServerCoordinateGroup& group); // Inserts a new group, returns its auto-generated ID
        ServerCoordinateGroup getGroupById(int id); // Retrieves a group by its ID
        std::vector<ServerCoordinateGroup> getAllGroups(); // Retrieves all stored coordinate groups
        std::vector<ServerCoordinateGroup> getGroupsByLabel(const std::string& label); // Retrieves groups by label
        void updateGroup(const ServerCoordinateGroup& group); // Updates an existing coordinate group
        void deleteGroup(int id); // Deletes a coordinate group by its ID
    };

    // Encapsulates the core business logic, orchestrating operations and applying rules
    class ServerBusinessLogic {
    public:
        // Aggregation: ServerBusinessLogic uses instances of ServerDatabaseManager and ServerCoordinateConverter
        ServerBusinessLogic(ServerDatabaseManager& dbManager, ServerCoordinateConverter& converter);

        ServerCoordinateGroup createGroup(const std::string& label, const ServerCartesianCoordinate& sourceCartesian);
        ServerCoordinateGroup createGroup(const std::string& label, const ServerPolarCoordinate& sourcePolar);
        void updateGroup(int id, const std::string& newLabel, const ServerCartesianCoordinate& newSourceCartesian);
        void updateGroup(int id, const std::string& newLabel, const ServerPolarCoordinate& newSourcePolar);
        std::vector<ServerCoordinateGroup> retrieveAllGroups();
        std::vector<ServerCoordinateGroup> retrieveGroupsByLabel(const std::string& label);
        void removeGroup(int id);

    private:
        ServerDatabaseManager& dbManager_;
        ServerCoordinateConverter& converter_;
    };

    // The main entry point for the server application, handling client requests
    class ServerApplication {
    public:
        ServerApplication(); // Constructor initializes internal components
        void start(int port); // Starts the server, listening on a specified port
        void stop(); // Stops the server
        // Processes an incoming client request (e.g., a JSON string) and returns a serialized response
        std::string processClientRequest(const std::string& requestJson); 

    private:
        // Composition: ServerApplication owns and manages its core components
        ServerDatabaseManager dbManager_;
        ServerCoordinateConverter converter_;
        // ServerBusinessLogic is initialized using references to dbManager_ and converter_
        ServerBusinessLogic businessLogic_; 
        // Other members for network listening (e.g., socket, thread pool for handling connections)
    };

} // namespace Server

// Definitions for Client-side classes
namespace Client {

    // Represents Cartesian coordinates (x, y) on the client side
    struct ClientCartesianCoordinate {
        double x;
        double y;
    };

    // Represents Polar coordinates (r, theta) on the client side
    struct ClientPolarCoordinate {
        double r;
        double theta; // Angle in radians
    };

    // Data Transfer Object (DTO) for displaying coordinate group information on the client
    class ClientCoordinateGroupDisplayData {
    public:
        int id;
        std::string timestamp;
        std::string label;
        ClientCartesianCoordinate cartesian;
        ClientPolarCoordinate polar;

        ClientCoordinateGroupDisplayData(); // Default constructor
        ClientCoordinateGroupDisplayData(int id, const std::string& timestamp, const std::string& label,
                                         const ClientCartesianCoordinate& cartesian, const ClientPolarCoordinate& polar);
    };

    // Manages network communication with the server (TCP/IP connection)
    class ClientNetworkManager {
    public:
        bool connect(const std::string& serverIp, int port); // Establishes connection to the server
        void disconnect(); // Closes the connection
        // Sends a serialized request (e.g., JSON string) to the server and receives a serialized response
        std::string sendAndReceive(const std::string& requestJson); 
    private:
        // Members for managing the network connection (e.g., socket descriptor)
    };

    // Acts as the bridge between the (conceptual) GUI and the ClientNetworkManager
    class ClientController {
    public:
        // Aggregation: ClientController uses an instance of ClientNetworkManager
        ClientController(ClientNetworkManager& networkManager);

        void createCoordinateGroup(const std::string& label, const ClientCartesianCoordinate& sourceCartesian);
        void createCoordinateGroup(const std::string& label, const ClientPolarCoordinate& sourcePolar);
        void modifyCoordinateGroup(int id, const std::string& newLabel, const ClientCartesianCoordinate& newSourceCartesian);
        void modifyCoordinateGroup(int id, const std::string& newLabel, const ClientPolarCoordinate& newSourcePolar);
        std::vector<ClientCoordinateGroupDisplayData> viewAllCoordinateGroups();
        std::vector<ClientCoordinateGroupDisplayData> viewCoordinateGroupsByLabel(const std::string& label);
        void deleteCoordinateGroup(int id);

    private:
        ClientNetworkManager& networkManager_;
        // Conceptual interface or callbacks for updating the GUI
    };

} // namespace Client

#endif // DCC_CLASS_DIAGRAM_HPP