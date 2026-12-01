#ifndef DCC_CLASS_DIAGRAM_HPP
#define DCC_CLASS_DIAGRAM_HPP

#include <string>
#include <vector>
#include <memory> // For std::unique_ptr or std::shared_ptr if needed, though raw pointers are used for simplicity where appropriate.

// Forward declarations for cross-namespace dependencies
namespace Model {
    class ModelCartesianCoordinate;
    class ModelPolarCoordinate;
    class ModelCoordinateGroup;
}

namespace View {
    class ViewMainWindow;
    class ViewInputPanel;
    class ViewButtonPanel;
    class ViewDisplayPanel;
}

namespace Controller {
    class ControllerApplication;
}

// --- Namespace Model ---
namespace Model {

    /**
     * @brief Represents Cartesian coordinates (x, y).
     */
    class ModelCartesianCoordinate {
    public:
        ModelCartesianCoordinate(double x = 0.0, double y = 0.0);

        double getX() const;
        void setX(double x);

        double getY() const;
        void setY(double y);

    private:
        double m_x;
        double m_y;
    };

    /**
     * @brief Represents Polar coordinates (r, theta).
     */
    class ModelPolarCoordinate {
    public:
        ModelPolarCoordinate(double r = 0.0, double theta = 0.0);

        double getR() const;
        void setR(double r);

        double getTheta() const;
        void setTheta(double theta);

    private:
        double m_r;
        double m_theta;
    };

    /**
     * @brief Handles the conversion logic between Cartesian and Polar coordinates.
     */
    class ModelCoordinateConverter {
    public:
        ModelPolarCoordinate convertCartesianToPolar(const ModelCartesianCoordinate& cartesian) const;
        ModelCartesianCoordinate convertPolarToCartesian(const ModelPolarCoordinate& polar) const;
    };

    /**
     * @brief Represents a single coordinate group, containing both Cartesian and Polar forms,
     *        along with a label, ID, and timestamp.
     */
    class ModelCoordinateGroup {
    public:
        // Constructor for existing groups retrieved from DB
        ModelCoordinateGroup(int id, const std::string& label, const std::string& timestamp,
                             const ModelCartesianCoordinate& cartesian, const ModelPolarCoordinate& polar);
        // Constructor for new groups (ID and timestamp will be assigned by DB)
        ModelCoordinateGroup(const std::string& label,
                             const ModelCartesianCoordinate& cartesian, const ModelPolarCoordinate& polar);

        int getId() const;
        void setId(int id); // Typically set by the database

        const std::string& getLabel() const;
        void setLabel(const std::string& label);

        const std::string& getTimestamp() const;
        void setTimestamp(const std::string& timestamp); // Typically set by the database

        const ModelCartesianCoordinate& getCartesian() const;
        void setCartesian(const ModelCartesianCoordinate& cartesian);

        const ModelPolarCoordinate& getPolar() const;
        void setPolar(const ModelPolarCoordinate& polar);

    private:
        int m_id;
        std::string m_label;
        std::string m_timestamp; // Stored as string as per SRS
        ModelCartesianCoordinate m_cartesian;
        ModelPolarCoordinate m_polar;
    };

    /**
     * @brief Manages database operations for CoordinateGroup objects.
     *        Encapsulates connection details and CRUD operations.
     */
    class ModelDatabaseManager {
    public:
        ModelDatabaseManager(const std::string& host, const std::string& user,
                             const std::string& password, const std::string& dbName);

        bool connect();
        void disconnect();

        bool createGroup(ModelCoordinateGroup& group); // Updates group with ID and timestamp
        std::vector<ModelCoordinateGroup> readAllGroups();
        std::unique_ptr<ModelCoordinateGroup> readGroupById(int id); // Returns unique_ptr to allow null if not found
        std::vector<ModelCoordinateGroup> readGroupByLabel(const std::string& label);
        bool updateGroup(const ModelCoordinateGroup& group);
        bool deleteGroup(int id);

    private:
        std::string m_dbHost;
        std::string m_dbUser;
        std::string m_dbPassword;
        std::string m_dbName;
        // Placeholder for actual database connection object (e.g., MySQL C++ Connector object)
        // void* m_dbConnection;
    };

} // namespace Model

// --- Namespace View ---
namespace View {

    // Forward declaration for Controller dependency within View
    class ControllerApplication;

    /**
     * @brief Represents the input fields section of the GUI.
     */
    class ViewInputPanel {
    public:
        ViewInputPanel();

        double getXInput() const;
        double getYInput() const;
        double getRInput() const;
        double getThetaInput() const;
        std::string getLabelInput() const;
        std::string getSourceCoordinateTypeInput() const; // e.g., "Cartesian" or "Polar"
        int getSelectedGroupId() const; // For modify/delete operations

        void setXInput(double x);
        void setYInput(double y);
        void setRInput(double r);
        void setThetaInput(double theta);
        void setLabelInput(const std::string& label);
        void setSourceCoordinateTypeInput(const std::string& type);
        void setSelectedGroupId(int id);

        void clearInputFields();

    private:
        // These attributes conceptually hold the current values of the GUI input fields.
        double m_xInput;
        double m_yInput;
        double m_rInput;
        double m_thetaInput;
        std::string m_labelInput;
        std::string m_sourceCoordinateTypeInput;
        int m_selectedGroupId; // Represents the ID of a group selected from a list for modification/deletion
    };

    /**
     * @brief Represents the button section of the GUI.
     */
    class ViewButtonPanel {
    public:
        ViewButtonPanel();

        // These methods would trigger events in a real GUI, which the Controller would listen to.
        // For a class diagram, they represent the actions initiated by button clicks.
        void onAddButtonClicked();
        void onUpdateButtonClicked();
        void onViewAllButtonClicked();
        void onViewByLabelButtonClicked();
        void onDeleteButtonClicked();
    };

    /**
     * @brief Represents the display area section of the GUI, showing messages or lists of groups.
     */
    class ViewDisplayPanel {
    public:
        ViewDisplayPanel();

        void displayMessage(const std::string& message);
        void displayCoordinateGroups(const std::vector<Model::ModelCoordinateGroup>& groups);
        void clearDisplay();

    private:
        std::string m_displayContent; // Represents the text/list content shown in the GUI
    };

    /**
     * @brief The main graphical user interface window, composed of input, button, and display panels.
     *        It holds a reference to the Controller to notify it of user actions.
     */
    class ViewMainWindow {
    public:
        // The ControllerApplication is passed to allow the View to notify it of user actions.
        ViewMainWindow(Controller::ControllerApplication& controller);

        void initializeGUI(); // Simulates setting up the GUI components
        void show();          // Simulates making the window visible

        // Accessors for sub-panels
        ViewInputPanel& getInputPanel();
        ViewButtonPanel& getButtonPanel();
        ViewDisplayPanel& getDisplayPanel();

        // Methods called by the Controller to update the UI
        void displayErrorMessage(const std::string& message);
        void displaySuccessMessage(const std::string& message);
        void updateCoordinateGroupList(const std::vector<Model::ModelCoordinateGroup>& groups);

    private:
        Controller::ControllerApplication& m_controller; // Association with Controller
        ViewInputPanel m_inputPanel;
        ViewButtonPanel m_buttonPanel;
        ViewDisplayPanel m_displayPanel;
    };

} // namespace View

// --- Namespace Controller ---
namespace Controller {

    /**
     * @brief The main application controller, handling user input, orchestrating
     *        interactions between the View and the Model.
     */
    class ControllerApplication {
    public:
        ControllerApplication();

        // Methods to handle user actions, typically called by the View
        void onCreateGroupRequested(const std::string& sourceType, double val1, double val2, const std::string& label);
        void onModifyGroupRequested(int groupId, const std::string& sourceType, double val1, double val2, const std::string& newLabel);
        void onDeleteGroupRequested(int groupId);
        void onViewAllGroupsRequested();
        void onViewGroupByLabelRequested(const std::string& label);

        // Method to start the application (e.g., initialize model and view, connect to DB)
        void startApplication();

    private:
        Model::ModelDatabaseManager m_dbManager;
        Model::ModelCoordinateConverter m_converter;
        View::ViewMainWindow m_mainWindow; // Controller owns/manages the View

        // Helper method to perform coordinate conversion and update group object
        void populateCoordinateGroup(Model::ModelCoordinateGroup& group, const std::string& sourceType, double val1, double val2);
    };

} // namespace Controller

#endif // DCC_CLASS_DIAGRAM_HPP