#ifndef DCC_APPLICATION_HPP
#define DCC_APPLICATION_HPP

#include <string>
#include <vector>
// No <chrono> or <stdexcept> includes here, as they are for implementation details
// and not part of the class declarations themselves.

// Forward declarations for cross-namespace dependencies
// The Client namespace needs to know about Server::ServerCoordinateService
namespace Server {
    class ServerCoordinateService;
    // No need to forward declare ServerCoordinateGroup here if ClientServiceProxy
    // handles the mapping to ClientCoordinateGroupDTOs for client-side consumption.
}

// --- Client Namespace ---
namespace Client {

    // Forward declarations for classes within the Client namespace
    // to resolve potential circular dependencies if any, or for clarity.
    class ClientServiceProxy;
    class ClientCoordinateConverter;

    // Represents Cartesian coordinates on the client side
    struct ClientCartesianCoordinate {
        double x;
        double y;
        // Constructor declaration
        ClientCartesianCoordinate(double x_val = 0.0, double y_val = 0.0);
    };

    // Represents Polar coordinates on the client side
    struct ClientPolarCoordinate {
        double r;
        double theta; // in radians
        // Constructor declaration
        ClientPolarCoordinate(double r_val = 0.0, double theta_val = 0.0);
    };

    // Data Transfer Object for a Coordinate Group, used for client-server communication
    class ClientCoordinateGroupDTO {
    public:
        int id; // Unique identifier (0 or -1 for new groups, actual ID for existing)
        std::string label; // User-defined string label
        ClientCartesianCoordinate cartesian;
        ClientPolarCoordinate polar;
        std::string timestamp; // Automatically assigned timestamp (ISO 8601 string)

        // Constructor declaration
        ClientCoordinateGroupDTO(int id_val = 0, const std::string& label_val = "",
                                 const ClientCartesianCoordinate& cartesian_val = ClientCartesianCoordinate(),
                                 const ClientPolarCoordinate& polar_val = ClientPolarCoordinate(),
                                 const std::string& timestamp_val = "");
        // DTOs typically have public members or simple getters/setters; direct access assumed here.
    };

    // Handles coordinate conversions on the client side
    class ClientCoordinateConverter {
    public:
        // Converts Cartesian to Polar coordinates
        ClientPolarCoordinate convertToPolar(const ClientCartesianCoordinate& cartesian) const;
        // Converts Polar to Cartesian coordinates
        ClientCartesianCoordinate convertToCartesian(const ClientPolarCoordinate& polar) const;
    };

    // Proxy for client-server communication, encapsulating direct method calls to the server
    class ClientServiceProxy {
    private:
        // A reference to the server service, representing the "direct method calls"
        Server::ServerCoordinateService& serverService;
        ClientCoordinateConverter converter; // Used for mapping server data to client DTOs

    public:
        // Constructor declaration
        ClientServiceProxy(Server::ServerCoordinateService& service);

        // Creates a new coordinate group on the server
        ClientCoordinateGroupDTO createGroup(const std::string& label,
                                             const ClientCartesianCoordinate& inputCartesian,
                                             const ClientPolarCoordinate& inputPolar);
        // Retrieves a coordinate group by its unique ID
        ClientCoordinateGroupDTO retrieveGroupById(int id);
        // Retrieves a coordinate group by its user-defined label
        ClientCoordinateGroupDTO retrieveGroupByLabel(const std::string& label);
        // Retrieves all stored coordinate groups
        std::vector<ClientCoordinateGroupDTO> retrieveAllGroups();
        // Updates an existing coordinate group
        void updateGroup(const ClientCoordinateGroupDTO& groupDTO);
        // Deletes a coordinate group by its unique ID
        void deleteGroup(int id);
    };

    // Main client application class, handling user interaction and orchestrating client-side logic
    class ClientApplication {
    private:
        ClientServiceProxy& serviceProxy; // Interacts with the server via the proxy
        ClientCoordinateConverter converter; // Used for client-side display/pre-processing

        // Helper methods for displaying coordinate group data
        void displayCoordinateGroup(const ClientCoordinateGroupDTO& group) const;
        void displayAllCoordinateGroups(const std::vector<ClientCoordinateGroupDTO>& groups) const;
        // Abstract methods for simulating user input (actual implementation would use Swing)
        ClientCartesianCoordinate getCartesianInput() const;
        ClientPolarCoordinate getPolarInput() const;
        std::string getStringInput(const std::string& prompt) const;
        int getIntInput(const std::string& prompt) const;

    public:
        // Constructor declaration
        ClientApplication(ClientServiceProxy& proxy);

        // Main application loop
        void run();
        // Handlers for specific user actions
        void handleCreateGroup();
        void handleRetrieveGroup();
        void handleModifyGroup();
        void handleDeleteGroup();
    };

} // namespace Client

// --- Server Namespace ---
namespace Server {

    // Forward declarations for classes within the Server namespace
    class ServerCoordinateConverter;
    class ServerCoordinateGroup;
    class ServerDatabaseManager;
    // ServerCoordinateService is also declared here for internal consistency,
    // and its forward declaration in the global scope is for Client namespace dependency.

    // Represents Cartesian coordinates on the server side
    struct ServerCartesianCoordinate {
        double x;
        double y;
        // Constructor declaration
        ServerCartesianCoordinate(double x_val = 0.0, double y_val = 0.0);
    };

    // Represents Polar coordinates on the server side
    struct ServerPolarCoordinate {
        double r;
        double theta; // in radians
        // Constructor declaration
        ServerPolarCoordinate(double r_val = 0.0, double theta_val = 0.0);
    };

    // Handles coordinate conversions on the server side
    class ServerCoordinateConverter {
    public:
        // Converts Cartesian to Polar coordinates
        ServerPolarCoordinate convertToPolar(const ServerCartesianCoordinate& cartesian) const;
        // Converts Polar to Cartesian coordinates
        ServerCartesianCoordinate convertToCartesian(const ServerPolarCoordinate& polar) const;
    };

    // The canonical entity representing a Coordinate Group stored in the database
    class ServerCoordinateGroup {
    private:
        int id;
        std::string label;
        ServerCartesianCoordinate cartesian;
        ServerPolarCoordinate polar;
        std::string timestamp; // ISO 8601 format string

    public:
        // Constructor declaration
        ServerCoordinateGroup(int id_val, const std::string& label_val,
                              const ServerCartesianCoordinate& cartesian_val,
                              const ServerPolarCoordinate& polar_val,
                              const std::string& timestamp_val);

        // Getters for all attributes
        int getId() const;
        const std::string& getLabel() const;
        const ServerCartesianCoordinate& getCartesian() const;
        const ServerPolarCoordinate& getPolar() const;
        const std::string& getTimestamp() const;

        // Setters for modifiable attributes
        void setLabel(const std::string& newLabel);
        void setCartesian(const ServerCartesianCoordinate& newCartesian);
        void setPolar(const ServerPolarCoordinate& newPolar);
        // ID and Timestamp are typically managed internally and not set directly after creation.
    };

    // Manages persistent storage of ServerCoordinateGroup objects in a MySQL database
    class ServerDatabaseManager {
    public:
        // Constructor declaration
        ServerDatabaseManager();

        // Establishes database connection
        void connect();
        // Closes database connection
        void disconnect();
        // Saves a new coordinate group to the database, returns its auto-generated ID
        int saveCoordinateGroup(const ServerCoordinateGroup& group);
        // Finds a coordinate group by its unique ID
        ServerCoordinateGroup findCoordinateGroupById(int id);
        // Finds a coordinate group by its user-defined label
        ServerCoordinateGroup findCoordinateGroupByLabel(const std::string& label);
        // Retrieves all coordinate groups from the database
        std::vector<ServerCoordinateGroup> findAllCoordinateGroups();
        // Updates an existing coordinate group in the database
        void updateCoordinateGroup(const ServerCoordinateGroup& group);
        // Deletes a coordinate group from the database by its unique ID
        void deleteCoordinateGroup(int id);
    };

    // Provides the core business logic for managing coordinate groups
    class ServerCoordinateService {
    private:
        ServerDatabaseManager dbManager; // Handles database interactions
        ServerCoordinateConverter converter; // Handles coordinate conversions

        // Helper method to generate an ISO 8601 timestamp string
        std::string generateTimestamp() const;
        // Helper method to ensure both Cartesian and Polar coordinates are present, converting if one is missing
        void ensureBothCoordinates(ServerCartesianCoordinate& cartesian, ServerPolarCoordinate& polar);

    public:
        // Constructor declaration
        ServerCoordinateService();

        // Creates a new coordinate group, handling conversion if only one coordinate type is provided
        ServerCoordinateGroup createCoordinateGroup(const std::string& label,
                                                    ServerCartesianCoordinate inputCartesian,
                                                    ServerPolarCoordinate inputPolar);
        // Retrieves a coordinate group by its ID
        ServerCoordinateGroup getCoordinateGroupById(int id);
        // Retrieves a coordinate group by its label
        ServerCoordinateGroup getCoordinateGroupByLabel(const std::string& label);
        // Retrieves all coordinate groups
        std::vector<ServerCoordinateGroup> getAllCoordinateGroups();
        // Updates an existing coordinate group
        void updateCoordinateGroup(ServerCoordinateGroup group);
        // Deletes a coordinate group by its ID
        void deleteCoordinateGroup(int id);
    };

    // Main server application class, responsible for starting and stopping the server components
    class ServerApplication {
    private:
        ServerCoordinateService service; // The core service managed by the server application

    public:
        // Constructor declaration
        ServerApplication();
        // Starts the server components
        void start();
        // Stops the server components
        void stop();
    };

} // namespace Server

#endif // DCC_APPLICATION_HPP