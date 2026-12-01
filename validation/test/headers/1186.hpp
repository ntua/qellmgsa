#include <string>
#include <vector>
#include <memory>
#include <ctime>

namespace DataStorage {
    class CoordinateGroup {
    public:
        int ID;
        std::string Label;
        std::time_t Timestamp;
        struct PolarCoordinates {
            double r;
            double theta;
        } polar;
        struct CartesianCoordinates {
            double x;
            double y;
        } cartesian;
    };
}

namespace ServiceLayer {
    class CoordinateConverterService {
    public:
        virtual DataStorage::CoordinateGroup convertToCartesian(const DataStorage::CoordinateGroup& group) = 0;
        virtual DataStorage::CoordinateGroup convertToPolar(const DataStorage::CoordinateGroup& group) = 0;
    };
}

namespace ServiceLayer {
    class CoordinateDatabaseService : public ServiceLayer::CoordinateConverterService {
    public:
        std::vector<DataStorage::CoordinateGroup> groups;

        void addGroup(const DataStorage::CoordinateGroup& group);
        bool removeGroup(int ID);
        std::unique_ptr<DataStorage::CoordinateGroup> getGroupByLabel(const std::string& label) const;
        std::vector<std::unique_ptr<DataStorage::CoordinateGroup>> getAllGroups() const;
    };
}

namespace PresentationLayer {
    class GUIController {
    public:
        ServiceLayer::CoordinateDatabaseService& service;

        GUIController(ServiceLayer::CoordinateDatabaseService& s) : service(s) {}

        void createGroup();
        void modifyGroup();
        void viewAllGroups();
        void viewGroupByLabel();
        void deleteGroup();
    };
}

namespace ClientApplication {
    class DummyCoordinateConverterApp {
    public:
        PresentationLayer::GUIController controller;

        DummyCoordinateConverterApp() : controller(ServiceLayer::CoordinateDatabaseService()) {}

        void run();
    };
}