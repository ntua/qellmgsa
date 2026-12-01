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

namespace ConversionService {
    class ConversionResult;
}

namespace GatewayService {

    // Represents the data entered by the user in the GUI form
    class GatewayInputForm {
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
        bool validate() const;
    };

    // Represents a row displayed in the coordinate group list in the GUI
    class GatewayDisplayRow {
    public:
        int id;
        std::string timestamp;
        std::string label;
        double r;
        double theta;
        double x;
        double y;

        int getId() const;
        std::string getTimestamp() const;
        std::string getLabel() const;
        double getR() const;
        double getTheta() const;
        double getX() const;
        double getY() const;
    };

    // The main GUI window that the user interacts with
    class GatewayMainWindow {
    private:
        std::vector<GatewayDisplayRow> displayedRows;
        GatewayInputForm currentForm;

    public:
        void initialize();
        void refreshDisplay(const std::vector<GatewayDisplayRow>& rows);
        void showErrorMessage(const std::string& message);
        void showSuccessMessage(const std::string& message);
        GatewayInputForm getCurrentFormData() const;
        int getSelectedRowId() const;
        std::string getLabelFilter() const;

        void onAddButtonClicked();
        void onUpdateButtonClicked();
        void onDeleteButtonClicked();
        void onViewAllButtonClicked();
        void onFindByLabelButtonClicked();
    };

    // Controller that routes GUI actions to the appropriate microservice endpoints
    class GatewayController {
    private:
        std::string coordinateServiceUrl;
        std::string conversionServiceUrl;

    public:
        GatewayController(const std::string& coordUrl, const std::string& convUrl);

        bool requestCreateCoordinateGroup(const GatewayInputForm& form);
        bool requestModifyCoordinateGroup(int id, const GatewayInputForm& form);
        bool requestDeleteCoordinateGroup(int id);
        std::vector<GatewayDisplayRow> requestViewAll();
        std::vector<GatewayDisplayRow> requestViewByLabel(const std::string& label);
        GatewayDisplayRow requestConvertAndBuildRow(const GatewayInputForm& form);
    };

    // HTTP client used by the gateway to communicate with other microservices
    class GatewayHttpClient {
    public:
        std::string sendGetRequest(const std::string& url) const;
        std::string sendPostRequest(const std::string& url, const std::string& jsonBody) const;
        std::string sendPutRequest(const std::string& url, const std::string& jsonBody) const;
        std::string sendDeleteRequest(const std::string& url) const;
    };

    // Validates user input before sending to backend services
    class GatewayInputValidator {
    public:
        bool validateLabel(const std::string& label) const;
        bool validateCartesianValues(double x, double y) const;
        bool validatePolarValues(double r, double theta) const;
        bool validateSourceType(const std::string& type) const;
        std::string getValidationError() const;

    private:
        mutable std::string lastError;
    };

    // Application entry point for the gateway microservice
    class GatewayApplication {
    private:
        GatewayMainWindow mainWindow;
        GatewayController* controller;

    public:
        GatewayApplication(const std::string& coordUrl, const std::string& convUrl);
        ~GatewayApplication();
        void run();
        void shutdown();
    };

} // namespace GatewayService


// ============================================================================
// Microservice 2: ConversionService
//   - Handles coordinate conversion between Cartesian and Polar formats.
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
        double getY() const;
        void setX(double x);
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
        double getTheta() const;
        void setR(double r);
        void setTheta(double theta);
    };

    // Result of a conversion operation, containing both representations
    class ConversionResult {
    public:
        CartesianCoordinate cartesian;
        PolarCoordinate polar;

        CartesianCoordinate getCartesian() const;
        PolarCoordinate getPolar() const;
    };

    // Request object for a conversion
    class ConversionRequest {
    public:
        std::string sourceType; // "Cartesian" or "Polar"
        double value1;
        double value2;

        std::string getSourceType() const;
        double getValue1() const;
        double getValue2() const;
    };

    // Performs the actual mathematical conversion
    class CoordinateConverter {
    public:
        PolarCoordinate cartesianToPolar(const CartesianCoordinate& cartesian) const;
        CartesianCoordinate polarToCartesian(const PolarCoordinate& polar) const;
        ConversionResult convert(const ConversionRequest& request) const;
    };

    // REST controller that exposes conversion endpoints
    class ConversionController {
    public:
        ConversionController(const CoordinateConverter& converter);

        std::string handleConvertRequest(const std::string& jsonRequest) const;

    private:
        CoordinateConverter converter;
    };

    // JSON serializer/deserializer for conversion data
    class ConversionSerializer {
    public:
        static std::string serializeResult(const ConversionResult& result);
        static ConversionRequest deserializeRequest(const std::string& json);
        static std::string serializeRequest(const ConversionRequest& request);
        static ConversionResult deserializeResult(const std::string& json);
    };

    // Application entry point for the conversion microservice
    class ConversionServiceApp {
    private:
        ConversionController* controller;
        int port;

    public:
        ConversionServiceApp(int port);
        ~ConversionServiceApp();
        void start();
        void stop();
    };

} // namespace ConversionService


// ============================================================================
// Microservice 3: CoordinateService
//   - Manages CRUD operations for coordinate groups and database persistence.
// ============================================================================

namespace CoordinateService {

    // Data Transfer Object representing a coordinate group
    class CoordinateGroupDTO {
    public:
        int id;
        std::string timestamp;
        std::string label;
        double r;
        double theta;
        double x;
        double y;

        int getId() const;
        void setId(int id);
        std::string getTimestamp() const;
        void setTimestamp(const std::string& ts);
        std::string getLabel() const;
        void setLabel(const std::string& label);
        double getR() const;
        void setR(double r);
        double getTheta() const;
        void setTheta(double theta);
        double getX() const;
        void setX(double x);
        double getY() const;
        void setY(double y);
    };

    // Entity representing the database record for a coordinate group
    class CoordinateGroupEntity {
    public:
        int id;
        std::string timestamp;
        std::string label;
        double polarR;
        double polarTheta;
        double cartesianX;
        double cartesianY;

        int getId() const;
        std::string getTimestamp() const;
        std::string getLabel() const;
        double getPolarR() const;
        double getPolarTheta() const;
        double getCartesianX() const;
        double getCartesianY() const;
    };

    // Manages the MySQL database connection
    class DatabaseConnection {
    private:
        std::string host;
        int port;
        std::string databaseName;
        std::string username;
        std::string password;
        bool connected;

    public:
        DatabaseConnection(const std::string& host, int port,
                           const std::string& dbName,
                           const std::string& user,
                           const std::string& pass);
        ~DatabaseConnection();

        bool connect();
        void disconnect();
        bool isConnected() const;
    };

    // Repository that performs SQL operations on the CoordinateGroup table
    class CoordinateGroupRepository {
    private:
        DatabaseConnection* dbConnection;

    public:
        CoordinateGroupRepository(DatabaseConnection* connection);

        bool insert(const CoordinateGroupEntity& entity);
        bool update(int id, const CoordinateGroupEntity& entity);
        bool deleteById(int id);
        CoordinateGroupEntity findById(int id) const;
        std::vector<CoordinateGroupEntity> findAll() const;
        std::vector<CoordinateGroupEntity> findByLabel(const std::string& label) const;
        bool existsById(int id) const;
        bool existsByLabel(const std::string& label) const;
    };

    // Maps between entity and DTO
    class CoordinateGroupMapper {
    public:
        static CoordinateGroupDTO entityToDTO(const CoordinateGroupEntity& entity);
        static CoordinateGroupEntity dtoToEntity(const CoordinateGroupDTO& dto);
        static std::vector<CoordinateGroupDTO> entitiesToDTOs(
            const std::vector<CoordinateGroupEntity>& entities);
    };

    // Service layer implementing business logic for coordinate group management
    class CoordinateGroupService {
    private:
        CoordinateGroupRepository* repository;

    public:
        CoordinateGroupService(CoordinateGroupRepository* repo);

        bool createCoordinateGroup(const CoordinateGroupDTO& dto);
        bool modifyCoordinateGroup(int id, const CoordinateGroupDTO& dto);
        bool deleteCoordinateGroup(int id);
        std::vector<CoordinateGroupDTO> viewAllCoordinateGroups() const;
        std::vector<CoordinateGroupDTO> viewCoordinateGroupsByLabel(
            const std::string& label) const;
        CoordinateGroupDTO getCoordinateGroupById(int id) const;
    };

    // REST controller exposing CRUD endpoints for coordinate groups
    class CoordinateGroupController {
    private:
        CoordinateGroupService* service;

    public:
        CoordinateGroupController(CoordinateGroupService* svc);

        std::string handleCreate(const std::string& jsonBody);
        std::string handleUpdate(int id, const std::string& jsonBody);
        std::string handleDelete(int id);
        std::string handleGetAll();
        std::string handleGetByLabel(const std::string& label);
        std::string handleGetById(int id);
    };

    // JSON serializer/deserializer for coordinate group data
    class CoordinateGroupSerializer {
    public:
        static std::string serializeDTO(const CoordinateGroupDTO& dto);
        static std::string serializeDTOList(const std::vector<CoordinateGroupDTO>& dtos);
        static CoordinateGroupDTO deserializeDTO(const std::string& json);
    };

    // Generates timestamps for new coordinate groups
    class TimestampGenerator {
    public:
        static std::string generateCurrentTimestamp();
    };

    // Application entry point for the coordinate microservice
    class CoordinateServiceApp {
    private:
        DatabaseConnection* dbConnection;
        CoordinateGroupRepository* repository;
        CoordinateGroupService* service;
        CoordinateGroupController* controller;
        int port;

    public:
        CoordinateServiceApp(int port, const std::string& dbHost, int dbPort,
                             const std::string& dbName, const std::string& dbUser,
                             const std::string& dbPass);
        ~CoordinateServiceApp();
        void start();
        void stop();
    };

} // namespace CoordinateService

#endif // DCC_MICROSERVICES_H