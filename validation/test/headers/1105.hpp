#include <string>
#include <vector>
#include <ctime>

namespace Data {
    class CoordinateGroupData {
    public:
        int id;
        std::time_t timestamp;
        std::string label;
        double polarR;
        double polarTheta;
        double cartesianX;
        double cartesianY;
    };
}

namespace Business {
    class CoordinateConverter {
    public:
        static Data::CoordinateGroupData convertPolarToCartesian(const Data::CoordinateGroupData& polarCoord);
        static Data::CoordinateGroupData convertCartesianToPolar(const Data::CoordinateGroupData& cartesianCoord);
    };

    class DatabaseManager {
    public:
        void addCoordinateGroup(const Data::CoordinateGroupData& coordGroup);
        std::vector<Data::CoordinateGroupData> getAllCoordinateGroups();
        std::vector<Data::CoordinateGroupData> getCoordinateGroupByLabel(const std::string& label);
        void updateCoordinateGroup(const Data::CoordinateGroupData& updatedCoordGroup);
        void deleteCoordinateGroup(int id);
    };
}

namespace Presentation {
    class UserInterface {
    public:
        void createCoordinateGroup();
        void modifyCoordinateGroup();
        void viewAllCoordinateGroups();
        void viewCoordinateGroupByLabel();
        void deleteCoordinateGroup();
    };
}