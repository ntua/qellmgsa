#ifndef DCC_APPLICATION_CLASSES_HPP
#define DCC_APPLICATION_CLASSES_HPP

#include <string>
#include <vector>
#include <chrono> // For timestamp

// --- Data Tier ---
namespace Data {

// Represents a coordinate group as it is stored in the MySQL database.
// This class directly maps to the database table structure.
class DataCoordinateGroup {
public:
    int id; // Unique auto-generated identifier
    std::string label; // User-defined string label
    std::chrono::system_clock::time_point timestamp; // Automatically assigned timestamp
    double cartesianX;
    double cartesianY;
    double polarR;
    double polarTheta;

    // Constructor for creating a new group (ID will be assigned by DB)
    DataCoordinateGroup(const std::string& label, double x, double y, double r, double theta);
    // Constructor for retrieving an existing group from the database
    DataCoordinateGroup(int id, const std::string& label, std::chrono::system_clock::time_point timestamp,
                        double x, double y, double r, double theta);
};

// Manages persistent storage operations for DataCoordinateGroup objects,
// simulating interaction with a MySQL database.
class DataRepository {
public:
    // Saves a new coordinate group to the database.
    // Returns the unique identifier assigned by the database.
    int save(const DataCoordinateGroup& group);

    // Retrieves a coordinate group by its unique identifier.
    DataCoordinateGroup findById(int id);

    // Retrieves coordinate groups by their user-defined string label.
    std::vector<DataCoordinateGroup> findByLabel(const std::string& label);

    // Retrieves all stored coordinate groups.
    std::vector<DataCoordinateGroup> findAll();

    // Updates an existing coordinate group in the database.
    void update(const DataCoordinateGroup& group);

    // Deletes a coordinate group from the database by its unique identifier.
    void deleteById(int id);
};

} // namespace Data

// --- Business Tier ---
namespace Business {

// Forward declarations for Data namespace classes used by BusinessService
namespace Data {
    class DataRepository;
    class DataCoordinateGroup;
}

// Forward declarations for mutual dependency between BusinessCartesianCoordinate and BusinessPolarCoordinate
class BusinessPolarCoordinate;

// Represents a Cartesian coordinate (x, y) within the business logic.
class BusinessCartesianCoordinate {
public:
    double x;
    double y;

    BusinessCartesianCoordinate(double x_val, double y_val);

    // Converts this Cartesian coordinate to its equivalent Polar coordinate.
    BusinessPolarCoordinate toPolar() const;
};

// Represents a Polar coordinate (r, theta) within the business logic.
class BusinessPolarCoordinate {
public:
    double r; // Radius
    double theta; // Angle in radians

    BusinessPolarCoordinate(double r_val, double theta_val);

    // Converts this Polar coordinate to its equivalent Cartesian coordinate.
    BusinessCartesianCoordinate toCartesian() const;
};

// Represents the core domain model of a coordinate group,
// encapsulating both Cartesian and Polar forms and handling conversions.
class BusinessCoordinateGroup {
public:
    int id; // Unique identifier (0 if not yet persisted)
    std::string label; // User-defined label
    std::chrono::system_clock::time_point timestamp; // Creation/last update timestamp

    BusinessCartesianCoordinate cartesian;
    BusinessPolarCoordinate polar;

    // Constructor for creating a new group from Cartesian input.
    // Automatically converts to polar coordinates.
    BusinessCoordinateGroup(const std::string& label, double x, double y);
    // Constructor for creating a new group from Polar input.
    // Automatically converts to cartesian coordinates.
    BusinessCoordinateGroup(const std::string& label, double r, double theta);
    // Constructor for loading an existing group from the data layer.
    BusinessCoordinateGroup(int id, const std::string& label, std::chrono::system_clock::time_point timestamp,
                            double x, double y, double r, double theta);

    // Sets new Cartesian coordinates and automatically updates the polar coordinates.
    void setCartesian(double x, double y);
    // Sets new Polar coordinates and automatically updates the cartesian coordinates.
    void setPolar(double r, double theta);
};

// Provides the core business logic for managing coordinate groups.
// It orchestrates data access and coordinate conversions.
class BusinessService {
public:
    // Constructor for dependency injection of the DataRepository.
    BusinessService(Data::DataRepository& dataRepository);

    // Creates a new coordinate group from Cartesian input.
    BusinessCoordinateGroup createGroup(const std::string& label, double x, double y);
    // Creates a new coordinate group from Polar input.
    BusinessCoordinateGroup createGroup(const std::string& label, double r, double theta);

    // Retrieves a coordinate group by its unique identifier.
    BusinessCoordinateGroup getGroupById(int id);

    // Retrieves coordinate groups by their user-defined label.
    std::vector<BusinessCoordinateGroup> getGroupByLabel(const std::string& label);

    // Retrieves all stored coordinate groups.
    std::vector<BusinessCoordinateGroup> getAllGroups();

    // Modifies an existing coordinate group.
    void modifyGroup(const BusinessCoordinateGroup& group);

    // Deletes a coordinate group by its unique identifier.
    void deleteGroup(int id);

private:
    Data::DataRepository& m_dataRepository; // Reference to the data access layer
};

} // namespace Business

// --- Presentation Tier ---
namespace Presentation {

// Forward declarations for Business namespace classes used by PresentationController
namespace Business {
    class BusinessService;
    class BusinessCoordinateGroup;
}

// Data Transfer Object (DTO) for exchanging coordinate group data with the user interface.
// All attributes are strings to facilitate flexible UI input/output handling.
class PresentationCoordinateGroupDTO {
public:
    std::string id; // Unique identifier (empty for new groups)
    std::string label;
    std::string timestamp; // Formatted timestamp string
    std::string cartesianX;
    std::string cartesianY;
    std::string polarR;
    std::string polarTheta;

    PresentationCoordinateGroupDTO(); // Default constructor
    // Constructor for convenience, typically used when populating from Business layer
    PresentationCoordinateGroupDTO(const std::string& id, const std::string& label, const std::string& timestamp,
                                   const std::string& x, const std::string& y,
                                   const std::string& r, const std::string& theta);
};

// Acts as the interface between the Java Swing frontend and the Business tier.
// It handles data conversion between DTOs and business objects.
class PresentationController {
public:
    // Constructor for dependency injection of the BusinessService.
    PresentationController(Business::BusinessService& businessService);

    // Creates a new coordinate group based on user input from the DTO.
    // Returns a DTO of the newly created group (with assigned ID and timestamp).
    PresentationCoordinateGroupDTO createCoordinateGroup(const PresentationCoordinateGroupDTO& dto);

    // Retrieves a coordinate group by its ID, provided in the DTO.
    PresentationCoordinateGroupDTO retrieveCoordinateGroupById(const std::string& id);

    // Retrieves coordinate groups by their label.
    std::vector<PresentationCoordinateGroupDTO> retrieveCoordinateGroupByLabel(const std::string& label);

    // Retrieves and displays all saved coordinate groups.
    std::vector<PresentationCoordinateGroupDTO> retrieveAllCoordinateGroups();

    // Modifies an existing coordinate group based on updated DTO details.
    void updateCoordinateGroup(const PresentationCoordinateGroupDTO& dto);

    // Deletes a coordinate group by its ID, provided in the DTO.
    void deleteCoordinateGroup(const std::string& id);

private:
    Business::BusinessService& m_businessService; // Reference to the business logic layer

    // Helper methods for converting between Presentation DTOs and Business objects.
    Business::BusinessCoordinateGroup convertToBusiness(const PresentationCoordinateGroupDTO& dto);
    PresentationCoordinateGroupDTO convertToDTO(const Business::BusinessCoordinateGroup& group);
};

} // namespace Presentation

#endif // DCC_APPLICATION_CLASSES_HPP