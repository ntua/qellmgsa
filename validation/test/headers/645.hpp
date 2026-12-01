#ifndef DCC_CLASS_DIAGRAM_H
#define DCC_CLASS_DIAGRAM_H

#include <string>
#include <vector>
#include <ctime>

namespace ManagementMicroservice {

class CartesianCoordinate {
public:
    double x;
    double y;
};

class PolarCoordinate {
public:
    double r;
    double theta;
};

class CoordinateGroup {
public:
    int id;
    std::string label;
    std::time_t timestamp;
    CartesianCoordinate cartesian;
    PolarCoordinate polar;
};

}

namespace ConversionMicroservice {

class CoordinateConverter {
public:
    ManagementMicroservice::PolarCoordinate convertToPolar(const ManagementMicroservice::CartesianCoordinate& cart);
    ManagementMicroservice::CartesianCoordinate convertToCartesian(const ManagementMicroservice::PolarCoordinate& pol);
};

}

namespace StorageMicroservice {

class DatabaseConnection {
public:
    void connect();
    void disconnect();
};

class CoordinateRepository {
private:
    DatabaseConnection connection;
public:
    void storeGroup(const ManagementMicroservice::CoordinateGroup& group);
    std::vector<ManagementMicroservice::CoordinateGroup> getAllGroups();
    ManagementMicroservice::CoordinateGroup getGroupByLabel(const std::string& label);
    void updateGroup(const ManagementMicroservice::CoordinateGroup& group);
    void deleteGroup(int id);
};

}

namespace ManagementMicroservice {

class CoordinateManager {
private:
    ConversionMicroservice::CoordinateConverter converter;
    StorageMicroservice::CoordinateRepository repository;
public:
    void createGroupFromCartesian(const CartesianCoordinate& cart, const std::string& label);
    void createGroupFromPolar(const PolarCoordinate& pol, const std::string& label);
    std::vector<CoordinateGroup> retrieveAll();
    CoordinateGroup retrieveByLabel(const std::string& label);
    void modifyGroup(const CoordinateGroup& updatedGroup);
    void deleteGroup(int id);
};

}

namespace UIMicroservice {

class UserInterface {
private:
    ManagementMicroservice::CoordinateManager manager;
public:
    void run();
    void createNewGroup();
    void viewAllGroups();
    void viewGroupByLabel();
    void modifyGroup();
    void deleteGroup();
};

}

#endif // DCC_CLASS_DIAGRAM_H