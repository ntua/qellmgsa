#pragma once

#include <string>
#include <vector>
#include <memory>   // For std::unique_ptr
#include <chrono>   // For timestamp generation (conceptual, not implemented)
#include <cmath>    // For mathematical functions like std::atan2, std::sqrt (conceptual, not implemented)

// Forward declarations for cross-namespace dependencies
namespace Server {
    class ServerApplicationLogic;
    class ServerCoordinateGroup;
    struct ServerCartesianCoordinate;
    struct ServerPolarCoordinate;
}

namespace Client {

    // Forward declarations for Client classes used by other Client classes
    class ClientServiceProxy;
    class ClientUserInterface;

    // Represents Cartesian coordinates (x, y) on the client side.
    struct ClientCartesianCoordinate {
        double x;
        double y;

        ClientCartesianCoordinate(double x_val = 0.0, double y_val = 0.0);
    };

    // Represents Polar coordinates (r, theta) on the client side.
    struct ClientPolarCoordinate {
        double r;
        double theta; // in radians

        ClientPolarCoordinate(double r_val = 0.0, double theta_val = 0.0);
    };

    // Handles coordinate conversions on the client side.
    class ClientCoordinateConverter {
    public:
        static ClientPolarCoordinate toPolar(const ClientCartesianCoordinate& cartesian);
        static ClientCartesianCoordinate toCartesian(const ClientPolarCoordinate& polar);
    };

    // Represents a coordinate group on the client side, used for display and user interaction.
    class ClientCoordinateGroup {
    private:
        int id;
        std::string label;
        std::string timestamp; // ISO 8601 format, e.g., "YYYY-MM-DDTHH:MM:SSZ"
        ClientCartesianCoordinate cartesian;
        ClientPolarCoordinate polar;

    public:
        ClientCoordinateGroup(int id_val = 0, const std::string& label_val = "",
                              const std::string& timestamp_val = "",
                              const ClientCartesianCoordinate& cartesian_val = ClientCartesianCoordinate(),
                              const ClientPolarCoordinate& polar_val = ClientPolarCoordinate());

        // Getters
        int getId() const;
        const std::string& getLabel() const;
        const std::string& getTimestamp() const;
        const ClientCartesianCoordinate& getCartesian() const;
        const ClientPolarCoordinate& getPolar() const;

        // Setters (for UI interaction before sending to server or after retrieval)
        void setId(int newId);
        void setLabel(const std::string& newLabel);
        void setTimestamp(const std::string& newTimestamp);
        void setCartesian(const ClientCartesianCoordinate& newCartesian);
        void setPolar(const ClientPolarCoordinate& newPolar);
    };

    // Acts as a proxy for the client to communicate with the server's application logic.
    // Encapsulates direct method calls to the server.
    class ClientServiceProxy {
    private:
        Server::ServerApplicationLogic& serverLogic; // Direct method call to server logic

        // Helper methods for converting between client and server data types
        Server::ServerCartesianCoordinate toServer(const ClientCartesianCoordinate& clientCoord) const;
        Server::ServerPolarCoordinate toServer(const ClientPolarCoordinate& clientCoord) const;
        Server::ServerCoordinateGroup toServer(const ClientCoordinateGroup& clientGroup) const;

        ClientCartesianCoordinate toClient(const Server::ServerCartesianCoordinate& serverCoord) const;
        ClientPolarCoordinate toClient(const Server::ServerPolarCoordinate& serverCoord) const;
        ClientCoordinateGroup toClient(const Server::ServerCoordinateGroup& serverGroup) const;

    public:
        // Constructor takes a reference to the ServerApplicationLogic instance
        ClientServiceProxy(Server::ServerApplicationLogic& serverAppLogic);

        // Client-side operations that delegate to the server
        ClientCoordinateGroup createCoordinateGroup(const std::string& label,
                                                    const ClientCartesianCoordinate* cartesianInput, // Null if not provided
                                                    const ClientPolarCoordinate* polarInput);        // Null if not provided

        std::unique_ptr<ClientCoordinateGroup> getCoordinateGroup(int id);
        std::unique_ptr<ClientCoordinateGroup> getCoordinateGroup(const std::string& label);
        std::vector<ClientCoordinateGroup> getAllCoordinateGroups();

        bool updateCoordinateGroup(const ClientCoordinateGroup& group);

        bool deleteCoordinateGroup(int id);
    };

    // Represents the client-side application logic that interacts with the user interface (Java Swing)
    // and the ClientServiceProxy.
    class ClientUserInterface {
    private:
        ClientServiceProxy& serviceProxy;

        void displayCoordinateGroup(const ClientCoordinateGroup& group) const;
        void displayAllCoordinateGroups(const std::vector<ClientCoordinateGroup>& groups) const;

    public:
        ClientUserInterface(ClientServiceProxy& proxy);

        void showMainMenu(); // Entry point for UI interaction loop

        // Methods corresponding to user actions
        void handleCreateNewGroup();
        void handleRetrieveGroup();
        void handleViewAllGroups();
        void handleModifyGroup();
        void handleDeleteGroup();
    };

} // namespace Client

namespace Server {

    // Forward declarations for Server classes used by other Server classes
    class ServerApplicationLogic;
    class ServerDatabaseManager;

    // Represents Cartesian coordinates (x, y) on the server side.
    struct ServerCartesianCoordinate {
        double x;
        double y;

        ServerCartesianCoordinate(double x_val = 0.0, double y_val = 0.0);
    };

    // Represents Polar coordinates (r, theta) on the server side.
    struct ServerPolarCoordinate {
        double r;
        double theta; // in radians

        ServerPolarCoordinate(double r_val = 0.0, double theta_val = 0.0);
    };

    // Handles coordinate conversions on the server side.
    class ServerCoordinateConverter {
    public:
        static ServerPolarCoordinate toPolar(const ServerCartesianCoordinate& cartesian);
        static ServerCartesianCoordinate toCartesian(const ServerPolarCoordinate& polar);
    };

    // Represents a coordinate group as stored and managed by the server.
    class ServerCoordinateGroup {
    private:
        int id;
        std::string label;
        std::string timestamp; // ISO 8601 format, e.g., "YYYY-MM-DDTHH:MM:SSZ"
        ServerCartesianCoordinate cartesian;
        ServerPolarCoordinate polar;

    public:
        ServerCoordinateGroup(int id_val = 0, const std::string& label_val = "",
                              const std::string& timestamp_val = "",
                              const ServerCartesianCoordinate& cartesian_val = ServerCartesianCoordinate(),
                              const ServerPolarCoordinate& polar_val = ServerPolarCoordinate());

        // Getters
        int getId() const;
        const std::string& getLabel() const;
        const std::string& getTimestamp() const;
        const ServerCartesianCoordinate& getCartesian() const;
        const ServerPolarCoordinate& getPolar() const;

        // Setters (primarily for internal server logic or database hydration)
        void setId(int newId);
        void setLabel(const std::string& newLabel);
        void setTimestamp(const std::string& newTimestamp);
        void setCartesian(const ServerCartesianCoordinate& newCartesian);
        void setPolar(const ServerPolarCoordinate& newPolar);
    };

    // Manages persistent storage of coordinate groups in a MySQL database.
    class ServerDatabaseManager {
    public:
        ServerDatabaseManager();
        ~ServerDatabaseManager();

        bool connect(const std::string& dbName, const std::string& user, const std::string& password);
        void disconnect();

        // Saves a new coordinate group, assigns an ID and timestamp, and updates the group object.
        int saveCoordinateGroup(ServerCoordinateGroup& group);
        std::unique_ptr<ServerCoordinateGroup> getCoordinateGroupById(int id);
        std::unique_ptr<ServerCoordinateGroup> getCoordinateGroupByLabel(const std::string& label);
        std::vector<ServerCoordinateGroup> getAllCoordinateGroups();
        bool updateCoordinateGroup(const ServerCoordinateGroup& group);
        bool deleteCoordinateGroup(int id);
    };

    // Encapsulates the core business logic of the server, orchestrating data conversion and persistence.
    class ServerApplicationLogic {
    private:
        ServerDatabaseManager dbManager;

        std::string generateTimestamp() const; // Helper for auto-assigned timestamp

    public:
        ServerApplicationLogic();

        // Handles creation of a coordinate group, including conversion and storage.
        // Expects exactly one of cartesianInput or polarInput to be non-null.
        ServerCoordinateGroup createCoordinateGroup(const std::string& label,
                                                    const ServerCartesianCoordinate* cartesianInput, // Null if not provided
                                                    const ServerPolarCoordinate* polarInput);        // Null if not provided

        // Handles retrieval of coordinate groups.
        std::unique_ptr<ServerCoordinateGroup> getCoordinateGroup(int id);
        std::unique_ptr<ServerCoordinateGroup> getCoordinateGroup(const std::string& label);
        std::vector<ServerCoordinateGroup> getAllCoordinateGroups();

        // Handles modification of an existing coordinate group.
        bool updateCoordinateGroup(const ServerCoordinateGroup& group);

        // Handles deletion of a coordinate group.
        bool deleteCoordinateGroup(int id);
    };

} // namespace Server