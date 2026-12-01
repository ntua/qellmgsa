#include <string>
#include <vector>
#include <ctime>

namespace Data {
    class CoordinateGroupData {
    public:
        int ID;
        std::string Label;
        double polar_r, polar_theta;
        double cartesian_x, cartesian_y;
        time_t timestamp;
    };
}

namespace Business {
    class CoordinateConverter {
    public:
        static Data::CoordinateGroupData convertPolarToCartesian(const Data::CoordinateGroupData& group);
        static Data::CoordinateGroupData convertCartesianToPolar(const Data::CoordinateGroupData& group);
    };

    class CoordinateRepository {
    public:
        std::vector<Data::CoordinateGroupData> groups;
        int addGroup(const Data::CoordinateGroupData& group);
        bool updateGroup(int id, const Data::CoordinateGroupData& newGroup);
        bool deleteGroup(int id);
        Data::CoordinateGroupData getGroupById(int id);
        std::vector<Data::CoordinateGroupData> getAllGroups();
        std::vector<Data::CoordinateGroupData> getGroupsByLabel(const std::string& label);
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