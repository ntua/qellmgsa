#include <string>
#include <vector>
#include <memory>
#include <ctime>

namespace DataStorage {
    class CoordinateGroup {
    public:
        int ID;
        std::time_t timestamp;
        std::string label;
        std::pair<double, double> polarCoordinates;
        std::pair<double, double> cartesianCoordinates;
    };
}

namespace ServiceLayer {
    class CoordinateConverter {
    public:
        virtual DataStorage::CoordinateGroup convertToPolar(const DataStorage::CoordinateGroup& group) = 0;
        virtual DataStorage::CoordinateGroup convertToCartesian(const DataStorage::CoordinateGroup& group) = 0;
    };

    class CoordinateService {
    public:
        void createCoordinateGroup(DataStorage::CoordinateGroup group);
        std::vector<DataStorage::CoordinateGroup> getAllCoordinateGroups();
        std::vector<DataStorage::CoordinateGroup> getCoordinateGroupByLabel(const std::string& label);
        bool updateCoordinateGroup(int id, DataStorage::CoordinateGroup newGroup);
        bool deleteCoordinateGroup(int id);
    };
}

namespace ClientLayer {
    class UserInterface {
    public:
        void displayAllGroups(const std::vector<DataStorage::CoordinateGroup>& groups);
        void displayGroupByLabel(const std::vector<DataStorage::CoordinateGroup>& groups);
        int getUserInput();
        DataStorage::CoordinateGroup getNewGroupDetails();
        std::string getLabelFromUser();
    };
}

namespace DatabaseLayer {
    class DatabaseConnector {
    public:
        void connect(const std::string& host, const std::string& user, const std::string& password);
        void saveCoordinateGroup(const DataStorage::CoordinateGroup& group);
        std::vector<DataStorage::CoordinateGroup> loadAllGroups();
        std::vector<DataStorage::CoordinateGroup> findByLabel(const std::string& label);
        bool updateGroup(int id, const DataStorage::CoordinateGroup& newGroup);
        bool deleteGroup(int id);
    };
}