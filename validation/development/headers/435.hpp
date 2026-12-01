#ifndef DCC_APPLICATION_HPP
#define DCC_APPLICATION_HPP

#include <string>
#include <vector>
#include <optional> // For ModelCoordinateGroupRepository::findById

// Forward declarations for cross-namespace dependencies
// These are necessary to allow classes to refer to types in other namespaces
// without including their full definitions, which helps prevent circular dependencies
// and reduces compilation times in larger projects.

// Forward declarations for Controller classes (used by View classes)
namespace Controller {
    class ControllerDCCApplication;
}

// Forward declarations for Model classes (used by View and Controller classes)
namespace Model {
    class ModelCartesianCoordinate;
    class ModelPolarCoordinate;
    class ModelCoordinateGroup;
    class ModelCoordinateGroupRepository;
}

// Forward declarations for View classes (used by Controller classes)
namespace View {
    class ViewMainApplicationWindow;
    class ViewCoordinateGroupForm;
    class ViewCoordinateGroupList;
}

// --- Model Namespace ---
// This namespace contains classes representing the application's data structures
// and the business logic for managing coordinate groups, including persistence.
namespace Model {

    // Represents a coordinate in Cartesian format (x, y).
    class ModelCartesianCoordinate {
    public:
        double x;
        double y;

        ModelCartesianCoordinate(double x_val = 0.0, double y_val = 0.0);

        // Getters for x and y coordinates.
        double getX() const;
        double getY() const;

        // Setters for x and y coordinates.
        void setX(double x_val);
        void setY(double y_val);
    };

    // Represents a coordinate in Polar format (r, theta).
    // Theta is expected to be in radians.
    class ModelPolarCoordinate {
    public:
        double r;     // Radius
        double theta; // Angle in radians

        ModelPolarCoordinate(double r_val = 0.0, double theta_val = 0.0);

        // Getters for radius and theta.
        double getR() const;
        double getTheta() const;

        // Setters for radius and theta.
        void setR(double r_val);
        void setTheta(double theta_val);
    };

    // Represents a complete coordinate group, holding both Cartesian and Polar
    // representations, along with metadata for storage.
    class ModelCoordinateGroup {
    public:
        int id; // Unique auto-generated identifier from the database.
        std::string label; // User-defined string label for identification.
        std::string timestamp; // Automatically assigned timestamp of creation/last update.

        ModelCartesianCoordinate cartesian; // The Cartesian representation.
        ModelPolarCoordinate polar;         // The Polar representation.

        // Constructors:
        // Automatically converts the input coordinate type to the other.
        ModelCoordinateGroup(const ModelCartesianCoordinate& cartesian_coord, const std::string& group_label);
        ModelCoordinateGroup(const ModelPolarCoordinate& polar_coord, const std::string& group_label);
        // Full constructor for loading from database.
        ModelCoordinateGroup(int id_val, const std::string& group_label, const std::string& ts,
                             const ModelCartesianCoordinate& cartesian_coord, const ModelPolarCoordinate& polar_coord);


        // Getters for all attributes of the coordinate group.
        int getId() const;
        const std::string& getLabel() const;
        const std::string& getTimestamp() const;
        const ModelCartesianCoordinate& getCartesian() const;
        const ModelPolarCoordinate& getPolar() const;

        // Setters for attributes.
        // setId and setTimestamp are typically used by the repository after database operations.
        void setId(int id_val);
        void setLabel(const std::string& new_label);
        void setTimestamp(const std::string& ts);

        // Update methods: when one coordinate type is updated, the other is automatically converted.
        void updateCartesian(const ModelCartesianCoordinate& new_cartesian);
        void updatePolar(const ModelPolarCoordinate& new_polar);

    private:
        // Internal methods to perform the coordinate conversions.
        void convertCartesianToPolar();
        void convertPolarToCartesian();
    };

    // This class provides an interface for persistent storage and retrieval
    // of ModelCoordinateGroup objects, abstracting the underlying MySQL database.
    class ModelCoordinateGroupRepository {
    public:
        ModelCoordinateGroupRepository();

        // CRUD (Create, Retrieve, Update, Delete) Operations:

        // Saves a new coordinate group to the database.
        // The 'group' object's ID and timestamp will be updated upon successful save.
        void save(ModelCoordinateGroup& group);

        // Retrieves a coordinate group by its unique identifier.
        // Returns std::optional to indicate if a group with the given ID was found.
        std::optional<ModelCoordinateGroup> findById(int id);

        // Retrieves a list of coordinate groups matching a given label.
        // Labels are not necessarily unique, so a vector is returned.
        std::vector<ModelCoordinateGroup> findByLabel(const std::string& label);

        // Retrieves all stored coordinate groups.
        std::vector<ModelCoordinateGroup> findAll();

        // Updates an existing coordinate group in the database.
        // The 'group' object must have a valid ID.
        void update(const ModelCoordinateGroup& group);

        // Deletes a coordinate group from the database by its ID.
        void remove(int id);
    };

} // namespace Model

// --- View Namespace ---
// This namespace contains classes responsible for the user interface.
// They display data to the user and capture user input, delegating actions
// to the Controller. (Conceptual representation of Java Swing UI).
namespace View {

    // Represents the main application window or entry point for the UI.
    // It orchestrates the display of other view components.
    class ViewMainApplicationWindow {
    public:
        // Establishes a dependency on the Controller to send user actions.
        void setController(Controller::ControllerDCCApplication* controller);

        // Methods to interact with the user or update the main window's state.
        void displayMessage(const std::string& message);
        void showCoordinateGroupForm(int groupId = -1); // Shows a form for creation (-1) or modification (ID).
        void showCoordinateGroupList(const std::vector<Model::ModelCoordinateGroup>& groups);
        void refreshDisplay(); // General method to update the visible parts of the UI.

        // Methods simulating user input from the main window (e.g., search box).
        std::string getUserInputLabelForSearch();
        int getSelectedGroupIdFromList(); // Simulates selecting an item from a list displayed on the main window.
    };

    // Represents a specific UI form for creating or modifying a single coordinate group.
    class ViewCoordinateGroupForm {
    public:
        // Establishes a dependency on the Controller to send user actions.
        void setController(Controller::ControllerDCCApplication* controller);

        // Methods to manage the form's display.
        void displayForm(int groupId = -1); // Displays the form, populating fields if a groupId is provided.
        void populateForm(const Model::ModelCoordinateGroup& group); // Fills form fields for modification.
        void clearForm(); // Clears all input fields.

        // Methods to retrieve user input from the form fields.
        Model::ModelCartesianCoordinate getCartesianInput();
        Model::ModelPolarCoordinate getPolarInput();
        std::string getLabelInput();

        // Method to display error messages specific to the form.
        void displayError(const std::string& message);
    };

    // Represents a UI component that displays a list of coordinate groups.
    class ViewCoordinateGroupList {
    public:
        // Establishes a dependency on the Controller to send user actions.
        void setController(Controller::ControllerDCCApplication* controller);

        // Methods to manage the list's display.
        void displayGroups(const std::vector<Model::ModelCoordinateGroup>& groups);
        void clearList(); // Clears all items from the list.

        // Method simulating user interaction with the list (e.g., selecting an item).
        int getSelectedGroupId(); // Returns the ID of the currently selected group.
    };

} // namespace View

// --- Controller Namespace ---
// This namespace contains the controller class, which acts as an intermediary
// between the View and the Model. It handles user input, processes it using
// the Model, and updates the View.
namespace Controller {

    // The main application controller responsible for orchestrating interactions
    // between the UI (View) and the data/business logic (Model).
    class ControllerDCCApplication {
    public:
        // Constructor: Dependencies (repository and view) are injected.
        ControllerDCCApplication(Model::ModelCoordinateGroupRepository* repo, View::ViewMainApplicationWindow* view);

        // Application lifecycle method, typically called at startup.
        void startApplication();

        // Event handlers / Action methods: These methods are called by the View
        // in response to user actions (e.g., button clicks, form submissions).

        // Handles requests to create a new coordinate group. Overloaded for different input types.
        void handleCreateGroupRequest(const Model::ModelCartesianCoordinate& cartesian, const std::string& label);
        void handleCreateGroupRequest(const Model::ModelPolarCoordinate& polar, const std::string& label);

        // Handles requests to retrieve coordinate groups.
        void handleRetrieveByLabelRequest(const std::string& label);
        void handleViewAllGroupsRequest();

        // Handles requests to modify an existing coordinate group. Overloaded for different input types.
        void handleModifyGroupRequest(int id, const Model::ModelCartesianCoordinate& cartesian, const std::string& label);
        void handleModifyGroupRequest(int id, const Model::ModelPolarCoordinate& polar, const std::string& label);

        // Handles requests to delete a coordinate group.
        void handleDeleteGroupRequest(int id);

        // Other utility methods that might be called by the View to trigger specific UI states.
        void showCreateForm();
        void showModifyForm(int groupId);

    private:
        Model::ModelCoordinateGroupRepository* repository_; // Pointer to the Model's repository.
        View::ViewMainApplicationWindow* view_;             // Pointer to the main View component.
    };

} // namespace Controller

#endif // DCC_APPLICATION_HPP