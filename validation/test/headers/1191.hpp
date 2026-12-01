#include <string>
#include <vector>
#include <memory>
#include <ctime>

namespace DataStorage {
    class CoordinateGroup {
    public:
        int id;
        std::string label;
        std::time_t timestamp;
        std::pair<double, double> cartesianCoordinates;
        std::pair<double, double> polarCoordinates;

        void setCartesian(double x, double y) {
            cartesianCoordinates = {x, y};
        }

        void setPolar(double r, double theta) {
            polarCoordinates = {r, theta};
        }
    };
}

namespace ServiceLayer {
    class CoordinateConverter {
    public:
        static std::pair<double, double> convertPolarToCartesian(const std::pair<double, double>& polar) {
            double r = polar.first;
            double theta = polar.second;
            return {r * cos(theta), r * sin(theta)};
        }

        static std::pair<double, double> convertCartesianToPolar(const std::pair<double, double>& cartesian) {
            double x = cartesian.first;
            double y = cartesian.second;
            double r = sqrt(x*x + y*y);
            double theta = atan2(y, x);
            return {r, theta};
        }
    };
}

namespace DatabaseAccess {
    class DataManager {
    public:
        std::vector<DataStorage::CoordinateGroup> getAllGroups() const;
        std::vector<DataStorage::CoordinateGroup> getGroupByLabel(const std::string& label) const;
        void addGroup(const DataStorage::CoordinateGroup& group);
        void updateGroup(const DataStorage::CoordinateGroup& group);
        void deleteGroup(int id);
    };
}

namespace PresentationLayer {
    class UserInterface {
    public:
        void createGroup();
        void modifyGroup();
        void viewAllGroups();
        void viewGroupByLabel();
        void deleteGroup();
    };
}