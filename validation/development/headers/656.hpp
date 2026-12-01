#ifndef DCC_ARCHITECTURE_H
#define DCC_ARCHITECTURE_H

#include <string>
#include <vector>

namespace ConversionMicroservice {

struct CartesianCoordinate {
    double x;
    double y;
};

struct PolarCoordinate {
    double r;
    double theta;
};

class ConversionService {
public:
    PolarCoordinate convertCartesianToPolar(const CartesianCoordinate& cartesian) const;
    CartesianCoordinate convertPolarToCartesian(const PolarCoordinate& polar) const;
};

}  // namespace ConversionMicroservice

namespace DataMicroservice {

struct CoordinateGroupEntity {
    int id;
    std::string timestamp;
    std::string label;
    ConversionMicroservice::PolarCoordinate polar;
    ConversionMicroservice::CartesianCoordinate cartesian;
};

class DatabaseConnection {
private:
    std::string host;
    std::string user;
    std::string password;
    std::string databaseName;

public:
    DatabaseConnection(const std::string& h, const std::string& u, const std::string& p, const std::string& db);
    void connect();
    void disconnect();
};

class CoordinateGroupRepository {
private:
    DatabaseConnection connection;

public:
    CoordinateGroupRepository(const DatabaseConnection& conn);
    void insert(CoordinateGroupEntity& group);
    void update(const CoordinateGroupEntity& group);
    void remove(int id);
    std::vector<CoordinateGroupEntity> getAll();
    std::vector<CoordinateGroupEntity> getByLabel(const std::string& label);
    CoordinateGroupEntity getById(int id);
};

}  // namespace DataMicroservice

namespace ManagementMicroservice {

class ConversionClient {
public:
    ConversionMicroservice::PolarCoordinate convertCartesianToPolar(const ConversionMicroservice::CartesianCoordinate& cartesian);
    ConversionMicroservice::CartesianCoordinate convertPolarToCartesian(const ConversionMicroservice::PolarCoordinate& polar);
};

class DataClient {
public:
    void insert(DataMicroservice::CoordinateGroupEntity& group);
    void update(const DataMicroservice::CoordinateGroupEntity& group);
    void remove(int id);
    std::vector<DataMicroservice::CoordinateGroupEntity> getAll();
    std::vector<DataMicroservice::CoordinateGroupEntity> getByLabel(const std::string& label);
    DataMicroservice::CoordinateGroupEntity getById(int id);
};

class CoordinateGroupManager {
private:
    ConversionClient conversionClient;
    DataClient dataClient;

public:
    void createCoordinateGroup(const std::string& label, const std::string& sourceType, double value1, double value2);
    void modifyCoordinateGroup(int id, const std::string& newLabel, const std::string& sourceType, double value1, double value2);
    void deleteCoordinateGroup(int id);
    std::vector<DataMicroservice::CoordinateGroupEntity> viewAllCoordinateGroups();
    std::vector<DataMicroservice::CoordinateGroupEntity> viewCoordinateGroupsByLabel(const std::string& label);
};

}  // namespace ManagementMicroservice

#endif  // DCC_ARCHITECTURE_H