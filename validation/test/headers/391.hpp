#pragma once

// Standard library includes
#include <string>
#include <vector>
#include <optional> // For optional return types
#include <chrono>   // For timestamp (Server-side)

// Forward declarations for cross-namespace dependencies
// Client::ClientApplication needs to know about Server::ServerApplication
// to hold a pointer to it and make direct method calls.
namespace Server {
    class ServerApplication;
}

// Define the Client namespace
namespace Client {

    // Client-side representation of Cartesian coordinates
    struct ClientCartesianCoordinate {
        double x;
        double y;

        // Constructor declaration
        ClientCartesianCoordinate(double x_val = 0.0, double y_val = 0.0);
    };

    // Client-side representation of Polar coordinates
    struct ClientPolarCoordinate {
        double r;
        double theta; // Angle in radians

        // Constructor declaration
        ClientPolarCoordinate(double r_val = 0.0, double theta_val = 0.0);
    };

    // Client-side representation of a Coordinate Group
    // This is the data model used by the client application and UI.
    class ClientCoordinateGroup {
    public:
        int id;
        std::string label;
        std::string timestamp; // Client might store/display timestamp as a formatted string
        ClientCartesianCoordinate cartesian;
        ClientPolarCoordinate polar;

        // Constructor declaration
        ClientCoordinateGroup(int id_val = 0, const std::string& label_val = "",
                              const std::string& timestamp_val = "",
                              const ClientCartesianCoordinate& cartesian_val = ClientCartesianCoordinate(),
                              const ClientPolarCoordinate& polar_val = ClientPolarCoordinate());

        // Getters declaration
        int getId() const;
        const std::string& getLabel() const;
        const std::string& getTimestamp() const;
        const ClientCartesianCoordinate& getCartesian() const;
        const ClientPolarCoordinate& getPolar() const;

        // Setters declaration
        void setLabel(const std::string& newLabel);
        void setCartesian(const ClientCartesianCoordinate& newCartesian);
        void setPolar(const ClientPolarCoordinate& newPolar);
        // ID and Timestamp are typically managed by the server/database and not directly set by client logic
    };

    // Client-side utility for coordinate conversions
    // Used for local conversions, e.g., for input validation or display formatting.
    class ClientCoordinateConverter {
    public:
        static ClientPolarCoordinate convertClientCartesianToPolar(const ClientCartesianCoordinate& cartesian);
        static ClientCartesianCoordinate convertClientPolarToCartesian(const ClientPolarCoordinate& polar);
    };

    // Client-side application logic, orchestrates user interactions and communicates with the Server.
    // This class would be called by the Java Swing frontend.
    class ClientApplication {
    public:
        // Association: ClientApplication communicates with ServerApplication via direct method calls.
        // This pointer represents the communication channel to the server-side logic.
        Server::ServerApplication* serverApp; // Forward declared type

        // Constructor declaration
        ClientApplication(Server::ServerApplication* server_app_ptr);

        // Methods corresponding to functional requirements, delegating to the server
        ClientCoordinateGroup createCoordinateGroup(const ClientCartesianCoordinate& cartesian, const std::string& label);
        ClientCoordinateGroup createCoordinateGroup(const ClientPolarCoordinate& polar, const std::string& label);

        std::optional<ClientCoordinateGroup> getCoordinateGroupById(int id);
        std::vector<ClientCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
        std::vector<ClientCoordinateGroup> getAllCoordinateGroups();

        bool updateCoordinateGroup(const ClientCoordinateGroup& group);
        bool deleteCoordinateGroup(int id);

        // Example method for client-specific logic, e.g., preparing data for UI display
        void displayCoordinateGroupDetails(const ClientCoordinateGroup& group);
    };

} // namespace Client

// Define the Server namespace
namespace Server {

    // Server-side representation of Cartesian coordinates
    struct ServerCartesianCoordinate {
        double x;
        double y;

        // Constructor declaration
        ServerCartesianCoordinate(double x_val = 0.0, double y_val = 0.0);
    };

    // Server-side representation of Polar coordinates
    struct ServerPolarCoordinate {
        double r;
        double theta; // Angle in radians

        // Constructor declaration
        ServerPolarCoordinate(double r_val = 0.0, double theta_val = 0.0);
    };

    // Server-side utility for coordinate conversions
    // Used for business logic, e.g., ensuring both coordinate types are present for storage.
    class ServerCoordinateConverter {
    public:
        static ServerPolarCoordinate convertServerCartesianToPolar(const ServerCartesianCoordinate& cartesian);
        static ServerCartesianCoordinate convertServerPolarToCartesian(const ServerPolarCoordinate& polar);
    };

    // Server-side representation of a Coordinate Group, as it is stored in the database.
    class ServerCoordinateGroup {
    public:
        int id;
        std::string label;
        std::chrono::system_clock::time_point timestamp; // Server uses a robust time point type
        ServerCartesianCoordinate cartesian;
        ServerPolarCoordinate polar;

        // Constructor declaration
        ServerCoordinateGroup(int id_val = 0, const std::string& label_val = "",
                              const std::chrono::system_clock::time_point& timestamp_val = std::chrono::system_clock::now(),
                              const ServerCartesianCoordinate& cartesian_val = ServerCartesianCoordinate(),
                              const ServerPolarCoordinate& polar_val = ServerPolarCoordinate());

        // Getters declaration
        int getId() const;
        const std::string& getLabel() const;
        const std::chrono::system_clock::time_point& getTimestamp() const;
        const ServerCartesianCoordinate& getCartesian() const;
        const ServerPolarCoordinate& getPolar() const;

        // Setters declaration
        void setId(int newId); // ID can be set by DB manager after creation
        void setLabel(const std::string& newLabel);
        void setTimestamp(const std::chrono::system_clock::time_point& newTimestamp);
        void setCartesian(const ServerCartesianCoordinate& newCartesian);
        void setPolar(const ServerPolarCoordinate& newPolar);
    };

    // Server-side component for interacting with the MySQL database.
    // Handles persistent storage of ServerCoordinateGroup objects.
    class ServerDatabaseManager {
    public:
        // Constructor declaration
        ServerDatabaseManager();

        // Database connection management declaration
        bool connect(const std::string& dbName, const std::string& user, const std::string& password);
        void disconnect();
        bool isConnected() const;

        // CRUD operations for ServerCoordinateGroup declaration
        // 'group.id' will be updated with the auto-generated ID upon successful save.
        int saveCoordinateGroup(ServerCoordinateGroup& group);

        std::optional<ServerCoordinateGroup> getCoordinateGroupById(int id);
        std::vector<ServerCoordinateGroup> getCoordinateGroupByLabel(const std::string& label);
        std::vector<ServerCoordinateGroup> getAllCoordinateGroups();

        bool updateCoordinateGroup(const ServerCoordinateGroup& group);
        bool deleteCoordinateGroup(int id);

    private:
        // Private members for database connection state/handle declaration
        bool connected;
        // Example: void* mysql_connection_handle; // Represents the actual DB connection
    };

    // Server-side application logic, acts as the main entry point for client requests.
    // Contains the core business logic and orchestrates database interactions.
    class ServerApplication {
    public:
        // Association: ServerApplication HAS-A ServerDatabaseManager (composition)
        ServerDatabaseManager dbManager;
        // Association: ServerApplication USES ServerCoordinateConverter (dependency, often via static methods)
        // No explicit member for converter as it's stateless and used directly.

        // Constructor declaration
        ServerApplication();

        // Methods corresponding to functional requirements, forming the server's public API
        ServerCoordinateGroup createServerCoordinateGroup(const ServerCartesianCoordinate& cartesian, const std::string& label);
        ServerCoordinateGroup createServerCoordinateGroup(const ServerPolarCoordinate& polar, const std::string& label);

        std::optional<ServerCoordinateGroup> retrieveServerCoordinateGroupById(int id);
        std::vector<ServerCoordinateGroup> retrieveServerCoordinateGroupByLabel(const std::string& label);
        std::vector<ServerCoordinateGroup> retrieveAllServerCoordinateGroups();

        bool modifyServerCoordinateGroup(const ServerCoordinateGroup& group);
        bool deleteServerCoordinateGroup(int id);
    };

} // namespace Server