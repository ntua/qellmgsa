#ifndef DCC_CLASS_DIAGRAM_HPP
#define DCC_CLASS_DIAGRAM_HPP

#include <string>
#include <vector>
// Potentially <chrono> for timestamp, but std::string is used for simplicity as per initial thought.

// Forward declarations for cross-namespace dependencies
namespace Data {
    class DataCoordinateGroup;
    class DataDatabaseManager;
}

namespace Business {
    class BusinessCartesianCoordinate;
    class BusinessPolarCoordinate;
    class BusinessCoordinateGroup;
    class BusinessService;
}

namespace Presentation {
    class PresentationController;
    class PresentationGUI;
}

// Data Layer
namespace Data {

    // Represents a coordinate group as stored in the database.
    // Corresponds to the CoordinateGroup entity in the ERD (SRS 3.2.1).
    class DataCoordinateGroup {
    public:
        // Attributes
        int id; // Auto-generated unique primary key
        std::string timestamp; // Automatically assigned date and time of group creation
        std::string label; // Unique user-defined label for identification
        double cartesianX;
        double cartesianY;
        double polarR;
        double polarTheta;

        // Constructors
        DataCoordinateGroup();
        DataCoordinateGroup(int id, const std::string& timestamp, const std::string& label,
                            double cartesianX, double cartesianY, double polarR, double polarTheta);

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

    // Manages database connection and CRUD operations for DataCoordinateGroup objects.
    // Interacts with the MySQL database as specified in SRS 3.2.2.
    class DataDatabaseManager {
    public:
        // Attributes for database connection
        std::string dbHost;
        std::string dbUser;
        std::string dbPassword;
        std::string dbName;

        // Constructors
        DataDatabaseManager(const std::string& host, const std::string& user,
                            const std::string& password, const std::string& db);

        // Methods for database operations
        bool connect();
        void disconnect();
        bool insertCoordinateGroup(const DataCoordinateGroup& group);
        bool updateCoordinateGroup(const DataCoordinateGroup& group);
        bool deleteCoordinateGroup(int id);
        std::vector<DataCoordinateGroup> getAllCoordinateGroups();
        DataCoordinateGroup getCoordinateGroupById(int id); // Returns a default/empty group if not found
        std::vector<DataCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
    };

} // namespace Data

// Business Layer
namespace Business {

    // Represents Cartesian coordinates (x, y).
    class BusinessCartesianCoordinate {
    public:
        // Attributes
        double x;
        double y;

        // Constructors
        BusinessCartesianCoordinate();
        BusinessCartesianCoordinate(double xVal, double yVal);

        // Getters
        double getX() const;
        double getY() const;

        // Setters
        void setX(double xVal);
        void setY(double yVal);
    };

    // Represents Polar coordinates (r, theta).
    class BusinessPolarCoordinate {
    public:
        // Attributes
        double r;
        double theta; // Angle in radians

        // Constructors
        BusinessPolarCoordinate();
        BusinessPolarCoordinate(double rVal, double thetaVal);

        // Getters
        double getR() const;
        double getTheta() const;

        // Setters
        void setR(double rVal);
        void setTheta(double thetaVal);
    };

    // Represents a complete coordinate group with both Cartesian and Polar forms, and a label.
    // This is the business object used for application logic.
    class BusinessCoordinateGroup {
    public:
        // Attributes
        int id; // 0 for new groups, actual ID for existing ones
        std::string timestamp;
        std::string label;
        BusinessCartesianCoordinate cartesian; // Composition
        BusinessPolarCoordinate polar;         // Composition

        // Constructors
        BusinessCoordinateGroup();
        BusinessCoordinateGroup(const std::string& label,
                                const BusinessCartesianCoordinate& cartesianCoord,
                                const BusinessPolarCoordinate& polarCoord);
        BusinessCoordinateGroup(int id, const std::string& timestamp, const std::string& label,
                                const BusinessCartesianCoordinate& cartesianCoord,
                                const BusinessPolarCoordinate& polarCoord);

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
    };

    // Utility class for converting between Cartesian and Polar coordinates.
    class BusinessCoordinateConverter {
    public:
        // Static methods for conversion
        static BusinessPolarCoordinate cartesianToPolar(const BusinessCartesianCoordinate& cartesian);
        static BusinessCartesianCoordinate polarToCartesian(const BusinessPolarCoordinate& polar);
    };

    // Provides business logic and orchestrates data access.
    // Implements the core use cases (SRS 3.1).
    class BusinessService {
    public:
        // Attributes
        Data::DataDatabaseManager& dataManager; // Association with Data layer

        // Constructors
        BusinessService(Data::DataDatabaseManager& manager);

        // Methods corresponding to use cases
        // Input can be Cartesian OR Polar, the service will convert to the other using BusinessCoordinateConverter.
        // Pointers allow passing nullptr if one type is not provided.
        bool createCoordinateGroup(const std::string& label,
                                   const BusinessCartesianCoordinate* cartesianInput,
                                   const BusinessPolarCoordinate* polarInput);
        bool modifyCoordinateGroup(int id, const std::string& newLabel,
                                   const BusinessCartesianCoordinate* newCartesianInput,
                                   const BusinessPolarCoordinate* newPolarInput);
        bool deleteCoordinateGroup(int id);
        std::vector<BusinessCoordinateGroup> getAllCoordinateGroups();
        std::vector<BusinessCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
    };

} // namespace Business

// Presentation Layer
namespace Presentation {

    // Handles user interactions and displays information.
    // This is a conceptual C++ class representing the GUI, as the SRS mentions Java Swing.
    class PresentationGUI {
    public:
        // Attributes (e.g., pointers to UI elements, though not detailed here)
        PresentationController& controller; // Association with Controller

        // Constructors
        PresentationGUI(PresentationController& ctrl);

        // Methods for UI operations
        void initGUI();
        void run(); // Main loop for GUI application
        void displayCoordinateGroups(const std::vector<Business::BusinessCoordinateGroup>& groups);
        void displayErrorMessage(const std::string& message);
        void displaySuccessMessage(const std::string& message);

        // Methods to simulate user input events (would be actual event handlers in a real GUI)
        void onCreateGroupButtonClicked(const std::string& label,
                                        double val1, double val2, bool isCartesianSource);
        void onModifyGroupButtonClicked(int id, const std::string& newLabel,
                                        double val1, double val2, bool isCartesianSource);
        void onDeleteGroupButtonClicked(int id);
        void onViewAllGroupsButtonClicked();
        void onViewGroupsByLabelButtonClicked(const std::string& label);
    };

    // Acts as a bridge between the GUI and the Business layer.
    // Handles user input, calls business services, and updates the GUI.
    class PresentationController {
    public:
        // Attributes
        Business::BusinessService& businessService; // Association with Business layer
        PresentationGUI* gui; // Association with GUI (pointer to avoid circular dependency in constructor)

        // Constructors
        PresentationController(Business::BusinessService& service);

        // Method to set GUI after controller is constructed (to break circular dependency)
        void setGUI(PresentationGUI* guiInstance);

        // Methods to handle requests from the GUI, translating them for the Business layer
        void createCoordinateGroup(const std::string& label,
                                   double val1, double val2, bool isCartesianSource);
        void modifyCoordinateGroup(int id, const std::string& newLabel,
                                   double val1, double val2, bool isCartesianSource);
        void deleteCoordinateGroup(int id);
        void viewAllCoordinateGroups();
        void viewCoordinateGroupsByLabel(const std::string& label);
    };

} // namespace Presentation

#endif // DCC_CLASS_DIAGRAM_HPP