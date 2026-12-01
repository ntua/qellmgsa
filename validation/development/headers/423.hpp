#ifndef DCC_APPLICATION_CLASSES_HPP
#define DCC_APPLICATION_CLASSES_HPP

#include <string>
#include <vector>
#include <memory> // For smart pointers if needed, though raw pointers are used for dependencies as per common MVC diagrams.

// Forward declarations for cross-namespace dependencies
// These are crucial to avoid circular includes and define relationships across namespaces.

namespace Model {
    class ModelCartesianCoordinate;
    class ModelPolarCoordinate;
    class ModelCoordinateGroup;
    class ModelCoordinateRepository;
}

namespace View {
    class ViewObserver;
    class ViewCoordinateInputForm;
    class ViewCoordinateDisplay;
    class ViewCoordinateSearchForm;
    class ViewCoordinateEditForm;
    class ViewCoordinateDeletionForm;
}

namespace Model {

    /**
     * @brief Represents a Cartesian coordinate (x, y).
     *        Part of the Model, holding fundamental data.
     */
    class ModelCartesianCoordinate {
    public:
        double x;
        double y;

        ModelCartesianCoordinate(double x_val, double y_val);
        
        double getX() const;
        double getY() const;
    };

    /**
     * @brief Represents a Polar coordinate (r, theta).
     *        Part of the Model, holding fundamental data.
     */
    class ModelPolarCoordinate {
    public:
        double r;
        double theta; // Angle in radians

        ModelPolarCoordinate(double r_val, double theta_val);
        
        double getR() const;
        double getTheta() const;
    };

    /**
     * @brief Utility class for converting between Cartesian and Polar coordinates.
     *        Encapsulates the core business logic for coordinate transformation.
     */
    class ModelCoordinateConverter {
    public:
        static ModelPolarCoordinate convertToPolar(const ModelCartesianCoordinate& cartesian);
        static ModelCartesianCoordinate convertToCartesian(const ModelPolarCoordinate& polar);
    };

    /**
     * @brief Represents a complete coordinate group, including both Cartesian and Polar forms,
     *        along with metadata for storage and identification.
     *        This is the primary data entity managed by the application.
     */
    class ModelCoordinateGroup {
    public:
        int id; // Unique auto-generated identifier
        std::string label; // User-defined string label
        std::string timestamp; // Automatically assigned timestamp
        ModelCartesianCoordinate cartesian;
        ModelPolarCoordinate polar;

        // Constructor for existing groups retrieved from storage
        ModelCoordinateGroup(int id_val, const std::string& label_val, const std::string& timestamp_val,
                             const ModelCartesianCoordinate& cartesian_val, const ModelPolarCoordinate& polar_val);
        // Constructor for new groups before ID/timestamp are assigned by the repository
        ModelCoordinateGroup(const std::string& label_val, const ModelCartesianCoordinate& cartesian_val, const ModelPolarCoordinate& polar_val);
        
        int getId() const;
        const std::string& getLabel() const;
        const std::string& getTimestamp() const;
        const ModelCartesianCoordinate& getCartesian() const;
        const ModelPolarCoordinate& getPolar() const;

        // Setters for modifiable attributes
        void setLabel(const std::string& newLabel);
        void setCartesian(const ModelCartesianCoordinate& newCartesian);
        void setPolar(const ModelPolarCoordinate& newPolar);
        void setTimestamp(const std::string& newTimestamp); // For internal use, e.g., after update
    };

    /**
     * @brief Interface for persistent storage operations of ModelCoordinateGroup objects.
     *        Abstracts the underlying database technology (e.g., MySQL) from the rest of the Model.
     *        Defines CRUD operations.
     */
    class ModelCoordinateRepository {
    public:
        virtual ~ModelCoordinateRepository() = default;

        /**
         * @brief Saves a new coordinate group to persistent storage.
         * @param group The ModelCoordinateGroup to save.
         * @return The auto-generated unique identifier for the saved group.
         */
        virtual int save(const ModelCoordinateGroup& group) = 0;

        /**
         * @brief Retrieves all coordinate groups from persistent storage.
         * @return A vector of all stored ModelCoordinateGroup objects.
         */
        virtual std::vector<ModelCoordinateGroup> findAll() = 0;

        /**
         * @brief Retrieves coordinate groups by their user-defined label.
         * @param label The label to search for.
         * @return A vector of ModelCoordinateGroup objects matching the label.
         */
        virtual std::vector<ModelCoordinateGroup> findByLabel(const std::string& label) = 0;

        /**
         * @brief Retrieves a single coordinate group by its unique identifier.
         * @param id The unique identifier of the group.
         * @return The ModelCoordinateGroup object. Throws an exception if not found.
         */
        virtual ModelCoordinateGroup findById(int id) = 0;

        /**
         * @brief Updates an existing coordinate group in persistent storage.
         * @param group The ModelCoordinateGroup with updated details.
         * @return True if the update was successful, false otherwise.
         */
        virtual bool update(const ModelCoordinateGroup& group) = 0;

        /**
         * @brief Deletes a coordinate group from persistent storage by its unique identifier.
         * @param id The unique identifier of the group to delete.
         * @return True if the deletion was successful, false otherwise.
         */
        virtual bool remove(int id) = 0;
    };

} // namespace Model

namespace View {

    /**
     * @brief Interface for views that need to be updated when the model's state changes.
     *        This is part of the Observer pattern, allowing the Controller to notify views.
     */
    class ViewObserver {
    public:
        virtual ~ViewObserver() = default;
        /**
         * @brief Called by the Controller to signal that the view should refresh its display.
         */
        virtual void updateView() = 0;
    };

    /**
     * @brief Abstract base class for displaying coordinate group data to the user.
     *        Concrete implementations would render this data (e.g., in a table, detail panel).
     */
    class ViewCoordinateDisplay {
    public:
        virtual ~ViewCoordinateDisplay() = default;
        virtual void displayCoordinateGroup(const Model::ModelCoordinateGroup& group) = 0;
        virtual void displayCoordinateGroups(const std::vector<Model::ModelCoordinateGroup>& groups) = 0;
        virtual void displayMessage(const std::string& message) = 0;
        virtual void displayError(const std::string& errorMessage) = 0;
    };

    /**
     * @brief Abstract base class for forms that take user input for creating new coordinate groups.
     *        Provides methods to retrieve the entered data.
     */
    class ViewCoordinateInputForm {
    public:
        virtual ~ViewCoordinateInputForm() = default;
        virtual std::string getLabelInput() = 0;
        virtual Model::ModelCartesianCoordinate getCartesianInput() = 0;
        virtual Model::ModelPolarCoordinate getPolarInput() = 0;
        virtual bool isCartesianInputProvided() = 0; // Indicates if Cartesian fields were filled
        virtual bool isPolarInputProvided() = 0;     // Indicates if Polar fields were filled
        virtual void clearInputs() = 0;
    };

    /**
     * @brief Abstract base class for forms that handle searching for coordinate groups.
     *        Allows input for search criteria (label or ID).
     */
    class ViewCoordinateSearchForm {
    public:
        virtual ~ViewCoordinateSearchForm() = default;
        virtual std::string getSearchLabelInput() = 0;
        virtual int getSearchIdInput() = 0;
        virtual bool isSearchByLabelRequested() = 0;
        virtual bool isSearchByIdRequested() = 0;
        virtual void clearSearchInputs() = 0;
    };

    /**
     * @brief Abstract base class for forms that allow modification of existing coordinate group details.
     *        Provides methods to get the ID of the group to edit and the new values.
     */
    class ViewCoordinateEditForm {
    public:
        virtual ~ViewCoordinateEditForm() = default;
        virtual int getGroupIdToEdit() = 0;
        virtual std::string getNewLabelInput() = 0;
        virtual Model::ModelCartesianCoordinate getNewCartesianInput() = 0;
        virtual Model::ModelPolarCoordinate getNewPolarInput() = 0;
        virtual bool isNewLabelProvided() = 0;
        virtual bool isNewCartesianInputProvided() = 0;
        virtual bool isNewPolarInputProvided() = 0;
        virtual void populateForm(const Model::ModelCoordinateGroup& group) = 0; // To display current values for editing
        virtual void clearEditInputs() = 0;
    };

    /**
     * @brief Abstract base class for forms that handle deletion of coordinate groups.
     *        Provides methods to get the ID of the group to delete and confirm the action.
     */
    class ViewCoordinateDeletionForm {
    public:
        virtual ~ViewCoordinateDeletionForm() = default;
        virtual int getGroupIdToDelete() = 0;
        virtual bool isDeletionConfirmed() = 0;
        virtual void clearDeletionInput() = 0;
    };

} // namespace View

namespace Controller {

    /**
     * @brief Manages the application logic, coordinating between View and Model.
     *        Receives user input from View, translates it into actions for the Model,
     *        and updates the View with Model's data.
     */
    class ControllerCoordinateManager {
    private:
        Model::ModelCoordinateRepository* repository; // Dependency on Model's persistence layer
        std::vector<View::ViewObserver*> registeredViews; // List of views to notify about model changes

    public:
        // Constructor takes a repository instance, establishing a dependency on the Model.
        ControllerCoordinateManager(Model::ModelCoordinateRepository* repo);
        ~ControllerCoordinateManager();

        // Methods for managing View subscriptions
        void addView(View::ViewObserver* view);
        void removeView(View::ViewObserver* view);

    private:
        // Helper method to notify all registered views about changes in the model.
        void notifyAllViews();

    public:
        // --- Public methods corresponding to user actions / functional requirements ---

        /**
         * @brief Handles the creation of a new coordinate group based on user input.
         *        Retrieves data from the input form, performs necessary conversions,
         *        saves to the repository, and updates the display.
         * @param inputForm The view form providing the new coordinate group data.
         * @param display The view display to show messages or updated lists.
         */
        void handleCreateCoordinateGroup(View::ViewCoordinateInputForm* inputForm, View::ViewCoordinateDisplay* display);

        /**
         * @brief Handles the request to retrieve and display all coordinate groups.
         *        Fetches data from the repository and updates the display.
         * @param display The view display to show the list of groups.
         */
        void handleRetrieveAllCoordinateGroups(View::ViewCoordinateDisplay* display);

        /**
         * @brief Handles the request to retrieve coordinate groups based on search criteria.
         *        Fetches data from the repository (by label or ID) and updates the display.
         * @param searchForm The view form providing the search criteria.
         * @param display The view display to show the search results.
         */
        void handleRetrieveCoordinateGroups(View::ViewCoordinateSearchForm* searchForm, View::ViewCoordinateDisplay* display);

        /**
         * @brief Handles the modification of an existing coordinate group.
         *        Retrieves updated data from the edit form, updates the repository,
         *        and refreshes the display.
         * @param editForm The view form providing the updated coordinate group data.
         * @param display The view display to show messages or updated lists.
         */
        void handleUpdateCoordinateGroup(View::ViewCoordinateEditForm* editForm, View::ViewCoordinateDisplay* display);

        /**
         * @brief Handles the deletion of a coordinate group.
         *        Retrieves the ID from the deletion form, removes from the repository,
         *        and refreshes the display.
         * @param deleteForm The view form providing the ID of the group to delete.
         * @param display The view display to show messages or updated lists.
         */
        void handleDeleteCoordinateGroup(View::ViewCoordinateDeletionForm* deleteForm, View::ViewCoordinateDisplay* display);
    };

} // namespace Controller

#endif // DCC_APPLICATION_CLASSES_HPP