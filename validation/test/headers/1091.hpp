#include <string>
#include <vector>
#include <memory>
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <cppconn/statement.h>
#include <cppconn/resultset.h>
#include <cppconn/exception.h>

namespace Data {
    class Coordinate {
    public:
        double x, y, r, theta;
        std::string type; // "Cartesian" or "Polar"
    };

    class CoordinateGroup {
    public:
        int id;
        std::string label;
        std::time_t timestamp;
        std::shared_ptr<Coordinate> coordinate;
    };

    class DatabaseManager {
    public:
        void saveCoordinateGroup(const CoordinateGroup& group);
        std::vector<CoordinateGroup> getCoordinateGroups();
        std::vector<CoordinateGroup> getCoordinateGroupByLabel(const std::string& label);
        void updateCoordinateGroup(const CoordinateGroup& group);
        void deleteCoordinateGroup(int id);
    private:
        sql::mysql::MySQL_Driver* driver;
        std::unique_ptr<sql::Connection> con;
    };
}

namespace Business {
    class CoordinateConverter {
    public:
        static Data::Coordinate convertToPolar(const Data::Coordinate& cartesian);
        static Data::Coordinate convertToCartesian(const Data::Coordinate& polar);
    };

    class CoordinateGroupManager {
    public:
        void createCoordinateGroup(Data::Coordinate coordinate, std::string label);
        std::vector<Data::CoordinateGroup> getCoordinateGroups();
        std::vector<Data::CoordinateGroup> getCoordinateGroupByLabel(const std::string& label);
        void updateCoordinateGroup(int id, Data::Coordinate newCoordinate, std::string newLabel = "");
        void deleteCoordinateGroup(int id);
    private:
        Data::DatabaseManager dbManager;
    };
}

namespace Presentation {
    class UserInterface {
    public:
        void displayMenu();
        void handleUserInput();
    private:
        Business::CoordinateGroupManager groupManager;
    };
}