#ifndef DCC_ARCHITECTURE_H
#define DCC_ARCHITECTURE_H

#include <string>
#include <vector>

namespace ConversionService {

class CartesianCoordinate {
private:
    double x;
    double y;
public:
    CartesianCoordinate();
    CartesianCoordinate(double x, double y);
    double GetX() const;
    double GetY() const;
    void SetX(double x);
    void SetY(double y);
};

class PolarCoordinate {
private:
    double r;
    double theta;
public:
    PolarCoordinate();
    PolarCoordinate(double r, double theta);
    double GetR() const;
    double GetTheta() const;
    void SetR(double r);
    void SetTheta(double theta);
};

class CoordinateConverter {
public:
    PolarCoordinate ConvertToPolar(const CartesianCoordinate& cart) const;
    CartesianCoordinate ConvertToCartesian(const PolarCoordinate& pol) const;
};

} // namespace ConversionService

namespace ManagementService {

class CoordinateGroupDTO {
private:
    int id;
    std::string timestamp;
    std::string label;
    ConversionService::CartesianCoordinate cartesian;
    ConversionService::PolarCoordinate polar;
public:
    CoordinateGroupDTO();
    int GetId() const;
    std::string GetTimestamp() const;
    std::string GetLabel() const;
    const ConversionService::CartesianCoordinate& GetCartesian() const;
    const ConversionService::PolarCoordinate& GetPolar() const;
    void SetId(int id);
    void SetTimestamp(const std::string& timestamp);
    void SetLabel(const std::string& label);
    void SetCartesian(const ConversionService::CartesianCoordinate& cartesian);
    void SetPolar(const ConversionService::PolarCoordinate& polar);
};

class ConversionClient {
public:
    ConversionService::PolarCoordinate ConvertToPolar(const ConversionService::CartesianCoordinate& cart);
    ConversionService::CartesianCoordinate ConvertToCartesian(const ConversionService::PolarCoordinate& pol);
};

class DatabaseClient {
public:
    bool Insert(CoordinateGroupDTO& dto);
    bool Update(const CoordinateGroupDTO& dto);
    bool Delete(int id);
    std::vector<CoordinateGroupDTO> GetAll();
    std::vector<CoordinateGroupDTO> GetByLabel(const std::string& label);
};

class CoordinateManager {
private:
    ConversionClient conversionClient;
    DatabaseClient databaseClient;
public:
    CoordinateManager();
    bool CreateCoordinateGroup(const std::string& label, bool isCartesian, double val1, double val2);
    bool ModifyCoordinateGroup(int id, const std::string& newLabel, bool isCartesian, double val1, double val2);
    std::vector<CoordinateGroupDTO> ViewAllCoordinateGroups();
    std::vector<CoordinateGroupDTO> ViewCoordinateGroupByLabel(const std::string& label);
    bool DeleteCoordinateGroup(int id);
};

} // namespace ManagementService

namespace DatabaseService {

class DatabaseConnection {
public:
    DatabaseConnection();
    ~DatabaseConnection();
    bool Connect(const std::string& host, int port, const std::string& user, const std::string& password, const std::string& database);
};

class CoordinateGroupEntity {
private:
    int id;
    std::string timestamp;
    std::string label;
    ConversionService::CartesianCoordinate cartesian;
    ConversionService::PolarCoordinate polar;
public:
    CoordinateGroupEntity();
    int GetId() const;
    std::string GetTimestamp() const;
    std::string GetLabel() const;
    const ConversionService::CartesianCoordinate& GetCartesian() const;
    const ConversionService::PolarCoordinate& GetPolar() const;
    void SetId(int id);
    void SetTimestamp(const std::string& timestamp);
    void SetLabel(const std::string& label);
    void SetCartesian(const ConversionService::CartesianCoordinate& cartesian);
    void SetPolar(const ConversionService::PolarCoordinate& polar);
};

class CoordinateGroupRepository {
private:
    DatabaseConnection connection;
public:
    CoordinateGroupRepository();
    bool Insert(CoordinateGroupEntity& entity);
    bool Update(const CoordinateGroupEntity& entity);
    bool Delete(int id);
    std::vector<CoordinateGroupEntity> GetAll();
    std::vector<CoordinateGroupEntity> GetByLabel(const std::string& label);
};

} // namespace DatabaseService

#endif // DCC_ARCHITECTURE_H