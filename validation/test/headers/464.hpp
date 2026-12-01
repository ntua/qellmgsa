#pragma once

#include <string>
#include <vector>
#include <chrono>   // For std::chrono::system_clock::time_point
#include <optional> // For std::optional, C++17 feature

// Forward declarations for cross-namespace dependencies.
// ConversionService needs to know about CoordinateGroupService's data types.
namespace CoordinateGroupService {
    class CoordinateGroupService_Cartesian;
    class CoordinateGroupService_Polar;
    class CoordinateGroupService_CoordinateGroup;
    // No need to forward declare Manager or Repository as ConversionService doesn't directly depend on them.
}

// Microservice 1: Coordinate Group Management Service
namespace CoordinateGroupService {

    // Represents Cartesian coordinates (x, y)
    class CoordinateGroupService_Cartesian {
    public:
        double x;
        double y;

        // Constructor
        CoordinateGroupService_Cartesian(double x_val, double y_val);

        // Getters
        double getX() const;
        double getY() const;
    };

    // Represents Polar coordinates (r, theta)
    class CoordinateGroupService_Polar {
    public:
        double r;
        double theta; // Angle in radians

        // Constructor
        CoordinateGroupService_Polar(double r_val, double theta_val);

        // Getters
        double getR() const;
        double getTheta() const;
    };

    // Represents a complete coordinate group with its metadata,
    // as stored in the database.
    class CoordinateGroupService_CoordinateGroup {
    public:
        int id; // Unique auto-generated identifier
        std::string label; // User-defined string label
        std::chrono::system_clock::time_point timestamp; // Automatically assigned timestamp
        CoordinateGroupService_Cartesian cartesian;
        CoordinateGroupService_Polar polar;

        // Constructor for creating a new group (id and timestamp will be assigned by repository)
        CoordinateGroupService_CoordinateGroup(
            const std::string& label_val,
            const CoordinateGroupService_Cartesian& cartesian_val,
            const CoordinateGroupService_Polar& polar_val);

        // Constructor for retrieving an existing group from the database
        CoordinateGroupService_CoordinateGroup(
            int id_val,
            const std::string& label_val,
            const std::chrono::system_clock::time_point& timestamp_val,
            const CoordinateGroupService_Cartesian& cartesian_val,
            const CoordinateGroupService_Polar& polar_val);

        // Setters (used by repository or manager to update internal state)
        void setId(int newId);
        void setTimestamp(const std::chrono::system_clock::time_point& newTimestamp);
        void setLabel(const std::string& newLabel);
        void setCartesian(const CoordinateGroupService_Cartesian& newCartesian);
        void setPolar(const CoordinateGroupService_Polar& newPolar);

        // Getters
        int getId() const;
        const std::string& getLabel() const;
        const std::chrono::system_clock::time_point& getTimestamp() const;
        const CoordinateGroupService_Cartesian& getCartesian() const;
        const CoordinateGroupService_Polar& getPolar() const;
    };

    // Handles persistent storage operations for CoordinateGroupService_CoordinateGroup objects.
    // Interacts directly with the MySQL database.
    class CoordinateGroupService_Repository {
    public:
        // Constructor (e.g., takes database connection details)
        CoordinateGroupService_Repository(const std::string& dbConnectionString);

        // Stores a new coordinate group or updates an existing one.
        // If group.id is 0, it's an insert; otherwise, it's an update.
        // The method updates the 'id' and 'timestamp' fields of the passed group object for new inserts.
        bool save(CoordinateGroupService_CoordinateGroup& group);

        // Retrieves a coordinate group by its unique identifier.
        std::optional<CoordinateGroupService_CoordinateGroup> findById(int id) const;

        // Retrieves all coordinate groups matching a given label.
        std::vector<CoordinateGroupService_CoordinateGroup> findByLabel(const std::string& label) const;

        // Retrieves all stored coordinate groups.
        std::vector<CoordinateGroupService_CoordinateGroup> findAll() const;

        // Deletes a coordinate group by its unique identifier.
        bool remove(int id);

        // Explicitly updates an existing coordinate group.
        bool update(const CoordinateGroupService_CoordinateGroup& group);
    };

    // Manages the business logic for coordinate groups, orchestrating interactions
    // between the repository and the conversion service. This is the main interface
    // for clients of the Coordinate Group Service.
    class CoordinateGroupService_Manager {
    public:
        // Dependency injection for repository and converter to ensure loose coupling.
        CoordinateGroupService_Manager(
            CoordinateGroupService_Repository& repo,
            ConversionService::ConversionService_Converter& converter);

        // Functional Requirements Implementation:

        // Coordinate Group Creation:
        // Creates a new coordinate group from Cartesian input, converts to Polar, and stores it.
        std::optional<CoordinateGroupService_CoordinateGroup> createGroupFromCartesian(
            const std::string& label,
            const CoordinateGroupService_Cartesian& cartesian);

        // Creates a new coordinate group from Polar input, converts to Cartesian, and stores it.
        std::optional<CoordinateGroupService_CoordinateGroup> createGroupFromPolar(
            const std::string& label,
            const CoordinateGroupService_Polar& polar);

        // Coordinate Group Retrieval:
        // Retrieves a specific coordinate group by its ID.
        std::optional<CoordinateGroupService_CoordinateGroup> getGroupById(int id) const;

        // Retrieves all coordinate groups matching a given label.
        std::vector<CoordinateGroupService_CoordinateGroup> getGroupsByLabel(const std::string& label) const;

        // Retrieves all stored coordinate groups.
        std::vector<CoordinateGroupService_CoordinateGroup> getAllGroups() const;

        // Coordinate Group Modification:
        // Modifies the Cartesian values of an existing group, re-converts Polar, and updates.
        bool modifyGroupCartesian(int id, const CoordinateGroupService_Cartesian& newCartesian);

        // Modifies the Polar values of an existing group, re-converts Cartesian, and updates.
        bool modifyGroupPolar(int id, const CoordinateGroupService_Polar& newPolar);

        // Modifies the label of an existing group.
        bool modifyGroupLabel(int id, const std::string& newLabel);

        // Coordinate Group Deletion:
        // Deletes a coordinate group by its ID.
        bool deleteGroup(int id);

    private:
        CoordinateGroupService_Repository& repository;
        ConversionService::ConversionService_Converter& converter;
    };

} // namespace CoordinateGroupService

// Microservice 2: Coordinate Conversion Service
namespace ConversionService {

    // Provides methods for converting between Cartesian and Polar coordinate systems.
    class ConversionService_Converter {
    public:
        // Converts Cartesian coordinates to Polar coordinates.
        CoordinateGroupService::CoordinateGroupService_Polar cartesianToPolar(
            const CoordinateGroupService::CoordinateGroupService_Cartesian& cartesian) const;

        // Converts Polar coordinates to Cartesian coordinates.
        CoordinateGroupService::CoordinateGroupService_Cartesian polarToCartesian(
            const CoordinateGroupService::CoordinateGroupService_Polar& polar) const;
    };

} // namespace ConversionService