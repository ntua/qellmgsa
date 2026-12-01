#pragma once

#include <string>
#include <vector>
#include <memory> // For smart pointers if needed, but raw pointers are fine for this diagram

// Forward declarations for cross-namespace dependencies
// Model namespace
namespace Model {
    class ModelCartesianCoordinates;
    class ModelPolarCoordinates;
    class ModelCoordinateGroup;
    class ModelCoordinateConverter;
    class ModelDatabaseManager;
}

// View namespace
namespace View {
    class ViewMainWindow;
}

// Controller namespace
namespace Controller {
    class ControllerAppController;
}

// --- Model Namespace ---
namespace Model {

    /**
     * @brief Represents Cartesian coordinates (x, y).
     */
    class ModelCartesianCoordinates {
    public:
        // Attributes
        double x;
        double y;

        // Methods
        ModelCartesianCoordinates(double x_val = 0.0, double y_val = 0.0);
        double getX() const;
        double getY() const;
        void setX(double x_val);
        void setY(double y_val);
    };

    /**
     * @brief Represents Polar coordinates (r, theta).
     */
    class ModelPolarCoordinates {
    public:
        // Attributes
        double r;
        double theta; // Angle in radians

        // Methods
        ModelPolarCoordinates(double r_val = 0.0, double theta_val = 0.0);
        double getR() const;
        double getTheta() const;
        void setR(double r_val);
        void setTheta(double theta_val);
    };

    /**
     * @brief Represents a Coordinate Group, containing both Cartesian and Polar forms,
     *        along with a label, ID, and timestamp.
     */
    class ModelCoordinateGroup {
    public:
        // Attributes
        int id; // Auto-generated unique primary key from database
        std::string timestamp; // Automatically assigned date and time of creation
        std::string label; // Unique user-defined label for identification
        ModelCartesianCoordinates cartesian;
        ModelPolarCoordinates polar;

        // Methods
        ModelCoordinateGroup(int id_val = 0, const std::string& timestamp_val = "",
                             const std::string& label_val = "",
                             const ModelCartesianCoordinates& cartesian_val = ModelCartesianCoordinates(),
                             const ModelPolarCoordinates& polar_val = ModelPolarCoordinates());
        int getId() const;
        std::string getTimestamp() const;
        std::string getLabel() const;
        ModelCartesianCoordinates getCartesian() const;
        ModelPolarCoordinates getPolar() const;
        void setId(int id_val);
        void setTimestamp(const std::string& timestamp_val);
        void setLabel(const std::string& label_val);
        void setCartesian(const ModelCartesianCoordinates& cartesian_val);
        void setPolar(const ModelPolarCoordinates& polar_val);
    };

    /**
     * @brief Provides static methods for converting between Cartesian and Polar coordinates.
     */
    class ModelCoordinateConverter {
    public:
        // Methods (static as it's a utility class with no internal state)
        static ModelPolarCoordinates convertCartesianToPolar(const ModelCartesianCoordinates& cartesian);
        static ModelCartesianCoordinates convertPolarToCartesian(const ModelPolarCoordinates& polar);
    };

    /**
     * @brief Manages database operations for Coordinate Groups.
     *        Handles connection, CRUD operations, and data retrieval.
     */
    class ModelDatabaseManager {
    public:
        // Attributes (representing database connection details)
        std::string dbHost;
        std::string dbUser;
        std::string dbPassword;
        std::string dbName;

        // Methods
        ModelDatabaseManager(const std::string& host, const std::string& user,
                             const std::string& password, const std::string& db);
        bool connect();
        void disconnect();
        bool createCoordinateGroup(ModelCoordinateGroup& group); // group passed by ref to update ID/timestamp after insertion
        bool updateCoordinateGroup(const ModelCoordinateGroup& group);
        bool deleteCoordinateGroup(int id);
        std::vector<ModelCoordinateGroup> getAllCoordinateGroups();
        std::vector<ModelCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
        bool isConnected() const;

    private:
        // Placeholder for actual database connection object (e.g., a MySQL C API handle)
        void* dbConnection; 
    };

} // namespace Model

// --- View Namespace ---
namespace View {

    /**
     * @brief Represents the main graphical user interface window of the application.
     *        Responsible for displaying data and capturing user input.
     */
    class ViewMainWindow {
    public:
        // Methods
        ViewMainWindow();
        void initializeGUI();
        void displayCoordinateGroups(const std::vector<Model::ModelCoordinateGroup>& groups);
        void displayErrorMessage(const std::string& message);
        void showSuccessMessage(const std::string& message);
        void clearInputFields();

        // Methods to get user input from GUI elements
        std::string getLabelInput() const;
        std::string getXInput() const;
        std::string getYInput() const;
        std::string getRInput() const;
        std::string getThetaInput() const;
        std::string getSourceCoordinateType() const; // Returns "Cartesian" or "Polar"
        int getSelectedCoordinateGroupId() const; // Returns ID of selected group from a list
        std::string getSelectedCoordinateGroupLabel() const; // Returns label of selected group from a list

        // Methods to simulate GUI button clicks / events (Controller will subscribe to/call these)
        void onAddButtonClicked();
        void onUpdateButtonClicked();
        void onDeleteButtonClicked();
        void onViewAllButtonClicked();
        void onViewByLabelButtonClicked();

    private:
        // Attributes representing the state of GUI elements (simplified for C++ header)
        std::string labelInputField;
        std::string xInputField;
        std::string yInputField;
        std::string rInputField;
        std::string thetaInputField;
        std::string sourceCoordinateTypeDropdown; // Stores the currently selected coordinate type
        int selectedGroupId; // Stores the ID of the coordinate group currently selected in a list/table
        std::string selectedGroupLabel; // Stores the label of the coordinate group currently selected
        std::vector<Model::ModelCoordinateGroup> displayedGroups; // Data currently shown in the list/table
    };

} // namespace View

// --- Controller Namespace ---
namespace Controller {

    /**
     * @brief Orchestrates the application flow, mediating between the View and Model.
     *        Handles user input, business logic, and updates the View.
     */
    class ControllerAppController {
    public:
        // Attributes (composition/aggregation)
        View::ViewMainWindow* view;
        Model::ModelDatabaseManager* databaseManager;
        // Model::ModelCoordinateConverter is stateless and provides static methods,
        // so an instance is not typically held as a member.

        // Methods
        ControllerAppController(View::ViewMainWindow* view_ptr, Model::ModelDatabaseManager* db_manager_ptr);
        void run(); // Initializes the application and starts the event loop/handling

        // Event handlers for user actions from the View
        void handleCreateCoordinateGroup();
        void handleModifyCoordinateGroup();
        void handleDeleteCoordinateGroup();
        void handleViewAllCoordinateGroups();
        void handleViewCoordinateGroupsByLabel();

    private:
        // Helper method for input validation and coordinate conversion logic
        bool validateAndConvertCoordinates(const std::string& type, const std::string& val1_str, const std::string& val2_str,
                                           Model::ModelCartesianCoordinates& out_cartesian, Model::ModelPolarCoordinates& out_polar,
                                           std::string& error_message);
    };

} // namespace Controller