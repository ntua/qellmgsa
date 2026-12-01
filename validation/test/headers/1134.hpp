#include <string>
#include <vector>
#include <memory>

namespace Client {
    class Coordinate {
    public:
        double x, y;
        Coordinate(double x = 0, double y = 0) : x(x), y(y) {}
    };

    class PolarCoordinate {
    public:
        double r, theta;
        PolarCoordinate(double r = 0, double theta = 0) : r(r), theta(theta) {}
    };

    class CoordinateGroup {
    private:
        int id;
        std::string label;
        std::vector<std::shared_ptr<Coordinate>> cartesianCoordinates;
        std::vector<std::shared_ptr<PolarCoordinate>> polarCoordinates;
    public:
        CoordinateGroup(int id, const std::string& label) : id(id), label(label) {}
        void addCartesian(double x, double y);
        void addPolar(double r, double theta);
        // Getters and setters for attributes
    };

    class CoordinateConverter {
    public:
        static PolarCoordinate toPolar(const Coordinate& cartesian);
        static Coordinate toCartesian(const PolarCoordinate& polar);
    };
}

namespace Server {
    class DatabaseConnection {
    private:
        std::string connectionString;
    public:
        DatabaseConnection(const std::string& connectionString) : connectionString(connectionString) {}
        void saveCoordinateGroup(const Client::CoordinateGroup& group);
        Client::CoordinateGroup loadCoordinateGroup(int id);
        // Other database operations
    };
}