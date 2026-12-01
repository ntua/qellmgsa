#ifndef DCC_CLASS_DIAGRAM_HPP
#define DCC_CLASS_DIAGRAM_HPP

#include <string>
#include <vector>
// No other standard library headers that define classes directly,
// only types like string and vector.

// Forward declarations for cross-namespace dependencies.
// These are declared in the global scope to ensure visibility across all namespaces
// and to allow classes to reference types from other namespaces without full definitions
// if they are only used as pointers, references, or in method signatures.
// For member variables, the full type definition is needed before the containing class's definition.
// Given the sequential definition of namespaces (Data -> Business -> Presentation),
// explicit global forward declarations are mainly for robustness and clarity,
// as classes in later namespaces can see full definitions of classes in earlier ones.

namespace Data {
    class DataCoordinateGroup;
    class DataDbManager;
}

namespace Business {
    class BusinessCartesianCoordinate;
    class BusinessPolarCoordinate;
    class BusinessCoordinateGroup;
    class BusinessCoordinateConverter;
    class BusinessGroupManager;
}

namespace Presentation {
    class PresentationGuiController;
}


// Data Tier: Responsible for data storage, retrieval, and persistence.
namespace Data {

/**
 * @class DataCoordinateGroup
 * @brief Represents the structure of a coordinate group as stored in the database.
 *
 * This class is a Plain Old Data (POD) equivalent for the Data tier,
 * encapsulating all attributes required for persistence in the database.
 * It serves as a data transfer object between the DataDbManager and the database.
 */
class DataCoordinateGroup {
public:
    // Attributes
    int id;                 ///< Auto-generated unique primary key
    std::string timestamp;  ///< Automatically assigned creation date and time
    std::string label;      ///< Unique user-defined label for identification
    double polar_r;         ///< Polar coordinate radius
    double polar_theta;     ///< Polar coordinate angle (in radians)
    double cartesian_x;     ///< Cartesian coordinate x-value
    double cartesian_y;     ///< Cartesian coordinate y-value

    // Constructors
    DataCoordinateGroup();
    DataCoordinateGroup(int id, const std::string& timestamp, const std::string& label,
                        double polar_r, double polar_theta, double cartesian_x, double cartesian_y);

    // No specific methods other than constructors are typically defined for a pure data container
    // in a class diagram context, as getters/setters are often implied or public members are accessed directly.
};

/**
 * @class DataDbManager
 * @brief Manages database connections and performs CRUD operations on DataCoordinateGroup objects.
 *
 * This class provides the interface for the Business tier to interact with the underlying
 * MySQL database. It abstracts the specifics of database connectivity and SQL operations.
 */
class DataDbManager {
public:
    // Methods for database interaction
    bool connect(const std::string& host, const std::string& user,
                 const std::string& password, const std::string& db_name);
    void disconnect();
    bool insertCoordinateGroup(const DataCoordinateGroup& group);
    bool updateCoordinateGroup(const DataCoordinateGroup& group);
    bool deleteCoordinateGroup(int id);
    std::vector<DataCoordinateGroup> getAllCoordinateGroups();
    std::vector<DataCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
    DataCoordinateGroup getCoordinateGroupById(int id); // Retrieves a single group by its unique ID
};

} // namespace Data


// Business Tier: Contains the core application logic, rules, and operations.
namespace Business {

/**
 * @class BusinessCartesianCoordinate
 * @brief Represents a Cartesian coordinate within the Business tier.
 *
 * This class encapsulates the x and y components of a Cartesian coordinate,
 * used for business logic operations and conversions.
 */
class BusinessCartesianCoordinate {
public:
    // Attributes
    double x; ///< Horizontal position
    double y; ///< Vertical position

    // Constructors
    BusinessCartesianCoordinate();
    BusinessCartesianCoordinate(double x, double y);
};

/**
 * @class BusinessPolarCoordinate
 * @brief Represents a Polar coordinate within the Business tier.
 *
 * This class encapsulates the radius (r) and angle (theta) components of a Polar coordinate,
 * used for business logic operations and conversions.
 */
class BusinessPolarCoordinate {
public:
    // Attributes
    double r;     ///< Radius
    double theta; ///< Angle (in radians)

    // Constructors
    BusinessPolarCoordinate();
    BusinessPolarCoordinate(double r, double theta);
};

/**
 * @class BusinessCoordinateConverter
 * @brief Provides static methods for converting between Cartesian and Polar coordinate systems.
 *
 * This utility class contains the mathematical algorithms for coordinate transformations,
 * centralizing conversion logic for reuse across the Business tier.
 */
class BusinessCoordinateConverter {
public:
    // Static methods for coordinate conversion
    static BusinessPolarCoordinate convertCartesianToPolar(const BusinessCartesianCoordinate& cartesian);
    static BusinessCartesianCoordinate convertPolarToCartesian(const BusinessPolarCoordinate& polar);
};

/**
 * @class BusinessCoordinateGroup
 * @brief Represents a complete coordinate group, including both Cartesian and Polar forms, and a label.
 *
 * This class is the primary data model for coordinate groups within the Business tier.
 * It combines the different coordinate representations with identifying information.
 */
class BusinessCoordinateGroup {
public:
    // Attributes
    int id;                                 ///< Unique ID (typically from database, 0 if not persisted)
    std::string label;                      ///< User-defined label for the group
    BusinessCartesianCoordinate cartesian;  ///< Cartesian representation of the coordinates
    BusinessPolarCoordinate polar;          ///< Polar representation of the coordinates
    std::string timestamp;                  ///< Creation timestamp of the group

    // Constructors
    BusinessCoordinateGroup();
    BusinessCoordinateGroup(int id, const std::string& label,
                            const BusinessCartesianCoordinate& cartesian,
                            const BusinessPolarCoordinate& polar,
                            const std::string& timestamp);
};

/**
 * @class BusinessGroupManager
 * @brief Manages the business logic and operations related to coordinate groups.
 *
 * This class acts as a facade for the Business tier, orchestrating interactions
 * between the Presentation tier and the Data tier. It handles the creation,
 * modification, deletion, and retrieval of coordinate groups, applying business rules
 * and utilizing the coordinate conversion functionality.
 */
class BusinessGroupManager {
private:
    // Aggregation/Composition: BusinessGroupManager uses DataDbManager to persist data.
    Data::DataDbManager db_manager;

public:
    // Constructor
    BusinessGroupManager();

    // Methods for managing coordinate groups (use cases)
    bool createGroup(const std::string& label, double val1, double val2, bool is_cartesian_source);
    bool modifyGroup(int id, const std::string& new_label, double new_val1, double new_val2, bool is_cartesian_source);
    bool deleteGroup(int id);
    std::vector<BusinessCoordinateGroup> viewAllGroups();
    std::vector<BusinessCoordinateGroup> viewGroupsByLabel(const std::string& label);
    BusinessCoordinateGroup getGroupById(int id); // Helper method to retrieve a single group by ID
};

} // namespace Business


// Presentation Tier: Handles user interface and user interaction logic.
namespace Presentation {

/**
 * @class PresentationGuiController
 * @brief Acts as the interface between the GUI (Java Swing) and the Business tier.
 *
 * This class receives user input events from the GUI, translates them into calls
 * to the Business tier, and formats responses or error messages for display
 * back to the user interface. It isolates the GUI specifics from the core business logic.
 */
class PresentationGuiController {
private:
    // Aggregation/Composition: PresentationGuiController uses BusinessGroupManager for business operations.
    Business::BusinessGroupManager group_manager;

public:
    // Constructor
    PresentationGuiController();

    // Methods to handle user actions from the GUI
    void handleCreateGroup(const std::string& label, double val1, double val2, bool is_cartesian_source);
    void handleModifyGroup(int id, const std::string& new_label, double new_val1, double new_val2, bool is_cartesian_source);
    void handleDeleteGroup(int id);
    std::vector<Business::BusinessCoordinateGroup> handleViewAllGroups();
    std::vector<Business::BusinessCoordinateGroup> handleViewGroupsByLabel(const std::string& label);

    // Conceptual methods for interacting with the GUI (e.g., displaying messages)
    // In a real C++ GUI, these would interact with GUI widgets.
    void displayErrorMessage(const std::string& message);
    void displaySuccessMessage(const std::string& message);
    void displayCoordinateGroups(const std::vector<Business::BusinessCoordinateGroup>& groups);
};

} // namespace Presentation

#endif // DCC_CLASS_DIAGRAM_HPP