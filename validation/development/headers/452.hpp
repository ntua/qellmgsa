#ifndef DCC_APPLICATION_HPP
#define DCC_APPLICATION_HPP

#include <string>
#include <vector>
#include <ctime> // For std::time_t

// The entire application logic for the Dummy Coordination Conversion (DCC)
// is encapsulated within a single microservice, as per the interpretation
// of the "Microservices" architecture for this scope and the instruction
// to use one namespace per microservice.
namespace CoordinateManagementService {

    // Forward declarations for classes to manage potential circular dependencies
    // or to allow pointer/reference usage before full definition.
    class CartesianCoordinate;
    class PolarCoordinate;
    class CoordinateGroup;
    class CoordinateConverter;
    class CoordinateGroupRepository;
    class CoordinateGroupService;

    // --- Data Model Classes ---

    // Represents a coordinate in Cartesian format (x, y).
    class CartesianCoordinate {
    public:
        double x;
        double y;

        // Constructor with default values
        CartesianCoordinate(double x_val = 0.0, double y_val = 0.0);

        // Getters
        double getX() const;
        double getY() const;

        // Setters
        void setX(double x_val);
        void setY(double y_val);
    };

    // Represents a coordinate in Polar format (r, theta).
    // Theta is typically in radians.
    class PolarCoordinate {
    public:
        double r;
        double theta; // Angle in radians

        // Constructor with default values
        PolarCoordinate(double r_val = 0.0, double theta_val = 0.0);

        // Getters
        double getR() const;
        double getTheta() const;

        // Setters
        void setR(double r_val);
        void setTheta(double theta_val);
    };

    // Represents a group of coordinates, including both Cartesian and Polar forms,
    // along with metadata for storage and identification.
    class CoordinateGroup {
    public:
        int id; // Unique auto-generated identifier from the database
        std::string label; // User-defined string label for identification
        std::time_t timestamp; // Automatically assigned creation/last-modified timestamp
        CartesianCoordinate cartesian; // Composition: A CoordinateGroup HAS-A CartesianCoordinate
        PolarCoordinate polar;         // Composition: A CoordinateGroup HAS-A PolarCoordinate

        // Constructor for creating a new group (ID and timestamp will be assigned by repository).
        // The service layer is responsible for ensuring both coordinate types are present after conversion.
        CoordinateGroup(const std::string& label_val,
                        const CartesianCoordinate& cartesian_val,
                        const PolarCoordinate& polar_val);

        // Constructor for retrieving an existing group from the database.
        CoordinateGroup(int id_val, const std::string& label_val, std::time_t timestamp_val,
                        const CartesianCoordinate& cartesian_val,
                        const PolarCoordinate& polar_val);

        // Getters
        int getId() const;
        const std::string& getLabel() const;
        std::time_t getTimestamp() const;
        const CartesianCoordinate& getCartesian() const;
        const PolarCoordinate& getPolar() const;

        // Setters for modifiable attributes (ID and timestamp are typically managed by the system/repository).
        void setLabel(const std::string& new_label);
        void setCartesian(const CartesianCoordinate& new_cartesian);
        void setPolar(const PolarCoordinate& new_polar);

        // Internal setters, primarily used by the repository when saving/retrieving.
        void setId(int new_id);
        void setTimestamp(std::time_t new_timestamp);
    };

    // --- Utility Class for Coordinate Conversions ---

    // Provides static methods to convert between Cartesian and Polar coordinate systems.
    // This class encapsulates the conversion logic.
    class CoordinateConverter {
    public:
        // Converts Cartesian coordinates to Polar coordinates.
        static PolarCoordinate convertCartesianToPolar(const CartesianCoordinate& cartesian);

        // Converts Polar coordinates to Cartesian coordinates.
        static CartesianCoordinate convertPolarToCartesian(const PolarCoordinate& polar);
    };

    // --- Data Access Layer (Repository) ---

    // Handles persistent storage and retrieval of CoordinateGroup objects from a MySQL database.
    // This class abstracts the database interactions.
    class CoordinateGroupRepository {
    public:
        // Constructor (might take database connection parameters in its implementation).
        CoordinateGroupRepository();

        // Saves a new CoordinateGroup to the database.
        // It assigns a unique ID and timestamp, updating the passed group object.
        // Returns the ID of the newly saved group.
        int save(CoordinateGroup& group);

        // Updates an existing CoordinateGroup's details in the database.
        void update(const CoordinateGroup& group);

        // Retrieves a CoordinateGroup by its unique integer identifier.
        CoordinateGroup findById(int id);

        // Retrieves a CoordinateGroup by its user-defined string label.
        CoordinateGroup findByLabel(const std::string& label);

        // Retrieves all stored CoordinateGroup objects from the database.
        std::vector<CoordinateGroup> findAll();

        // Deletes a CoordinateGroup from the database by its unique identifier.
        void deleteById(int id);
    };

    // --- Business Logic Layer (Service) ---

    // Provides the main interface for managing CoordinateGroup objects.
    // It orchestrates operations, applying business rules, and coordinating
    // between the client (frontend) and the data access layer.
    class CoordinateGroupService {
    private:
        // Aggregation: CoordinateGroupService HAS-A (uses) a CoordinateGroupRepository.
        // The repository dependency is typically injected via the constructor.
        CoordinateGroupRepository& repository;

    public:
        // Constructor: Injects the CoordinateGroupRepository dependency.
        CoordinateGroupService(CoordinateGroupRepository& repo);

        // --- Functional Requirements Mapped to Service Methods ---

        // Coordinate Group Creation:
        // Users can create a coordinate group by providing either Cartesian or Polar coordinates.
        // The service handles the conversion to the other type before storing.
        int createCoordinateGroup(const std::string& label, const CartesianCoordinate& cartesian);
        int createCoordinateGroup(const std::string& label, const PolarCoordinate& polar);

        // Coordinate Group Retrieval:
        // Retrieve coordinate groups either by label or view all.
        CoordinateGroup getCoordinateGroupById(int id);
        CoordinateGroup getCoordinateGroupbyLabel(const std::string& label);
        std::vector<CoordinateGroup> getAllCoordinateGroups();

        // Coordinate Group Modification:
        // Select and modify details of a coordinate group (Cartesian or polar values, label).
        // Each method updates a specific aspect of the group.
        void updateCoordinateGroupLabel(int id, const std::string& newLabel);
        void updateCoordinateGroupCartesian(int id, const CartesianCoordinate& newCartesian);
        void updateCoordinateGroupPolar(int id, const PolarCoordinate& newPolar);

        // Coordinate Group Deletion:
        // Delete a coordinate group from the database.
        void deleteCoordinateGroup(int id);
    };

} // namespace CoordinateManagementService

#endif // DCC_APPLICATION_HPP