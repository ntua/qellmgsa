#ifndef DCC_APPLICATION_H
#define DCC_APPLICATION_H

#include <string>
#include <vector>
#include <memory>
#include <ctime>

namespace CoordinateConversionService {

class ConversionUtility {
public:
    static std::pair<double, double> cartesianToPolar(double x, double y);
    static std::pair<double, double> polarToCartesian(double r, double theta);
};

class Coordinate {
public:
    virtual ~Coordinate() = default;
    virtual std::string toString() const = 0;
};

class CartesianCoordinate : public Coordinate {
private:
    double x;
    double y;
public:
    CartesianCoordinate(double x, double y);
    double getX() const;
    double getY() const;
    std::string toString() const override;
};

class PolarCoordinate : public Coordinate {
private:
    double r;
    double theta;
public:
    PolarCoordinate(double r, double theta);
    double getR() const;
    double getTheta() const;
    std::string toString() const override;
};

class CoordinateGroup {
private:
    int id;
    std::time_t timestamp;
    std::string label;
    std::unique_ptr<CartesianCoordinate> cartesian;
    std::unique_ptr<PolarCoordinate> polar;
public:
    CoordinateGroup(int id, const std::string& label,
                   std::unique_ptr<CartesianCoordinate> cartesian,
                   std::unique_ptr<PolarCoordinate> polar);
    int getId() const;
    std::time_t getTimestamp() const;
    std::string getLabel() const;
    const CartesianCoordinate* getCartesian() const;
    const PolarCoordinate* getPolar() const;
    void updateCartesian(double x, double y);
    void updatePolar(double r, double theta);
};

class ConversionService {
public:
    std::unique_ptr<CoordinateGroup> createCoordinateGroup(
        const std::string& label,
        const std::string& type,
        double val1, double val2);
    void updateCoordinateGroup(CoordinateGroup& group,
                              const std::string& type,
                              double val1, double val2);
};

} // namespace CoordinateConversionService

namespace DataAccessService {

class DatabaseConnection {
public:
    virtual ~DatabaseConnection() = default;
    virtual bool connect() = 0;
    virtual bool disconnect() = 0;
};

class MySQLConnection : public DatabaseConnection {
public:
    bool connect() override;
    bool disconnect() override;
};

class CoordinateGroupRepository {
private:
    std::unique_ptr<DatabaseConnection> dbConnection;
public:
    explicit CoordinateGroupRepository(std::unique_ptr<DatabaseConnection> connection);
    bool insertCoordinateGroup(const CoordinateConversionService::CoordinateGroup& group);
    bool updateCoordinateGroup(const CoordinateConversionService::CoordinateGroup& group);
    bool deleteCoordinateGroup(int id);
    std::vector<CoordinateConversionService::CoordinateGroup> getAllCoordinateGroups();
    std::vector<CoordinateConversionService::CoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
    std::unique_ptr<CoordinateConversionService::CoordinateGroup> getCoordinateGroupById(int id);
};

} // namespace DataAccessService

namespace UserInterfaceService {

class CoordinateGroupView {
public:
    virtual ~CoordinateGroupView() = default;
    virtual void display(const std::vector<CoordinateConversionService::CoordinateGroup>& groups) = 0;
    virtual void displayError(const std::string& message) = 0;
};

class SwingCoordinateGroupView : public CoordinateGroupView {
public:
    void display(const std::vector<CoordinateConversionService::CoordinateGroup>& groups) override;
    void displayError(const std::string& message) override;
};

class UserInterfaceController {
private:
    CoordinateConversionService::ConversionService& conversionService;
    DataAccessService::CoordinateGroupRepository& repository;
    CoordinateGroupView& view;
public:
    UserInterfaceController(
        CoordinateConversionService::ConversionService& conversionService,
        DataAccessService::CoordinateGroupRepository& repository,
        CoordinateGroupView& view);

    void createCoordinateGroup(const std::string& label, const std::string& type, double val1, double val2);
    void modifyCoordinateGroup(int id, const std::string& label, const std::string& type, double val1, double val2);
    void deleteCoordinateGroup(int id);
    void viewAllCoordinateGroups();
    void viewCoordinateGroupByLabel(const std::string& label);
};

} // namespace UserInterfaceService

#endif // DCC_APPLICATION_H