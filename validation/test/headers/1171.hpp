#include <string>
#include <vector>
#include <memory>
#include <ctime>
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <cppconn/statement.h>
#include <cppconn/resultset.h>
#include <cppconn/exception.h>

namespace ConversionService {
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
}

namespace DataStorageService {
    class DatabaseManager {
    private:
        sql::mysql::MySQL_Driver* driver;
        std::unique_ptr<sql::Connection> con;
    public:
        DatabaseManager() : driver(nullptr), con(nullptr) {}
        void connect();
        void saveCoordinateGroup(ConversionService::CoordinateGroup& group);
        std::vector<std::shared_ptr<ConversionService::CoordinateGroup>> retrieveAllGroups();
        std::shared_ptr<ConversionService::CoordinateGroup> retrieveGroupByLabel(const std::string& label);
        void updateCoordinateGroup(ConversionService::CoordinateGroup& group);
        void deleteCoordinateGroup(int id);
    };
}

namespace UserInterfaceService {
    class SwingUI {
    public:
        void displayGroups(const std::vector<std::shared_ptr<ConversionService::CoordinateGroup>>& groups);
        int getUserInput();
        std::string getLabelInput();
        ConversionService::CartesianCoordinate* getCartesianInput();
        ConversionService::PolarCoordinate* getPolarInput();
    };
}