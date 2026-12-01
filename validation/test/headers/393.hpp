#ifndef DCC_APPLICATION_HPP
#define DCC_APPLICATION_HPP

#include <string>
#include <vector>
#include <chrono> // For std::chrono::system_clock::time_point
#include <cmath>  // For coordinate conversions (e.g., M_PI, sqrt, atan2, sin, cos)
#include <memory> // For std::unique_ptr or std::shared_ptr if needed, though direct pointers are used here as per "direct method calls"

// Forward declarations for cross-namespace dependencies
// Client::ClientDCCController needs to know about Server::ServerDCCService
namespace Server {
    class ServerDCCService;
    class ServerCoordinateGroup;
    class ServerCartesianCoordinate;
    class ServerPolarCoordinate;
}

namespace Server {

// Represents a Cartesian coordinate (x, y)
class ServerCartesianCoordinate {
public:
    double x;
    double y;

    ServerCartesianCoordinate(double x_val = 0.0, double y_val = 0.0);
};

// Represents a Polar coordinate (r, theta) where theta is in radians
class ServerPolarCoordinate {
public:
    double r;
    double theta; // in radians

    ServerPolarCoordinate(double r_val = 0.0, double theta_val = 0.0);
};

// Utility class for converting between Cartesian and Polar coordinates
class ServerCoordinateConverter {
public:
    static ServerPolarCoordinate toPolar(const ServerCartesianCoordinate& cartesian);
    static ServerCartesianCoordinate toCartesian(const ServerPolarCoordinate& polar);
};

// Represents a complete coordinate group, encapsulating both Cartesian and Polar forms,
// along with unique identifier, user-defined label, and creation timestamp.
// It handles internal conversions to maintain consistency between coordinate types.
class ServerCoordinateGroup {
public:
    int id;
    std::string label;
    std::chrono::system_clock::time_point timestamp;
    ServerCartesianCoordinate cartesian;
    ServerPolarCoordinate polar;

    // Constructor for creating a new group from Cartesian coordinates
    ServerCoordinateGroup(const std::string& label_val, const ServerCartesianCoordinate& cartesian_val);
    // Constructor for creating a new group from Polar coordinates
    ServerCoordinateGroup(const std::string& label_val, const ServerPolarCoordinate& polar_val);

    // Update methods that also trigger internal conversions to keep both coordinate types consistent
    void updateCartesian(const ServerCartesianCoordinate& new_cartesian);
    void updatePolar(const ServerPolarCoordinate& new_polar);
    void updateLabel(const std::string& new_label);

    // Getters for all attributes
    int getId() const;
    const std::string& getLabel() const;
    std::chrono::system_clock::time_point getTimestamp() const;
    const ServerCartesianCoordinate& getCartesian() const;
    const ServerPolarCoordinate& getPolar() const;

private:
    // Private constructor used by ServerDatabaseManager when loading existing groups from the database
    ServerCoordinateGroup(int id_val, const std::string& label_val, std::chrono::system_clock::time_point timestamp_val,
                          const ServerCartesianCoordinate& cartesian_val, const ServerPolarCoordinate& polar_val);

    // Allow ServerDatabaseManager to access the private constructor and set ID/timestamp
    friend class ServerDatabaseManager;
};

// Manages persistent storage operations for ServerCoordinateGroup objects in a MySQL database.
class ServerDatabaseManager {
public:
    ServerDatabaseManager(); // Constructor to initialize database connection parameters

    void connect();    // Establishes a connection to the database
    void disconnect(); // Closes the database connection

    // Saves a new coordinate group to the database.
    // The database assigns a unique ID and timestamp, which are updated in the passed group object.
    ServerCoordinateGroup saveGroup(ServerCoordinateGroup& group);
    // Retrieves a single coordinate group by its unique identifier.
    ServerCoordinateGroup getGroupById(int id);
    // Retrieves all coordinate groups matching a given label. Labels are not necessarily unique.
    std::vector<ServerCoordinateGroup> getGroupsByLabel(const std::string& label);
    // Retrieves all coordinate groups stored in the database.
    std::vector<ServerCoordinateGroup> getAllGroups();
    // Updates an existing coordinate group in the database based on its ID.
    void updateGroup(const ServerCoordinateGroup& group);
    // Deletes a coordinate group from the database by its unique identifier.
    void deleteGroup(int id);
};

// The main service layer on the server side. It exposes the core business logic
// for managing coordinate groups to client applications. It orchestrates operations
// using ServerCoordinateGroup and ServerDatabaseManager.
class ServerDCCService {
public:
    ServerDCCService(); // Constructor initializes the database manager

    // Coordinate Group Creation:
    // Creates a new coordinate group from Cartesian input, converts to Polar, and stores it.
    ServerCoordinateGroup createGroup(const std::string& label, const ServerCartesianCoordinate& cartesian);
    // Creates a new coordinate group from Polar input, converts to Cartesian, and stores it.
    ServerCoordinateGroup createGroup(const std::string& label, const ServerPolarCoordinate& polar);

    // Coordinate Group Retrieval:
    // Retrieves a specific coordinate group by its unique ID.
    ServerCoordinateGroup getGroupById(int id);
    // Retrieves all coordinate groups that match the given label.
    std::vector<ServerCoordinateGroup> getGroupsByLabel(const std::string& label);
    // Retrieves all coordinate groups currently stored in the system.
    std::vector<ServerCoordinateGroup> getAllGroups();

    // Coordinate Group Modification:
    // Updates an existing coordinate group identified by ID with new label and Cartesian values.
    ServerCoordinateGroup updateGroup(int id, const std::string& newLabel, const ServerCartesianCoordinate& newCartesian);
    // Updates an existing coordinate group identified by ID with new label and Polar values.
    ServerCoordinateGroup updateGroup(int id, const std::string& newLabel, const ServerPolarCoordinate& newPolar);

    // Coordinate Group Deletion:
    // Deletes a coordinate group from the system using its unique ID.
    void deleteGroup(int id);

private:
    ServerDatabaseManager dbManager; // Aggregation: ServerDCCService uses a ServerDatabaseManager
};

} // namespace Server

namespace Client {

// Represents a Cartesian coordinate (x, y) for client-side data handling and display.
class ClientCartesianCoordinate {
public:
    double x;
    double y;

    ClientCartesianCoordinate(double x_val = 0.0, double y_val = 0.0);
};

// Represents a Polar coordinate (r, theta) for client-side data handling and display.
class ClientPolarCoordinate {
public:
    double r;
    double theta; // in radians

    ClientPolarCoordinate(double r_val = 0.0, double theta_val = 0.0);
};

// Represents a coordinate group on the client side. This is a data transfer object (DTO)
// used to pass information between the client controller and the UI (Java Swing).
// The timestamp is stored as a string, implying it's already formatted for display.
class ClientCoordinateGroup {
public:
    int id;
    std::string label;
    std::string timestampString; // Formatted timestamp for display purposes
    ClientCartesianCoordinate cartesian;
    ClientPolarCoordinate polar;

    ClientCoordinateGroup(int id_val = 0, const std::string& label_val = "",
                          const std::string& timestamp_str_val = "",
                          const ClientCartesianCoordinate& cartesian_val = ClientCartesianCoordinate(),
                          const ClientPolarCoordinate& polar_val = ClientPolarCoordinate());
};

// The client-side controller. This class acts as the primary interface for the
// Java Swing frontend, translating UI actions into calls to the ServerDCCService
// and converting server responses into client-friendly data structures.
class ClientDCCController {
public:
    // The controller establishes a direct connection to the server service.
    // In a real-world distributed system, this would typically be a proxy or an interface.
    ClientDCCController(Server::ServerDCCService* server_service);

    // Coordinate Group Creation:
    // Creates a new group by providing a label and Cartesian coordinates.
    ClientCoordinateGroup createCoordinateGroup(const std::string& label, double x, double y);
    // Creates a new group by providing a label and Polar coordinates.
    ClientCoordinateGroup createCoordinateGroup(const std::string& label, double r, double theta);

    // Coordinate Group Retrieval:
    // Retrieves a single coordinate group by its ID.
    ClientCoordinateGroup getCoordinateGroupById(int id);
    // Retrieves all coordinate groups matching a given label.
    std::vector<ClientCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
    // Retrieves all coordinate groups available in the system.
    std::vector<ClientCoordinateGroup> getAllCoordinateGroups();

    // Coordinate Group Modification:
    // Modifies an existing group identified by ID with a new label and Cartesian values.
    ClientCoordinateGroup modifyCoordinateGroup(int id, const std::string& newLabel, double newX, double newY);
    // Modifies an existing group identified by ID with a new label and Polar values.
    ClientCoordinateGroup modifyCoordinateGroup(int id, const std::string& newLabel, double newR, double newTheta);

    // Coordinate Group Deletion:
    // Deletes a coordinate group from the system using its ID.
    void deleteCoordinateGroup(int id);

private:
    Server::ServerDCCService* serverService; // Dependency: ClientDCCController uses ServerDCCService

    // Helper method to convert a Server::ServerCoordinateGroup object
    // received from the server into a Client::ClientCoordinateGroup object for client use.
    ClientCoordinateGroup convertToServerToClient(const Server::ServerCoordinateGroup& serverGroup) const;
};

} // namespace Client

#endif // DCC_APPLICATION_HPP