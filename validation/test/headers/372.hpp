#ifndef DCC_APPLICATION_HPP
#define DCC_APPLICATION_HPP

#include <string>
#include <vector>

// Forward declarations for cross-namespace dependencies.
// These are needed when a class in one namespace holds a pointer/reference
// to a class in another namespace, and the dependent namespace is defined later.
namespace Data {
    class DataCoordinateGroup;
    class DataCoordinateGroupDAO;
}

namespace Business {
    class BusinessCartesianCoordinate;
    class BusinessPolarCoordinate;
    class BusinessCoordinateGroup;
    class BusinessCoordinateGroupManager;
}

namespace Presentation {
    class PresentationCoordinateGroupDTO;
}

// Data Tier: Responsible for database interactions and data persistence.
namespace Data {

    // DataCoordinateGroup represents a single record of a coordinate group
    // as it is stored in the MySQL database.
    class DataCoordinateGroup {
    public:
        int id;
        std::string label;
        std::string timestamp; // Stored as string, e.g., "YYYY-MM-DD HH:MM:SS"
        double x;
        double y;
        double r;
        double theta;

        DataCoordinateGroup();
        DataCoordinateGroup(int id, const std::string& label, const std::string& timestamp, double x, double y, double r, double theta);

        // Getters
        int getId() const;
        const std::string& getLabel() const;
        const std::string& getTimestamp() const;
        double getX() const;
        double getY() const;
        double getR() const;
        double getTheta() const;

        // Setters (ID and Timestamp are typically managed by the database or business logic upon creation/retrieval)
        void setLabel(const std::string& newLabel);
        void setX(double newX);
        void setY(double newY);
        void setR(double newR);
        void setTheta(double newTheta);
    };

    // DataCoordinateGroupDAO (Data Access Object) defines the interface for
    // CRUD operations on DataCoordinateGroup entities in the database.
    // This is an abstract class to allow for different database implementations.
    class DataCoordinateGroupDAO {
    public:
        virtual ~DataCoordinateGroupDAO() = default;

        // Creates a new coordinate group record in the database and returns its auto-generated ID.
        virtual int create(const DataCoordinateGroup& group) = 0;

        // Retrieves a coordinate group by its unique identifier.
        virtual DataCoordinateGroup retrieveById(int id) = 0;

        // Retrieves coordinate groups by their user-defined string label.
        virtual std::vector<DataCoordinateGroup> retrieveByLabel(const std::string& label) = 0;

        // Retrieves and displays all saved coordinate groups.
        virtual std::vector<DataCoordinateGroup> retrieveAll() = 0;

        // Updates an existing coordinate group record in the database.
        virtual void update(const DataCoordinateGroup& group) = 0;

        // Deletes a coordinate group record from the database by its unique identifier.
        virtual void deleteById(int id) = 0;
    };

} // namespace Data

// Business Tier: Contains the core application logic, coordinate conversions,
// and orchestrates interactions with the Data tier.
namespace Business {

    // BusinessCartesianCoordinate represents Cartesian coordinates (x, y)
    // within the business logic.
    class BusinessCartesianCoordinate {
    public:
        double x;
        double y;

        BusinessCartesianCoordinate(double x = 0.0, double y = 0.0);

        // Getters
        double getX() const;
        double getY() const;

        // Setters
        void setX(double newX);
        void setY(double newY);
    };

    // BusinessPolarCoordinate represents Polar coordinates (r, theta)
    // within the business logic. Theta is typically in radians.
    class BusinessPolarCoordinate {
    public:
        double r;
        double theta; // Angle in radians

        BusinessPolarCoordinate(double r = 0.0, double theta = 0.0);

        // Getters
        double getR() const;
        double getTheta() const;

        // Setters
        void setR(double newR);
        void setTheta(double newTheta);
    };

    // BusinessCoordinateConverter is a utility class for performing
    // conversions between Cartesian and Polar coordinate systems.
    class BusinessCoordinateConverter {
    public:
        // Converts Cartesian coordinates to Polar coordinates.
        static BusinessPolarCoordinate toPolar(const BusinessCartesianCoordinate& cartesian);

        // Converts Polar coordinates to Cartesian coordinates.
        static BusinessCartesianCoordinate toCartesian(const BusinessPolarCoordinate& polar);
    };

    // BusinessCoordinateGroup represents a complete coordinate group
    // as a business entity, encapsulating both Cartesian and Polar forms.
    class BusinessCoordinateGroup {
    public:
        int id; // Unique identifier; -1 for new groups not yet persisted
        std::string label;
        std::string timestamp; // Automatically assigned timestamp upon creation/retrieval
        BusinessCartesianCoordinate cartesian;
        BusinessPolarCoordinate polar;

        BusinessCoordinateGroup(const std::string& label, const BusinessCartesianCoordinate& cartesian, const BusinessPolarCoordinate& polar);
        BusinessCoordinateGroup(int id, const std::string& label, const std::string& timestamp, const BusinessCartesianCoordinate& cartesian, const BusinessPolarCoordinate& polar);

        // Getters
        int getId() const;
        const std::string& getLabel() const;
        const std::string& getTimestamp() const;
        const BusinessCartesianCoordinate& getCartesian() const;
        const BusinessPolarCoordinate& getPolar() const;

        // Setters
        void setLabel(const std::string& newLabel);
        void setCartesian(const BusinessCartesianCoordinate& newCartesian);
        void setPolar(const BusinessPolarCoordinate& newPolar);
        void setId(int newId); // Used when a group is persisted and receives an ID
        void setTimestamp(const std::string& newTimestamp); // Used when a group is retrieved
    };

    // BusinessCoordinateGroupManager handles the primary business logic
    // for managing coordinate groups, including creation, retrieval,
    // modification, and deletion. It interacts with the Data tier.
    class BusinessCoordinateGroupManager {
    private:
        Data::DataCoordinateGroupDAO* dataDAO; // Dependency on the Data Access Object

    public:
        // Constructor injects the Data Access Object.
        BusinessCoordinateGroupManager(Data::DataCoordinateGroupDAO* dao);

        // Creates a new coordinate group from Cartesian input, converts to Polar, and stores it.
        BusinessCoordinateGroup createGroupFromCartesian(const std::string& label, double x, double y);

        // Creates a new coordinate group from Polar input, converts to Cartesian, and stores it.
        BusinessCoordinateGroup createGroupFromPolar(const std::string& label, double r, double theta);

        // Retrieves a coordinate group by its unique identifier.
        BusinessCoordinateGroup retrieveGroupById(int id);

        // Retrieves coordinate groups by their user-defined label.
        std::vector<BusinessCoordinateGroup> retrieveGroupsByLabel(const std::string& label);

        // Retrieves all stored coordinate groups.
        std::vector<BusinessCoordinateGroup> retrieveAllGroups();

        // Updates an existing coordinate group. Handles internal conversions if coordinates change.
        void updateGroup(const BusinessCoordinateGroup& group);

        // Deletes a coordinate group by its unique identifier.
        void deleteGroup(int id);
    };

} // namespace Business

// Presentation Tier: Provides an interface for the frontend (Java Swing)
// to interact with the C++ backend application logic.
namespace Presentation {

    // PresentationCoordinateGroupDTO (Data Transfer Object) is used to
    // transfer coordinate group data between the Presentation tier and the UI.
    // It flattens the coordinate data for easier consumption by the frontend.
    class PresentationCoordinateGroupDTO {
    public:
        int id;
        std::string label;
        double x;
        double y;
        double r;
        double theta;
        std::string timestamp;

        PresentationCoordinateGroupDTO();
        PresentationCoordinateGroupDTO(int id, const std::string& label, double x, double y, double r, double theta, const std::string& timestamp);

        // Getters
        int getId() const;
        const std::string& getLabel() const;
        double getX() const;
        double getY() const;
        double getR() const;
        double getTheta() const;
        const std::string& getTimestamp() const;

        // Setters
        void setLabel(const std::string& newLabel);
        void setX(double newX);
        void setY(double newY);
        void setR(double newR);
        void setTheta(double newTheta);
        void setId(int newId);
        void setTimestamp(const std::string& newTimestamp);
    };

    // PresentationController serves as the main entry point (API) for the
    // Java Swing frontend. It translates UI requests into business operations
    // and converts business entities to DTOs for the UI.
    class PresentationController {
    private:
        Business::BusinessCoordinateGroupManager* groupManager; // Dependency on the Business Logic Manager

    public:
        // Constructor injects the Business Logic Manager.
        PresentationController(Business::BusinessCoordinateGroupManager* manager);

        // Creates a coordinate group from Cartesian input provided by the UI.
        PresentationCoordinateGroupDTO createCoordinateGroupCartesian(const std::string& label, double x, double y);

        // Creates a coordinate group from Polar input provided by the UI.
        PresentationCoordinateGroupDTO createCoordinateGroupPolar(const std::string& label, double r, double theta);

        // Retrieves a coordinate group by its ID, returning a DTO for the UI.
        PresentationCoordinateGroupDTO getCoordinateGroupById(int id);

        // Retrieves coordinate groups by label, returning DTOs for the UI.
        std::vector<PresentationCoordinateGroupDTO> getCoordinateGroupsByLabel(const std::string& label);

        // Retrieves all coordinate groups, returning DTOs for the UI.
        std::vector<PresentationCoordinateGroupDTO> getAllCoordinateGroups();

        // Updates an existing coordinate group based on DTO data from the UI.
        void updateCoordinateGroup(const PresentationCoordinateGroupDTO& dto);

        // Deletes a coordinate group by its ID.
        void deleteCoordinateGroup(int id);
    };

} // namespace Presentation

#endif // DCC_APPLICATION_HPP