#ifndef DCC_APPLICATION_CLASS_DIAGRAM_HPP
#define DCC_APPLICATION_CLASS_DIAGRAM_HPP

#include <string>
#include <vector>
#include <optional>
#include <chrono>
// Note: <cmath> would be used for actual conversion logic (e.g., M_PI, std::sqrt, std::atan2),
// but is not strictly needed in the header for declarations only.

// Forward declarations for cross-namespace dependencies
// These are needed because CoordinateServiceManager depends on ConversionServiceConverter,
// and ConversionServiceConverter's methods use ConversionServiceCartesianCoordinate and ConversionServicePolarCoordinate.
namespace ConversionService {
    class ConversionServiceCartesianCoordinate;
    class ConversionServicePolarCoordinate;
    class ConversionServiceConverter;
} // namespace ConversionService

// Microservice 1: ConversionService
// This namespace encapsulates the functionality related to coordinate type conversions.
namespace ConversionService {

    // Represents a Cartesian coordinate (x, y) for conversion operations.
    class ConversionServiceCartesianCoordinate {
    private:
        double m_x;
        double m_y;

    public:
        // Constructor to initialize Cartesian coordinates.
        ConversionServiceCartesianCoordinate(double x, double y);

        // Getters for x and y components.
        double getX() const;
        double getY() const;
    };

    // Represents a Polar coordinate (r, theta) for conversion operations.
    class ConversionServicePolarCoordinate {
    private:
        double m_r;       // Radius
        double m_theta;   // Angle in radians

    public:
        // Constructor to initialize Polar coordinates.
        ConversionServicePolarCoordinate(double r, double theta);

        // Getters for r and theta components.
        double getR() const;
        double getTheta() const;
    };

    // Provides methods for converting between Cartesian and Polar coordinate types.
    class ConversionServiceConverter {
    public:
        // Converts a Cartesian coordinate to its Polar equivalent.
        ConversionServicePolarCoordinate convertToPolar(
            const ConversionServiceCartesianCoordinate& cartesian
        );

        // Converts a Polar coordinate to its Cartesian equivalent.
        ConversionServiceCartesianCoordinate convertToCartesian(
            const ConversionServicePolarCoordinate& polar
        );
    };

} // namespace ConversionService

// Microservice 2: CoordinateService
// This namespace manages the lifecycle of coordinate groups, including storage, retrieval,
// modification, and deletion, and orchestrates with the ConversionService for conversions.
namespace CoordinateService {

    // Represents a Cartesian coordinate (x, y) within the CoordinateService domain.
    // Includes setters as these coordinates can be modified as part of a CoordinateGroup.
    class CoordinateServiceCartesianCoordinate {
    private:
        double m_x;
        double m_y;

    public:
        // Constructor to initialize Cartesian coordinates.
        CoordinateServiceCartesianCoordinate(double x, double y);

        // Getters for x and y components.
        double getX() const;
        double getY() const;

        // Setters for x and y components, allowing modification.
        void setX(double x);
        void setY(double y);
    };

    // Represents a Polar coordinate (r, theta) within the CoordinateService domain.
    // Includes setters as these coordinates can be modified as part of a CoordinateGroup.
    class CoordinateServicePolarCoordinate {
    private:
        double m_r;       // Radius
        double m_theta;   // Angle in radians

    public:
        // Constructor to initialize Polar coordinates.
        CoordinateServicePolarCoordinate(double r, double theta);

        // Getters for r and theta components.
        double getR() const;
        double getTheta() const;

        // Setters for r and theta components, allowing modification.
        void setR(double r);
        void setTheta(double theta);
    };

    // Represents a complete group of coordinates, including both Cartesian and Polar forms,
    // along with metadata for persistent storage.
    class CoordinateServiceCoordinateGroup {
    private:
        int m_id;                                       // Unique auto-generated identifier (from DB)
        std::string m_label;                            // User-defined string label
        std::chrono::system_clock::time_point m_timestamp; // Automatically assigned timestamp (from DB)
        CoordinateServiceCartesianCoordinate m_cartesian; // Cartesian representation
        CoordinateServicePolarCoordinate m_polar;         // Polar representation

    public:
        // Constructor for creating a new group before persistence.
        // ID and timestamp will be assigned by the repository/manager.
        CoordinateServiceCoordinateGroup(
            const std::string& label,
            const CoordinateServiceCartesianCoordinate& cartesian,
            const CoordinateServicePolarCoordinate& polar
        );

        // Constructor for reconstructing a group retrieved from the database.
        CoordinateServiceCoordinateGroup(
            int id,
            const std::string& label,
            const std::chrono::system_clock::time_point& timestamp,
            const CoordinateServiceCartesianCoordinate& cartesian,
            const CoordinateServicePolarCoordinate& polar
        );

        // Getters for all attributes.
        int getId() const;
        const std::string& getLabel() const;
        const std::chrono::system_clock::time_point& getTimestamp() const;
        const CoordinateServiceCartesianCoordinate& getCartesian() const;
        const CoordinateServicePolarCoordinate& getPolar() const;

        // Setters for attributes that can be modified or are assigned post-creation.
        void setId(int id); // Typically set by the repository after initial save.
        void setLabel(const std::string& label);
        void setTimestamp(const std::chrono::system_clock::time_point& timestamp); // Typically set by the repository.
        void setCartesian(const CoordinateServiceCartesianCoordinate& cartesian);
        void setPolar(const CoordinateServicePolarCoordinate& polar);
    };

    // Handles persistent storage operations for CoordinateServiceCoordinateGroup objects,
    // abstracting interaction with the MySQL database.
    class CoordinateServiceRepository {
    public:
        // Stores a new coordinate group in the database.
        // The group's ID and timestamp will be updated upon successful save.
        int save(CoordinateServiceCoordinateGroup& group);

        // Updates an existing coordinate group in the database based on its ID.
        void update(const CoordinateServiceCoordinateGroup& group);

        // Retrieves a coordinate group by its unique integer identifier.
        std::optional<CoordinateServiceCoordinateGroup> findById(int id);

        // Retrieves a coordinate group by its user-defined string label.
        std::optional<CoordinateServiceCoordinateGroup> findByLabel(const std::string& label);

        // Retrieves and returns all stored coordinate groups.
        std::vector<CoordinateServiceCoordinateGroup> findAll();

        // Deletes a coordinate group from the database using its unique identifier.
        void deleteById(int id);
    };

    // Manages the business logic for coordinate group operations.
    // It orchestrates interactions between the repository and the conversion service.
    class CoordinateServiceManager {
    private:
        CoordinateServiceRepository& m_repository; // Dependency on the repository for persistence.
        // Dependency on the ConversionService for coordinate conversions.
        ConversionService::ConversionServiceConverter& m_converter;

    public:
        // Constructor for the manager, injecting its dependencies.
        CoordinateServiceManager(
            CoordinateServiceRepository& repository,
            ConversionService::ConversionServiceConverter& converter
        );

        // Creates a new coordinate group from a Cartesian input, converts it to Polar,
        // and stores the complete group.
        CoordinateServiceCoordinateGroup createCoordinateGroupFromCartesian(
            const std::string& label,
            const CoordinateServiceCartesianCoordinate& cartesian
        );

        // Creates a new coordinate group from a Polar input, converts it to Cartesian,
        // and stores the complete group.
        CoordinateServiceCoordinateGroup createCoordinateGroupFromPolar(
            const std::string& label,
            const CoordinateServicePolarCoordinate& polar
        );

        // Retrieves a coordinate group using its user-defined label.
        std::optional<CoordinateServiceCoordinateGroup> retrieveByLabel(const std::string& label);

        // Retrieves all coordinate groups currently stored in the system.
        std::vector<CoordinateServiceCoordinateGroup> retrieveAll();

        // Modifies an existing coordinate group identified by its ID.
        // Allows updating the label, Cartesian values, or Polar values.
        // If a coordinate type is updated, the other type is automatically re-calculated.
        void modifyCoordinateGroup(
            int id,
            std::optional<std::string> newLabel,
            std::optional<CoordinateServiceCartesianCoordinate> newCartesian,
            std::optional<CoordinateServicePolarCoordinate> newPolar
        );

        // Deletes a coordinate group from the system using its unique identifier.
        void deleteCoordinateGroup(int id);
    };

} // namespace CoordinateService

#endif // DCC_APPLICATION_CLASS_DIAGRAM_HPP