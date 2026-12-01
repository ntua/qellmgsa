#ifndef DCC_APPLICATION_CLASSES_HPP
#define DCC_APPLICATION_CLASSES_HPP

#include <string>
#include <vector>
#include <optional> // For std::optional

// Forward declarations for cross-namespace dependencies to avoid circular includes
// and to adhere to header-only class diagram representation.

// Forward declarations for classes within CoordinateConversionService
namespace CoordinateConversionService {
    class CartesianCoordinate;
    class PolarCoordinate;
    class CoordinateConverter;
}

// Forward declarations for classes within PersistenceService
namespace PersistenceService {
    class DatabaseConnection;
    class DatabaseManager;
}

// Forward declarations for classes within CoordinateGroupManagementService
namespace CoordinateGroupManagementService {
    class CoordinateGroup;
    class CoordinateGroupManager;
}

// --- Microservice 1: CoordinateConversionService ---
// This namespace encapsulates classes responsible for handling coordinate data
// and performing conversions between Cartesian and Polar formats.
namespace CoordinateConversionService {

    // Represents a point in Cartesian coordinate system (x, y).
    class CartesianCoordinate {
    public:
        CartesianCoordinate(double x, double y);
        double getX() const;
        double getY() const;

    private:
        double x_;
        double y_;
    };

    // Represents a point in Polar coordinate system (r, theta).
    class PolarCoordinate {
    public:
        PolarCoordinate(double r, double theta);
        double getR() const;
        double getTheta() const;

    private:
        double r_;
        double theta_;
    };

    // Provides static methods for converting between Cartesian and Polar coordinates.
    class CoordinateConverter {
    public:
        static PolarCoordinate convertCartesianToPolar(const CartesianCoordinate& cartesian);
        static CartesianCoordinate convertPolarToCartesian(const PolarCoordinate& polar);
    };

} // namespace CoordinateConversionService

// --- Microservice 2: PersistenceService ---
// This namespace encapsulates classes responsible for database interactions,
// abstracting the underlying data storage (MySQL).
namespace PersistenceService {

    // Manages the connection to the MySQL database.
    class DatabaseConnection {
    public:
        DatabaseConnection(const std::string& connectionString);
        bool connect();
        void disconnect();
        // Placeholder for generic query execution methods.
        // Actual implementation would involve specific SQL query execution.
        // bool executeQuery(const std::string& query);

    private:
        std::string connectionString_;
    };

    // Manages CRUD operations for CoordinateGroup data in the database.
    // It aggregates a DatabaseConnection to perform its operations.
    class DatabaseManager {
    public:
        // Aggregation: DatabaseManager owns a DatabaseConnection instance.
        DatabaseManager(const std::string& dbConnectionString);

        // Inserts a new CoordinateGroup into the database.
        bool insertCoordinateGroup(const CoordinateGroupManagementService::CoordinateGroup& group);
        // Updates an existing CoordinateGroup in the database.
        bool updateCoordinateGroup(const CoordinateGroupManagementService::CoordinateGroup& group);
        // Deletes a CoordinateGroup from the database by its ID.
        bool deleteCoordinateGroup(int id);
        // Retrieves a specific CoordinateGroup by its ID.
        std::optional<CoordinateGroupManagementService::CoordinateGroup> selectCoordinateGroupById(int id);
        // Retrieves all CoordinateGroups from the database.
        std::vector<CoordinateGroupManagementService::CoordinateGroup> selectAllCoordinateGroups();
        // Retrieves CoordinateGroups filtered by a specific label.
        std::vector<CoordinateGroupManagementService::CoordinateGroup> selectCoordinateGroupsByLabel(const std::string& label);

    private:
        DatabaseConnection connection_; // Aggregation
    };

} // namespace PersistenceService

// --- Microservice 3: CoordinateGroupManagementService ---
// This namespace encapsulates classes responsible for the business logic
// related to managing CoordinateGroup entities, including CRUD operations
// and coordinating with conversion and persistence services.
namespace CoordinateGroupManagementService {

    // Represents a collection of coordinates, including both Cartesian and Polar formats,
    // along with a unique label, ID, and timestamp.
    // It composes CartesianCoordinate and PolarCoordinate objects.
    class CoordinateGroup {
    public:
        // Constructor for existing groups retrieved from the database.
        CoordinateGroup(int id, const std::string& label, const std::string& timestamp,
                        const CoordinateConversionService::CartesianCoordinate& cartesian,
                        const CoordinateConversionService::PolarCoordinate& polar);

        // Constructor for new groups, where ID and timestamp are assigned by the database.
        CoordinateGroup(const std::string& label,
                        const CoordinateConversionService::CartesianCoordinate& cartesian,
                        const CoordinateConversionService::PolarCoordinate& polar);

        int getId() const;
        const std::string& getLabel() const;
        const std::string& getTimestamp() const;
        const CoordinateConversionService::CartesianCoordinate& getCartesianCoordinates() const;
        const CoordinateConversionService::PolarCoordinate& getPolarCoordinates() const;

        void setId(int id); // To be set after insertion into DB
        void setTimestamp(const std::string& timestamp); // To be set after insertion into DB
        void setLabel(const std::string& label);
        void setCartesianCoordinates(const CoordinateConversionService::CartesianCoordinate& cartesian);
        void setPolarCoordinates(const CoordinateConversionService::PolarCoordinate& polar);

    private:
        int id_;
        std::string label_;
        std::string timestamp_;
        CoordinateConversionService::CartesianCoordinate cartesianCoords_; // Composition
        CoordinateConversionService::PolarCoordinate polarCoords_;       // Composition
    };

    // Manages the lifecycle and operations of CoordinateGroup entities.
    // It depends on PersistenceService::DatabaseManager for data storage
    // and CoordinateConversionService::CoordinateConverter for coordinate transformations.
    class CoordinateGroupManager {
    public:
        // Dependency/Association: CoordinateGroupManager uses a DatabaseManager instance.
        CoordinateGroupManager(PersistenceService::DatabaseManager& dbManager);

        // Creates a new coordinate group from Cartesian input, converting to Polar.
        std::optional<CoordinateGroup> createCoordinateGroup(const std::string& label,
                                                             const CoordinateConversionService::CartesianCoordinate& sourceCartesian);
        // Creates a new coordinate group from Polar input, converting to Cartesian.
        std::optional<CoordinateGroup> createCoordinateGroup(const std::string& label,
                                                             const CoordinateConversionService::PolarCoordinate& sourcePolar);

        // Modifies an existing coordinate group with new Cartesian values and label.
        bool modifyCoordinateGroup(int id, const std::string& newLabel,
                                   const CoordinateConversionService::CartesianCoordinate& newCartesian);
        // Modifies an existing coordinate group with new Polar values and label.
        bool modifyCoordinateGroup(int id, const std::string& newLabel,
                                   const CoordinateConversionService::PolarCoordinate& newPolar);

        // Deletes a coordinate group by its ID.
        bool deleteCoordinateGroup(int id);
        // Retrieves all coordinate groups.
        std::vector<CoordinateGroup> viewAllCoordinateGroups();
        // Retrieves a specific coordinate group by its ID.
        std::optional<CoordinateGroup> viewCoordinateGroupById(int id);
        // Retrieves coordinate groups filtered by label.
        std::vector<CoordinateGroup> viewCoordinateGroupsByLabel(const std::string& label);

    private:
        PersistenceService::DatabaseManager& dbManager_; // Association (reference)
    };

} // namespace CoordinateGroupManagementService

#endif // DCC_APPLICATION_CLASSES_HPP