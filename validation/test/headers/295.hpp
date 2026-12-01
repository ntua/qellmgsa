#ifndef DCC_MICROSERVICES_H
#define DCC_MICROSERVICES_H

#include <string>
#include <vector>
#include <ctime>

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

    // Represents the data entered/displayed in the GUI
    class GatewayCoordinateGroupDTO {
    public:
        int id;
        std::string label;
        std::string timestamp;
        double x;
        double y;
        double r;
        double theta;
        GatewayCoordinateType sourceType;

        GatewayCoordinateGroupDTO();
        ~GatewayCoordinateGroupDTO();
    };

    // The main GUI window
    class MainWindow {
    private:
        class CoordinateFormPanel* formPanel;
        class CoordinateListPanel* listPanel;
        class GatewayController* controller;

    public:
        MainWindow();
        ~MainWindow();

        void initialize();
        void show();
        void displayError(const std::string& message);
        void displayCoordinateGroups(const std::vector<GatewayCoordinateGroupDTO>& groups);
    };

    // Panel for input form (coordinate type dropdown, fields, label)
    class CoordinateFormPanel {
    private:
        GatewayCoordinateType selectedType;
        std::string labelField;
        double field1;
        double field2;

    public:
        CoordinateFormPanel();
        ~CoordinateFormPanel();

        void setCoordinateType(GatewayCoordinateType type);
        GatewayCoordinateType getCoordinateType() const;
        void setLabel(const std::string& label);
        std::string getLabel() const;
        void setField1(double value);
        double getField1() const;
        void setField2(double value);
        double getField2() const;
        void clear();
        bool validateFields() const;
    };

    // Panel for displaying the list of coordinate groups
    class CoordinateListPanel {
    private:
        std::vector<GatewayCoordinateGroupDTO> displayedGroups;
        int selectedIndex;

    public:
        CoordinateListPanel();
        ~CoordinateListPanel();

        void setGroups(const std::vector<GatewayCoordinateGroupDTO>& groups);
        GatewayCoordinateGroupDTO getSelectedGroup() const;
        int getSelectedIndex() const;
        void clearSelection();
    };

    // Controller that orchestrates calls from the GUI to backend microservices
    class GatewayController {
    private:
        CoordinateFormPanel* formPanel;
        CoordinateListPanel* listPanel;
        MainWindow* mainWindow;
        CoordinateService::CoordinateServiceClient* coordinateClient;

    public:
        GatewayController(MainWindow* window, CoordinateFormPanel* form, CoordinateListPanel* list);
        ~GatewayController();

        void onAddButtonClicked();
        void onUpdateButtonClicked();
        void onDeleteButtonClicked();
        void onViewAllButtonClicked();
        void onFindByLabelButtonClicked(const std::string& label);
    };

    // HTTP/REST client to communicate with the CoordinateService
    class GatewayHttpClient {
    private:
        std::string baseUrl;
        int port;

    public:
        GatewayHttpClient(const std::string& url, int port);
        ~GatewayHttpClient();

        std::string sendGetRequest(const std::string& endpoint) const;
        std::string sendPostRequest(const std::string& endpoint, const std::string& body) const;
        std::string sendPutRequest(const std::string& endpoint, const std::string& body) const;
        std::string sendDeleteRequest(const std::string& endpoint) const;
    };

} // namespace GatewayService


// ============================================================================
// Microservice 2: CoordinateService
//   - Core business logic: manages coordinate groups, delegates conversion
//     and persistence to other microservices
// ============================================================================

namespace ConversionService { class ConversionServiceClient; }
namespace DataService { class DataServiceClient; }

namespace CoordinateService {

    enum class ServiceCoordinateType {
        CARTESIAN,
        POLAR
    };

    // DTO used within the coordinate service
    class ServiceCoordinateGroupDTO {
    public:
        int id;
        std::string label;
        std::string timestamp;
        double x;
        double y;
        double r;
        double theta;
        ServiceCoordinateType sourceType;

        ServiceCoordinateGroupDTO();
        ~ServiceCoordinateGroupDTO();
    };

    // Validates input data before processing
    class CoordinateValidator {
    public:
        CoordinateValidator();
        ~CoordinateValidator();

        bool validateLabel(const std::string& label) const;
        bool validateCartesianValues(double x, double y) const;
        bool validatePolarValues(double r, double theta) const;
        bool validate(const ServiceCoordinateGroupDTO& dto) const;
        std::string getLastError() const;

    private:
        mutable std::string lastError;
    };

    // REST API endpoint handler for the CoordinateService
    class CoordinateServiceEndpoint {
    private:
        class CoordinateManager* manager;
        int listeningPort;

    public:
        CoordinateServiceEndpoint(int port);
        ~CoordinateServiceEndpoint();

        void start();
        void stop();

        std::string handleCreateRequest(const std::string& requestBody);
        std::string handleUpdateRequest(int id, const std::string& requestBody);
        std::string handleDeleteRequest(int id);
        std::string handleGetAllRequest();
        std::string handleGetByLabelRequest(const std::string& label);
    };

    // Core manager that orchestrates validation, conversion, and persistence
    class CoordinateManager {
    private:
        CoordinateValidator* validator;
        ConversionService::ConversionServiceClient* conversionClient;
        DataService::DataServiceClient* dataClient;

    public:
        CoordinateManager();
        ~CoordinateManager();

        ServiceCoordinateGroupDTO createCoordinateGroup(const ServiceCoordinateGroupDTO& input);
        ServiceCoordinateGroupDTO modifyCoordinateGroup(int id, const ServiceCoordinateGroupDTO& input);
        bool deleteCoordinateGroup(int id);
        std::vector<ServiceCoordinateGroupDTO> getAllCoordinateGroups();
        std::vector<ServiceCoordinateGroupDTO> getCoordinateGroupsByLabel(const std::string& label);
    };

    // Client stub used by GatewayService to call CoordinateService over network
    class CoordinateServiceClient {
    private:
        std::string serviceUrl;
        int servicePort;

    public:
        CoordinateServiceClient(const std::string& url, int port);
        ~CoordinateServiceClient();

        ServiceCoordinateGroupDTO createCoordinateGroup(const ServiceCoordinateGroupDTO& dto);
        ServiceCoordinateGroupDTO updateCoordinateGroup(int id, const ServiceCoordinateGroupDTO& dto);
        bool deleteCoordinateGroup(int id);
        std::vector<ServiceCoordinateGroupDTO> getAllCoordinateGroups();
        std::vector<ServiceCoordinateGroupDTO> getCoordinateGroupsByLabel(const std::string& label);
    };

    // Serializer/Deserializer for coordinate group DTOs (JSON)
    class CoordinateGroupSerializer {
    public:
        CoordinateGroupSerializer();
        ~CoordinateGroupSerializer();

        std::string serialize(const ServiceCoordinateGroupDTO& dto) const;
        std::string serializeList(const std::vector<ServiceCoordinateGroupDTO>& dtos) const;
        ServiceCoordinateGroupDTO deserialize(const std::string& json) const;
        std::vector<ServiceCoordinateGroupDTO> deserializeList(const std::string& json) const;
    };

} // namespace CoordinateService


// ============================================================================
// Microservice 3: ConversionService
//   - Handles coordinate conversion between Cartesian and Polar formats
// ============================================================================

namespace ConversionService {

    // Represents a Cartesian coordinate pair
    class CartesianCoordinate {
    public:
        double x;
        double y;

        CartesianCoordinate();
        CartesianCoordinate(double x, double y);
        ~CartesianCoordinate();
    };

    // Represents a Polar coordinate pair
    class PolarCoordinate {
    public:
        double r;
        double theta;

        PolarCoordinate();
        PolarCoordinate(double r, double theta);
        ~PolarCoordinate();
    };

    // Conversion request DTO
    class ConversionRequest {
    public:
        std::string sourceType; // "CARTESIAN" or "POLAR"
        double value1;          // x or r
        double value2;          // y or theta

        ConversionRequest();
        ~ConversionRequest();
    };

    // Conversion response DTO
    class ConversionResponse {
    public:
        double convertedValue1; // resulting x or r
        double convertedValue2; // resulting y or theta
        std::string targetType;
        bool success;
        std::string errorMessage;

        ConversionResponse();
        ~ConversionResponse();
    };

    // Performs the actual mathematical conversion
    class CoordinateConverter {
    public:
        CoordinateConverter();
        ~CoordinateConverter();

        PolarCoordinate cartesianToPolar(const CartesianCoordinate& cartesian) const;
        CartesianCoordinate polarToCartesian(const PolarCoordinate& polar) const;
    };

    // REST API endpoint handler for the ConversionService
    class ConversionServiceEndpoint {
    private:
        CoordinateConverter* converter;
        int listeningPort;

    public:
        ConversionServiceEndpoint(int port);
        ~ConversionServiceEndpoint();

        void start();
        void stop();

        std::string handleConvertRequest(const std::string& requestBody);
    };

    // Client stub used by CoordinateService to call ConversionService over network
    class ConversionServiceClient {
    private:
        std::string serviceUrl;
        int servicePort;

    public:
        ConversionServiceClient(const std::string& url, int port);
        ~ConversionServiceClient();

        ConversionResponse convert(const ConversionRequest& request);
    };

    // Serializer for conversion request/response (JSON)
    class ConversionSerializer {
    public:
        ConversionSerializer();
        ~ConversionSerializer();

        std::string serializeRequest(const ConversionRequest& request) const;
        ConversionRequest deserializeRequest(const std::string& json) const;
        std::string serializeResponse(const ConversionResponse& response) const;
        ConversionResponse deserializeResponse(const std::string& json) const;
    };

} // namespace ConversionService


// ============================================================================
// Microservice 4: DataService
//   - Handles persistence: CRUD operations against the MySQL database
// ============================================================================

namespace DataService {

    // Entity representing a row in the CoordinateGroup table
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
        ~CoordinateGroupEntity();
    };

    // Manages the TCP/IP connection to the MySQL database
    class MySQLConnectionManager {
    private:
        std::string host;
        int port;
        std::string databaseName;
        std::string username;
        std::string password;
        bool connected;

    public:
        MySQLConnectionManager(const std::string& host, int port,
                               const std::string& dbName,
                               const std::string& user,
                               const std::string& pass);
        ~MySQLConnectionManager();

        bool connect();
        void disconnect();
        bool isConnected() const;
    };

    // Repository that performs CRUD operations on CoordinateGroupEntity
    class CoordinateGroupRepository {
    private:
        MySQLConnectionManager* connectionManager;

    public:
        CoordinateGroupRepository(MySQLConnectionManager* connMgr);
        ~CoordinateGroupRepository();

        CoordinateGroupEntity insert(const CoordinateGroupEntity& entity);
        CoordinateGroupEntity update(int id, const CoordinateGroupEntity& entity);
        bool deleteById(int id);
        std::vector<CoordinateGroupEntity> findAll();
        std::vector<CoordinateGroupEntity> findByLabel(const std::string& label);
        CoordinateGroupEntity findById(int id);
        bool existsById(int id);
        bool existsByLabel(const std::string& label);
    };

    // REST API endpoint handler for the DataService
    class DataServiceEndpoint {
    private:
        CoordinateGroupRepository* repository;
        int listeningPort;

    public:
        DataServiceEndpoint(int port, CoordinateGroupRepository* repo);
        ~DataServiceEndpoint();

        void start();
        void stop();

        std::string handleInsertRequest(const std::string& requestBody);
        std::string handleUpdateRequest(int id, const std::string& requestBody);
        std::string handleDeleteRequest(int id);
        std::string handleFindAllRequest();
        std::string handleFindByLabelRequest(const std::string& label);
        std::string handleFindByIdRequest(int id);
    };

    // Client stub used by CoordinateService to call DataService over network
    class DataServiceClient {
    private:
        std::string serviceUrl;
        int servicePort;

    public:
        DataServiceClient(const std::string& url, int port);
        ~DataServiceClient();

        CoordinateGroupEntity insert(const CoordinateGroupEntity& entity);
        CoordinateGroupEntity update(int id, const CoordinateGroupEntity& entity);
        bool deleteById(int id);
        std::vector<CoordinateGroupEntity> findAll();
        std::vector<CoordinateGroupEntity> findByLabel(const std::string& label);
        CoordinateGroupEntity findById(int id);
    };

    // Serializer for CoordinateGroupEntity (JSON)
    class DataEntitySerializer {
    public:
        DataEntitySerializer();
        ~DataEntitySerializer();

        std::string serialize(const CoordinateGroupEntity& entity) const;
        std::string serializeList(const std::vector<CoordinateGroupEntity>& entities) const;
        CoordinateGroupEntity deserialize(const std::string& json) const;
        std::vector<CoordinateGroupEntity> deserializeList(const std::string& json) const;
    };

} // namespace DataService

#endif // DCC_MICROSERVICES_H