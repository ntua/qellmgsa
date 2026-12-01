#pragma once

// Standard library includes
#include <string>   // For std::string
#include <vector>   // For std::vector
#include <optional> // For std::optional, used for methods that might not return a value
#include <cmath>    // For mathematical operations in coordinate conversions (conceptual, no implementation here)

// Forward declarations for cross-namespace dependencies.
// This allows classes in one namespace to refer to classes in another
// without requiring the full definition of the referred class at that point,
// which helps manage circular dependencies and compilation times.
namespace PersistenceService {
    class DCCRepo; // Declares the existence of DCCRepo in PersistenceService namespace.
                   // This is needed by CoordinateService::CoordManager.
}

// Namespace representing the CoordinateService microservice.
// This service is responsible for managing coordinate data, conversions,
// and the core business logic related to coordinate groups.
namespace CoordinateService {

    // Class: CartesianCoord
    // Represents a point in a 2D Cartesian coordinate system with x and y components.
    class CartesianCoord {
    public:
        double x; // The x-coordinate value.
        double y; // The y-coordinate value.

        // Constructor to initialize Cartesian coordinates.
        CartesianCoord(double x_val, double y_val);

        // No method bodies are provided as per the instructions.
        // Getters could be added here if direct public access to members was not desired.
    };

    // Class: PolarCoord
    // Represents a point in a 2D Polar coordinate system with radial distance (r) and angle (theta).
    class PolarCoord {
    public:
        double r;     // The radial distance from the origin.
        double theta; // The angle (in radians) from the positive x-axis.

        // Constructor to initialize Polar coordinates.
        PolarCoord(double r_val, double theta_val);

        // No method bodies are provided as per the instructions.
    };

    // Class: CoordConverter
    // A utility class providing static methods for converting between Cartesian and Polar coordinate systems.
    // This encapsulates the conversion logic, adhering to the single responsibility principle.
    class CoordConverter {
    public:
        // Converts Cartesian coordinates to their equivalent Polar coordinates.
        static PolarCoord convertCartesianToPolar(const CartesianCoord& cartesian);

        // Converts Polar coordinates to their equivalent Cartesian coordinates.
        static CartesianCoord convertPolarToCartesian(const PolarCoord& polar);
    };

    // Class: CoordGroup
    // Represents a complete coordinate group, encapsulating both Cartesian and Polar
    // representations along with metadata required for storage and identification.
    class CoordGroup {
    public:
        int id;                // Unique auto-generated identifier, typically from the database.
        std::string label;     // User-defined string label for easy identification.
        std::string timestamp; // Automatically assigned timestamp (e.g., creation or last update time).
        CartesianCoord cartesian; // The Cartesian representation of the coordinate group.
        PolarCoord polar;         // The Polar representation of the coordinate group.

        // Constructor for creating a new coordinate group.
        // 'id' and 'timestamp' are expected to be assigned by the persistence layer upon saving.
        CoordGroup(const std::string& label_val, const CartesianCoord& cartesian_val, const PolarCoord& polar_val);

        // Constructor for reconstructing a coordinate group retrieved from the database,
        // where all attributes including ID and timestamp are already known.
        CoordGroup(int id_val, const std::string& label_val, const std::string& timestamp_val,
                   const CartesianCoord& cartesian_val, const PolarCoord& polar_val);

        // Methods to modify specific details of the coordinate group.
        // 'id' and 'timestamp' are typically managed by the persistence layer and not directly modified by users.
        void setLabel(const std::string& new_label);
        void setCartesian(const CartesianCoord& new_cartesian);
        void setPolar(const PolarCoord& new_polar);
    };

    // Class: CoordManager
    // The primary business logic component within the CoordinateService microservice.
    // It orchestrates operations like creating, converting, retrieving, modifying, and deleting
    // coordinate groups, interacting with the persistence layer as needed.
    class CoordManager {
    private:
        // Dependency on the PersistenceService's repository.
        // This demonstrates dependency injection for loose coupling between services.
        PersistenceService::DCCRepo& dcc_repo;

    public:
        // Constructor that injects the persistence repository dependency.
        CoordManager(PersistenceService::DCCRepo& repo);

        // Creates a new coordinate group from Cartesian input, automatically converts it to Polar,
        // and then stores it using the persistence service. Returns the ID of the new group.
        int createCoordGroupFromCartesian(const std::string& label, double x, double y);

        // Creates a new coordinate group from Polar input, automatically converts it to Cartesian,
        // and then stores it using the persistence service. Returns the ID of the new group.
        int createCoordGroupFromPolar(const std::string& label, double r, double theta);

        // Retrieves a coordinate group by its unique identifier.
        // Returns an std::optional<CoordGroup>, which will be empty if no group is found.
        std::optional<CoordGroup> getCoordGroupById(int id);

        // Retrieves all coordinate groups that match a given user-defined label.
        // Returns a vector of matching CoordGroup objects.
        std::vector<CoordGroup> getCoordGroupsByLabel(const std::string& label);

        // Retrieves all stored coordinate groups from the persistence layer.
        // Returns a vector containing all CoordGroup objects.
        std::vector<CoordGroup> getAllCoordGroups();

        // Updates an existing coordinate group in the persistence layer.
        // The group is identified by its 'id' attribute.
        void updateCoordGroup(const CoordGroup& group);

        // Deletes a coordinate group from the persistence layer by its unique identifier.
        void deleteCoordGroup(int id);
    };

} // namespace CoordinateService

// Namespace representing the PersistenceService microservice.
// This service is solely responsible for handling data storage and retrieval
// operations with the MySQL database.
namespace PersistenceService {

    // Class: DCCRepo
    // The Data Access Object (DAO) for the PersistenceService microservice.
    // It provides an abstraction layer over the underlying MySQL database,
    // handling all CRUD (Create, Retrieve, Update, Delete) operations for CoordGroup entities.
    class DCCRepo {
    public:
        // Constructor for DCCRepo, conceptually handles database connection setup.
        DCCRepo();

        // Saves a new CoordinateService::CoordGroup to the database.
        // Returns the auto-generated unique identifier (ID) assigned by the database.
        int save(const CoordinateService::CoordGroup& group);

        // Finds and retrieves a CoordinateService::CoordGroup by its unique ID.
        // Returns an std::optional<CoordinateService::CoordGroup>, which is empty if no group is found.
        std::optional<CoordinateService::CoordGroup> findById(int id);

        // Finds and retrieves all CoordinateService::CoordGroup entities that match a specific label.
        // Returns a vector of matching CoordGroup objects.
        std::vector<CoordinateService::CoordGroup> findByLabel(const std::string& label);

        // Retrieves all CoordinateService::CoordGroup entities currently stored in the database.
        // Returns a vector containing all stored CoordGroup objects.
        std::vector<CoordinateService::CoordGroup> findAll();

        // Updates an existing CoordinateService::CoordGroup in the database.
        // The group is identified by its 'id' attribute.
        void update(const CoordinateService::CoordGroup& group);

        // Removes a CoordinateService::CoordGroup from the database by its unique ID.
        void remove(int id);
    };

} // namespace PersistenceService