#ifndef DCC_CLASS_DIAGRAM_HPP
#define DCC_CLASS_DIAGRAM_HPP

#include <string>
#include <vector>
#include <memory>
#include <cstdint>

// Forward declarations to resolve cross-namespace dependencies
namespace ui {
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

// Namespace: ui - handles user interface (Swing-like simulation in C++)
namespace ui {
    class MainWindow {
    public:
        MainWindow();
        virtual ~MainWindow();

        // Methods to handle user actions
        void createCoordinateGroup(const std::string& label, bool isCartesianInput,
                                   double xOrR, double yOrTheta);
        void retrieveByLabel(const std::string& label);
        void retrieveAll();
        void modifyCoordinateGroup(int id, const std::string& newLabel,
                                   bool isCartesianInput, double xOrR, double yOrTheta);
        void deleteCoordinateGroup(int id);

    private:
        // UI components (not detailed per requirement)
        std::shared_ptr<service::CoordinateGroupService> service_;
    };
}

// Namespace: service - business logic layer (microservice for coordinate group operations)
namespace service {
    class CoordinateGroupService {
    public:
        CoordinateGroupService();
        virtual ~CoordinateGroupService();

        // Business methods
        int createCoordinateGroup(const std::string& label,
                                  bool isCartesianInput, double xOrR, double yOrTheta);
        std::vector<std::shared_ptr<model::CoordinateGroup>> retrieveByLabel(const std::string& label);
        std::vector<std::shared_ptr<model::CoordinateGroup>> retrieveAll();
        bool modifyCoordinateGroup(int id, const std::string& newLabel,
                                   bool isCartesianInput, double xOrR, double yOrTheta);
        bool deleteCoordinateGroup(int id);

    private:
        std::shared_ptr<repository::CoordinateGroupRepository> repository_;
    };
}

// Namespace: model - domain classes (data structures)
namespace model {
    class CartesianCoordinate {
    public:
        double x;
        double y;

        CartesianCoordinate(double xVal, double yVal);
    };

    class PolarCoordinate {
    public:
        double r;
        double theta;

        PolarCoordinate(double rVal, double thetaVal);
    };

    class CoordinateGroup {
    public:
        int id;
        std::string label;
        long timestamp; // Unix timestamp
        CartesianCoordinate cartesian;
        PolarCoordinate polar;

        CoordinateGroup(int idVal, const std::string& labelVal,
                        long timestampVal, CartesianCoordinate&& cart,
                        PolarCoordinate&& pol);
    };
}

// Namespace: repository - persistence layer (MySQL access simulation)
namespace repository {
    class CoordinateGroupRepository {
    public:
        CoordinateGroupRepository();
        virtual ~CoordinateGroupRepository();

        // Data access methods
        int insert(const model::CoordinateGroup& group);
        std::vector<std::shared_ptr<model::CoordinateGroup>> selectByLabel(const std::string& label);
        std::vector<std::shared_ptr<model::CoordinateGroup>> selectAll();
        bool update(const model::CoordinateGroup& group);
        bool remove(int id);

    private:
        // MySQL connection handle simulation
        void* mysqlHandle_; // opaque pointer for illustration
    };
};

#endif // DCC_CLASS_DIAGRAM_HPP