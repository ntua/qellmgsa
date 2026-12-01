#include <string>
#include <vector>
#include <cstdint>
#include <memory>

namespace DccFrontendService {
    class CoordinateGroupView;
    class CoordinateEditorView;
    class DatabaseConnectionManager;
}

namespace DccCoordinationService {
    class CartesianCoordinate;
    class PolarCoordinate;
    class CoordinateGroup;
}

namespace DccPersistenceService {
    class CoordinateGroupRepository;
    class DatabaseClient;
}

namespace DccFrontendService {

    // Main entry point for UI interaction
    class ApplicationCoordinator {
    public:
        void initialize();
        CoordinateGroupView* createCoordinateGroupView();
        CoordinateEditorView* createCoordinateEditorView();
    };

    // View for displaying and creating coordinate groups
    class CoordinateGroupView {
    public:
        virtual void displayCoordinateGroups(const std::vector<std::string>& labels) = 0;
        virtual void promptForCartesianInput() = 0;
        virtual void promptForPolarInput() = 0;
        virtual std::string askForLabel() = 0;
    };

    // View for editing existing coordinate groups
    class CoordinateEditorView {
    public:
        virtual void displayCoordinateGroup(const std::string& label, double x, double y, double r, double theta) = 0;
        virtual void promptForNewCartesianInput(double& x, double& y) = 0;
        virtual void promptForNewPolarInput(double& r, double& theta) = 0;
        virtual std::string promptForNewLabel(const std::string& oldLabel) = 0;
    };

}

namespace DccCoordinationService {

    // Represents Cartesian coordinate (x, y)
    class CartesianCoordinate {
    public:
        double x;
        double y;

        CartesianCoordinate(double xVal, double yVal);
    };

    // Represents Polar coordinate (r, theta)
    class PolarCoordinate {
    public:
        double r;
        double theta;

        PolarCoordinate(double rVal, double thetaVal);
    };

    // Core domain object: coordinate group (encapsulates both forms)
    class CoordinateGroup {
    public:
        int64_t id;
        std::string label;
        std::string timestamp;
        CartesianCoordinate cartesian;
        PolarCoordinate polar;

        CoordinateGroup(int64_t idVal, const std::string& labelVal,
                        const std::string& timestampVal,
                        const CartesianCoordinate& cart,
                        const PolarCoordinate& polar);
        CoordinateGroup(const std::string& labelVal, const CartesianCoordinate& cart);
        CoordinateGroup(const std::string& labelVal, const PolarCoordinate& polar);

        void updateCartesian(const CartesianCoordinate& cart);
        void updatePolar(const PolarCoordinate& polar);
    };

}

namespace DccPersistenceService {

    // Abstract database client for MySQL interaction
    class DatabaseClient {
    public:
        virtual bool connect() = 0;
        virtual void disconnect() = 0;
        virtual bool execute(const std::string& query) = 0;
        virtual std::vector<std::vector<std::string>> query(const std::string& query) = 0;
    };

    // Repository for CRUD operations on coordinate groups
    class CoordinateGroupRepository {
    public:
        virtual int64_t insert(const DccCoordinationService::CoordinateGroup& group) = 0;
        virtual bool update(int64_t id, const DccCoordinationService::CoordinateGroup& group) = 0;
        virtual bool remove(int64_t id) = 0;
        virtual DccCoordinationService::CoordinateGroup* findById(int64_t id) = 0;
        virtual std::vector<DccCoordinationService::CoordinateGroup*> findByLabel(const std::string& label) = 0;
        virtual std::vector<DccCoordinationService::CoordinateGroup*> findAll() = 0;
    };

}

// Forward declarations for cross-namespace dependencies
namespace DccFrontendService {
    class DatabaseConnectionManager;
}

// Utility conversion function (must be defined outside namespaces to avoid ambiguity)
namespace DccCoordinationService {
    PolarCoordinate cartesianToPolar(const CartesianCoordinate& cart);
    CartesianCoordinate polarToCartesian(const PolarCoordinate& polar);
}

// Implementation note: All dependencies between namespaces are resolved via pointers/references
// and forward declarations. Actual linking occurs at link time.