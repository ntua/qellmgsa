#ifndef DCC_CLASS_DIAGRAM_HPP
#define DCC_CLASS_DIAGRAM_HPP

#include <string>
#include <vector>
// No other headers like <cmath> for implementation details, as per instructions.

// Forward declarations for cross-namespace dependencies.
// These are necessary to declare classes that are used as types or parameters
// in other namespaces without including their full definitions.
namespace Model {
    class ModelCartesianCoordinate;
    class ModelPolarCoordinate;
    class ModelCoordinateGroup;
    class ModelCoordinateConverter;
    class ModelDatabaseManager;
}

namespace View {
    class ViewUserActionListener;
    class ViewMainFrame;
}

namespace Controller {
    class ControllerAppController;
}

namespace Model {

    // Represents Cartesian coordinates with an x and y component.
    class ModelCartesianCoordinate {
    public:
        double x;
        double y;

        ModelCartesianCoordinate(double x_val, double y_val);
        
        double getX() const;
        double getY() const;
    };

    // Represents Polar coordinates with a radius (r) and an angle (theta).
    class ModelPolarCoordinate {
    public:
        double r;
        double theta; // Angle in radians

        ModelPolarCoordinate(double r_val, double theta_val);
        
        double getR() const;
        double getTheta() const;
    };

    // Provides functionality to convert between Cartesian and Polar coordinate systems.
    class ModelCoordinateConverter {
    public:
        ModelPolarCoordinate convertCartesianToPolar(const ModelCartesianCoordinate& cartesian) const;
        ModelCartesianCoordinate convertPolarToCartesian(const ModelPolarCoordinate& polar) const;
    };

    // Represents a complete coordinate group, encapsulating both Cartesian and Polar
    // representations, along with a unique ID, user-defined label, and creation timestamp.
    class ModelCoordinateGroup {
    public:
        int id; // Auto-generated unique primary key
        std::string label; // Unique user-defined label for identification
        std::string timestamp; // Automatically assigned date and time of creation
        ModelCartesianCoordinate cartesian;
        ModelPolarCoordinate polar;

        // Constructor for loading an existing coordinate group from the database.
        ModelCoordinateGroup(int id_val, const std::string& label_val, const std::string& timestamp_val,
                             const ModelCartesianCoordinate& cartesian_val, const ModelPolarCoordinate& polar_val);
        
        // Constructor for creating a new coordinate group before it's persisted.
        // ID and timestamp will be assigned by the database manager upon insertion.
        ModelCoordinateGroup(const std::string& label_val,
                             const ModelCartesianCoordinate& cartesian_val, const ModelPolarCoordinate& polar_val);

        int getId() const;
        const std::string& getLabel() const;
        const std::string& getTimestamp() const;
        const ModelCartesianCoordinate& getCartesian() const;
        const ModelPolarCoordinate& getPolar() const;

        void setLabel(const std::string& newLabel);
        void setCartesian(const ModelCartesianCoordinate& newCartesian);
        void setPolar(const ModelPolarCoordinate& newPolar);
        void setTimestamp(const std::string& newTimestamp); // For internal use (e.g., after DB assignment)
        void setId(int newId); // For internal use (e.g., after DB assignment)
    };

    // Manages persistent storage and retrieval of ModelCoordinateGroup objects
    // in a MySQL database. Handles connection, CRUD operations.
    class ModelDatabaseManager {
    public:
        bool connect(const std::string& dbUrl, const std::string& user, const std::string& password);
        void disconnect();
        int insertCoordinateGroup(ModelCoordinateGroup& group); // Inserts and returns new ID
        bool updateCoordinateGroup(const ModelCoordinateGroup& group);
        bool deleteCoordinateGroup(int id);
        std::vector<ModelCoordinateGroup> getAllCoordinateGroups();
        std::vector<ModelCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
        ModelCoordinateGroup getCoordinateGroupById(int id);
    };

} // namespace Model


namespace View {

    // An abstract interface that defines methods for handling user interactions.
    // The Controller will implement this interface to receive events from the View.
    class ViewUserActionListener {
    public:
        virtual ~ViewUserActionListener() = default; // Virtual destructor for interface
        virtual void onCreateGroupRequested(const std::string& label, const std::string& sourceType, double val1, double val2) = 0;
        virtual void onModifyGroupRequested(int groupId, const std::string& newLabel, const std::string& newSourceType, double newVal1, double newVal2) = 0;
        virtual void onDeleteGroupRequested(int groupId) = 0;
        virtual void onViewAllGroupsRequested() = 0;
        virtual void onViewGroupByLabelRequested(const std::string& label) = 0;
    };

    // Represents the main application window and its user interface components.
    // It's an abstraction of the GUI (e.g., Java Swing in the SRS) and is responsible
    // for displaying data to the user and capturing user input.
    class ViewMainFrame {
    public:
        // Methods for the Controller to update the GUI display.
        void displayCoordinateGroups(const std::vector<Model::ModelCoordinateGroup>& groups);
        void displayCoordinateGroupDetails(const Model::ModelCoordinateGroup& group);
        void displayErrorMessage(const std::string& message);
        void clearInputFields();

        // Method for the Controller to register itself as a listener for user actions.
        void addUserActionListener(ViewUserActionListener* listener);

        // Method to simulate GUI visibility or lifecycle.
        void show();

        // These methods represent the capability of the View to provide input data.
        // In an event-driven system, this data would often be passed directly
        // through the ViewUserActionListener methods.
        std::string getLabelInput() const;
        std::string getXInput() const;
        std::string getYInput() const;
        std::string getRInput() const;
        std::string getThetaInput() const;
        std::string getSelectedCoordinateType() const; // e.g., "Cartesian" or "Polar" from a dropdown
        int getSelectedCoordinateGroupId() const; // ID of the currently selected group for modification/deletion
    };

} // namespace View


namespace Controller {

    // The central application controller. It mediates between the View and the Model.
    // It listens to user actions from the View, orchestrates business logic using
    // Model components, and updates the View with results or error messages.
    class ControllerAppController : public View::ViewUserActionListener {
    private:
        Model::ModelDatabaseManager* dbManager;
        Model::ModelCoordinateConverter* converter;
        View::ViewMainFrame* view;

    public:
        // Constructor: Injects dependencies (Model components and View).
        ControllerAppController(Model::ModelDatabaseManager* db, Model::ModelCoordinateConverter* conv, View::ViewMainFrame* v);
        
        // Initializes the controller, typically by registering itself with the View
        // to start listening for user actions.
        void initialize();

        // Implementation of the View::ViewUserActionListener interface.
        // These methods are invoked by the View when corresponding user actions occur.
        void onCreateGroupRequested(const std::string& label, const std::string& sourceType, double val1, double val2) override;
        void onModifyGroupRequested(int groupId, const std::string& newLabel, const std::string& newSourceType, double newVal1, double newVal2) override;
        void onDeleteGroupRequested(int groupId) override;
        void onViewAllGroupsRequested() override;
        void onViewGroupByLabelRequested(const std::string& label) override;
    };

} // namespace Controller

#endif // DCC_CLASS_DIAGRAM_HPP