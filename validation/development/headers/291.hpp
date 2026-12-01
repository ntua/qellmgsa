#ifndef DCC_MICROSERVICES_H
#define DCC_MICROSERVICES_H

#include <string>
#include <vector>
#include <cstdint>

// ============================================================================
// Microservice 1: GatewayService
//   - Handles the GUI (Swing-like front-end), user interaction, and routing
//     requests to the appropriate microservice.
// ============================================================================

// Forward declarations for cross-namespace dependencies
namespace CoordinateService {
    class CoordinateGroupDTO;
}

namespace GatewayService {

    // Represents the data transferred from the UI to backend services
    class GatewayCoordinateRequest {
    public:
        std::string label;
        std::string sourceType; // "Cartesian" or "Polar"
        double value1;          // x or r
        double value2;          // y or theta

        std::string getLabel() const;
        void setLabel(const std::string& label);
        std::string getSourceType() const;
        void setSourceType(const std::string& type);
        double getValue1() const;
        void setValue1(double v);
        double getValue2() const;
        void setValue2(double v);
    };

    // Represents a response sent back to the UI layer
    class GatewayResponse {
    public:
        bool success;
        std::string message;
        std::vector<CoordinateService::CoordinateGroupDTO> coordinateGroups;

        bool isSuccess() const;
        void setSuccess(bool s);
        std::string getMessage() const;
        void setMessage(const std::string& msg);
    };

    // Validates user input before forwarding to services
    class InputValidator {
    public:
        bool validateCoordinateInput(const GatewayCoordinateRequest& request) const;
        bool validateLabel(const std::string& label) const;
        std::string getErrorMessage() const;

    private:
        std::string lastError;
    };

    // The main GUI window — represents the Swing-based graphical interface
    class MainWindow {
    public:
        void initialize();
        void display();
        void showError(const std::string& message);
        void showCoordinateGroups(const std::vector<CoordinateService::CoordinateGroupDTO>& groups);
        void onAddButtonClicked();
        void onUpdateButtonClicked();
        void onDeleteButtonClicked();
        void onViewAllButtonClicked();
        void onFindByLabelButtonClicked();

    private:
        std::string selectedSourceType;
        std::string labelField;
        std::string value1Field;
        std::string value2Field;
        int selectedGroupIndex;
    };

    // Routes requests from the GUI to the appropriate microservice endpoint
    class APIGatewayRouter {
    public:
        GatewayResponse createCoordinateGroup(const GatewayCoordinateRequest& request);
        GatewayResponse modifyCoordinateGroup(int id, const GatewayCoordinateRequest& request);
        GatewayResponse deleteCoordinateGroup(int id);
        GatewayResponse viewAllCoordinateGroups();
        GatewayResponse viewCoordinateGroupsByLabel(const std::string& label);

    private:
        std::string coordinateServiceUrl;
        std::string conversionServiceUrl;
        InputValidator validator;
    };

} // namespace GatewayService


// ============================================================================
// Microservice 2: ConversionService
//   - Handles all coordinate conversion logic between Cartesian and Polar.
// ============================================================================

namespace ConversionService {

    // Represents a Cartesian coordinate pair
    class CartesianCoordinate {
    public:
        double x;
        double y;

        CartesianCoordinate();
        CartesianCoordinate(double x, double y);
        double getX() const;
        void setX(double x);
        double getY() const;
        void setY(double y);
    };

    // Represents a Polar coordinate pair
    class PolarCoordinate {
    public:
        double r;
        double theta;

        PolarCoordinate();
        PolarCoordinate(double r, double theta);
        double getR() const;
        void setR(double r);
        double getTheta() const;
        void setTheta(double theta);
    };

    // Request object for conversion operations
    class ConversionRequest {
    public:
        std::string sourceType; // "Cartesian" or "Polar"
        double value1;
        double value2;

        std::string getSourceType() const;
        void setSourceType(const std::string& type);
    };

    // Response object containing both coordinate representations
    class ConversionResult {
    public:
        CartesianCoordinate cartesian;
        PolarCoordinate polar;
        bool success;
        std::string errorMessage;

        bool isSuccess() const;
    };

    // Performs the actual mathematical conversion between coordinate systems
    class CoordinateConverter {
    public:
        PolarCoordinate cartesianToPolar(const CartesianCoordinate& cartesian) const;
        CartesianCoordinate polarToCartesian(const PolarCoordinate& polar) const;
    };

    // Controller that exposes conversion as a service endpoint
    class ConversionController {
    public:
        ConversionResult convert(const ConversionRequest& request);

    private:
        CoordinateConverter converter;
    };

} // namespace ConversionService


// ============================================================================
// Microservice 3: CoordinateService
//   - Manages CRUD operations for coordinate groups, interacts with the
//     database, and orchestrates calls to the ConversionService.
// ============================================================================

namespace CoordinateService {

    // Data Transfer Object representing a coordinate group exchanged between services
    class CoordinateGroupDTO {
    public:
        int id;
        std::string timestamp;
        std::string label;
        double x;
        double y;
        double r;
        double theta;

        int getId() const;
        void setId(int id);
        std::string getTimestamp() const;
        void setTimestamp(const std::string& ts);
        std::string getLabel() const;
        void setLabel(const std::string& label);
        double getX() const;
        void setX(double x);
        double getY() const;
        void setY(double y);
        double getR() const;
        void setR(double r);
        double getTheta() const;
        void setTheta(double theta);
    };

    // Entity class representing a coordinate group as stored in the database
    class CoordinateGroupEntity {
    public:
        int id;               // Auto-generated unique primary key
        std::string timestamp; // Automatically assigned date/time of creation
        std::string label;     // Unique user-defined label
        double polarR;
        double polarTheta;
        double cartesianX;
        double cartesianY;

        int getId() const;
        void setId(int id);
        std::string getTimestamp() const;
        void setTimestamp(const std::string& ts);
        std::string getLabel() const;
        void setLabel(const std::string& label);
        double getPolarR() const;
        void setPolarR(double r);
        double getPolarTheta() const;
        void setPolarTheta(double theta);
        double getCartesianX() const;
        void setCartesianX(double x);
        double getCartesianY() const;
        void setCartesianY(double y);
    };

    // Manages the TCP/IP connection to the MySQL database
    class DatabaseConnection {
    public:
        bool connect(const std::string& host, int port, const std::string& dbName,
                     const std::string& username, const std::string& password);
        void disconnect();
        bool isConnected() const;

    private:
        std::string host;
        int port;
        std::string databaseName;
        std::string username;
        std::string password;
        bool connected;
    };

    // Repository class — performs direct SQL operations on the CoordinateGroup table
    class CoordinateGroupRepository {
    public:
        CoordinateGroupRepository(DatabaseConnection& dbConnection);

        int insert(const CoordinateGroupEntity& entity);
        bool update(const CoordinateGroupEntity& entity);
        bool deleteById(int id);
        CoordinateGroupEntity findById(int id) const;
        std::vector<CoordinateGroupEntity> findAll() const;
        std::vector<CoordinateGroupEntity> findByLabel(const std::string& label) const;

    private:
        DatabaseConnection& dbConnection;
    };

    // Mapper that converts between entity and DTO representations
    class CoordinateGroupMapper {
    public:
        static CoordinateGroupDTO toDTO(const CoordinateGroupEntity& entity);
        static CoordinateGroupEntity toEntity(const CoordinateGroupDTO& dto);
    };

    // Client proxy that calls the ConversionService microservice
    class ConversionServiceClient {
    public:
        ConversionServiceClient(const std::string& conversionServiceUrl);

        void convertCartesianToPolar(double x, double y, double& outR, double& outTheta) const;
        void convertPolarToCartesian(double r, double theta, double& outX, double& outY) const;

    private:
        std::string serviceUrl;
    };

    // Request object for creating a coordinate group
    class CreateCoordinateGroupRequest {
    public:
        std::string label;
        std::string sourceType; // "Cartesian" or "Polar"
        double value1;
        double value2;
    };

    // Request object for modifying a coordinate group
    class ModifyCoordinateGroupRequest {
    public:
        int id;
        std::string newLabel;
        std::string sourceType;
        double value1;
        double value2;
    };

    // Service response wrapping operation results
    class CoordinateServiceResponse {
    public:
        bool success;
        std::string message;
        std::vector<CoordinateGroupDTO> groups;

        bool isSuccess() const;
        std::string getMessage() const;
    };

    // Business logic service — orchestrates conversion and persistence
    class CoordinateGroupService {
    public:
        CoordinateGroupService(CoordinateGroupRepository& repository,
                               ConversionServiceClient& conversionClient);

        CoordinateServiceResponse createCoordinateGroup(const CreateCoordinateGroupRequest& request);
        CoordinateServiceResponse modifyCoordinateGroup(const ModifyCoordinateGroupRequest& request);
        CoordinateServiceResponse deleteCoordinateGroup(int id);
        CoordinateServiceResponse getAllCoordinateGroups();
        CoordinateServiceResponse getCoordinateGroupsByLabel(const std::string& label);

    private:
        CoordinateGroupRepository& repository;
        ConversionServiceClient& conversionClient;
        std::string generateTimestamp() const;
    };

    // REST-like controller that exposes endpoints for the CoordinateService
    class CoordinateGroupController {
    public:
        CoordinateGroupController(CoordinateGroupService& service);

        CoordinateServiceResponse handleCreate(const CreateCoordinateGroupRequest& request);
        CoordinateServiceResponse handleModify(const ModifyCoordinateGroupRequest& request);
        CoordinateServiceResponse handleDelete(int id);
        CoordinateServiceResponse handleViewAll();
        CoordinateServiceResponse handleFindByLabel(const std::string& label);

    private:
        CoordinateGroupService& service;
    };

} // namespace CoordinateService

#endif // DCC_MICROSERVICES_H