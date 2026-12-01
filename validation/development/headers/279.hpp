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
//   Responsible for persistent storage, retrieval, modification, and deletion
//   of coordinate groups in a MySQL database.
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
        std::time_t timestamp;

        CoordinateGroupEntity();
        CoordinateGroupEntity(int id, const std::string& label, double x, double y,
                              double r, double theta, std::time_t timestamp);
        int getId() const;
        std::string getLabel() const;
        double getX() const;
        double getY() const;
        double getR() const;
        double getTheta() const;
        std::time_t getTimestamp() const;
        void setId(int id);
        void setLabel(const std::string& label);
        void setX(double x);
        void setY(double y);
        void setR(double r);
        void setTheta(double theta);
        void setTimestamp(std::time_t timestamp);
    };

    class MySQLDatabaseConnection {
    private:
        std::string host;
        int port;
        std::string databaseName;
        std::string username;
        std::string password;
        bool connected;

    public:
        MySQLDatabaseConnection();
        MySQLDatabaseConnection(const std::string& host, int port,
                                const std::string& databaseName,
                                const std::string& username,
                                const std::string& password);
        bool connect();
        bool disconnect();
        bool isConnected() const;
    };

    class CoordinateGroupRepository {
    private:
        MySQLDatabaseConnection* dbConnection;

    public:
        CoordinateGroupRepository(MySQLDatabaseConnection* dbConnection);
        int insert(const CoordinateGroupEntity& entity);
        CoordinateGroupEntity findById(int id) const;
        std::vector<CoordinateGroupEntity> findByLabel(const std::string& label) const;
        std::vector<CoordinateGroupEntity> findAll() const;
        bool update(const CoordinateGroupEntity& entity);
        bool deleteById(int id);
    };

    class StorageServiceController {
    private:
        CoordinateGroupRepository* repository;

    public:
        StorageServiceController(CoordinateGroupRepository* repository);
        int storeCoordinateGroup(const std::string& label, double x, double y,
                                 double r, double theta);
        CoordinateGroupEntity retrieveById(int id) const;
        std::vector<CoordinateGroupEntity> retrieveByLabel(const std::string& label) const;
        std::vector<CoordinateGroupEntity> retrieveAll() const;
        bool modifyCoordinateGroup(int id, const std::string& label,
                                   double x, double y, double r, double theta);
        bool deleteCoordinateGroup(int id);
    };

} // namespace StorageService

// ============================================================================
// Microservice 3: GatewayService
//   Acts as the API gateway / orchestrator that the frontend (Java Swing)
//   communicates with. Coordinates calls between ConversionService and
//   StorageService.
// ============================================================================

namespace GatewayService {

    class CoordinateGroupDTO {
    public:
        int id;
        std::string label;
        double x;
        double y;
        double r;
        double theta;
        std::time_t timestamp;

        CoordinateGroupDTO();
        CoordinateGroupDTO(int id, const std::string& label, double x, double y,
                           double r, double theta, std::time_t timestamp);
        int getId() const;
        std::string getLabel() const;
        double getX() const;
        double getY() const;
        double getR() const;
        double getTheta() const;
        std::time_t getTimestamp() const;
        void setId(int id);
        void setLabel(const std::string& label);
        void setX(double x);
        void setY(double y);
        void setR(double r);
        void setTheta(double theta);
        void setTimestamp(std::time_t timestamp);
    };

    class DTOMapper {
    public:
        static CoordinateGroupDTO fromEntity(const StorageService::CoordinateGroupEntity& entity);
        static std::vector<CoordinateGroupDTO> fromEntityList(const std::vector<StorageService::CoordinateGroupEntity>& entities);
    };

    class GatewayServiceController {
    private:
        ConversionService::ConversionServiceController* conversionController;
        StorageService::StorageServiceController* storageController;

    public:
        GatewayServiceController(ConversionService::ConversionServiceController* conversionController,
                                 StorageService::StorageServiceController* storageController);

        CoordinateGroupDTO createFromCartesian(double x, double y, const std::string& label);
        CoordinateGroupDTO createFromPolar(double r, double theta, const std::string& label);
        CoordinateGroupDTO getById(int id) const;
        std::vector<CoordinateGroupDTO> getByLabel(const std::string& label) const;
        std::vector<CoordinateGroupDTO> getAll() const;
        CoordinateGroupDTO modifyCartesian(int id, double x, double y);
        CoordinateGroupDTO modifyPolar(int id, double r, double theta);
        CoordinateGroupDTO modifyLabel(int id, const std::string& label);
        bool remove(int id);
    };

    class RequestValidator {
    public:
        static bool validateCartesianInput(double x, double y);
        static bool validatePolarInput(double r, double theta);
        static bool validateLabel(const std::string& label);
        static bool validateId(int id);
    };

} // namespace GatewayService

#endif // DCC_MICROSERVICES_H