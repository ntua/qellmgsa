#ifndef DCC_MICROSERVICES_H
#define DCC_MICROSERVICES_H

#include <string>
#include <vector>
#include <cstdint>

// ============================================================================
// Microservice 1: GatewayService
//   - Handles the GUI (Swing-like front-end) and user interaction
// ============================================================================

// Forward declarations for cross-namespace dependencies
namespace CoordinateService { class CoordinateServiceClient; }
namespace ConversionService { class ConversionServiceClient; }
namespace DataService { class DataServiceClient; }

namespace GatewayService {

    enum class GatewayCoordinateType {
        CARTESIAN,
        POLAR
    };

    // Represents the data entered/displayed in the GUI for a coordinate group
    class GatewayCoordinateGroupDTO {
    public:
        int id;
        std::string timestamp;
        std::string label;
        double x;
        double y;
        double r;
        double theta;

        GatewayCoordinateGroupDTO();
        ~GatewayCoordinateGroupDTO();
    };

    // The main GUI window providing all controls for the user
    class MainWindow {
    private:
        // Drop-down for coordinate type selection
        GatewayCoordinateType selectedType;
        // Input fields
        std::string labelField;
        double field1; // x or r
        double field2; // y or theta
        // Search field
        std::string searchLabelField;
        // Currently selected group in the list
        int selectedGroupId;
        // Displayed list
        std::vector<GatewayCoordinateGroupDTO> displayedGroups;

        GatewayController* controller;

    public:
        MainWindow();
        ~MainWindow();

        void initialize();
        void onAddButtonClicked();
        void onUpdateButtonClicked();
        void onDeleteButtonClicked();
        void onViewAllButtonClicked();
        void onFindByLabelButtonClicked();
        void displayCoordinateGroups(const std::vector<GatewayCoordinateGroupDTO>& groups);
        void displayErrorMessage(const std::string& message);
        void setController(GatewayController* ctrl);
    };

    // Controller that mediates between the GUI and the downstream microservice clients
    class GatewayController {
    private:
        CoordinateService::CoordinateServiceClient* coordinateClient;

    public:
        GatewayController();
        ~GatewayController();

        void setCoordinateServiceClient(CoordinateService::CoordinateServiceClient* client);

        bool createCoordinateGroup(const std::string& label,
                                   GatewayCoordinateType sourceType,
                                   double val1, double val2);
        bool modifyCoordinateGroup(int id,
                                   const std::string& newLabel,
                                   GatewayCoordinateType sourceType,
                                   double val1, double val2);
        bool deleteCoordinateGroup(int id);
        std::vector<GatewayCoordinateGroupDTO> viewAllCoordinateGroups();
        std::vector<GatewayCoordinateGroupDTO> viewCoordinateGroupsByLabel(const std::string& label);
    };

    // Validates user input before sending requests
    class InputValidator {
    public:
        InputValidator();
        ~InputValidator();

        bool validateLabel(const std::string& label);
        bool validateCartesianValues(double x, double y);
        bool validatePolarValues(double r, double theta);
    };

} // namespace GatewayService

// ============================================================================
// Microservice 2: CoordinateService
//   - Core business logic: orchestrates creation, modification, deletion,
//     retrieval of coordinate groups; delegates conversion and persistence
// ============================================================================

namespace ConversionService { class ConversionServiceClient; }
namespace DataService { class DataServiceClient; }

namespace CoordinateService {

    enum class ServiceCoordinateType {
        CARTESIAN,
        POLAR
    };

    // Data transfer object used within and across the coordinate service boundary
    class CoordinateGroupDTO {
    public:
        int id;
        std::string timestamp;
        std::string label;
        double x;
        double y;
        double r;
        double theta;

        CoordinateGroupDTO();
        ~CoordinateGroupDTO();
    };

    // Request object for create/modify operations
    class CoordinateGroupRequest {
    public:
        int id; // 0 for create, >0 for modify
        std::string label;
        ServiceCoordinateType sourceType;
        double value1; // x or r
        double value2; // y or theta

        CoordinateGroupRequest();
        ~CoordinateGroupRequest();
    };

    // Response object wrapping results and status
    class CoordinateGroupResponse {
    public:
        bool success;
        std::string errorMessage;
        std::vector<CoordinateGroupDTO> groups;

        CoordinateGroupResponse();
        ~CoordinateGroupResponse();
    };

    // Main service class that handles all coordinate group business logic
    class CoordinateGroupService {
    private:
        ConversionService::ConversionServiceClient* conversionClient;
        DataService::DataServiceClient* dataClient;

    public:
        CoordinateGroupService();
        ~CoordinateGroupService();

        void setConversionClient(ConversionService::ConversionServiceClient* client);
        void setDataClient(DataService::DataServiceClient* client);

        CoordinateGroupResponse createGroup(const CoordinateGroupRequest& request);
        CoordinateGroupResponse modifyGroup(const CoordinateGroupRequest& request);
        CoordinateGroupResponse deleteGroup(int id);
        CoordinateGroupResponse getAllGroups();
        CoordinateGroupResponse getGroupsByLabel(const std::string& label);
    };

    // REST-like endpoint handler that receives requests from the gateway
    class CoordinateServiceEndpoint {
    private:
        CoordinateGroupService* service;

    public:
        CoordinateServiceEndpoint();
        ~CoordinateServiceEndpoint();

        void setService(CoordinateGroupService* svc);

        CoordinateGroupResponse handleCreate(const CoordinateGroupRequest& request);
        CoordinateGroupResponse handleModify(const CoordinateGroupRequest& request);
        CoordinateGroupResponse handleDelete(int id);
        CoordinateGroupResponse handleGetAll();
        CoordinateGroupResponse handleGetByLabel(const std::string& label);
    };

    // Client stub used by GatewayService to communicate with CoordinateService
    class CoordinateServiceClient {
    private:
        std::string serviceHost;
        int servicePort;

    public:
        CoordinateServiceClient(const std::string& host, int port);
        ~CoordinateServiceClient();

        CoordinateGroupResponse createGroup(const CoordinateGroupRequest& request);
        CoordinateGroupResponse modifyGroup(const CoordinateGroupRequest& request);
        CoordinateGroupResponse deleteGroup(int id);
        CoordinateGroupResponse getAllGroups();
        CoordinateGroupResponse getGroupsByLabel(const std::string& label);
    };

} // namespace CoordinateService

// ============================================================================
// Microservice 3: ConversionService
//   - Responsible for converting between Cartesian and Polar coordinates
// ============================================================================

namespace ConversionService {

    enum class ConversionSourceType {
        CARTESIAN_TO_POLAR,
        POLAR_TO_CARTESIAN
    };

    // Holds a pair of Cartesian coordinates
    class CartesianCoordinate {
    public:
        double x;
        double y;

        CartesianCoordinate();
        CartesianCoordinate(double x, double y);
        ~CartesianCoordinate();
    };

    // Holds a pair of Polar coordinates
    class PolarCoordinate {
    public:
        double r;
        double theta;

        PolarCoordinate();
        PolarCoordinate(double r, double theta);
        ~PolarCoordinate();
    };

    // Request for a conversion operation
    class ConversionRequest {
    public:
        ConversionSourceType conversionType;
        double value1; // x or r
        double value2; // y or theta

        ConversionRequest();
        ~ConversionRequest();
    };

    // Result of a conversion operation
    class ConversionResult {
    public:
        bool success;
        std::string errorMessage;
        CartesianCoordinate cartesian;
        PolarCoordinate polar;

        ConversionResult();
        ~ConversionResult();
    };

    // Core converter that performs the mathematical transformations
    class CoordinateConverter {
    public:
        CoordinateConverter();
        ~CoordinateConverter();

        CartesianCoordinate polarToCartesian(double r, double theta);
        PolarCoordinate cartesianToPolar(double x, double y);
    };

    // Endpoint handler for the conversion microservice
    class ConversionServiceEndpoint {
    private:
        CoordinateConverter* converter;

    public:
        ConversionServiceEndpoint();
        ~ConversionServiceEndpoint();

        void setConverter(CoordinateConverter* conv);
        ConversionResult handleConversion(const ConversionRequest& request);
    };

    // Client stub used by CoordinateService to communicate with ConversionService
    class ConversionServiceClient {
    private:
        std::string serviceHost;
        int servicePort;

    public:
        ConversionServiceClient(const std::string& host, int port);
        ~ConversionServiceClient();

        ConversionResult convert(const ConversionRequest& request);
    };

} // namespace ConversionService

// ============================================================================
// Microservice 4: DataService
//   - Responsible for all database (MySQL) persistence operations
// ============================================================================

namespace DataService {

    // Entity representing a coordinate group row in the database
    class CoordinateGroupEntity {
    public:
        int id;           // Auto-generated primary key
        std::string timestamp;  // Auto-assigned creation timestamp
        std::string label;      // Unique user-defined label
        double r;
        double theta;
        double x;
        double y;

        CoordinateGroupEntity();
        ~CoordinateGroupEntity();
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

    // Repository that performs CRUD operations on CoordinateGroupEntity
    class CoordinateGroupRepository {
    private:
        DatabaseConnection* dbConnection;

    public:
        CoordinateGroupRepository();
        ~CoordinateGroupRepository();

        void setDatabaseConnection(DatabaseConnection* conn);

        int insert(const CoordinateGroupEntity& entity);
        bool update(const CoordinateGroupEntity& entity);
        bool deleteById(int id);
        std::vector<CoordinateGroupEntity> findAll();
        std::vector<CoordinateGroupEntity> findByLabel(const std::string& label);
        CoordinateGroupEntity findById(int id);
        bool existsById(int id);
        bool existsByLabel(const std::string& label);
    };

    // Data access response wrapping query results and status
    class DataAccessResponse {
    public:
        bool success;
        std::string errorMessage;
        std::vector<CoordinateGroupEntity> entities;

        DataAccessResponse();
        ~DataAccessResponse();
    };

    // Data access request for parameterized queries
    class DataAccessRequest {
    public:
        int id;
        std::string label;
        CoordinateGroupEntity entity;

        DataAccessRequest();
        ~DataAccessRequest();
    };

    // Endpoint handler for the data microservice
    class DataServiceEndpoint {
    private:
        CoordinateGroupRepository* repository;

    public:
        DataServiceEndpoint();
        ~DataServiceEndpoint();

        void setRepository(CoordinateGroupRepository* repo);

        DataAccessResponse handleInsert(const DataAccessRequest& request);
        DataAccessResponse handleUpdate(const DataAccessRequest& request);
        DataAccessResponse handleDelete(int id);
        DataAccessResponse handleFindAll();
        DataAccessResponse handleFindByLabel(const std::string& label);
        DataAccessResponse handleFindById(int id);
    };

    // Client stub used by CoordinateService to communicate with DataService
    class DataServiceClient {
    private:
        std::string serviceHost;
        int servicePort;

    public:
        DataServiceClient(const std::string& host, int port);
        ~DataServiceClient();

        DataAccessResponse insert(const DataAccessRequest& request);
        DataAccessResponse update(const DataAccessRequest& request);
        DataAccessResponse deleteById(int id);
        DataAccessResponse findAll();
        DataAccessResponse findByLabel(const std::string& label);
        DataAccessResponse findById(int id);
    };

} // namespace DataService

#endif // DCC_MICROSERVICES_H