#ifndef DCC_CLASS_DIAGRAM_H
#define DCC_CLASS_DIAGRAM_H

#include <string>
#include <vector>
#include <memory>
#include <chrono>

// Forward declarations to resolve cross-namespace dependencies
namespace gui {
    class MainWindow;
}

namespace service {
    class CoordinateGroupService;
}

namespace model {
    class CoordinateGroup;
}

namespace repository {
    class CoordinateGroupRepository;
}

// Namespace for GUI microservice
namespace gui {

    // Enum for coordinate type selection
    enum class CoordinateType {
        CARTESIAN,
        POLAR
    };

    // Main window class for GUI interaction
    class MainWindow {
    public:
        MainWindow();
        ~MainWindow();

        // UI actions corresponding to use cases
        void onCreateCoordinateGroup(CoordinateType type, double x, double y, double r, double theta, const std::string& label);
        void onModifyCoordinateGroup(int id, CoordinateType type, double x, double y, double r, double theta, const std::string& label);
        void onViewAllCoordinateGroups();
        void onViewCoordinateGroupByLabel(const std::string& label);
        void onDeleteCoordinateGroup(int id);

    private:
        // UI components (simplified representation)
        std::vector<std::string> coordinateGroupLabels_;
        int selectedGroupId_;
    };

}

// Namespace for Service microservice
namespace service {

    // DTO for coordinate group data transfer between layers
    class CoordinateGroupDTO {
    public:
        int id;
        std::chrono::system_clock::time_point timestamp;
        std::string label;
        double cartesianX;
        double cartesianY;
        double polarR;
        double polarTheta;

        CoordinateGroupDTO();
        ~CoordinateGroupDTO();
    };

    // Service class handling business logic for coordinate groups
    class CoordinateGroupService {
    public:
        CoordinateGroupService();
        ~CoordinateGroupService();

        // Business methods corresponding to use cases
        void createCoordinateGroup(const CoordinateGroupDTO& dto);
        void modifyCoordinateGroup(int id, const CoordinateGroupDTO& dto);
        std::vector<CoordinateGroupDTO> viewAllCoordinateGroups();
        std::vector<CoordinateGroupDTO> viewCoordinateGroupByLabel(const std::string& label);
        void deleteCoordinateGroup(int id);

    private:
        // Reference to repository (dependency injection)
        std::unique_ptr<repository::CoordinateGroupRepository> repository_;
    };

}

// Namespace for Model microservice
namespace model {

    // Core domain entity representing a coordinate group
    class CoordinateGroup {
    public:
        int id;
        std::chrono::system_clock::time_point timestamp;
        std::string label;
        double cartesianX;
        double cartesianY;
        double polarR;
        double polarTheta;

        CoordinateGroup();
        ~CoordinateGroup();

        // Conversion methods
        void convertCartesianToPolar();
        void convertPolarToCartesian();

    private:
        // Helper for conversion
        static double degreesToRadians(double degrees);
        static double radiansToDegrees(double radians);
    };

}

// Namespace for Repository microservice
namespace repository {

    // Interface for database access (abstract base class)
    class CoordinateGroupRepository {
    public:
        virtual ~CoordinateGroupRepository() = default;

        // CRUD operations
        virtual void insert(const model::CoordinateGroup& group) = 0;
        virtual void update(int id, const model::CoordinateGroup& group) = 0;
        virtual std::vector<model::CoordinateGroup> findAll() = 0;
        virtual std::vector<model::CoordinateGroup> findByLabel(const std::string& label) = 0;
        virtual void remove(int id) = 0;

    protected:
        CoordinateGroupRepository();
    };

}

#endif // DCC_CLASS_DIAGRAM_H