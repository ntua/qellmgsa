#ifndef DCC_ARCHITECTURE_H
#define DCC_ARCHITECTURE_H

#include <string>
#include <vector>

// Forward declarations for cross-namespace dependencies
namespace StorageMicroservice {
class CoordinateRepository;
}

namespace ConversionMicroservice {

class CartesianCoordinate {
private:
    double x_;
    double y_;

public:
    CartesianCoordinate(double x, double y);
    double getX() const;
    double getY() const;
};

class PolarCoordinate {
private:
    double r_;
    double theta_;

public:
    PolarCoordinate(double r, double theta);
    double getR() const;
    double getTheta() const;
};

class CoordinateConverter {
public:
    PolarCoordinate convertToPolar(const CartesianCoordinate& cartesian) const;
    CartesianCoordinate convertToCartesian(const PolarCoordinate& polar) const;
};

}  // namespace ConversionMicroservice

namespace ManagementMicroservice {

class CoordinateGroup {
private:
    int id_;
    std::string label_;
    std::string timestamp_;
    ConversionMicroservice::CartesianCoordinate cartesian_;
    ConversionMicroservice::PolarCoordinate polar_;

public:
    CoordinateGroup(int id, const std::string& label, const std::string& timestamp,
                    const ConversionMicroservice::CartesianCoordinate& cartesian,
                    const ConversionMicroservice::PolarCoordinate& polar);
    CoordinateGroup(const std::string& label, const std::string& timestamp,
                    const ConversionMicroservice::CartesianCoordinate& cartesian,
                    const ConversionMicroservice::PolarCoordinate& polar);
    void setId(int id);
    int getId() const;
    std::string getLabel() const;
    std::string getTimestamp() const;
    ConversionMicroservice::CartesianCoordinate getCartesian() const;
    ConversionMicroservice::PolarCoordinate getPolar() const;
    void setLabel(const std::string& label);
    void setCartesian(const ConversionMicroservice::CartesianCoordinate& cartesian);
    void setPolar(const ConversionMicroservice::PolarCoordinate& polar);
};

class CoordinateManager {
private:
    ConversionMicroservice::CoordinateConverter* converter_;
    StorageMicroservice::CoordinateRepository* repository_;

public:
    CoordinateManager(ConversionMicroservice::CoordinateConverter* converter,
                      StorageMicroservice::CoordinateRepository* repository);
    CoordinateGroup createGroupFromCartesian(const std::string& label,
                                             const ConversionMicroservice::CartesianCoordinate& cartesian);
    CoordinateGroup createGroupFromPolar(const std::string& label,
                                         const ConversionMicroservice::PolarCoordinate& polar);
    void modifyGroup(const CoordinateGroup& updatedGroup);
    void deleteGroup(int id);
    std::vector<CoordinateGroup> getGroupsByLabel(const std::string& label);
    std::vector<CoordinateGroup> getAllGroups();
    CoordinateGroup getGroupById(int id);
};

}  // namespace ManagementMicroservice

namespace StorageMicroservice {

class DatabaseConnector {
private:
    std::string connectionString_;

public:
    DatabaseConnector(const std::string& connectionString);
    void connect();
    void disconnect();
};

class CoordinateRepository {
private:
    DatabaseConnector* db_;

public:
    CoordinateRepository(DatabaseConnector* db);
    void storeGroup(ManagementMicroservice::CoordinateGroup& group);
    ManagementMicroservice::CoordinateGroup getGroupById(int id);
    std::vector<ManagementMicroservice::CoordinateGroup> getGroupsByLabel(const std::string& label);
    std::vector<ManagementMicroservice::CoordinateGroup> getAllGroups();
    void updateGroup(const ManagementMicroservice::CoordinateGroup& group);
    void deleteGroup(int id);
};

}  // namespace StorageMicroservice

namespace UIMicroservice {

class CreateCoordinateGroupController {
private:
    ManagementMicroservice::CoordinateManager* manager_;

public:
    CreateCoordinateGroupController(ManagementMicroservice::CoordinateManager* manager);
    void execute();
};

class RetrieveCoordinateGroupController {
private:
    ManagementMicroservice::CoordinateManager* manager_;

public:
    RetrieveCoordinateGroupController(ManagementMicroservice::CoordinateManager* manager);
    void retrieveByLabel(const std::string& label);
    void retrieveAll();
};

class UpdateCoordinateGroupController {
private:
    ManagementMicroservice::CoordinateManager* manager_;

public:
    UpdateCoordinateGroupController(ManagementMicroservice::CoordinateManager* manager);
    void execute();
};

class DeleteCoordinateGroupController {
private:
    ManagementMicroservice::CoordinateManager* manager_;

public:
    DeleteCoordinateGroupController(ManagementMicroservice::CoordinateManager* manager);
    void execute();
};

class UIMainController {
private:
    CreateCoordinateGroupController* createController_;
    RetrieveCoordinateGroupController* retrieveController_;
    UpdateCoordinateGroupController* updateController_;
    DeleteCoordinateGroupController* deleteController_;

public:
    UIMainController(ManagementMicroservice::CoordinateManager* manager);
    void run();
};

}  // namespace UIMicroservice

#endif  // DCC_ARCHITECTURE_H