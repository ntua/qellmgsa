#ifndef DCC_ARCHITECTURE_H
#define DCC_ARCHITECTURE_H

#include <string>
#include <vector>

namespace ConversionMicroservice {

class ConversionCartesianCoordinate {
public:
    double x;
    double y;
};

class ConversionPolarCoordinate {
public:
    double r;
    double theta;
};

class ConversionCoordinateGroup {
public:
    std::string label;
    ConversionCartesianCoordinate cartesian;
    ConversionPolarCoordinate polar;
};

class ConversionService {
public:
    ConversionCoordinateGroup createGroupFromCartesian(const std::string& label, double x, double y);
    ConversionCoordinateGroup createGroupFromPolar(const std::string& label, double r, double theta);
    ConversionPolarCoordinate convertToPolar(double x, double y);
    ConversionCartesianCoordinate convertToCartesian(double r, double theta);
};

}  // namespace ConversionMicroservice

namespace StorageMicroservice {

class StorageCartesianCoordinate {
public:
    double x;
    double y;
};

class StoragePolarCoordinate {
public:
    double r;
    double theta;
};

class StorageCoordinateGroup {
public:
    int id;
    std::string label;
    std::string timestamp;
    StorageCartesianCoordinate cartesian;
    StoragePolarCoordinate polar;
};

class DatabaseConnection {
public:
    void connect();
    void disconnect();
};

class StorageService {
private:
    DatabaseConnection connection;

public:
    void create(StorageCoordinateGroup& group);
    StorageCoordinateGroup getById(int id);
    std::vector<StorageCoordinateGroup> searchByLabel(const std::string& label);
    std::vector<StorageCoordinateGroup> getAll();
    void update(const StorageCoordinateGroup& group);
    void remove(int id);
};

}  // namespace StorageMicroservice

namespace UIMicroservice {

// Forward declarations for cross-namespace dependencies (used as pointers)
namespace ConversionMicroservice {
class ConversionService;
}

namespace StorageMicroservice {
class StorageService;
}

class GroupMapper {
public:
    StorageMicroservice::StorageCoordinateGroup mapToStorage(const ConversionMicroservice::ConversionCoordinateGroup& conv);
    ConversionMicroservice::ConversionCoordinateGroup mapToConversion(const StorageMicroservice::StorageCoordinateGroup& stor);
};

class ConversionClient {
private:
    ConversionMicroservice::ConversionService* service;

public:
    ConversionMicroservice::ConversionCoordinateGroup createGroupFromCartesian(const std::string& label, double x, double y);
    ConversionMicroservice::ConversionCoordinateGroup createGroupFromPolar(const std::string& label, double r, double theta);
    ConversionMicroservice::ConversionPolarCoordinate convertToPolar(double x, double y);
    ConversionMicroservice::ConversionCartesianCoordinate convertToCartesian(double r, double theta);
};

class StorageClient {
private:
    StorageMicroservice::StorageService* service;

public:
    void create(StorageMicroservice::StorageCoordinateGroup& group);
    StorageMicroservice::StorageCoordinateGroup getById(int id);
    std::vector<StorageMicroservice::StorageCoordinateGroup> searchByLabel(const std::string& label);
    std::vector<StorageMicroservice::StorageCoordinateGroup> getAll();
    void update(const StorageMicroservice::StorageCoordinateGroup& group);
    void remove(int id);
};

class UserInterface {
private:
    ConversionClient conversionClient;
    StorageClient storageClient;
    GroupMapper mapper;

public:
    void createNewGroup();
    void retrieveByLabel(const std::string& label);
    void viewAll();
    void modifyGroup(int id);
    void deleteGroup(int id);
};

}  // namespace UIMicroservice

#endif  // DCC_ARCHITECTURE_H