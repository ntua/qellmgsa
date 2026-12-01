#include <string>
#include <vector>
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
        std::vector<Coordinate> coordinates;
        std::string timestamp;
    };

    class DatabaseManager {
    public:
        void saveCoordinateGroup(const CoordinateGroup& group);
        std::vector<CoordinateGroup> getCoordinateGroups();
        void updateCoordinateGroup(const CoordinateGroup& group);
        void deleteCoordinateGroup(int id);
    private:
        sql::mysql::MySQL_Driver* driver;
        std::unique_ptr<sql::Connection> con;
    };
}

namespace Business {
    class Converter {
    public:
        Data::Coordinate convertCartesianToPolar(const Data::Coordinate& cartesian);
        Data::Coordinate convertPolarToCartesian(const Data::Coordinate& polar);
    };

    class CoordinateGroupManager {
    public:
        void createCoordinateGroup(Data::Coordinate coordinate, std::string label = "");
        std::vector<Data::CoordinateGroup> getCoordinateGroups();
        void updateCoordinateGroup(int id, const Data::Coordinate& newCoordinate, const std::string& newLabel);
        void deleteCoordinateGroup(int id);
    private:
        Data::DatabaseManager dbManager;
        Converter converter;
    };
}

namespace Presentation {
    class UserInterface {
    public:
        void displayMenu();
        void handleUserInput();
    private:
        Business::CoordinateGroupManager manager;
    };
}