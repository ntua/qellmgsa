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
        GatewayInputForm getCurrentForm() const;
        int getSelectedRowId() const;
        std::string getLabelFilter() const;
    };

    // Controller that handles GUI events and dispatches to microservices
    class GatewayController {
    private:
        GatewayMainWindow* mainWindow;

    public:
        GatewayController(GatewayMainWindow* window);
        ~GatewayController();

        void onAddButtonClicked();
        void onUpdateButtonClicked();
        void onDeleteButtonClicked();
        void onViewAllButtonClicked();
        void onFindByLabelButtonClicked();
    };

    // HTTP/REST client that communicates with other microservices
    class GatewayHttpClient {
    public:
        std::string sendPostRequest(const std::string& url, const std::string& jsonBody);
        std::string sendPutRequest(const std::string& url, const std::string& jsonBody);
        std::string sendGetRequest(const std::string& url);
        std::string sendDeleteRequest(const std::string& url);
    };

    // Serializes/deserializes data for communication between gateway and services
    class GatewaySerializer {
    public:
        std::string serializeInputForm(const GatewayInputForm& form);
        std::vector<GatewayDisplayRow> deserializeDisplayRows(const std::string& json);
        GatewayDisplayRow deserializeDisplayRow(const std::string& json);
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

    // Holds both representations after conversion
    class ConversionResult {
    public:
        CartesianCoordinate cartesian;
        PolarCoordinate polar;

        CartesianCoordinate getCartesian() const;
        PolarCoordinate getPolar() const;
    };

    // Request object for the conversion endpoint
    class ConversionRequest {
    public:
        std::string sourceType; // "Cartesian" or "Polar"
        double value1;          // x or r
        double value2;          // y or theta

        std::string getSourceType() const;
        double getValue1() const;
        double getValue2() const;
        bool isValid() const;
    };

    // Performs the actual mathematical conversion
    class CoordinateConverter {
    public:
        PolarCoordinate cartesianToPolar(const CartesianCoordinate& cartesian);
        CartesianCoordinate polarToCartesian(const PolarCoordinate& polar);
        ConversionResult convert(const ConversionRequest& request);
    };

    // REST controller that exposes conversion endpoints
    class ConversionEndpoint {
    private:
        CoordinateConverter converter;

    public:
        ConversionEndpoint();
        std::string handleConvertRequest(const std::string& jsonBody);
    };

    // Serializer for conversion service data
    class ConversionSerializer {
    public:
        ConversionRequest deserializeRequest(const std::string& json);
        std::string serializeResult(const ConversionResult& result);
    };

} // namespace ConversionService

// ============================================================================
// Microservice 3: CoordinateService
//   - Manages CRUD operations for coordinate groups and database persistence.
// ============================================================================

namespace CoordinateService {

    // Domain entity representing a coordinate group stored in the database
    class CoordinateGroupEntity {
    public:
        int id;
        std::string timestamp;
        std::string label;
        double r;
        double theta;
        double x;
        double y;

        CoordinateGroupEntity();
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

    // Data Transfer Object used for API communication
    class CoordinateGroupDTO {
    public:
        int id;
        std::string timestamp;
        std::string label;
        std::string sourceType;
        double value1;
        double value2;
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

    // Manages the TCP/IP connection to the MySQL database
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
        ~CoordinateGroupRepository();

        int insert(const CoordinateGroupEntity& entity);
        bool update(const CoordinateGroupEntity& entity);
        bool deleteById(int id);
        CoordinateGroupEntity findById(int id);
        std::vector<CoordinateGroupEntity> findAll();
        std::vector<CoordinateGroupEntity> findByLabel(const std::string& label);
    };

    // Service layer that orchestrates business logic, including calling
    // the ConversionService before persisting data
    class CoordinateGroupService {
    private:
        CoordinateGroupRepository* repository;
        std::string conversionServiceUrl;

    public:
        CoordinateGroupService(CoordinateGroupRepository* repo,
                               const std::string& conversionUrl);
        ~CoordinateGroupService();

        CoordinateGroupDTO createCoordinateGroup(const CoordinateGroupDTO& dto);
        CoordinateGroupDTO modifyCoordinateGroup(int id, const CoordinateGroupDTO& dto);
        bool deleteCoordinateGroup(int id);
        std::vector<CoordinateGroupDTO> getAllCoordinateGroups();
        std::vector<CoordinateGroupDTO> getCoordinateGroupsByLabel(const std::string& label);
        CoordinateGroupDTO getCoordinateGroupById(int id);
    };

    // REST controller that exposes CRUD endpoints for coordinate groups
    class CoordinateGroupEndpoint {
    private:
        CoordinateGroupService* service;

    public:
        CoordinateGroupEndpoint(CoordinateGroupService* svc);
        ~CoordinateGroupEndpoint();

        std::string handleCreate(const std::string& jsonBody);
        std::string handleUpdate(int id, const std::string& jsonBody);
        std::string handleDelete(int id);
        std::string handleGetAll();
        std::string handleGetByLabel(const std::string& label);
        std::string handleGetById(int id);
    };

    // Serializer for coordinate service data
    class CoordinateGroupSerializer {
    public:
        CoordinateGroupDTO deserializeDTO(const std::string& json);
        std::string serializeDTO(const CoordinateGroupDTO& dto);
        std::string serializeDTOList(const std::vector<CoordinateGroupDTO>& dtos);
        CoordinateGroupEntity dtoToEntity(const CoordinateGroupDTO& dto);
        CoordinateGroupDTO entityToDTO(const CoordinateGroupEntity& entity);
    };

    // HTTP client used by CoordinateGroupService to call ConversionService
    class CoordinateServiceHttpClient {
    public:
        std::string sendPostRequest(const std::string& url, const std::string& jsonBody);
    };

    // Generates timestamps for new coordinate groups
    class TimestampGenerator {
    public:
        std::string generateCurrentTimestamp();
    };

} // namespace CoordinateService

#endif // DCC_MICROSERVICES_H