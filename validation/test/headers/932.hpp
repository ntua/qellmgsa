#include <string>
#include <vector>
#include <memory>

// Forward declarations to resolve cross-namespace dependencies
namespace Client { class CoordinateGroupUI; }
namespace Server { class DatabaseManager; }

// Client namespace: Contains client-side classes for UI and local processing
namespace Client {

    // Represents a single coordinate (either Cartesian or Polar)
    class Coordinate {
    public:
        enum Type { CARTESIAN, POLAR };
        
        // Cartesian: (x, y)
        double x;
        double y;
        // Polar: (r, theta) - stored in radians
        double r;
        double theta;

        Type type;

        Coordinate(double x, double y);
        Coordinate(double r, double theta);

        void toCartesian();
        void toPolar();

        std::string toString() const;
    };

    // Represents a group of coordinates (one Cartesian + one Polar representation)
    class CoordinateGroup {
    public:
        int id;
        std::string label;
        std::string timestamp;

        Coordinate cartesianCoord;
        Coordinate polarCoord;

        CoordinateGroup(int id, const std::string& label, 
                        double x, double y, double r, double theta);
        CoordinateGroup(int id, const std::string& label,
                        const Coordinate& cartesian, const Coordinate& polar);

        void updateLabel(const std::string& newLabel);
    };

    // Handles UI interactions and user input
    class CoordinateGroupUI {
    public:
        void showCreateForm();
        void showEditForm(CoordinateGroup& group);
        void showViewAll(const std::vector<CoordinateGroup>& groups);
        void showSearchResults(const std::vector<CoordinateGroup>& results);

        // Delegates to Server layer for actual operations
        void createCoordinateGroup(const CoordinateGroup& group);
        std::vector<CoordinateGroup> getAllCoordinateGroups();
        std::vector<CoordinateGroup> searchByLabel(const std::string& label);
        void updateCoordinateGroup(const CoordinateGroup& group);
        void deleteCoordinateGroup(int id);

    private:
        std::shared_ptr<Server::DatabaseManager> dbManager;
    };

}

// Server namespace: Contains server-side classes for data persistence and business logic
namespace Server {

    // Handles database operations (MySQL)
    class DatabaseManager {
    public:
        bool connect();
        void disconnect();

        int insertCoordinateGroup(const std::string& label, 
                                  double x, double y, double r, double theta);
        std::vector<std::tuple<int, std::string, std::string, double, double, double, double>> 
            selectAllCoordinateGroups();
        std::vector<std::tuple<int, std::string, std::string, double, double, double, double>> 
            selectByLabel(const std::string& label);
        bool updateCoordinateGroup(int id, const std::string& label,
                                   double x, double y, double r, double theta);
        bool deleteCoordinateGroup(int id);

    private:
        // Placeholder for actual database connection state
        void* connectionHandle;
    };

    // Business logic layer: orchestrates conversion and persistence
    class CoordinateGroupService {
    public:
        // Create a new coordinate group (converts and stores)
        int createCoordinateGroup(const std::string& label,
                                  double x, double y);

        // Retrieve all coordinate groups
        std::vector<std::tuple<int, std::string, std::string, double, double, double, double>> 
            getAllCoordinateGroups();

        // Retrieve coordinate groups by label
        std::vector<std::tuple<int, std::string, std::string, double, double, double, double>> 
            searchByLabel(const std::string& label);

        // Update an existing coordinate group
        bool updateCoordinateGroup(int id, const std::string& label,
                                   double x, double y);

        // Delete a coordinate group
        bool deleteCoordinateGroup(int id);

    private:
        std::shared_ptr<DatabaseManager> dbManager;

        // Helper to convert Cartesian (x, y) to Polar (r, theta)
        void cartesianToPolar(double x, double y, double& r, double& theta);

        // Helper to convert Polar (r, theta) to Cartesian (x, y)
        void polarToCartesian(double r, double theta, double& x, double& y);
    };

}

// Implementation details (not required per instructions, but structure is complete)