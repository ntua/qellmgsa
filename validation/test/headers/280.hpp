#ifndef DCC_MICROSERVICES_H
#define DCC_MICROSERVICES_H

#include <string>
#include <vector>
#include <ctime>

// ============================================================================
// Microservice Architecture for Dummy Coordination Conversion (DCC) Application
//
// Microservices identified:
// 1. ConversionService    - Handles coordinate conversion logic
// 2. StorageService       - Handles persistence (MySQL database operations)
// 3. CoordinateService    - Handles coordinate group CRUD orchestration
// 4. GatewayService       - API Gateway / Frontend-facing service
// ============================================================================

// Forward declarations for cross-namespace dependencies
namespace ConversionService { class ConversionEngine; }
namespace StorageService { class StorageDatabaseConnector; }
namespace CoordinateService { class CoordinateGroupManager; }
namespace GatewayService { class GatewayRequestDispatcher; }

// ============================================================================
// Namespace 1: ConversionService
// Responsible for converting between Cartesian and Polar coordinates
// ============================================================================
namespace ConversionService {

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

    class ConversionEngine {
    public:
        ConversionEngine();
        ~ConversionEngine();

        PolarCoordinate cartesianToPolar(const CartesianCoordinate& cartesian) const;
        CartesianCoordinate polarToCartesian(const PolarCoordinate& polar) const;
    };

    class ConversionRequest {
    private:
        std::string sourceType; // "cartesian" or "polar"
        double value1;
        double value2;
    public:
        ConversionRequest();
        ConversionRequest(const std::string& sourceType, double value1, double value2);
        std::string getSourceType() const;
        double getValue1() const;
        double getValue2() const;
        void setSourceType(const std::string& sourceType);
        void setValue1(double value1);
        void setValue2(double value2);
    };

    class ConversionResponse {
    private:
        CartesianCoordinate cartesian;
        PolarCoordinate polar;
        bool success;
        std::string errorMessage;
    public:
        ConversionResponse();
        CartesianCoordinate getCartesian() const;
        PolarCoordinate getPolar() const;
        bool isSuccess() const;
        std::string getErrorMessage() const;
        void setCartesian(const CartesianCoordinate& cartesian);
        void setPolar(const PolarCoordinate& polar);
        void setSuccess(bool success);
        void setErrorMessage(const std::string& errorMessage);
    };

    class ConversionServiceController {
    private:
        ConversionEngine* engine;
    public:
        ConversionServiceController();
        ~ConversionServiceController();

        ConversionResponse convert(const ConversionRequest& request);
    };

} // namespace ConversionService

// ============================================================================
// Namespace 2: StorageService
// Responsible for MySQL database operations (CRUD) for coordinate groups
// ============================================================================
namespace StorageService {

    class StorageCoordinateRecord {
    private:
        int id;
        std::string label;
        double cartesianX;
        double cartesianY;
        double polarR;
        double polarTheta;
        std::string timestamp;
    public:
        StorageCoordinateRecord();
        StorageCoordinateRecord(int id, const std::string& label,
                                double cartesianX, double cartesianY,
                                double polarR, double polarTheta,
                                const std::string& timestamp);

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

    class StorageDatabaseConnector {
    private:
        std::string host;
        int port;
        std::string databaseName;
        std::string username;
        std::string password;
        bool connected;
    public:
        StorageDatabaseConnector();
        StorageDatabaseConnector(const std::string& host, int port,
                                 const std::string& databaseName,
                                 const std::string& username,
                                 const std::string& password);
        ~StorageDatabaseConnector();

        bool connect();
        void disconnect();
        bool isConnected() const;
    };

    class StorageCoordinateRepository {
    private:
        StorageDatabaseConnector* dbConnector;
    public:
        StorageCoordinateRepository();
        StorageCoordinateRepository(StorageDatabaseConnector* connector);
        ~StorageCoordinateRepository();

        int insert(const StorageCoordinateRecord& record);
        StorageCoordinateRecord findById(int id) const;
        std::vector<StorageCoordinateRecord> findByLabel(const std::string& label) const;
        std::vector<StorageCoordinateRecord> findAll() const;
        bool update(const StorageCoordinateRecord& record);
        bool deleteById(int id);
    };

    class StorageServiceController {
    private:
        StorageCoordinateRepository* repository;
    public:
        StorageServiceController();
        StorageServiceController(StorageCoordinateRepository* repository);
        ~StorageServiceController();

        int saveRecord(const StorageCoordinateRecord& record);
        StorageCoordinateRecord getRecordById(int id) const;
        std::vector<StorageCoordinateRecord> getRecordsByLabel(const std::string& label) const;
        std::vector<StorageCoordinateRecord> getAllRecords() const;
        bool updateRecord(const StorageCoordinateRecord& record);
        bool deleteRecord(int id);
    };

} // namespace StorageService

// ============================================================================
// Namespace 3: CoordinateService
// Orchestrates coordinate group operations: creation, retrieval, modification,
// deletion. Communicates with ConversionService and StorageService.
// ============================================================================
namespace CoordinateService {

    class CoordinateGroupDTO {
    private:
        int id;
        std::string label;
        double cartesianX;
        double cartesianY;
        double polarR;
        double polarTheta;
        std::string timestamp;
    public:
        CoordinateGroupDTO();
        CoordinateGroupDTO(int id, const std::string& label,
                           double cartesianX, double cartesianY,
                           double polarR, double polarTheta,
                           const std::string& timestamp);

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

    class CoordinateCreationRequest {
    private:
        std::string label;
        std::string inputType; // "cartesian" or "polar"
        double value1;
        double value2;
    public:
        CoordinateCreationRequest();
        CoordinateCreationRequest(const std::string& label,
                                  const std::string& inputType,
                                  double value1, double value2);

        std::string getLabel() const;
        std::string getInputType() const;
        double getValue1() const;
        double getValue2() const;
        void setLabel(const std::string& label);
        void setInputType(const std::string& inputType);
        void setValue1(double value1);
        void setValue2(double value2);
    };

    class CoordinateModificationRequest {
    private:
        int id;
        std::string label;
        std::string modifiedField; // "cartesian", "polar", or "label"
        double newValue1;
        double newValue2;
        std::string newLabel;
    public:
        CoordinateModificationRequest();

        int getId() const;
        std::string getLabel() const;
        std::string getModifiedField() const;
        double getNewValue1() const;
        double getNewValue2() const;
        std::string getNewLabel() const;

        void setId(int id);
        void setLabel(const std::string& label);
        void setModifiedField(const std::string& modifiedField);
        void setNewValue1(double value1);
        void setNewValue2(double value2);
        void setNewLabel(const std::string& newLabel);
    };

    class ConversionServiceClient {
    private:
        std::string serviceUrl;
    public:
        ConversionServiceClient();
        ConversionServiceClient(const std::string& serviceUrl);
        ~ConversionServiceClient();

        void convertCartesianToPolar(double x, double y, double& r, double& theta) const;
        void convertPolarToCartesian(double r, double theta, double& x, double& y) const;
    };

    class StorageServiceClient {
    private:
        std::string serviceUrl;
    public:
        StorageServiceClient();
        StorageServiceClient(const std::string& serviceUrl);
        ~StorageServiceClient();

        int save(const CoordinateGroupDTO& dto);
        CoordinateGroupDTO getById(int id) const;
        std::vector<CoordinateGroupDTO> getByLabel(const std::string& label) const;
        std::vector<CoordinateGroupDTO> getAll() const;
        bool update(const CoordinateGroupDTO& dto);
        bool remove(int id);
    };

    class CoordinateGroupManager {
    private:
        ConversionServiceClient* conversionClient;
        StorageServiceClient* storageClient;
    public:
        CoordinateGroupManager();
        CoordinateGroupManager(ConversionServiceClient* conversionClient,
                               StorageServiceClient* storageClient);
        ~CoordinateGroupManager();

        CoordinateGroupDTO createCoordinateGroup(const CoordinateCreationRequest& request);
        CoordinateGroupDTO retrieveById(int id) const;
        std::vector<CoordinateGroupDTO> retrieveByLabel(const std::string& label) const;
        std::vector<CoordinateGroupDTO> retrieveAll() const;
        CoordinateGroupDTO modifyCoordinateGroup(const CoordinateModificationRequest& request);
        bool deleteCoordinateGroup(int id);
    };

    class CoordinateServiceController {
    private:
        CoordinateGroupManager* manager;
    public:
        CoordinateServiceController();
        CoordinateServiceController(CoordinateGroupManager* manager);
        ~CoordinateServiceController();

        CoordinateGroupDTO handleCreate(const CoordinateCreationRequest& request);
        CoordinateGroupDTO handleRetrieveById(int id) const;
        std::vector<CoordinateGroupDTO> handleRetrieveByLabel(const std::string& label) const;
        std::vector<CoordinateGroupDTO> handleRetrieveAll() const;
        CoordinateGroupDTO handleModify(const CoordinateModificationRequest& request);
        bool handleDelete(int id);
    };

} // namespace CoordinateService

// ============================================================================
// Namespace 4: GatewayService
// API Gateway that serves as the entry point for the Java Swing frontend.
// Routes requests to the CoordinateService.
// ============================================================================
namespace GatewayService {

    class GatewayCoordinateGroupView {
    private:
        int id;
        std::string label;
        double cartesianX;
        double cartesianY;
        double polarR;
        double polarTheta;
        std::string timestamp;
    public:
        GatewayCoordinateGroupView();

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

    class GatewayCreateRequest {
    private:
        std::string label;
        std::string inputType;
        double value1;
        double value2;
    public:
        GatewayCreateRequest();
        GatewayCreateRequest(const std::string& label,
                             const std::string& inputType,
                             double value1, double value2);

        std::string getLabel() const;
        std::string getInputType() const;
        double getValue1() const;
        double getValue2() const;
        void setLabel(const std::string& label);
        void setInputType(const std::string& inputType);
        void setValue1(double value1);
        void setValue2(double value2);
    };

    class GatewayModifyRequest {
    private:
        int id;
        std::string label;
        std::string modifiedField;
        double newValue1;
        double newValue2;
        std::string newLabel;
    public:
        GatewayModifyRequest();

        int getId() const;
        std::string getLabel() const;
        std::string getModifiedField() const;
        double getNewValue1() const;
        double getNewValue2() const;
        std::string getNewLabel() const;

        void setId(int id);
        void setLabel(const std::string& label);
        void setModifiedField(const std::string& modifiedField);
        void setNewValue1(double value1);
        void setNewValue2(double value2);
        void setNewLabel(const std::string& newLabel);
    };

    class GatewayResponse {
    private:
        bool success;
        std::string message;
        std::vector<GatewayCoordinateGroupView> data;
    public:
        GatewayResponse();

        bool isSuccess() const;
        std::string getMessage() const;
        std::vector<GatewayCoordinateGroupView> getData() const;

        void setSuccess(bool success);
        void setMessage(const std::string& message);
        void setData(const std::vector<GatewayCoordinateGroupView>& data);
        void addDataItem(const GatewayCoordinateGroupView& item);
    };

    class CoordinateServiceProxy {
    private:
        std::string coordinateServiceUrl;
    public:
        CoordinateServiceProxy();
        CoordinateServiceProxy(const std::string& coordinateServiceUrl);
        ~CoordinateServiceProxy();

        GatewayCoordinateGroupView createGroup(const GatewayCreateRequest& request);
        GatewayCoordinateGroupView getGroupById(int id) const;
        std::vector<GatewayCoordinateGroupView> getGroupsByLabel(const std::string& label) const;
        std::vector<GatewayCoordinateGroupView> getAllGroups() const;
        GatewayCoordinateGroupView modifyGroup(const GatewayModifyRequest& request);
        bool deleteGroup(int id);
    };

    class GatewayRequestDispatcher {
    private:
        CoordinateServiceProxy* coordinateProxy;
    public:
        GatewayRequestDispatcher();
        GatewayRequestDispatcher(CoordinateServiceProxy* proxy);
        ~GatewayRequestDispatcher();

        GatewayResponse dispatchCreate(const GatewayCreateRequest& request);
        GatewayResponse dispatchRetrieveById(int id);
        GatewayResponse dispatchRetrieveByLabel(const std::string& label);
        GatewayResponse dispatchRetrieveAll();
        GatewayResponse dispatchModify(const GatewayModifyRequest& request);
        GatewayResponse dispatchDelete(int id);
    };

    class GatewayServiceController {
    private:
        GatewayRequestDispatcher* dispatcher;
    public:
        GatewayServiceController();
        GatewayServiceController(GatewayRequestDispatcher* dispatcher);
        ~GatewayServiceController();

        GatewayResponse createCoordinateGroup(const GatewayCreateRequest& request);
        GatewayResponse retrieveCoordinateGroupById(int id);
        GatewayResponse retrieveCoordinateGroupsByLabel(const std::string& label);
        GatewayResponse retrieveAllCoordinateGroups();
        GatewayResponse modifyCoordinateGroup(const GatewayModifyRequest& request);
        GatewayResponse deleteCoordinateGroup(int id);
    };

} // namespace GatewayService

#endif // DCC_MICROSERVICES_H