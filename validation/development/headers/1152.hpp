#include <string>
#include <vector>
#include <ctime>
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <cppconn/statement.h>
#include <cppconn/resultset.h>
#include <cppconn/exception.h>

namespace Model {
    class Coordinate {
    public:
        double x, y, r, theta;
        bool isCartesian;
        void convertToPolar();
        void convertToCartesian();
    };

    class CoordinateGroup {
    public:
        int id;
        std::string label;
        time_t timestamp;
        Coordinate cartesianCoord;
        Coordinate polarCoord;
        bool isCartesian;
        void saveToDatabase(sql::Connection* conn);
        static CoordinateGroup loadFromDatabase(int id, sql::Connection* conn);
    };
}

namespace View {
    class UserInterface {
    public:
        void displayCoordinateGroup(const Model::CoordinateGroup& group);
        std::string getUserInput();
        void showMessage(const std::string& message);
    };
}

namespace Controller {
    class CoordinateConverterController {
    private:
        sql::mysql::MySQL_Driver* driver;
        std::unique_ptr<sql::Connection> conn;
    public:
        CoordinateConverterController() : driver(new sql::mysql::MySQL_Driver), conn(driver->connect("tcp://127.0.0.1:3306", "user", "password")) {
            conn->setSchema("CoordinateDB");
        }
        void createCoordinateGroup(bool isCartesian);
        std::vector<Model::CoordinateGroup> retrieveCoordinateGroups();
        bool updateCoordinateGroup(int id, const std::string& label = "", double x = 0.0, double y = 0.0, double r = 0.0, double theta = 0.0);
        bool deleteCoordinateGroup(int id);
    };
}