#include <string>
#include <vector>
#include <ctime>

namespace Data {
    class CoordinateGroupData {
    public:
        int ID;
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
        static Data::CoordinateGroupData convertPolarToCartesian(const Data::CoordinateGroupData& polarData);
        static Data::CoordinateGroupData convertCartesianToPolar(const Data::CoordinateGroupData& cartesianData);
    };

    class CoordinateGroupManager {
    public:
        void createCoordinateGroup(const Data::CoordinateGroupData& data);
        std::vector<Data::CoordinateGroupData> getAllCoordinateGroups();
        std::vector<Data::CoordinateGroupData> getCoordinateGroupByLabel(const std::string& label);
        bool updateCoordinateGroup(const Data::CoordinateGroupData& newData);
        bool deleteCoordinateGroup(int ID);
    };
}

namespace Presentation {
    class UserInterface {
    public:
        void displayAllGroups(const std::vector<Data::CoordinateGroupData>& groups);
        void displayGroupByLabel(const std::vector<Data::CoordinateGroupData>& groups);
        int getUserInputID();
        std::string getUserInputLabel();
        Data::CoordinateGroupData getUserInputCreate();
        Data::CoordinateGroupData getUserInputModify();
    };
}