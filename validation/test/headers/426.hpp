#ifndef DCC_APPLICATION_HPP
#define DCC_APPLICATION_HPP

#include <string>
#include <vector>
#include <memory> // For std::unique_ptr
#include <cmath>  // For mathematical operations like std::sqrt, std::atan2

// Forward declarations for cross-namespace dependencies
namespace Model {
    class ModelCoordinateGroup;
    class ModelCartesianCoordinate;
    class ModelPolarCoordinate;
    class ModelDatabaseManager;
}

namespace Controller {
    class ControllerCoordinator;
}

namespace View {
    class ViewMainFrame;
}

// --- Namespace Model ---
namespace Model {

    /**
     * @brief Represents a Cartesian coordinate (x, y).
     */
    class ModelCartesianCoordinate {
    public:
        double x;
        double y;

        ModelCartesianCoordinate(double x_val = 0.0, double y_val = 0.0);
    };

    /**
     * @brief Represents a Polar coordinate (r, theta).
     *        Theta is expected to be in radians.
     */
    class ModelPolarCoordinate {
    public:
        double r;
        double theta; // Angle in radians

        ModelPolarCoordinate(double r_val = 0.0, double theta_val = 0.0);
    };

    /**
     * @brief Represents a group of coordinates, including both Cartesian and Polar forms,
     *        along with metadata for storage. Handles conversion between coordinate types.
     */
    class ModelCoordinateGroup {
    public:
        int id; // Unique auto-generated identifier from the database
        std::string label; // User-defined string label for identification
        std::string timestamp; // Automatically assigned timestamp from the database

        ModelCartesianCoordinate cartesian;
        ModelPolarCoordinate polar;

        // Constructor for creating a group from Cartesian coordinates.
        // Automatically converts to polar.
        ModelCoordinateGroup(const std::string& label_val, double x_val, double y_val);

        // Constructor for creating a group from Polar coordinates.
        // Automatically converts to cartesian.
        ModelCoordinateGroup(const std::string& label_val, double r_val, double theta_val);

        // Default constructor, typically used when loading data from the database
        // before setting specific values.
        ModelCoordinateGroup();

        // Methods to set coordinates and trigger automatic conversion to the other type.
        void setCartesian(double x_val, double y_val);
        void setPolar(double r_val, double theta_val);

        // Setters for metadata attributes.
        void setLabel(const std::string& new_label);
        void setId(int new_id); // Used when loading from DB or after saving
        void setTimestamp(const std::string& new_timestamp); // Used when loading from DB or after saving

        // Getters for all attributes.
        int getId() const;
        const std::string& getLabel() const;
        const std::string& getTimestamp() const;
        const ModelCartesianCoordinate& getCartesian() const;
        const ModelPolarCoordinate& getPolar() const;

    private:
        // Internal methods to perform coordinate conversions.
        void convertToPolarFromCartesian();
        void convertToCartesianFromPolar();
    };

    /**
     * @brief Manages persistent storage of ModelCoordinateGroup objects in a MySQL database.
     *        Handles connection, disconnection, and CRUD operations.
     */
    class ModelDatabaseManager {
    public:
        ModelDatabaseManager();
        ~ModelDatabaseManager();

        // Connects to the database using provided credentials. Returns true on success.
        bool connect(const std::string& db_name, const std::string& user, const std::string& password);
        // Disconnects from the database.
        void disconnect();

        // Saves a new coordinate group to the database.
        // The 'group' object's ID and timestamp will be updated upon successful saving.
        bool saveCoordinateGroup(ModelCoordinateGroup& group);

        // Retrieves a coordinate group by its unique integer ID.
        // Returns a unique_ptr to the group if found, nullptr otherwise.
        std::unique_ptr<ModelCoordinateGroup> getCoordinateGroupById(int id);

        // Retrieves a coordinate group by its user-defined string label.
        // Returns a unique_ptr to the group if found, nullptr otherwise.
        // Assumes labels are unique or returns the first match.
        std::unique_ptr<ModelCoordinateGroup> getCoordinateGroupByLabel(const std::string& label);

        // Retrieves all coordinate groups stored in the database.
        std::vector<ModelCoordinateGroup> getAllCoordinateGroups();

        // Updates an existing coordinate group in the database.
        // The 'group' object must have a valid ID.
        bool updateCoordinateGroup(const ModelCoordinateGroup& group);

        // Deletes a coordinate group from the database by its ID.
        bool deleteCoordinateGroup(int id);

    private:
        // Placeholder for actual database connection handle (e.g., MySQL C API connection pointer)
        // void* db_connection_handle;
        // bool is_connected;
    };

} // namespace Model

// --- Namespace View ---
namespace View {

    /**
     * @brief Represents the main user interface window of the application.
     *        Responsible for displaying data to the user and capturing user input.
     *        Conceptually implemented using Java Swing as per requirements.
     */
    class ViewMainFrame {
    public:
        // The View needs a reference to the Controller to notify it of user actions.
        ViewMainFrame(Controller::ControllerCoordinator* controller_ptr);
        ~ViewMainFrame();

        // Initializes the UI components (conceptually for Java Swing).
        void initUI();

        // Methods to display data to the user.
        void displayAllCoordinateGroups(const std::vector<Model::ModelCoordinateGroup>& groups);
        void displayCoordinateGroupDetails(const Model::ModelCoordinateGroup& group);
        void clearDisplay();

        // Methods to retrieve user input from UI elements.
        std::string getLabelInput() const;
        double getXInput() const;
        double getYInput() const;
        double getRInput() const;
        double getThetaInput() const;
        int getSelectedGroupId() const; // For identifying which group to modify/delete
        std::string getSearchLabelInput() const;

        // Methods to provide feedback (messages, errors) to the user.
        void showMessage(const std::string& message);
        void showErrorMessage(const std::string& error_message);

    private:
        // Association: View holds a pointer to its Controller to send user actions.
        Controller::ControllerCoordinator* controller;

        // Placeholder for actual UI components (e.g., Java Swing JFrame, JTable, JTextFields, JButtons).
        // JFrame mainFrame;
        // JTable coordinateTable;
        // JTextField labelField, xField, yField, rField, thetaField, searchField;
        // JButton createButton, retrieveAllButton, retrieveByLabelButton, modifyButton, deleteButton;

        // Conceptual event handlers that would be triggered by user interaction
        // and would call corresponding methods in the Controller.
        void onCreateButtonClicked();
        void onRetrieveAllButtonClicked();
        void onRetrieveByLabelButtonClicked();
        void onModifyButtonClicked();
        void onDeleteButtonClicked();
    };

} // namespace View

// --- Namespace Controller ---
namespace Controller {

    /**
     * @brief The central controller for the DCC Application.
     *        Handles user input from the View, orchestrates operations on the Model,
     *        and updates the View with results.
     */
    class ControllerCoordinator {
    public:
        ControllerCoordinator();
        ~ControllerCoordinator();

        // Initializes the application, setting up View and Model dependencies.
        void startApplication();

        // Methods to handle specific user actions, typically called by the View.
        void handleCreateCoordinateGroup(const std::string& label, double x, double y);
        void handleCreateCoordinateGroup(const std::string& label, double r, double theta);
        void handleRetrieveAllCoordinateGroups();
        void handleRetrieveCoordinateGroupByLabel(const std::string& label);
        void handleModifyCoordinateGroup(int id, const std::string& new_label, double new_x, double new_y);
        void handleModifyCoordinateGroup(int id, const std::string& new_label, double new_r, double new_theta);
        void handleDeleteCoordinateGroup(int id);

        // Methods to inject dependencies (View and Model instances) into the Controller.
        void setView(View::ViewMainFrame* view_ptr);
        void setModelDatabaseManager(Model::ModelDatabaseManager* db_manager_ptr);

    private:
        // Associations: Controller holds pointers to its View and Model components.
        View::ViewMainFrame* view;
        Model::ModelDatabaseManager* dbManager;
    };

} // namespace Controller

#endif // DCC_APPLICATION_HPP