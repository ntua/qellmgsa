#ifndef DCC_APPLICATION_HPP
#define DCC_APPLICATION_HPP

#include <string>
#include <vector>

// Forward declarations for cross-namespace dependencies
namespace Model {
    class CoordinateGroup;
    class CartesianCoordinate;
    class PolarCoordinate;
    class CoordinateGroupRepository;
}

namespace View {
    class MainApplicationWindow;
    class CoordinateGroupForm;
}

namespace Controller {
    class ApplicationController;
}

// --- Model Namespace ---
namespace Model {

    // Forward declaration for internal dependency within Model namespace
    // This is needed because CartesianCoordinate::toPolar() returns PolarCoordinate
    // and PolarCoordinate::toCartesian() returns CartesianCoordinate.
    // They are mutually dependent.
    class PolarCoordinate;

    class CartesianCoordinate {
    public:
        // Attributes
        double x;
        double y;

        // Methods
        CartesianCoordinate(double x_val = 0.0, double y_val = 0.0);
        PolarCoordinate toPolar() const; // Converts to PolarCoordinate
    };

    class PolarCoordinate {
    public:
        // Attributes
        double r;     // Radius
        double theta; // Angle in radians

        // Methods
        PolarCoordinate(double r_val = 0.0, double theta_val = 0.0);
        CartesianCoordinate toCartesian() const; // Converts to CartesianCoordinate
    };

    class CoordinateGroup {
    public:
        // Attributes
        int id; // Unique auto-generated identifier
        std::string label; // User-defined string label
        std::string timestamp; // Automatically assigned timestamp (e.g., ISO 8601 string)
        CartesianCoordinate cartesian;
        PolarCoordinate polar;

        // Methods
        CoordinateGroup(int id_val = 0, const std::string& label_val = "",
                        const std::string& timestamp_val = "",
                        const CartesianCoordinate& cartesian_val = CartesianCoordinate(),
                        const PolarCoordinate& polar_val = PolarCoordinate());

        // Update methods that handle internal conversion to keep both coordinate types consistent
        void updateFromCartesian(const CartesianCoordinate& newCartesian);
        void updateFromPolar(const PolarCoordinate& newPolar);
    };

    class CoordinateGroupRepository {
    public:
        // Methods for CRUD operations with a MySQL database
        // Note: In a real scenario, these would interact with a MySQL API.
        // For this header, we just define the interface.
        // Methods returning CoordinateGroup by ID might throw an exception (e.g., std::runtime_error) if not found.
        int createGroup(const CoordinateGroup& group); // Stores a new group, returns its auto-generated ID
        CoordinateGroup retrieveGroupById(int id); // Retrieves a group by its unique ID
        std::vector<CoordinateGroup> retrieveGroupByLabel(const std::string& label); // Retrieves groups by user-defined label
        std::vector<CoordinateGroup> retrieveAllGroups(); // Retrieves all stored coordinate groups
        bool updateGroup(const CoordinateGroup& group); // Modifies an existing group
        bool deleteGroup(int id); // Deletes a group by its unique ID
    };

} // namespace Model

// --- View Namespace ---
namespace View {

    class MainApplicationWindow {
    public:
        // Methods for displaying information to the user
        void displayCoordinateGroups(const std::vector<Model::CoordinateGroup>& groups);
        void showCreationForm(); // Displays the form for creating a new group
        void showModificationForm(const Model::CoordinateGroup& group); // Displays form pre-filled for modification
        void showErrorMessage(const std::string& message); // Displays an error message to the user
        void showSuccessMessage(const std::string& message); // Displays a success message to the user

        // Methods to get user input/selection (simulated for C++ header representing a Java Swing UI)
        std::string getSearchLabel(); // Gets the label entered by the user for search
        int getSelectedGroupId(); // Gets the ID of the coordinate group selected by the user

        // Method for the Controller to register itself to receive events from the View
        // This establishes the communication channel from View to Controller.
        void registerController(Controller::ApplicationController* controller);
    };

    class CoordinateGroupForm {
    public:
        // Methods to get input values from the form fields
        std::string getLabelInput();
        double getXInput();
        double getYInput();
        double getRInput();
        double getThetaInput();

        // Methods to pre-fill form fields (e.g., when modifying an existing group)
        void setLabelInput(const std::string& label);
        void setXInput(double x);
        void setYInput(double y);
        void setRInput(double r);
        void setThetaInput(double theta);

        void clearForm(); // Resets all form fields
        void showValidationErrors(const std::string& errors); // Displays input validation errors
    };

} // namespace View

// --- Controller Namespace ---
namespace Controller {

    class ApplicationController {
    public:
        // Constructor takes dependencies (pointers to Model and View components)
        // This demonstrates the Controller's aggregation of Model and View.
        ApplicationController(Model::CoordinateGroupRepository* repo,
                              View::MainApplicationWindow* mainWin,
                              View::CoordinateGroupForm* groupForm);

        // Core application flow methods
        void initializeApplication(); // Sets up the initial state of the application and view

        // Event handlers triggered by user actions in the View
        void handleCreateGroupRequest(); // Called when the user initiates creation of a new group
        // Overloaded methods to handle creation based on whether Cartesian or Polar coordinates are provided
        void handleSaveNewGroup(const std::string& label, double x, double y);
        void handleSaveNewGroup(const std::string& label, double r, double theta);

        void handleRetrieveAllGroupsRequest(); // Called when the user requests to view all groups
        void handleRetrieveGroupByLabelRequest(const std::string& label); // Called when the user searches by label

        void handleModifyGroupRequest(int groupId); // Called when the user selects a group to modify
        // Overloaded methods to handle modification based on whether Cartesian or Polar coordinates are provided
        void handleSaveModifiedGroup(int id, const std::string& label, double x, double y);
        void handleSaveModifiedGroup(int id, const std::string& label, double r, double theta);

        void handleDeleteGroupRequest(int groupId); // Called when the user requests to delete a group

    private:
        Model::CoordinateGroupRepository* repository; // Dependency on the Model's persistence layer
        View::MainApplicationWindow* mainWindow; // Dependency on the main application window View
        View::CoordinateGroupForm* groupForm; // Dependency on the coordinate group form View

        // Helper method to encapsulate the logic of creating or updating a Model::CoordinateGroup
        // This method handles the internal coordinate conversion based on the input type.
        Model::CoordinateGroup createOrUpdateCoordinateGroup(int id, const std::string& label,
                                                             double val1, double val2, bool isCartesian);
    };

} // namespace Controller

#endif // DCC_APPLICATION_HPP