#ifndef DCC_APPLICATION_H
#define DCC_APPLICATION_H

#include <string>
#include <vector>
#include <memory>
#include <ctime>

namespace CoordinateConversionService {

class ConversionUtils {
public:
    static std::pair<double, double> polarToCartesian(double r, double theta);
    static std::pair<double, double> cartesianToPolar(double x, double y);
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

class CoordinateGroupBuilder {
public:
    static CoordinateGroup createFromCartesian(int id, const std::string& label, double x, double y);
    static CoordinateGroup createFromPolar(int id, const std::string& label, double r, double theta);
};

} // namespace CoordinateConversionService

namespace DatabaseService {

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
    std::unique_ptr<DatabaseConnection> connection;
public:
    explicit CoordinateGroupRepository(std::unique_ptr<DatabaseConnection> conn);
    bool insert(const CoordinateConversionService::CoordinateGroup& group);
    bool update(const CoordinateConversionService::CoordinateGroup& group);
    bool remove(int id);
    std::vector<CoordinateConversionService::CoordinateGroup> findAll();
    std::vector<CoordinateConversionService::CoordinateGroup> findByLabel(const std::string& label);
    CoordinateConversionService::CoordinateGroup findById(int id);
};

} // namespace DatabaseService

namespace ApiGatewayService {

class CoordinateGroupDTO {
private:
    int id;
    std::string label;
    std::string cartesian;
    std::string polar;
    std::string timestamp;
public:
    CoordinateGroupDTO(int id, const std::string& label,
                      const std::string& cartesian, const std::string& polar,
                      const std::string& timestamp);
    int getId() const;
    std::string getLabel() const;
    std::string getCartesian() const;
    std::string getPolar() const;
    std::string getTimestamp() const;
};

class CoordinateGroupRequest {
private:
    std::string label;
    std::string sourceType;
    double value1;
    double value2;
public:
    CoordinateGroupRequest(const std::string& label, const std::string& sourceType,
                          double value1, double value2);
    std::string getLabel() const;
    std::string getSourceType() const;
    double getValue1() const;
    double getValue2() const;
};

class CoordinateGroupResponse {
private:
    bool success;
    std::string message;
    std::vector<CoordinateGroupDTO> groups;
public:
    CoordinateGroupResponse(bool success, const std::string& message);
    CoordinateGroupResponse(bool success, const std::string& message,
                           const std::vector<CoordinateGroupDTO>& groups);
    bool isSuccess() const;
    std::string getMessage() const;
    const std::vector<CoordinateGroupDTO>& getGroups() const;
};

class CoordinateConversionFacade {
private:
    DatabaseService::CoordinateGroupRepository& repository;
public:
    explicit CoordinateConversionFacade(DatabaseService::CoordinateGroupRepository& repo);
    CoordinateGroupResponse createCoordinateGroup(const CoordinateGroupRequest& request);
    CoordinateGroupResponse updateCoordinateGroup(int id, const CoordinateGroupRequest& request);
    CoordinateGroupResponse deleteCoordinateGroup(int id);
    CoordinateGroupResponse getAllCoordinateGroups();
    CoordinateGroupResponse getCoordinateGroupByLabel(const std::string& label);
    CoordinateGroupResponse getCoordinateGroupById(int id);
};

} // namespace ApiGatewayService

namespace UserInterfaceService {

class CoordinateGroupViewModel {
private:
    int id;
    std::string label;
    std::string cartesian;
    std::string polar;
    std::string timestamp;
public:
    CoordinateGroupViewModel(int id, const std::string& label,
                            const std::string& cartesian, const std::string& polar,
                            const std::string& timestamp);
    int getId() const;
    std::string getLabel() const;
    std::string getCartesian() const;
    std::string getPolar() const;
    std::string getTimestamp() const;
};

class UserInterfaceController {
private:
    ApiGatewayService::CoordinateConversionFacade& facade;
public:
    explicit UserInterfaceController(ApiGatewayService::CoordinateConversionFacade& facade);
    void handleCreateRequest(const std::string& label, const std::string& type,
                            double value1, double value2);
    void handleUpdateRequest(int id, const std::string& label, const std::string& type,
                            double value1, double value2);
    void handleDeleteRequest(int id);
    std::vector<CoordinateGroupViewModel> handleViewAllRequest();
    std::vector<CoordinateGroupViewModel> handleViewByLabelRequest(const std::string& label);
    CoordinateGroupViewModel handleViewByIdRequest(int id);
    void displayError(const std::string& message);
};

} // namespace UserInterfaceService

#endif // DCC_APPLICATION_H