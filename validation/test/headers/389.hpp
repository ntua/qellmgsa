#pragma once

#include <string>
#include <vector>
#include <cmath> // For coordinate conversions (e.g., M_PI for theta, sqrt, atan2)
// #include <memory> // Not strictly required by instructions, raw pointers for dependencies are fine.

// Forward declarations for cross-namespace dependencies to avoid circular includes
namespace Data {
    class DataCoordinateGroup;
    class DataDatabaseManager;
}

namespace Business {
    class BusinessCartesianCoordinate;
    class BusinessPolarCoordinate;
    class BusinessCoordinateGroup;
    // BusinessCoordinateConverter uses static methods, so no forward declaration for it as a member.
    class BusinessDCCService;
}

namespace Presentation {
    class PresentationCoordinateInputData;
    class PresentationDCCGUI;
}

// -----------------------------------------------------------------------------
// Namespace: Data - Data Access Layer
// Handles direct interaction with the database (MySQL in this case).
// -----------------------------------------------------------------------------
namespace Data {

    /**
     * @class DataCoordinateGroup
     * @brief Represents a coordinate group as stored in the database.
     *
     * This class holds the raw data attributes for a coordinate group,
     * including its unique ID, timestamp, label, and both Cartesian
     * and Polar coordinate values. It mirrors the database schema.
     */
    class DataCoordinateGroup {
    public:
        int id;
        std::string timestamp;
        std::string label;
        double cartesianX;
        double cartesianY;
        double polarR;
        double polarTheta; // in radians

        DataCoordinateGroup();
        DataCoordinateGroup(int id, const std::string& timestamp, const std::string& label,
                            double cartX, double cartY, double polR, double polTheta);

        // Getters
        int getId() const;
        const std::string& getTimestamp() const;
        const std::string& getLabel() const;
        double getCartesianX() const;
        double getCartesianY() const;
        double getPolarR() const;
        double getPolarTheta() const;

        // Setters
        void setId(int newId);
        void setTimestamp(const std::string& newTimestamp);
        void setLabel(const std::string& newLabel);
        void setCartesianX(double newX);
        void setCartesianY(double newY);
        void setPolarR(double newR);
        void setPolarTheta(double newTheta);
    };

    /**
     * @class DataDatabaseManager
     * @brief Manages database connections and CRUD operations for DataCoordinateGroup objects.
     *
     * This class abstracts the details of connecting to a MySQL database
     * and performing operations like inserting, retrieving, updating, and
     * deleting coordinate groups. It operates directly on DataCoordinateGroup
     * objects.
     */
    class DataDatabaseManager {
    public:
        DataDatabaseManager();
        DataDatabaseManager(const std::string& host, const std::string& user,
                            const std::string& password, const std::string& dbName);

        bool connect();
        void disconnect();
        bool isConnected() const;

        // CRUD operations
        // For create, group's ID might be updated by the database (e.g., auto-increment)
        bool createCoordinateGroup(DataCoordinateGroup& group);
        std::vector<DataCoordinateGroup> readAllCoordinateGroups();
        std::vector<DataCoordinateGroup> readCoordinateGroupByLabel(const std::string& label);
        // Returns a default-constructed DataCoordinateGroup if not found, or throws an exception.
        DataCoordinateGroup readCoordinateGroupById(int id);
        bool updateCoordinateGroup(const DataCoordinateGroup& group);
        bool deleteCoordinateGroup(int id);

    private:
        // Placeholder members for database connection details
        std::string dbHost_;
        std::string dbUser_;
        std::string dbPassword_;
        std::string dbName_;
        bool connected_; // Simulates connection status
        // void* mysqlConnectionHandle_; // Placeholder for an actual database connection handle
    };

} // namespace Data

// -----------------------------------------------------------------------------
// Namespace: Business - Business Logic Layer
// Contains core application logic, coordinate conversion, and validation.
// -----------------------------------------------------------------------------
namespace Business {

    /**
     * @class BusinessCartesianCoordinate
     * @brief Represents a Cartesian coordinate (x, y).
     */
    class BusinessCartesianCoordinate {
    public:
        double x;
        double y;

        BusinessCartesianCoordinate();
        BusinessCartesianCoordinate(double xVal, double yVal);

        // Getters
        double getX() const;
        double getY() const;

        // Setters
        void setX(double newX);
        void setY(double newY);

        std::string toString() const;
    };

    /**
     * @class BusinessPolarCoordinate
     * @brief Represents a Polar coordinate (r, theta).
     */
    class BusinessPolarCoordinate {
    public:
        double r;
        double theta; // in radians

        BusinessPolarCoordinate();
        BusinessPolarCoordinate(double rVal, double thetaVal);

        // Getters
        double getR() const;
        double getTheta() const;

        // Setters
        void setR(double newR);
        void setTheta(double newTheta);

        std::string toString() const;
    };

    /**
     * @class BusinessCoordinateConverter
     * @brief Provides static methods for converting between Cartesian and Polar coordinates.
     *
     * This class is stateless and offers utility functions for coordinate transformations.
     */
    class BusinessCoordinateConverter {
    public:
        static BusinessPolarCoordinate toPolar(const BusinessCartesianCoordinate& cartesian);
        static BusinessCartesianCoordinate toCartesian(const BusinessPolarCoordinate& polar);
    };

    /**
     * @class BusinessCoordinateGroup
     * @brief Represents a coordinate group with both Cartesian and Polar forms, and a label.
     *
     * This is the business object that the business logic layer operates on.
     * It encapsulates the coordinate data and provides methods for validation.
     */
    class BusinessCoordinateGroup {
    public:
        int id; // 0 for new groups, actual ID for existing
        std::string timestamp; // Empty for new groups, filled upon creation/retrieval
        std::string label;
        BusinessCartesianCoordinate cartesian;
        BusinessPolarCoordinate polar;

        BusinessCoordinateGroup();
        BusinessCoordinateGroup(const std::string& label,
                                const BusinessCartesianCoordinate& cart,
                                const BusinessPolarCoordinate& pol);
        BusinessCoordinateGroup(int id, const std::string& timestamp, const std::string& label,
                                const BusinessCartesianCoordinate& cart,
                                const BusinessPolarCoordinate& pol);

        // Getters
        int getId() const;
        const std::string& getTimestamp() const;
        const std::string& getLabel() const;
        const BusinessCartesianCoordinate& getCartesian() const;
        const BusinessPolarCoordinate& getPolar() const;

        // Setters
        void setId(int newId);
        void setTimestamp(const std::string& newTimestamp);
        void setLabel(const std::string& newLabel);
        void setCartesian(const BusinessCartesianCoordinate& newCartesian);
        void setPolar(const BusinessPolarCoordinate& newPolar);

        bool isValid() const; // Basic validation for coordinates and label
        std::string toString() const;
    };

    /**
     * @class BusinessDCCService
     * @brief The main service class for the Dummy Coordinate Converter application.
     *
     * This class implements the core business logic, orchestrating data access
     * through Data::DataDatabaseManager and performing coordinate conversions
     * using BusinessCoordinateConverter. It handles all use cases.
     */
    class BusinessDCCService {
    public:
        // Dependency injection for DataDatabaseManager
        BusinessDCCService(Data::DataDatabaseManager* dbManager);
        // No explicit destructor if dbManager_ ownership is not managed here (raw pointer)
        // ~BusinessDCCService();

        // Use Case: Create Coordinate Group
        // isCartesianSource: true if val1, val2 are Cartesian (x,y), false if Polar (r,theta)
        bool createGroup(const std::string& label, double val1, double val2, bool isCartesianSource);

        // Use Case: Modify Coordinate Group
        bool modifyGroup(int id, const std::string& newLabel, double newVal1, double newVal2, bool isCartesianSource);

        // Use Case: Delete Coordinate Group
        bool deleteGroup(int id);

        // Use Case: View All Coordinate Groups
        std::vector<BusinessCoordinateGroup> getAllGroups();

        // Use Case: View Coordinate Group by Label
        std::vector<BusinessCoordinateGroup> getGroupsByLabel(const std::string& label);

        // Helper for input validation (could be public or private)
        bool validateInput(const std::string& label, double val1, double val2) const;

    private:
        Data::DataDatabaseManager* dbManager_; // Raw pointer for dependency injection
        // BusinessCoordinateConverter is used via static methods, no member needed.
    };

} // namespace Business

// -----------------------------------------------------------------------------
// Namespace: Presentation - Presentation Layer
// Handles user interface interactions and displays results.
// -----------------------------------------------------------------------------
namespace Presentation {

    /**
     * @class PresentationCoordinateInputData
     * @brief A simple data structure to hold user input from the GUI.
     *
     * This class encapsulates the raw input provided by the user
     * for creating or modifying a coordinate group.
     */
    class PresentationCoordinateInputData {
    public:
        std::string label;
        double value1; // x or r
        double value2; // y or theta
        bool isCartesianSource; // true if (value1, value2) are Cartesian

        PresentationCoordinateInputData();
        PresentationCoordinateInputData(const std::string& lbl, double v1, double v2, bool isCart);
    };

    /**
     * @class PresentationDCCGUI
     * @brief Represents the main Graphical User Interface (GUI) for the application.
     *
     * This class handles user interactions, collects input, displays output,
     * and delegates business logic operations to the Business::BusinessDCCService.
     * It is responsible for rendering the GUI elements (buttons, fields, lists).
     */
    class PresentationDCCGUI {
    public:
        // Dependency injection for BusinessDCCService
        PresentationDCCGUI(Business::BusinessDCCService* dccService);
        // No explicit destructor if dccService_ ownership is not managed here (raw pointer)
        // ~PresentationDCCGUI();

        void initGUI(); // Initializes and displays the GUI window

        // Event handlers for GUI actions (simulated by direct method calls)
        void onAddButtonClicked(const PresentationCoordinateInputData& input);
        void onModifyButtonClicked(int selectedId, const PresentationCoordinateInputData& input);
        void onDeleteButtonClicked(int selectedId);
        void onViewAllButtonClicked();
        void onViewByLabelButtonClicked(const std::string& labelFilter);

        // Methods to display feedback to the user
        void displayCoordinateGroups(const std::vector<Business::BusinessCoordinateGroup>& groups);
        void displayErrorMessage(const std::string& message);
        void displaySuccessMessage(const std::string& message);

    private:
        Business::BusinessDCCService* dccService_; // Raw pointer for dependency injection
        // Placeholder members for actual GUI components (e.g., JFrame, JPanel in Java Swing)
        // void* mainFrame_;
        // void* addButton_;
        // void* coordinateListDisplay_;
        // void* labelInputField_;
    };

} // namespace Presentation