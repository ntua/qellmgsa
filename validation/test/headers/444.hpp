#include <string>
#include <vector>
#include <memory> // For smart pointers if needed, but raw pointers are used as per common C++ MVC examples

// Forward declarations for cross-namespace dependencies.
// These are necessary to allow classes in different namespaces to refer to each other
// without including full definitions, which helps prevent circular dependencies
// and keeps the header clean.

namespace Model {
    class ModelCartesianCoordinate;
    class ModelPolarCoordinate;
    class ModelCoordinateGroup;
    class ModelDatabaseManager;
}

namespace View {
    class ViewMainWindow;
    class ViewInputForm;
    class ViewCoordinateGroupList;
    class ViewMessageDisplay;
}

namespace Controller {
    class ControllerApplication;
    class ControllerCoordinateGroupManager;
}

// Namespace Model: Contains data structures, business logic, and data access.
namespace Model {

    /**
     * @class ModelCartesianCoordinate
     * @brief Represents a point in Cartesian coordinate system (x, y).
     */
    class ModelCartesianCoordinate {
    public:
        // Attributes
        double x; ///< The x-coordinate.
        double y; ///< The y-coordinate.

        // Methods
        /**
         * @brief Constructor for ModelCartesianCoordinate.
         * @param x_val The initial x-coordinate.
         * @param y_val The initial y-coordinate.
         */
        ModelCartesianCoordinate(double x_val = 0.0, double y_val = 0.0);

        // Getters
        double getX() const;
        double getY() const;

        // Setters
        void setX(double x_val);
        void setY(double y_val);
    };

    /**
     * @class ModelPolarCoordinate
     * @brief Represents a point in Polar coordinate system (r, theta).
     */
    class ModelPolarCoordinate {
    public:
        // Attributes
        double r;     ///< The radius (distance from origin).
        double theta; ///< The angle in radians from the positive x-axis.

        // Methods
        /**
         * @brief Constructor for ModelPolarCoordinate.
         * @param r_val The initial radius.
         * @param theta_val The initial angle in radians.
         */
        ModelPolarCoordinate(double r_val = 0.0, double theta_val = 0.0);

        // Getters
        double getR() const;
        double getTheta() const;

        // Setters
        void setR(double r_val);
        void setTheta(double theta_val);
    };

    /**
     * @class ModelCoordinateConverter
     * @brief Provides static methods for converting between Cartesian and Polar coordinates.
     */
    class ModelCoordinateConverter {
    public:
        // Static methods for conversion
        /**
         * @brief Converts Cartesian coordinates to Polar coordinates.
         * @param cartesian The Cartesian coordinates to convert.
         * @return The equivalent Polar coordinates.
         */
        static ModelPolarCoordinate convertCartesianToPolar(const ModelCartesianCoordinate& cartesian);

        /**
         * @brief Converts Polar coordinates to Cartesian coordinates.
         * @param polar The Polar coordinates to convert.
         * @return The equivalent Cartesian coordinates.
         */
        static ModelCartesianCoordinate convertPolarToCartesian(const ModelPolarCoordinate& polar);
    };

    /**
     * @class ModelCoordinateGroup
     * @brief Represents a collection of coordinates including both Cartesian and Polar formats,
     *        along with a unique label, ID, and timestamp.
     */
    class ModelCoordinateGroup {
    public:
        // Attributes
        int id;                               ///< Auto-generated unique primary key.
        std::string timestamp;                ///< Automatically assigned date and time of creation.
        std::string label;                    ///< Unique user-defined label for identification.
        ModelCartesianCoordinate cartesianCoords; ///< Cartesian representation of the coordinates.
        ModelPolarCoordinate polarCoords;         ///< Polar representation of the coordinates.

        // Methods
        /**
         * @brief Constructor for ModelCoordinateGroup.
         * @param id_val The unique ID.
         * @param timestamp_val The creation timestamp.
         * @param label_val The user-defined label.
         * @param cartesian The Cartesian coordinates.
         * @param polar The Polar coordinates.
         */
        ModelCoordinateGroup(int id_val = 0, const std::string& timestamp_val = "", const std::string& label_val = "",
                             const ModelCartesianCoordinate& cartesian = ModelCartesianCoordinate(),
                             const ModelPolarCoordinate& polar = ModelPolarCoordinate());

        // Getters
        int getID() const;
        std::string getTimestamp() const;
        std::string getLabel() const;
        const ModelCartesianCoordinate& getCartesian() const;
        const ModelPolarCoordinate& getPolar() const;

        // Setters
        void setID(int id_val);
        void setTimestamp(const std::string& timestamp_val);
        void setLabel(const std::string& label_val);
        void setCartesian(const ModelCartesianCoordinate& cartesian_val);
        void setPolar(const ModelPolarCoordinate& polar_val);
    };

    /**
     * @class ModelDatabaseManager
     * @brief Manages persistence operations for ModelCoordinateGroup objects in a MySQL database.
     */
    class ModelDatabaseManager {
    public:
        // Methods
        ModelDatabaseManager();
        /**
         * @brief Establishes a connection to the MySQL database.
         * @param dbName The name of the database.
         * @param user The database username.
         * @param password The database password.
         * @param host The database host (e.g., "localhost").
         * @return True if connection is successful, false otherwise.
         */
        bool connect(const std::string& dbName, const std::string& user, const std::string& password, const std::string& host);

        /**
         * @brief Disconnects from the database.
         */
        void disconnect();

        /**
         * @brief Inserts a new coordinate group into the database.
         *        The ID of the group might be updated with the auto-generated ID from the database.
         * @param group The ModelCoordinateGroup object to create.
         * @return True if creation is successful, false otherwise.
         */
        bool createCoordinateGroup(ModelCoordinateGroup& group);

        /**
         * @brief Retrieves all coordinate groups from the database.
         * @return A vector of all ModelCoordinateGroup objects.
         */
        std::vector<ModelCoordinateGroup> readAllCoordinateGroups();

        /**
         * @brief Retrieves a specific coordinate group by its ID.
         * @param id The ID of the coordinate group to retrieve.
         * @return The ModelCoordinateGroup object if found, otherwise a default-constructed object.
         */
        ModelCoordinateGroup readCoordinateGroupById(int id);

        /**
         * @brief Retrieves coordinate groups by their label.
         * @param label The label to search for.
         * @return A vector of ModelCoordinateGroup objects matching the label.
         */
        std::vector<ModelCoordinateGroup> readCoordinateGroupsByLabel(const std::string& label);

        /**
         * @brief Updates an existing coordinate group in the database.
         * @param group The ModelCoordinateGroup object with updated values.
         * @return True if update is successful, false otherwise.
         */
        bool updateCoordinateGroup(const ModelCoordinateGroup& group);

        /**
         * @brief Deletes a coordinate group from the database by its ID.
         * @param id The ID of the coordinate group to delete.
         * @return True if deletion is successful, false otherwise.
         */
        bool deleteCoordinateGroup(int id);

        /**
         * @brief Checks if the database connection is active.
         * @return True if connected, false otherwise.
         */
        bool isConnected() const;

    private:
        // Private attributes for database connection state
        // In a real implementation, this would hold a pointer to a database connection object (e.g., MySQL_Connection*)
        bool _isConnected;
    };

} // namespace Model

// Namespace View: Contains classes responsible for the user interface.
namespace View {

    /**
     * @class ViewInputForm
     * @brief Represents the UI component for inputting coordinate data and labels.
     */
    class ViewInputForm {
    public:
        // Methods
        ViewInputForm();
        std::string getSourceCoordinateType() const; // Returns "Cartesian" or "Polar" based on user selection
        double getXInput() const;
        double getYInput() const;
        double getRInput() const;
        double getThetaInput() const;
        std::string getLabelInput() const;
        void clearInputs();
        void displayErrorMessage(const std::string& message);
        void displaySuccessMessage(const std::string& message);
    };

    /**
     * @class ViewCoordinateGroupList
     * @brief Represents the UI component for displaying a list of coordinate groups.
     */
    class ViewCoordinateGroupList {
    public:
        // Methods
        ViewCoordinateGroupList();
        /**
         * @brief Displays a list of coordinate groups in the UI.
         * @param groups A vector of ModelCoordinateGroup objects to display.
         */
        void displayCoordinateGroups(const std::vector<Model::ModelCoordinateGroup>& groups);
        int getSelectedCoordinateGroupId() const;
        std::string getSelectedCoordinateGroupLabel() const;
        void clearList();
    };

    /**
     * @class ViewMessageDisplay
     * @brief Represents a generic UI component for displaying messages (e.g., errors, confirmations).
     */
    class ViewMessageDisplay {
    public:
        // Methods
        ViewMessageDisplay();
        /**
         * @brief Displays a message to the user.
         * @param message The message string to display.
         * @param isError True if the message is an error, false otherwise.
         */
        void showMessage(const std::string& message, bool isError = false);
    };

    /**
     * @class ViewMainWindow
     * @brief The main application window, composing other UI components and handling user interactions.
     */
    class ViewMainWindow {
    public:
        // Attributes (composition)
        ViewInputForm inputForm;           ///< Component for inputting data.
        ViewCoordinateGroupList groupList; ///< Component for displaying group lists.
        ViewMessageDisplay messageDisplay; ///< Component for displaying messages.

        // Methods
        ViewMainWindow();
        void initializeUI(); ///< Sets up the layout and components of the main window.
        void show();         ///< Makes the main window visible.

        /**
         * @brief Registers the application controller to handle UI events.
         * @param controller A pointer to the ControllerApplication instance.
         */
        void registerController(Controller::ControllerApplication* controller);

        // Event handlers (these methods would be called by the GUI framework upon user actions)
        void onCreateGroupButtonClicked();
        void onModifyGroupButtonClicked();
        void onDeleteGroupButtonClicked();
        void onViewAllGroupsButtonClicked();
        void onViewGroupByLabelButtonClicked();

    private:
        Controller::ControllerApplication* _controller; ///< Weak reference to the main controller.
    };

} // namespace View

// Namespace Controller: Handles user input, orchestrates Model and View interactions.
namespace Controller {

    /**
     * @class ControllerCoordinateGroupManager
     * @brief Manages the business logic for coordinate group operations (CRUD and conversion).
     *        Acts as an intermediary between the main application controller and the Model.
     */
    class ControllerCoordinateGroupManager {
    public:
        // Methods
        /**
         * @brief Constructor for ControllerCoordinateGroupManager.
         * @param dbManager A pointer to the ModelDatabaseManager instance.
         */
        ControllerCoordinateGroupManager(Model::ModelDatabaseManager* dbManager);

        /**
         * @brief Creates a new coordinate group, converts coordinates, and stores it.
         * @param sourceType The type of source coordinates ("Cartesian" or "Polar").
         * @param val1 The first coordinate value (x or r).
         * @param val2 The second coordinate value (y or theta).
         * @param label The unique label for the group.
         * @param errorMessage Output parameter for any error messages.
         * @return True if the group was created successfully, false otherwise.
         */
        bool createCoordinateGroup(const std::string& sourceType, double val1, double val2, const std::string& label, std::string& errorMessage);

        /**
         * @brief Modifies an existing coordinate group, converts new coordinates, and updates it.
         * @param id The ID of the group to modify.
         * @param sourceType The type of new source coordinates.
         * @param val1 The new first coordinate value.
         * @param val2 The new second coordinate value.
         * @param newLabel The new label for the group.
         * @param errorMessage Output parameter for any error messages.
         * @return True if the group was modified successfully, false otherwise.
         */
        bool modifyCoordinateGroup(int id, const std::string& sourceType, double val1, double val2, const std::string& newLabel, std::string& errorMessage);

        /**
         * @brief Deletes a coordinate group from the database.
         * @param id The ID of the group to delete.
         * @param errorMessage Output parameter for any error messages.
         * @return True if the group was deleted successfully, false otherwise.
         */
        bool deleteCoordinateGroup(int id, std::string& errorMessage);

        /**
         * @brief Retrieves all coordinate groups from the database.
         * @param errorMessage Output parameter for any error messages.
         * @return A vector of all ModelCoordinateGroup objects.
         */
        std::vector<Model::ModelCoordinateGroup> getAllCoordinateGroups(std::string& errorMessage);

        /**
         * @brief Retrieves coordinate groups by a specific label.
         * @param label The label to search for.
         * @param errorMessage Output parameter for any error messages.
         * @return A vector of ModelCoordinateGroup objects matching the label.
         */
        std::vector<Model::ModelCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label, std::string& errorMessage);

    private:
        Model::ModelDatabaseManager* _dbManager; ///< Pointer to the database manager.
    };

    /**
     * @class ControllerApplication
     * @brief The main application controller, responsible for initializing the application,
     *        handling overall flow, and coordinating between the View and the Model.
     */
    class ControllerApplication {
    public:
        // Attributes (composition)
        View::ViewMainWindow mainWindow;                               ///< The main application window.
        Model::ModelDatabaseManager dbManager;                         ///< Manages database interactions.
        ControllerCoordinateGroupManager groupManager;                 ///< Manages coordinate group business logic.

        // Methods
        ControllerApplication();
        void run(); ///< Initializes and starts the application.

        // Methods corresponding to UI actions (called by ViewMainWindow event handlers)
        void handleCreateGroup();
        void handleModifyGroup();
        void handleDeleteGroup();
        void handleViewAllGroups();
        void handleViewGroupByLabel();

    private:
        /**
         * @brief Ensures an active connection to the database.
         * @return True if connected, false otherwise.
         */
        bool ensureDatabaseConnection();
    };

} // namespace Controller