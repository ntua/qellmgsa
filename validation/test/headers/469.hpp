#include <string>
#include <vector>
#include <chrono>
#include <optional> // For std::optional

// Forward declarations for cross-namespace dependencies
namespace CoordinateConversionService {
    class CartesianCoordinate;
    class PolarCoordinate;
    class CoordinateConverter;
}

namespace CoordinateGroupManagementService {
    class CoordinateGroup;
    class CoordinateGroupManager;
}

namespace DatabaseService {
    class DatabaseConnection;
    class CoordinateGroupRepository;
}

// Namespace representing the Coordinate Conversion Microservice
namespace CoordinateConversionService {

    // Represents a point in Cartesian coordinate system (x, y).
    class CartesianCoordinate {
    public:
        // Attributes
        double x;
        double y;

        // Constructor
        CartesianCoordinate(double x_val, double y_val);

        // Getters
        double getX() const;
        double getY() const;
    };

    // Represents a point in Polar coordinate system (r, theta).
    class PolarCoordinate {
    public:
        // Attributes
        double r;
        double theta; // Angle in radians

        // Constructor
        PolarCoordinate(double r_val, double theta_val);

        // Getters
        double getR() const;
        double getTheta() const;
    };

    // Provides functionality to convert between Cartesian and Polar coordinates.
    class CoordinateConverter {
    public:
        // Converts Cartesian coordinates to Polar coordinates.
        PolarCoordinate convertCartesianToPolar(const CartesianCoordinate& cartesian) const;

        // Converts Polar coordinates to Cartesian coordinates.
        CartesianCoordinate convertPolarToCartesian(const PolarCoordinate& polar) const;
    };

} // namespace CoordinateConversionService

// Namespace representing the Coordinate Group Management Microservice
namespace CoordinateGroupManagementService {

    // Represents a complete coordinate group, including both Cartesian and Polar forms,
    // along with a unique label, ID, and creation timestamp.
    class CoordinateGroup {
    public:
        // Attributes
        int id; // Auto-generated unique primary key
        std::string label; // Unique user-defined label
        std::chrono::system_clock::time_point timestamp; // Automatically assigned creation date/time
        CoordinateConversionService::CartesianCoordinate cartesian; // Cartesian representation
        CoordinateConversionService::PolarCoordinate polar; // Polar representation

        // Constructor for creating a new group (ID and timestamp are set by the repository)
        CoordinateGroup(const std::string& label_val,
                        const CoordinateConversionService::CartesianCoordinate& cartesian_val,
                        const CoordinateConversionService::PolarCoordinate& polar_val);

        // Constructor for retrieving an existing group from the database
        CoordinateGroup(int id_val,
                        const std::string& label_val,
                        std::chrono::system_clock::time_point timestamp_val,
                        const CoordinateConversionService::CartesianCoordinate& cartesian_val,
                        const CoordinateConversionService::PolarCoordinate& polar_val);

        // Getters
        int getId() const;
        const std::string& getLabel() const;
        std::chrono::system_clock::time_point getTimestamp() const;
        const CoordinateConversionService::CartesianCoordinate& getCartesian() const;
        const CoordinateConversionService::PolarCoordinate& getPolar() const;

        // Setters (primarily for internal use by repository/manager to update fields)
        void setId(int newId);
        void setLabel(const std::string& newLabel);
        void setTimestamp(std::chrono::system_clock::time_point newTimestamp);
        void setCartesian(const CoordinateConversionService::CartesianCoordinate& newCartesian);
        void setPolar(const CoordinateConversionService::PolarCoordinate& newPolar);
    };

    // Manages the business logic for creating, modifying, deleting, and viewing coordinate groups.
    class CoordinateGroupManager {
    public:
        // Constructor with dependency injection for repository and converter.
        CoordinateGroupManager(DatabaseService::CoordinateGroupRepository& repository,
                               CoordinateConversionService::CoordinateConverter& converter);

        // Creates a new coordinate group, converting from Cartesian input.
        CoordinateGroup createGroupFromCartesian(const std::string& label,
                                                 const CoordinateConversionService::CartesianCoordinate& sourceCartesian);

        // Creates a new coordinate group, converting from Polar input.
        CoordinateGroup createGroupFromPolar(const std::string& label,
                                             const CoordinateConversionService::PolarCoordinate& sourcePolar);

        // Modifies an existing coordinate group, updating with new Cartesian input.
        CoordinateGroup modifyGroupWithCartesian(int id,
                                                 const std::string& newLabel,
                                                 const CoordinateConversionService::CartesianCoordinate& newSourceCartesian);

        // Modifies an existing coordinate group, updating with new Polar input.
        CoordinateGroup modifyGroupWithPolar(int id,
                                             const std::string& newLabel,
                                             const CoordinateConversionService::PolarCoordinate& newSourcePolar);

        // Deletes a coordinate group by its unique ID.
        bool deleteGroup(int id);

        // Retrieves all stored coordinate groups.
        std::vector<CoordinateGroup> getAllGroups();

        // Retrieves coordinate groups that match a specific label.
        std::vector<CoordinateGroup> getGroupsByLabel(const std::string& label);

        // Retrieves a specific coordinate group by its unique ID.
        std::optional<CoordinateGroup> getGroupById(int id);

    private:
        DatabaseService::CoordinateGroupRepository& repository_;
        CoordinateConversionService::CoordinateConverter& converter_;
    };

} // namespace CoordinateGroupManagementService

// Namespace representing the Database Microservice
namespace DatabaseService {

    // Manages the connection to the underlying MySQL database.
    class DatabaseConnection {
    public:
        // Constructor to initialize connection parameters.
        DatabaseConnection(const std::string& host, const std::string& user,
                           const std::string& password, const std::string& dbName);

        // Establishes a connection to the database.
        bool connect();

        // Closes the database connection.
        void disconnect();

        // Checks if the database connection is currently active.
        bool isConnected() const;

        // Provides access to the native database connection handle (e.g., MYSQL* for MySQL C API).
        void* getNativeConnectionHandle();

    private:
        std::string host_;
        std::string user_;
        std::string password_;
        std::string dbName_;
        void* mysqlHandle_; // Placeholder for the actual MySQL connection handle
        bool connected_;
    };

    // Provides an abstraction layer for CRUD operations on CoordinateGroup objects in the database.
    class CoordinateGroupRepository {
    public:
        // Constructor with dependency injection for the database connection.
        CoordinateGroupRepository(DatabaseConnection& connection);

        // Saves a new CoordinateGroup to the database.
        // The 'group' object's ID and timestamp will be updated upon successful insertion.
        int save(CoordinateGroupManagementService::CoordinateGroup& group);

        // Updates an existing CoordinateGroup in the database.
        bool update(const CoordinateGroupManagementService::CoordinateGroup& group);

        // Removes a CoordinateGroup from the database by its ID.
        bool remove(int id);

        // Retrieves all CoordinateGroups from the database.
        std::vector<CoordinateGroupManagementService::CoordinateGroup> findAll();

        // Retrieves CoordinateGroups from the database that match a specific label.
        std::vector<CoordinateGroupManagementService::CoordinateGroup> findByLabel(const std::string& label);

        // Retrieves a single CoordinateGroup from the database by its unique ID.
        std::optional<CoordinateGroupManagementService::CoordinateGroup> findById(int id);

    private:
        DatabaseConnection& connection_;
    };

} // namespace DatabaseService