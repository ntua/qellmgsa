#include <string>
#include <vector>
#include <memory>
#include <ctime>
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <cppconn/statement.h>
#include <cppconn/resultset.h>
#include <cppconn/exception.h>

namespace CoordinationService {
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
        CartesianCoordinate* cartesian;
        PolarCoordinate* polar;
        CoordinateGroup(int id, const std::string& label, time_t timestamp) 
            : id(id), label(label), timestamp(timestamp), cartesian(nullptr), polar(nullptr) {}
        virtual ~CoordinateGroup() {
            delete cartesian;
            delete polar;
        }
    };

    class CartesianGroup : public CoordinateGroup {
    public:
        CartesianCoordinate* cartesian;
        PolarCoordinate* convertToPolar();
        CartesianGroup(int id, const std::string& label, time_t timestamp, double x, double y) 
            : CoordinateGroup(id, label, timestamp), cartesian(new CartesianCoordinate(x, y)) {}
    };

    class PolarGroup : public CoordinateGroup {
    public:
        PolarCoordinate* polar;
        CartesianCoordinate* convertToCartesian();
        PolarGroup(int id, const std::string& label, time_t timestamp, double r, double theta) 
            : CoordinateGroup(id, label, timestamp), polar(new PolarCoordinate(r, theta)) {}
    };
}

namespace DatabaseService {
    class MySQLDatabase {
    private:
        sql::mysql::MySQL_Driver* driver;
        std::unique_ptr<sql::Connection> con;
    public:
        MySQLDatabase();
        ~MySQLDatabase();
        void saveCoordinateGroup(CoordinationService::CoordinateGroup& group);
        std::vector<std::shared_ptr<CoordinationService::CoordinateGroup>> retrieveAllGroups();
        std::shared_ptr<CoordinationService::CoordinateGroup> retrieveGroupByLabel(const std::string& label);
        void updateGroup(CoordinationService::CoordinateGroup& group);
        void deleteGroup(int id);
    };
}

namespace UserInterface {
    class SwingUI {
    public:
        void displayGroups(const std::vector<std::shared_ptr<CoordinationService::CoordinateGroup>>& groups);
        int getUserInput();
        std::string getLabelInput();
        CoordinationService::CartesianCoordinate* getCartesianInput();
        CoordinationService::PolarCoordinate* getPolarInput();
    };
}