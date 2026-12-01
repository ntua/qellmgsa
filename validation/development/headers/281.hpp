#ifndef DCC_MICROSERVICES_H
#define DCC_MICROSERVICES_H

#include <string>
#include <vector>
#include <ctime>

// ============================================================================
// Microservice 1: ConversionService
//   Responsible for coordinate conversion logic between Cartesian and Polar.
// ============================================================================

// Forward declarations for cross-namespace dependencies
namespace StorageService {
    class CoordinateGroupEntity;
}

namespace ConversionService {

    class CartesianCoordinate {
    public:
        double x;
        double y;

        CartesianCoordinate();
        CartesianCoordinate(double x, double y);
        double getX() const;
        double getY() const;
        void setX(double x);
        void setY(double y);
    };

    class PolarCoordinate {
    public:
        double r;
        double theta;

        PolarCoordinate();
        PolarCoordinate(double r, double theta);
        double getR() const;
        double getTheta() const;
        void setR(double r);
        void setTheta(double theta);
    };

    class CoordinateGroup {
    public:
        CartesianCoordinate cartesian;
        PolarCoordinate polar;
        std::string label;

        CoordinateGroup();
        CoordinateGroup(const CartesianCoordinate& cartesian, const PolarCoordinate& polar, const std::string& label);
        CartesianCoordinate getCartesian() const;
        PolarCoordinate getPolar() const;
        std::string getLabel() const;
        void setCartesian(const CartesianCoordinate& cartesian);
        void setPolar(const PolarCoordinate& polar);
        void setLabel(const std::string& label);
    };

    class CoordinateConverter {
    public:
        PolarCoordinate cartesianToPolar(const CartesianCoordinate& cartesian) const;
        CartesianCoordinate polarToCartesian(const PolarCoordinate& polar) const;
    };

    class ConversionServiceController {
    private:
        CoordinateConverter converter;

    public:
        ConversionServiceController();
        CoordinateGroup createGroupFromCartesian(double x, double y, const std::string& label);
        CoordinateGroup createGroupFromPolar(double r, double theta, const std::string& label);
        CoordinateGroup updateGroupFromCartesian(const CoordinateGroup& group, double x, double y);
        CoordinateGroup updateGroupFromPolar(const CoordinateGroup& group, double r, double theta);
    };

} // namespace ConversionService


// ============================================================================
// Microservice 2: StorageService
//   Responsible for persistent storage (MySQL) of coordinate groups:
//   CRUD operations.
// ============================================================================

namespace StorageService {

    class CoordinateGroupEntity {
    public:
        int id;
        std::string label;
        double x;
        double y;
        double r;
        double theta;
        std::string timestamp;

        CoordinateGroupEntity();
        CoordinateGroupEntity(int id, const std::string& label, double x, double y,
                              double r, double theta, const std::string& timestamp);
        int getId() const;
        std::string getLabel() const;
        double getX() const;
        double getY() const;
        double getR() const;
        double getTheta() const;
        std::string getTimestamp() const;
        void setId(int id);
        void setLabel(const std::string& label);
        void setX(double x);
        void setY(double y);
        void setR(double r);
        void setTheta(double theta);
        void setTimestamp(const std::string& timestamp);
    };

    class MySQLConnectionManager {
    private:
        std::string host;
        int port;
        std::string databaseName;
        std::string username;
        std::string password;
        void* connectionHandle; // opaque DB connection handle

    public:
        MySQLConnectionManager();
        MySQLConnectionManager(const std::string& host, int port,
                               const std::string& databaseName,
                               const std::string& username,
                               const std::string& password);
        bool connect();
        bool disconnect();
        bool isConnected() const;
        void* getConnectionHandle() const;
    };

    class CoordinateGroupRepository {
    private:
        MySQLConnectionManager* connectionManager;

    public:
        CoordinateGroupRepository(MySQLConnectionManager* connectionManager);
        int insert(const CoordinateGroupEntity& entity);
        bool update(const CoordinateGroupEntity& entity);
        bool deleteById(int id);
        CoordinateGroupEntity findById(int id) const;
        std::vector<CoordinateGroupEntity> findByLabel(const std::string& label) const;
        std::vector<CoordinateGroupEntity> findAll() const;
    };

    class StorageServiceController {
    private:
        CoordinateGroupRepository* repository;

    public:
        StorageServiceController(CoordinateGroupRepository* repository);
        int storeCoordinateGroup(const std::string& label, double x, double y,
                                 double r, double theta);
        bool updateCoordinateGroup(int id, const std::string& label, double x, double y,
                                   double r, double theta);
        bool deleteCoordinateGroup(int id);
        CoordinateGroupEntity getCoordinateGroupById(int id) const;
        std::vector<CoordinateGroupEntity> getCoordinateGroupsByLabel(const std::string& label) const;
        std::vector<CoordinateGroupEntity> getAllCoordinateGroups() const;
    };

} // namespace StorageService


// ============================================================================
// Microservice 3: GatewayService
//   Acts as the API gateway / orchestrator between the frontend (Java Swing)
//   and the backend microservices. Coordinates calls between ConversionService
//   and StorageService.
// ============================================================================

namespace GatewayService {

    // Forward-declared cross-namespace dependencies are used via pointers

    class CoordinateGroupDTO {
    public:
        int id;
        std::string label;
        double x;
        double y;
        double r;
        double theta;
        std::string timestamp;

        CoordinateGroupDTO();
        CoordinateGroupDTO(int id, const std::string& label, double x, double y,
                           double r, double theta, const std::string& timestamp);
        int getId() const;
        std::string getLabel() const;
        double getX() const;
        double getY() const;
        double getR() const;
        double getTheta() const;
        std::string getTimestamp() const;
        void setId(int id);
        void setLabel(const std::string& label);
        void setX(double x);
        void setY(double y);
        void setR(double r);
        void setTheta(double theta);
        void setTimestamp(const std::string& timestamp);
    };

    class GatewayRequestHandler {
    private:
        ConversionService::ConversionServiceController* conversionController;
        StorageService::StorageServiceController* storageController;

    public:
        GatewayRequestHandler(ConversionService::ConversionServiceController* conversionCtrl,
                              StorageService::StorageServiceController* storageCtrl);

        // Create a coordinate group from Cartesian input, convert, and store
        CoordinateGroupDTO createFromCartesian(double x, double y, const std::string& label);

        // Create a coordinate group from Polar input, convert, and store
        CoordinateGroupDTO createFromPolar(double r, double theta, const std::string& label);

        // Retrieve by label
        std::vector<CoordinateGroupDTO> retrieveByLabel(const std::string& label) const;

        // Retrieve all
        std::vector<CoordinateGroupDTO> retrieveAll() const;

        // Modify coordinate group with new Cartesian values
        CoordinateGroupDTO modifyWithCartesian(int id, double x, double y, const std::string& label);

        // Modify coordinate group with new Polar values
        CoordinateGroupDTO modifyWithPolar(int id, double r, double theta, const std::string& label);

        // Delete coordinate group
        bool deleteCoordinateGroup(int id);
    };

    class GatewayEntityMapper {
    public:
        static CoordinateGroupDTO fromEntity(const StorageService::CoordinateGroupEntity& entity);
        static std::vector<CoordinateGroupDTO> fromEntities(const std::vector<StorageService::CoordinateGroupEntity>& entities);
    };

    class GatewayApplication {
    private:
        GatewayRequestHandler* requestHandler;

    public:
        GatewayApplication(GatewayRequestHandler* handler);
        void start();
        void stop();
        GatewayRequestHandler* getRequestHandler() const;
    };

} // namespace GatewayService

#endif // DCC_MICROSERVICES_H