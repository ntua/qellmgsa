#include <string>
#include <vector>
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <cppconn/statement.h>
#include <cppconn/resultset.h>
#include <cppconn/exception.h>

namespace Client {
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
        std::string timestamp;
        CartesianCoordinate* cartesian;
        PolarCoordinate* polar;
        CoordinateGroup(int id, const std::string& label, const std::string& timestamp) 
            : id(id), label(label), timestamp(timestamp), cartesian(nullptr), polar(nullptr) {}
        virtual ~CoordinateGroup() {
            delete cartesian;
            delete polar;
        }
    };

    class CartesianGroup : public CoordinateGroup {
    public:
        CartesianCoordinate* cartesian;
        PolarCoordinate* polar;
        CartesianGroup(int id, const std::string& label, const std::string& timestamp, 
                       double x, double y) 
            : CoordinateGroup(id, label, timestamp), cartesian(new CartesianCoordinate(x, y)), polar(nullptr) {}
    };

    class PolarGroup : public CoordinateGroup {
    public:
        CartesianCoordinate* cartesian;
        PolarCoordinate* polar;
        PolarGroup(int id, const std::string& label, const std::string& timestamp, 
                   double r, double theta) 
            : CoordinateGroup(id, label, timestamp), cartesian(nullptr), polar(new PolarCoordinate(r, theta)) {}
    };
}

namespace Server {
    class DatabaseManager {
    public:
        sql::mysql::MySQL_Driver* driver;
        std::unique_ptr<sql::Connection> con;
        DatabaseManager() : driver(nullptr), con(nullptr) {}
        void connect();
        void saveGroup(Client::CoordinateGroup* group);
        std::vector<Client::CoordinateGroup*> retrieveGroups();
        void updateGroup(Client::CoordinateGroup* group);
        void deleteGroup(int id);
    };
}