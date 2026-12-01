#ifndef DCC_CLASS_DIAGRAM_HPP
#define DCC_CLASS_DIAGRAM_HPP

#include <string>
#include <vector>
#include <optional> // Used for optional return values, e.g., from database queries or selected items

// Forward declarations for cross-namespace dependencies
// These declarations allow classes in one namespace to refer to classes in other namespaces
// without needing full definitions, adhering to header file best practices.

namespace Model {
    class ModelCartesianCoordinate;
    class ModelPolarCoordinate;
    class ModelCoordinateGroup;
    class ModelCoordinateConverter;
    class ModelDatabaseManager;
}

namespace View {
    class ViewMainApplicationWindow;
    class ViewCoordinateInputForm;
    class ViewCoordinateGroupDisplayList;
}

namespace Controller {
    class ControllerApplicationLogic;
}


// --- Namespace Model ---
// This namespace contains classes representing the application's data structures,
// business logic (like coordinate conversion), and data persistence mechanisms.
namespace Model {

class ModelCartesianCoordinate {
public:
    // Constructor to initialize Cartesian coordinates
    ModelCartesianCoordinate(double x_val = 0.0, double y_val = 0.0);

    // Getters for x and y coordinates
    double getX() const;
    double getY() const;

    // Setters for x and y coordinates
    void setX(double x_val);
    void setY(double y_val);

private:
    double _x;
    double _y;
};

class ModelPolarCoordinate {
public:
    // Constructor to initialize Polar coordinates
    ModelPolarCoordinate(double r_val = 0.0, double theta_val = 0.0); // theta in radians

    // Getters for radius (r) and angle (theta)
    double getR() const;
    double getTheta() const;

    // Setters for radius (r) and angle (theta)
    void setR(double r_val);
    void setTheta(double theta_val);

private:
    double _r;
    double _theta; // Angle in radians
};

class ModelCoordinateGroup {
public:
    // Constructor to initialize a Coordinate Group
    ModelCoordinateGroup(int id_val = 0, const std::string& timestamp_val = "",
                         const std::string& label_val = "",
                         const ModelCartesianCoordinate& cartesian = ModelCartesianCoordinate(),
                         const ModelPolarCoordinate& polar = ModelPolarCoordinate());

    // Getters for all attributes of a Coordinate Group
    int getId() const;
    const std::string& getTimestamp() const;
    const std::string& getLabel() const;
    const ModelCartesianCoordinate& getCartesianCoords() const;
    const ModelPolarCoordinate& getPolarCoords() const;

    // Setters for attributes (ID and Timestamp typically set by system/DB)
    void setId(int id_val);
    void setTimestamp(const std::string& timestamp_val);
    void setLabel(const std::string& label_val);
    void setCartesianCoords(const ModelCartesianCoordinate& coords);
    void setPolarCoords(const ModelPolarCoordinate& coords);

private:
    int _id;                      // Auto-generated unique primary key
    std::string _timestamp;       // Automatically assigned creation date and time
    std::string _label;           // Unique user-defined label for identification
    ModelCartesianCoordinate _cartesianCoords; // Cartesian representation of coordinates
    ModelPolarCoordinate _polarCoords;         // Polar representation of coordinates
};

class ModelCoordinateConverter {
public:
    // Static methods for converting between Cartesian and Polar coordinate systems
    static ModelPolarCoordinate convertCartesianToPolar(const ModelCartesianCoordinate& cartesian);
    static ModelCartesianCoordinate convertPolarToCartesian(const ModelPolarCoordinate& polar);
};

class ModelDatabaseManager {
public:
    // Constructor that takes database connection details
    ModelDatabaseManager(const std::string& connectionString);

    // Methods for managing database connection
    bool connect();
    void disconnect();
    bool isConnected() const;

    // CRUD (Create, Retrieve, Update, Delete) operations for ModelCoordinateGroup
    // createCoordinateGroup: The 'group' object's ID might be updated with the auto-generated ID from the database.
    bool createCoordinateGroup(ModelCoordinateGroup& group);
    bool updateCoordinateGroup(const ModelCoordinateGroup& group);
    bool deleteCoordinateGroup(int id);
    std::vector<ModelCoordinateGroup> getAllCoordinateGroups();
    std::optional<ModelCoordinateGroup> getCoordinateGroupById(int id);
    std::vector<ModelCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);

private:
    std::string _connectionString; // Connection string for MySQL database
    bool _isConnected;             // Flag indicating current connection status
};

} // namespace Model


// --- Namespace View ---
// This namespace contains classes responsible for the graphical user interface (GUI).
// These classes define the visual components and handle direct user interaction,
// but delegate actual logic to the Controller.
namespace View {

class ViewCoordinateInputForm {
public:
    // Methods to populate the form fields with data
    void setLabel(const std::string& label);
    void setCartesianCoords(double x, double y);
    void setPolarCoords(double r, double theta);
    void setSourceCoordinateType(const std::string& type); // e.g., "Cartesian" or "Polar"
    void clearFields();

    // Methods to retrieve user input from the form fields
    std::string getLabel() const;
    std::string getSourceCoordinateType() const;
    double getCartesianX() const;
    double getCartesianY() const;
    double getPolarR() const;
    double getPolarTheta() const;
};

class ViewCoordinateGroupDisplayList {
public:
    // Methods to display a list of coordinate groups
    void displayCoordinateGroups(const std::vector<Model::ModelCoordinateGroup>& groups);
    void clearList();

    // Method to get the ID of the currently selected coordinate group in the list
    std::optional<int> getSelectedCoordinateGroupId() const;
    // Method to programmatically select/highlight a coordinate group in the list
    void setSelectedCoordinateGroupId(int id);
};

class ViewMainApplicationWindow {
public:
    // Constructor for the main application window, taking its sub-panels as dependencies.
    // This represents an aggregation relationship where the main window uses these panels.
    ViewMainApplicationWindow(ViewCoordinateInputForm* inputForm, ViewCoordinateGroupDisplayList* displayList);

    // Methods for overall window management and displaying messages to the user
    void display();
    void showErrorMessage(const std::string& message);
    void showSuccessMessage(const std::string& message);
    void clearInputForm(); // Delegates to the associated input form
    void setController(Controller::ControllerApplicationLogic* controller); // Registers the controller to handle GUI events

    // Method to retrieve specific input from the main window (e.g., a search query)
    std::string getSearchLabelInput() const;

    // Methods simulating GUI event triggers (e.g., button clicks).
    // These methods would typically be called by the actual Java Swing GUI layer
    // when a user action occurs, which then notifies the Controller.
    void onAddButtonClicked();
    void onUpdateButtonClicked();
    void onDeleteButtonClicked();
    void onViewAllButtonClicked();
    void onViewByLabelButtonClicked();
    void onCoordinateGroupSelected(int id); // Triggered when a user selects an item in the list

private:
    Controller::ControllerApplicationLogic* _controller; // Aggregation: The View notifies the Controller of user actions.
    ViewCoordinateInputForm* _inputForm;                 // Aggregation: The main window contains/uses the input form panel.
    ViewCoordinateGroupDisplayList* _displayList;       // Aggregation: The main window contains/uses the list display panel.
};

} // namespace View


// --- Namespace Controller ---
// This namespace contains classes that handle the application's business logic,
// process user input from the View, interact with the Model, and update the View.
namespace Controller {

class ControllerApplicationLogic {
public:
    // Constructor for the main application controller, using dependency injection
    // to receive pointers to the Model and View components it interacts with.
    ControllerApplicationLogic(Model::ModelDatabaseManager* dbManager,
                               View::ViewMainApplicationWindow* mainWindow,
                               View::ViewCoordinateInputForm* inputForm,
                               View::ViewCoordinateGroupDisplayList* displayList);

    // Application lifecycle management methods
    void initializeApplication();
    void shutdownApplication();

    // Event handlers for user actions, triggered by the View
    void handleAddCoordinateGroup();
    void handleModifyCoordinateGroup();
    void handleDeleteCoordinateGroup();
    void handleViewAllCoordinateGroups();
    void handleViewCoordinateGroupByLabel();
    void handleCoordinateGroupSelection(int id); // Handles selection of a group in the display list

private:
    Model::ModelDatabaseManager* _databaseManager; // Aggregation: Controller interacts with the database manager.
    View::ViewMainApplicationWindow* _mainWindow; // Aggregation: Controller updates the main window.
    View::ViewCoordinateInputForm* _inputForm; // Aggregation: Controller reads from/writes to the input form.
    View::ViewCoordinateGroupDisplayList* _displayList; // Aggregation: Controller updates the display list.

    std::optional<int> _currentlySelectedGroupId; // Stores the ID of the group currently selected for modification/deletion.

    // Helper methods for internal controller logic
    void refreshCoordinateGroupListDisplay();
    void displayError(const std::string& message);
    void displaySuccess(const std::string& message);
    // Helper to create a ModelCoordinateGroup object from data retrieved from the View's input fields
    std::optional<Model::ModelCoordinateGroup> createCoordinateGroupFromViewInput(const std::string& label_override = "");
};

} // namespace Controller

#endif // DCC_CLASS_DIAGRAM_HPP