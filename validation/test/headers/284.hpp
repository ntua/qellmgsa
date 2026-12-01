#ifndef DCC_APPLICATION_H
#define DCC_APPLICATION_H

#include <string>
#include <vector>
#include <ctime>

// ============================================================================
// Microservices Architecture for DCC Application
// 
// Microservices identified:
// 1. CoordinateConversionService - Handles coordinate conversion logic
// 2. CoordinateStorageService    - Handles CRUD operations and DB persistence
// 3. APIGatewayService           - Entry point, routing, frontend communication
// ============================================================================

// Forward declarations for cross-namespace dependencies
namespace CoordinateConversionService {
    class CartesianCoordinate;
    class PolarCoordinate;
    class CoordinateGroup;
    class ConversionResponse;
}

namespace CoordinateStorageService {
    class StoredCoordinateGroup;
    class StorageResponse;
}

namespace APIGatewayService {
    class GatewayCoordinateGroup;
}

// ============================================================================
// Microservice 1: CoordinateConversionService
// Responsible for coordinate conversion between Cartesian and Polar formats
// ============================================================================
namespace CoordinateConversionService {

    class CartesianCoordinate {
    private:
        double x;
        double y;
    public:
        CartesianCoordinate();
        CartesianCoordinate(double x, double y);
        double getX() const;
        double getY() const;
        void setX(double x);
        void setY(double y);
    };

    class PolarCoordinate {
    private:
        double r;
        double theta;
    public:
        PolarCoordinate();
        PolarCoordinate(double r, double theta);
        double getR() const;
        double getTheta() const;
        void setR(double r);
        void setTheta(double theta);
    };

    class CoordinateGroup {
    private:
        CartesianCoordinate cartesian;
        PolarCoordinate polar;
    public:
        CoordinateGroup();
        CoordinateGroup(const CartesianCoordinate& cartesian, const PolarCoordinate& polar);
        CartesianCoordinate getCartesian() const;
        PolarCoordinate getPolar() const;
        void setCartesian(const CartesianCoordinate& cartesian);
        void setPolar(const PolarCoordinate& polar);
    };

    class ConversionResponse {
    private:
        bool success;
        std::string errorMessage;
        CoordinateGroup coordinateGroup;
    public:
        ConversionResponse();
        bool isSuccess() const;
        std::string getErrorMessage() const;
        CoordinateGroup getCoordinateGroup() const;
        void setSuccess(bool success);
        void setErrorMessage(const std::string& message);
        void setCoordinateGroup(const CoordinateGroup& group);
    };

    class CartesianToPolarConverter {
    public:
        CartesianToPolarConverter();
        PolarCoordinate convert(const CartesianCoordinate& cartesian) const;
    };

    class PolarToCartesianConverter {
    public:
        PolarToCartesianConverter();
        CartesianCoordinate convert(const PolarCoordinate& polar) const;
    };

    class ConversionValidator {
    private:
        double maxRadius;
        double maxCoordinateValue;
    public:
        ConversionValidator();
        bool validateCartesian(const CartesianCoordinate& cartesian) const;
        bool validatePolar(const PolarCoordinate& polar) const;
        std::string getValidationError() const;
    };

    class ConversionServiceController {
    private:
        CartesianToPolarConverter cartesianToPolarConverter;
        PolarToCartesianConverter polarToCartesianConverter;
        ConversionValidator validator;
    public:
        ConversionServiceController();
        ConversionResponse convertFromCartesian(double x, double y);
        ConversionResponse convertFromPolar(double r, double theta);
        ConversionResponse recalculateFromCartesian(const CoordinateGroup& group, double x, double y);
        ConversionResponse recalculateFromPolar(const CoordinateGroup& group, double r, double theta);
    };

} // namespace CoordinateConversionService

// ============================================================================
// Microservice 2: CoordinateStorageService
// Responsible for CRUD operations and MySQL database persistence
// ============================================================================
namespace CoordinateStorageService {

    class StoredCoordinateGroup {
    private:
        int id;
        std::string label;
        double cartesianX;
        double cartesianY;
        double polarR;
        double polarTheta;
        std::string timestamp;
    public:
        StoredCoordinateGroup();
        int getId() const;
        std::string getLabel() const;
        double getCartesianX() const;
        double getCartesianY() const;
        double getPolarR() const;
        double getPolarTheta() const;
        std::string getTimestamp() const;
        void setId(int id);
        void setLabel(const std::string& label);
        void setCartesianX(double x);
        void setCartesianY(double y);
        void setPolarR(double r);
        void setPolarTheta(double theta);
        void setTimestamp(const std::string& timestamp);
    };

    class StorageResponse {
    private:
        bool success;
        std::string errorMessage;
        std::vector<StoredCoordinateGroup> results;
    public:
        StorageResponse();
        bool isSuccess() const;
        std::string getErrorMessage() const;
        std::vector<StoredCoordinateGroup> getResults() const;
        void setSuccess(bool success);
        void setErrorMessage(const std::string& message);
        void setResults(const std::vector<StoredCoordinateGroup>& results);
        void addResult(const StoredCoordinateGroup& group);
    };

    class MySQLConnectionManager {
    private:
        std::string host;
        int port;
        std::string databaseName;
        std::string username;
        std::string password;
        bool connected;
    public:
        MySQLConnectionManager();
        MySQLConnectionManager(const std::string& host, int port,
                               const std::string& dbName,
                               const std::string& user,
                               const std::string& pass);
        bool connect();
        bool disconnect();
        bool isConnected() const;
        std::string getConnectionString() const;
    };

    class CoordinateGroupRepository {
    private:
        MySQLConnectionManager* connectionManager;
    public:
        CoordinateGroupRepository(MySQLConnectionManager* connManager);
        StoredCoordinateGroup insert(const StoredCoordinateGroup& group);
        StoredCoordinateGroup findById(int id);
        std::vector<StoredCoordinateGroup> findByLabel(const std::string& label);
        std::vector<StoredCoordinateGroup> findAll();
        StoredCoordinateGroup update(const StoredCoordinateGroup& group);
        bool deleteById(int id);
        bool exists(int id);
    };

    class StorageInputValidator {
    public:
        StorageInputValidator();
        bool validateLabel(const std::string& label) const;
        bool validateId(int id) const;
        bool validateCoordinateValues(double x, double y, double r, double theta) const;
        std::string getValidationError() const;
    };

    class StorageServiceController {
    private:
        CoordinateGroupRepository* repository;
        StorageInputValidator validator;
    public:
        StorageServiceController(CoordinateGroupRepository* repo);
        StorageResponse createCoordinateGroup(const std::string& label,
                                              double cartesianX, double cartesianY,
                                              double polarR, double polarTheta);
        StorageResponse getCoordinateGroupById(int id);
        StorageResponse getCoordinateGroupsByLabel(const std::string& label);
        StorageResponse getAllCoordinateGroups();
        StorageResponse updateCoordinateGroup(int id, const std::string& label,
                                              double cartesianX, double cartesianY,
                                              double polarR, double polarTheta);
        StorageResponse deleteCoordinateGroup(int id);
    };

} // namespace CoordinateStorageService

// ============================================================================
// Microservice 3: APIGatewayService
// Entry point for the frontend (Java Swing), routes requests to other services
// ============================================================================
namespace APIGatewayService {

    class GatewayCoordinateGroup {
    private:
        int id;
        std::string label;
        double cartesianX;
        double cartesianY;
        double polarR;
        double polarTheta;
        std::string timestamp;
    public:
        GatewayCoordinateGroup();
        int getId() const;
        std::string getLabel() const;
        double getCartesianX() const;
        double getCartesianY() const;
        double getPolarR() const;
        double getPolarTheta() const;
        std::string getTimestamp() const;
        void setId(int id);
        void setLabel(const std::string& label);
        void setCartesianX(double x);
        void setCartesianY(double y);
        void setPolarR(double r);
        void setPolarTheta(double theta);
        void setTimestamp(const std::string& timestamp);
    };

    class GatewayResponse {
    private:
        bool success;
        std::string errorMessage;
        std::vector<GatewayCoordinateGroup> coordinateGroups;
    public:
        GatewayResponse();
        bool isSuccess() const;
        std::string getErrorMessage() const;
        std::vector<GatewayCoordinateGroup> getCoordinateGroups() const;
        void setSuccess(bool success);
        void setErrorMessage(const std::string& message);
        void setCoordinateGroups(const std::vector<GatewayCoordinateGroup>& groups);
        void addCoordinateGroup(const GatewayCoordinateGroup& group);
    };

    class GatewayRequestDTO {
    private:
        std::string operationType;
        int coordinateGroupId;
        std::string label;
        double cartesianX;
        double cartesianY;
        double polarR;
        double polarTheta;
        std::string inputType; // "cartesian" or "polar"
    public:
        GatewayRequestDTO();
        std::string getOperationType() const;
        int getCoordinateGroupId() const;
        std::string getLabel() const;
        double getCartesianX() const;
        double getCartesianY() const;
        double getPolarR() const;
        double getPolarTheta() const;
        std::string getInputType() const;
        void setOperationType(const std::string& type);
        void setCoordinateGroupId(int id);
        void setLabel(const std::string& label);
        void setCartesianX(double x);
        void setCartesianY(double y);
        void setPolarR(double r);
        void setPolarTheta(double theta);
        void setInputType(const std::string& type);
    };

    class ConversionServiceClient {
    private:
        CoordinateConversionService::ConversionServiceController* conversionService;
    public:
        ConversionServiceClient(CoordinateConversionService::ConversionServiceController* service);
        CoordinateConversionService::ConversionResponse requestConversionFromCartesian(double x, double y);
        CoordinateConversionService::ConversionResponse requestConversionFromPolar(double r, double theta);
        CoordinateConversionService::ConversionResponse requestRecalculationFromCartesian(
            const CoordinateConversionService::CoordinateGroup& group, double x, double y);
        CoordinateConversionService::ConversionResponse requestRecalculationFromPolar(
            const CoordinateConversionService::CoordinateGroup& group, double r, double theta);
    };

    class StorageServiceClient {
    private:
        CoordinateStorageService::StorageServiceController* storageService;
    public:
        StorageServiceClient(CoordinateStorageService::StorageServiceController* service);
        CoordinateStorageService::StorageResponse requestCreate(const std::string& label,
                                                                 double cx, double cy,
                                                                 double pr, double pt);
        CoordinateStorageService::StorageResponse requestGetById(int id);
        CoordinateStorageService::StorageResponse requestGetByLabel(const std::string& label);
        CoordinateStorageService::StorageResponse requestGetAll();
        CoordinateStorageService::StorageResponse requestUpdate(int id, const std::string& label,
                                                                 double cx, double cy,
                                                                 double pr, double pt);
        CoordinateStorageService::StorageResponse requestDelete(int id);
    };

    class GatewayRequestValidator {
    public:
        GatewayRequestValidator();
        bool validateCreateRequest(const GatewayRequestDTO& request) const;
        bool validateRetrieveRequest(const GatewayRequestDTO& request) const;
        bool validateUpdateRequest(const GatewayRequestDTO& request) const;
        bool validateDeleteRequest(const GatewayRequestDTO& request) const;
        std::string getValidationError() const;
    };

    class GatewayResponseMapper {
    public:
        GatewayResponseMapper();
        GatewayCoordinateGroup mapFromStoredGroup(
            const CoordinateStorageService::StoredCoordinateGroup& stored) const;
        std::vector<GatewayCoordinateGroup> mapFromStoredGroups(
            const std::vector<CoordinateStorageService::StoredCoordinateGroup>& storedGroups) const;
        GatewayResponse buildSuccessResponse(const std::vector<GatewayCoordinateGroup>& groups) const;
        GatewayResponse buildErrorResponse(const std::string& errorMessage) const;
    };

    class APIGatewayController {
    private:
        ConversionServiceClient* conversionClient;
        StorageServiceClient* storageClient;
        GatewayRequestValidator requestValidator;
        GatewayResponseMapper responseMapper;
    public:
        APIGatewayController(ConversionServiceClient* convClient,
                             StorageServiceClient* storeClient);
        GatewayResponse createCoordinateGroup(const GatewayRequestDTO& request);
        GatewayResponse retrieveByLabel(const std::string& label);
        GatewayResponse retrieveAll();
        GatewayResponse modifyCoordinateGroup(const GatewayRequestDTO& request);
        GatewayResponse deleteCoordinateGroup(int id);
    };

} // namespace APIGatewayService

#endif // DCC_APPLICATION_H