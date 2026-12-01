#include <string>
#include <vector>
#include <memory>
#include <ctime>

namespace CoordinateService {
    class CartesianCoordinate {
    public:
        double x, y;
        CartesianCoordinate(double x, double y) : x(x), y(y) {}
    };

    class PolarCoordinate {
    public:
        double r, theta;
        PolarCoordinate(double r, double theta) : r(r), theta(theta) {}
    };

    class CoordinateGroup {
    public:
        int id;
        std::string label;
        time_t timestamp;
        std::shared_ptr<CartesianCoordinate> cartesian;
        std::shared_ptr<PolarCoordinate> polar;
        CoordinateGroup(int id, const std::string& label) : id(id), label(label), timestamp(time(nullptr)) {}
    };
}

namespace DatabaseManager {
    class DBConnector {
    public:
        virtual void saveCoordinateGroup(const CoordinateService::CoordinateGroup& group) = 0;
        virtual std::vector<CoordinateService::CoordinateGroup> loadCoordinateGroups() = 0;
        virtual void updateCoordinateGroup(const CoordinateService::CoordinateGroup& group) = 0;
        virtual void deleteCoordinateGroup(int id) = 0;
    };
}

namespace UserInterface {
    class UserInteractionHandler {
    public:
        virtual void createCoordinateGroup() = 0;
        virtual void modifyCoordinateGroup() = 0;
        virtual void viewAllGroups() = 0;
        virtual void deleteCoordinateGroup() = 0;
    };
}

namespace ServiceLayer {
    class CoordinateConverter {
    public:
        static std::shared_ptr<CoordinateService::PolarCoordinate> convertCartesianToPolar(const std::shared_ptr<CoordinateService::CartesianCoordinate>& cartesian);
        static std::shared_ptr<CoordinateService::CartesianCoordinate> convertPolarToCartesian(const std::shared_ptr<CoordinateService::PolarCoordinate>& polar);
    };
}