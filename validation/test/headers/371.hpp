#pragma once

#include <string>
#include <vector>

// Forward declarations for cross-namespace dependencies
namespace Data {
    struct DataCartesian;
    struct DataPolar;
    class DataCoordinateGroup;
    class DataCoordinateRepository;
}

namespace Business {
    struct BusinessCartesian;
    struct BusinessPolar;
    class BusinessCoordinateGroup;
    class BusinessCoordinateConverter;
    class BusinessCoordinateManager;
}

namespace Presentation {
    struct PresentationCartesian;
    struct PresentationPolar;
    class PresentationCoordinateGroup;
    class PresentationCoordinateView;
    class PresentationCoordinateController;
}

// -----------------------------------------------------------------------------
// Namespace: Data - Handles persistence and data transfer objects for the database.
// -----------------------------------------------------------------------------
namespace Data {

    // Represents Cartesian coordinates for data storage.
    struct DataCartesian {
        double x;
        double y;

        DataCartesian(double x_val = 0.0, double y_val = 0.0);
    };

    // Represents Polar coordinates for data storage.
    struct DataPolar {
        double r;
        double theta; // Angle in radians

        DataPolar(double r_val = 0.0, double theta_val = 0.0);
    };

    // Represents a complete coordinate group entity for database storage.
    class DataCoordinateGroup {
    public:
        int id;
        std::string label;
        std::string timestamp; // Automatically assigned, e.g., ISO 8601 format
        DataCartesian cartesian;
        DataPolar polar;

        DataCoordinateGroup(int id_val = 0,
                            const std::string& label_val = "",
                            const std::string& timestamp_val = "",
                            const DataCartesian& cartesian_val = DataCartesian(),
                            const DataPolar& polar_val = DataPolar());
    };

    // Manages CRUD operations for DataCoordinateGroup with the database.
    class DataCoordinateRepository {
    public:
        DataCoordinateRepository();

        // Saves a new coordinate group to the database. Returns the auto-generated ID.
        int save(const DataCoordinateGroup& group);

        // Retrieves all coordinate groups from the database.
        std::vector<DataCoordinateGroup> findAll();

        // Retrieves coordinate groups by their user-defined label.
        std::vector<DataCoordinateGroup> findByLabel(const std::string& label);

        // Updates an existing coordinate group in the database.
        bool update(const DataCoordinateGroup& group);

        // Deletes a coordinate group from the database by its ID.
        bool remove(int id);
    };

} // namespace Data

// -----------------------------------------------------------------------------
// Namespace: Business - Contains core application logic, conversions, and management.
// -----------------------------------------------------------------------------
namespace Business {

    // Represents Cartesian coordinates for business logic.
    struct BusinessCartesian {
        double x;
        double y;

        BusinessCartesian(double x_val = 0.0, double y_val = 0.0);
    };

    // Represents Polar coordinates for business logic.
    struct BusinessPolar {
        double r;
        double theta; // Angle in radians

        BusinessPolar(double r_val = 0.0, double theta_val = 0.0);
    };

    // Represents a complete coordinate group for business logic.
    class BusinessCoordinateGroup {
    public:
        int id;
        std::string label;
        std::string timestamp;
        BusinessCartesian cartesian;
        BusinessPolar polar;

        BusinessCoordinateGroup(int id_val = 0,
                                const std::string& label_val = "",
                                const std::string& timestamp_val = "",
                                const BusinessCartesian& cartesian_val = BusinessCartesian(),
                                const BusinessPolar& polar_val = BusinessPolar());
    };

    // Handles conversions between Cartesian and Polar coordinate systems.
    class BusinessCoordinateConverter {
    public:
        BusinessCoordinateConverter();

        // Converts Cartesian coordinates to Polar coordinates.
        BusinessPolar convertCartesianToPolar(const BusinessCartesian& cartesian);

        // Converts Polar coordinates to Cartesian coordinates.
        BusinessCartesian convertPolarToCartesian(const BusinessPolar& polar);
    };

    // Manages coordinate group operations, applying business rules and interacting with the Data layer.
    class BusinessCoordinateManager {
    public:
        // Constructor with dependency injection for DataCoordinateRepository and BusinessCoordinateConverter.
        BusinessCoordinateManager(Data::DataCoordinateRepository& repo,
                                  BusinessCoordinateConverter& converter);

        // Creates a new coordinate group from Cartesian input, converting to Polar.
        // Returns the ID of the newly created group.
        int createCoordinateGroup(const std::string& label, const BusinessCartesian& cartesian);

        // Creates a new coordinate group from Polar input, converting to Cartesian.
        // Returns the ID of the newly created group.
        int createCoordinateGroup(const std::string& label, const BusinessPolar& polar);

        // Retrieves all coordinate groups.
        std::vector<BusinessCoordinateGroup> getAllCoordinateGroups();

        // Retrieves coordinate groups by label.
        std::vector<BusinessCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);

        // Updates an existing coordinate group.
        bool updateCoordinateGroup(const BusinessCoordinateGroup& group);

        // Deletes a coordinate group by ID.
        bool deleteCoordinateGroup(int id);

    private:
        Data::DataCoordinateRepository& dataRepository;
        BusinessCoordinateConverter& coordinateConverter;
    };

} // namespace Business

// -----------------------------------------------------------------------------
// Namespace: Presentation - Manages user interaction, input, and display.
// -----------------------------------------------------------------------------
namespace Presentation {

    // Represents Cartesian coordinates for the presentation layer (e.g., UI display).
    struct PresentationCartesian {
        double x;
        double y;

        PresentationCartesian(double x_val = 0.0, double y_val = 0.0);
    };

    // Represents Polar coordinates for the presentation layer (e.g., UI display).
    struct PresentationPolar {
        double r;
        double theta; // Angle in degrees for user interaction

        PresentationPolar(double r_val = 0.0, double theta_val = 0.0);
    };

    // Represents a complete coordinate group for UI display.
    class PresentationCoordinateGroup {
    public:
        int id;
        std::string label;
        std::string timestamp;
        PresentationCartesian cartesian;
        PresentationPolar polar;

        PresentationCoordinateGroup(int id_val = 0,
                                    const std::string& label_val = "",
                                    const std::string& timestamp_val = "",
                                    const PresentationCartesian& cartesian_val = PresentationCartesian(),
                                    const PresentationPolar& polar_val = PresentationPolar());
    };

    // Abstract representation of the user interface for displaying messages and coordinate groups.
    class PresentationCoordinateView {
    public:
        PresentationCoordinateView();

        // Displays a general message to the user.
        void displayMessage(const std::string& message);

        // Displays a list of coordinate groups.
        void displayCoordinateGroups(const std::vector<PresentationCoordinateGroup>& groups);

        // Displays an error message to the user.
        void displayError(const std::string& errorMessage);
    };

    // Handles user input, delegates actions to the Business layer, and updates the View.
    class PresentationCoordinateController {
    public:
        // Constructor with dependency injection for BusinessCoordinateManager and PresentationCoordinateView.
        PresentationCoordinateController(Business::BusinessCoordinateManager& manager,
                                         PresentationCoordinateView& view);

        // Handles the creation of a coordinate group from Cartesian input.
        void handleCreateCartesianGroup(const std::string& label, double x, double y);

        // Handles the creation of a coordinate group from Polar input.
        void handleCreatePolarGroup(const std::string& label, double r, double theta);

        // Handles the request to view all coordinate groups.
        void handleViewAllGroups();

        // Handles the request to search for coordinate groups by label.
        void handleSearchGroupsByLabel(const std::string& label);

        // Handles the modification of a coordinate group with Cartesian values.
        void handleModifyGroup(int id, const std::string& newLabel, double newX, double newY);

        // Handles the modification of a coordinate group with Polar values.
        void handleModifyGroup(int id, const std::string& newLabel, double newR, double newTheta);

        // Handles the deletion of a coordinate group.
        void handleDeleteGroup(int id);

    private:
        Business::BusinessCoordinateManager& businessManager;
        PresentationCoordinateView& coordinateView;
    };

} // namespace Presentation