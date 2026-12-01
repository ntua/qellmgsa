#ifndef DCC_H
#define DCC_H

#include <string>
#include <vector>

namespace ConversionService {

class CartesianCoordinate {
public:
    double getX() const;
    double getY() const;
    void setX(double x);
    void setY(double y);

private:
    double x;
    double y;
};

class PolarCoordinate {
public:
    double getR() const;
    double getTheta() const;
    void setR(double r);
    void setTheta(double theta);

private:
    double r;
    double theta;
};

class ICoordinateConverter {
public:
    virtual ~ICoordinateConverter() = default;
    virtual PolarCoordinate convertToPolar(const CartesianCoordinate& cart) = 0;
    virtual CartesianCoordinate convertToCartesian(const PolarCoordinate& pol) = 0;
};

class CoordinateConverter : public ICoordinateConverter {
public:
    PolarCoordinate convertToPolar(const CartesianCoordinate& cart) override;
    CartesianCoordinate convertToCartesian(const PolarCoordinate& pol) override;
};

} // namespace ConversionService

namespace StorageService {

class CoordinateGroupEntity {
public:
    int getId() const;
    std::string getLabel() const;
    std::string getTimestamp() const;
    ConversionService::CartesianCoordinate getCartesian() const;
    ConversionService::PolarCoordinate getPolar() const;
    void setId(int id);
    void setLabel(const std::string& label);
    void setTimestamp(const std::string& timestamp);
    void setCartesian(const ConversionService::CartesianCoordinate& cartesian);
    void setPolar(const ConversionService::PolarCoordinate& polar);

private:
    int id;
    std::string label;
    std::string timestamp;
    ConversionService::CartesianCoordinate cartesian;
    ConversionService::PolarCoordinate polar;
};

class MySQLConnection {
public:
    void connect();
    void disconnect();

private:
    std::string host;
    std::string user;
    std::string password;
    std::string database;
};

class ICoordinateGroupRepository {
public:
    virtual ~ICoordinateGroupRepository() = default;
    virtual void store(CoordinateGroupEntity& entity) = 0;
    virtual CoordinateGroupEntity retrieveById(int id) = 0;
    virtual std::vector<CoordinateGroupEntity> retrieveByLabel(const std::string& label) = 0;
    virtual std::vector<CoordinateGroupEntity> retrieveAll() = 0;
    virtual void update(const CoordinateGroupEntity& entity) = 0;
    virtual void remove(int id) = 0;
};

class MySQLCoordinateGroupRepository : public ICoordinateGroupRepository {
public:
    MySQLCoordinateGroupRepository();
    void store(CoordinateGroupEntity& entity) override;
    CoordinateGroupEntity retrieveById(int id) override;
    std::vector<CoordinateGroupEntity> retrieveByLabel(const std::string& label) override;
    std::vector<CoordinateGroupEntity> retrieveAll() override;
    void update(const CoordinateGroupEntity& entity) override;
    void remove(int id) override;

private:
    MySQLConnection connection;
};

} // namespace StorageService

namespace ManagementService {

class ManagementCoordinateGroup {
public:
    int getId() const;
    std::string getLabel() const;
    std::string getTimestamp() const;
    ConversionService::CartesianCoordinate getCartesian() const;
    ConversionService::PolarCoordinate getPolar() const;
    void setLabel(const std::string& label);
    void setCartesian(const ConversionService::CartesianCoordinate& cartesian);
    void setPolar(const ConversionService::PolarCoordinate& polar);

private:
    int id;
    std::string label;
    std::string timestamp;
    ConversionService::CartesianCoordinate cartesian;
    ConversionService::PolarCoordinate polar;
};

class GroupManagementService {
public:
    GroupManagementService(ConversionService::ICoordinateConverter* conv, StorageService::ICoordinateGroupRepository* repo);
    ManagementCoordinateGroup createFromCartesian(const std::string& label, double x, double y);
    ManagementCoordinateGroup createFromPolar(const std::string& label, double r, double theta);
    std::vector<ManagementCoordinateGroup> retrieveAll();
    std::vector<ManagementCoordinateGroup> retrieveByLabel(const std::string& label);
    void updateGroup(const ManagementCoordinateGroup& group);
    void deleteGroup(int id);

private:
    ConversionService::ICoordinateConverter* converter;
    StorageService::ICoordinateGroupRepository* repository;
};

} // namespace ManagementService

#endif // DCC_H