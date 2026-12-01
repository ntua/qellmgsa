#ifndef DCC_CLASSES_HPP
#define DCC_CLASSES_HPP

#include <string>
#include <vector> // For collections of coordinate groups

// Forward declarations for cross-namespace dependencies
// Data namespace classes
namespace Data {
    class DataCoordinateGroup;
    class DataMySQLRepository;
}

// Business namespace classes
namespace Business {
    class BusinessCartesianCoord;
    class BusinessPolarCoord;
    class BusinessCoordinateGroupEntity;
    class BusinessCoordinateConverter;
    class BusinessDCCService;
}

// Presentation namespace classes
namespace Presentation {
    class PresentationCartesianCoord;
    class PresentationPolarCoord;
    class PresentationCoordinateGroupView;
    class PresentationDCCController;
}

// --- Data Layer ---
namespace Data {

    /**
     * @class DataCoordinateGroup
     * @brief Represents a coordinate group as stored in the MySQL database.
     *        This is a Data Transfer Object (DTO) for persistence.
     */
    class DataCoordinateGroup {
    public:
        int id;
        std::string label;
        std::string timestamp; // Automatically assigned timestamp (e.g., ISO 8601 string)
        double cartesianX;
        double cartesianY;
        double polarR;
        double polarTheta; // Angle in radians

        // Constructor with default values
        DataCoordinateGroup(int id = 0, const std::string& label = "", const std::string& timestamp = "",
                            double cartesianX = 0.0, double cartesianY = 0.0,
                            double polarR = 0.0, double polarTheta = 0.0);

        // Getters
        int getId() const;
        const std::string& getLabel() const;
        const std::string& getTimestamp() const;
        double getCartesianX() const;
        double getCartesianY() const;
        double getPolarR() const;
        double getPolarTheta() const;

        // Setters
        void setId(int newId);
        void setLabel(const std::string& newLabel);
        void setTimestamp(const std::string& newTimestamp);
        void setCartesianX(double newX);
        void setCartesianY(double newY);
        void setPolarR(double newR);
        void setPolarTheta(double newTheta);
    };

    /**
     * @class DataMySQLRepository
     * @brief Manages persistent storage operations for DataCoordinateGroup objects
     *        using a MySQL database. Abstracts database-specific logic.
     */
    class DataMySQLRepository {
    public:
        // CRUD operations for DataCoordinateGroup
        // Saves a new coordinate group and returns its auto-generated ID.
        int save(const DataCoordinateGroup& group);
        // Retrieves a coordinate group by its unique identifier.
        DataCoordinateGroup findById(int id);
        // Retrieves coordinate groups by a user-defined label.
        std::vector<DataCoordinateGroup> findByLabel(const std::string& label);
        // Retrieves all stored coordinate groups.
        std::vector<DataCoordinateGroup> findAll();
        // Updates an existing coordinate group. Returns true on success, false otherwise.
        bool update(const DataCoordinateGroup& group);
        // Deletes a coordinate group by its unique identifier. Returns true on success, false otherwise.
        bool deleteById(int id);
    };

} // namespace Data

// --- Business Layer ---
namespace Business {

    /**
     * @class BusinessCartesianCoord
     * @brief Represents a Cartesian coordinate pair (x, y) in the business logic.
     */
    class BusinessCartesianCoord {
    public:
        double x;
        double y;

        BusinessCartesianCoord(double x = 0.0, double y = 0.0);

        double getX() const;
        void setX(double newX);
        double getY() const;
        void setY(double newY);
    };

    /**
     * @class BusinessPolarCoord
     * @brief Represents a Polar coordinate pair (r, theta) in the business logic.
     */
    class BusinessPolarCoord {
    public:
        double r;
        double theta; // Angle in radians

        BusinessPolarCoord(double r = 0.0, double theta = 0.0);

        double getR() const;
        void setR(double newR);
        double getTheta() const;
        void setTheta(double newTheta);
    };

    /**
     * @class BusinessCoordinateGroupEntity
     * @brief Represents a complete coordinate group (Cartesian and Polar)
     *        as a core domain entity in the business layer.
     */
    class BusinessCoordinateGroupEntity {
    public:
        int id;
        std::string label;
        std::string timestamp;
        BusinessCartesianCoord cartesian;
        BusinessPolarCoord polar;

        BusinessCoordinateGroupEntity(int id = 0, const std::string& label = "", const std::string& timestamp = "",
                                      const BusinessCartesianCoord& cartesian = BusinessCartesianCoord(),
                                      const BusinessPolarCoord& polar = BusinessPolarCoord());

        // Getters
        int getId() const;
        const std::string& getLabel() const;
        const std::string& getTimestamp() const;
        const BusinessCartesianCoord& getCartesian() const;
        const BusinessPolarCoord& getPolar() const;

        // Setters
        void setId(int newId);
        void setLabel(const std::string& newLabel);
        void setTimestamp(const std::string& newTimestamp);
        void setCartesian(const BusinessCartesianCoord& newCartesian);
        void setPolar(const BusinessPolarCoord& newPolar);
    };

    /**
     * @class BusinessCoordinateConverter
     * @brief Provides static utility methods for converting between Cartesian and Polar coordinates.
     */
    class BusinessCoordinateConverter {
    public:
        // Converts Cartesian coordinates to Polar coordinates.
        static BusinessPolarCoord cartesianToPolar(const BusinessCartesianCoord& cartesian);
        // Converts Polar coordinates to Cartesian coordinates.
        static BusinessCartesianCoord polarToCartesian(const BusinessPolarCoord& polar);
    };

    /**
     * @class BusinessDCCService
     * @brief The main service class for the Dummy Coordination Conversion (DCC) application.
     *        Encapsulates core business logic, orchestrates data access, and handles conversions.
     */
    class BusinessDCCService {
    private:
        // Dependency on the Data layer repository for persistence operations
        Data::DataMySQLRepository dataRepository;

    public:
        BusinessDCCService(); // Constructor to initialize dependencies

        // Creates a new coordinate group from Cartesian input, converts to Polar, and stores it.
        BusinessCoordinateGroupEntity createGroupFromCartesian(const std::string& label, const BusinessCartesianCoord& cartesian);
        // Creates a new coordinate group from Polar input, converts to Cartesian, and stores it.
        BusinessCoordinateGroupEntity createGroupFromPolar(const std::string& label, const BusinessPolarCoord& polar);

        // Retrieves a coordinate group by its unique identifier.
        BusinessCoordinateGroupEntity getGroupById(int id);
        // Retrieves coordinate groups by a user-defined label.
        std::vector<BusinessCoordinateGroupEntity> getGroupsByLabel(const std::string& label);
        // Retrieves all stored coordinate groups.
        std::vector<BusinessCoordinateGroupEntity> getAllGroups();

        // Updates an existing coordinate group's details and saves the changes.
        BusinessCoordinateGroupEntity updateGroup(const BusinessCoordinateGroupEntity& group);

        // Deletes a coordinate group by its unique identifier. Returns true on success, false otherwise.
        bool deleteGroup(int id);
    };

} // namespace Business

// --- Presentation Layer ---
namespace Presentation {

    /**
     * @class PresentationCartesianCoord
     * @brief Represents a Cartesian coordinate pair (x, y) for UI input/output.
     */
    class PresentationCartesianCoord {
    public:
        double x;
        double y;

        PresentationCartesianCoord(double x = 0.0, double y = 0.0);

        double getX() const;
        void setX(double newX);
        double getY() const;
        void setY(double newY);
    };

    /**
     * @class PresentationPolarCoord
     * @brief Represents a Polar coordinate pair (r, theta) for UI input/output.
     */
    class PresentationPolarCoord {
    public:
        double r;
        double theta; // Angle in radians

        PresentationPolarCoord(double r = 0.0, double theta = 0.0);

        double getR() const;
        void setR(double newR);
        double getTheta() const;
        void setTheta(double newTheta);
    };

    /**
     * @class PresentationCoordinateGroupView
     * @brief Represents a coordinate group for display in the user interface.
     *        This is a View Model or DTO for the UI.
     */
    class PresentationCoordinateGroupView {
    public:
        int id;
        std::string label;
        std::string timestamp;
        PresentationCartesianCoord cartesian;
        PresentationPolarCoord polar;

        PresentationCoordinateGroupView(int id = 0, const std::string& label = "", const std::string& timestamp = "",
                                        const PresentationCartesianCoord& cartesian = PresentationCartesianCoord(),
                                        const PresentationPolarCoord& polar = PresentationPolarCoord());

        // Getters
        int getId() const;
        const std::string& getLabel() const;
        const std::string& getTimestamp() const;
        const PresentationCartesianCoord& getCartesian() const;
        const PresentationPolarCoord& getPolar() const;

        // Setters
        void setId(int newId);
        void setLabel(const std::string& newLabel);
        void setTimestamp(const std::string& newTimestamp);
        void setCartesian(const PresentationCartesianCoord& newCartesian);
        void setPolar(const PresentationPolarCoord& newPolar);
    };

    /**
     * @class PresentationDCCController
     * @brief Handles user interaction, translates UI requests into calls to the
     *        business layer, and formats responses for display.
     *        Acts as the entry point for the Java Swing frontend.
     */
    class PresentationDCCController {
    private:
        // Dependency on the Business layer service for application logic
        Business::BusinessDCCService businessService;

    public:
        PresentationDCCController(); // Constructor to initialize dependencies

        // Handles UI request to create a group from Cartesian input.
        PresentationCoordinateGroupView createGroupWithCartesian(const std::string& label, double x, double y);
        // Handles UI request to create a group from Polar input.
        PresentationCoordinateGroupView createGroupWithPolar(const std::string& label, double r, double theta);

        // Handles UI request to retrieve a group by ID.
        PresentationCoordinateGroupView getGroupById(int id);
        // Handles UI request to retrieve groups by label.
        std::vector<PresentationCoordinateGroupView> getGroupsByLabel(const std::string& label);
        // Handles UI request to retrieve all groups.
        std::vector<PresentationCoordinateGroupView> getAllGroups();

        // Handles UI request to modify an existing group's details.
        PresentationCoordinateGroupView modifyGroup(int id, const std::string& newLabel,
                                                    double newCartesianX, double newCartesianY,
                                                    double newPolarR, double newPolarTheta);

        // Handles UI request to delete a group. Returns true on success, false otherwise.
        bool deleteGroup(int id);
    };

} // namespace Presentation

#endif // DCC_CLASSES_HPP