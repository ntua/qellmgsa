#ifndef DCC_MICROSERVICES_H
#define DCC_MICROSERVICES_H

#include <string>
#include <vector>
#include <ctime>

// ============================================================================
// Microservice 1: GatewayService
//   - Handles the GUI (Swing-like front-end) and user interaction
// ============================================================================
// ============================================================================
// Microservice 2: CoordinateService
//   - Core business logic: coordinate conversion, coordinate group management
// ============================================================================
// ============================================================================
// Microservice 3: PersistenceService
//   - Database access layer: MySQL connection, CRUD operations
// ============================================================================

// Forward declarations for cross-namespace dependencies
namespace CoordinateService {
    class CoordinateGroupDTO;
    class CoordinateServiceController;
}

namespace PersistenceService {
    class CoordinateGroupEntity;
    class PersistenceServiceController;
}

// ============================================================================
// Namespace: GatewayService
// ============================================================================
namespace GatewayService {

    // Forward declarations within namespace
    class GatewayMainWindow;
    class GatewayEventHandler;
    class GatewayCoordinateFormPanel;
    class GatewayCoordinateListPanel;
    class GatewayServiceProxy;

    // Enum for coordinate type selection in the UI
    enum class GatewayCoordinateType {
        CARTESIAN,
        POLAR
    };

    // Represents the form panel where users input coordinate data
    class GatewayCoordinateFormPanel {
    public:
        GatewayCoordinateFormPanel();
        ~GatewayCoordinateFormPanel();

        void setCoordinateType(GatewayCoordinateType type);
        GatewayCoordinateType getCoordinateType() const;

        void setXValue(double x);
        double getXValue() const;

        void setYValue(double y);
        double getYValue() const;

        void setRValue(double r);
        double getRValue() const;

        void setThetaValue(double theta);
        double getThetaValue() const;

        void setLabel(const std::string& label);
        std::string getLabel() const;

        void clearFields();
        bool validateFields() const;

    private:
        GatewayCoordinateType coordinateType_;
        double xValue_;
        double yValue_;
        double rValue_;
        double thetaValue_;
        std::string label_;
    };

    // Represents the list panel where coordinate groups are displayed
    class GatewayCoordinateListPanel {
    public:
        GatewayCoordinateListPanel();
        ~GatewayCoordinateListPanel();

        void displayCoordinateGroups(const std::vector<CoordinateService::CoordinateGroupDTO>& groups);
        void clearList();
        int getSelectedIndex() const;
        void setSelectedIndex(int index);
        bool hasSelection() const;

    private:
        std::vector<CoordinateService::CoordinateGroupDTO> displayedGroups_;
        int selectedIndex_;
    };

    // Proxy that communicates with the CoordinateService microservice (via network/IPC)
    class GatewayServiceProxy {
    public:
        GatewayServiceProxy();
        GatewayServiceProxy(const std::string& coordinateServiceUrl);
        ~GatewayServiceProxy();

        void setServiceUrl(const std::string& url);
        std::string getServiceUrl() const;

        bool createCoordinateGroup(const CoordinateService::CoordinateGroupDTO& dto);
        bool modifyCoordinateGroup(int id, const CoordinateService::CoordinateGroupDTO& dto);
        bool deleteCoordinateGroup(int id);
        std::vector<CoordinateService::CoordinateGroupDTO> fetchAllCoordinateGroups();
        std::vector<CoordinateService::CoordinateGroupDTO> fetchCoordinateGroupsByLabel(const std::string& label);

    private:
        std::string coordinateServiceUrl_;
    };

    // Handles UI events (button clicks) and delegates to the proxy
    class GatewayEventHandler {
    public:
        GatewayEventHandler();
        GatewayEventHandler(GatewayCoordinateFormPanel* formPanel,
                            GatewayCoordinateListPanel* listPanel,
                            GatewayServiceProxy* serviceProxy);
        ~GatewayEventHandler();

        void onAddButtonClicked();
        void onUpdateButtonClicked();
        void onDeleteButtonClicked();
        void onViewAllButtonClicked();
        void onFindByLabelButtonClicked();
        void onListSelectionChanged();

        void displayErrorMessage(const std::string& message);

    private:
        GatewayCoordinateFormPanel* formPanel_;
        GatewayCoordinateListPanel* listPanel_;
        GatewayServiceProxy* serviceProxy_;
    };

    // Main application window
    class GatewayMainWindow {
    public:
        GatewayMainWindow();
        ~GatewayMainWindow();

        void initialize();
        void show();
        void close();

    private:
        GatewayCoordinateFormPanel* formPanel_;
        GatewayCoordinateListPanel* listPanel_;
        GatewayEventHandler* eventHandler_;
        GatewayServiceProxy* serviceProxy_;
    };

} // namespace GatewayService

// ============================================================================
// Namespace: CoordinateService
// ============================================================================
namespace CoordinateService {

    // Forward declarations within namespace
    class CartesianCoordinate;
    class PolarCoordinate;
    class CoordinateGroupDTO;
    class CoordinateConverter;
    class CoordinateGroupManager;
    class CoordinateServiceController;
    class CoordinateValidationService;
    class PersistenceClientProxy;

    // Represents a Cartesian coordinate (x, y)
    class CartesianCoordinate {
    public:
        CartesianCoordinate();
        CartesianCoordinate(double x, double y);
        ~CartesianCoordinate();

        void setX(double x);
        double getX() const;

        void setY(double y);
        double getY() const;

    private:
        double x_;
        double y_;
    };

    // Represents a Polar coordinate (r, theta)
    class PolarCoordinate {
    public:
        PolarCoordinate();
        PolarCoordinate(double r, double theta);
        ~PolarCoordinate();

        void setR(double r);
        double getR() const;

        void setTheta(double theta);
        double getTheta() const;

    private:
        double r_;
        double theta_;
    };

    // Data Transfer Object for a coordinate group
    class CoordinateGroupDTO {
    public:
        CoordinateGroupDTO();
        CoordinateGroupDTO(const std::string& label,
                           const CartesianCoordinate& cartesian,
                           const PolarCoordinate& polar);
        ~CoordinateGroupDTO();

        void setId(int id);
        int getId() const;

        void setLabel(const std::string& label);
        std::string getLabel() const;

        void setTimestamp(const std::string& timestamp);
        std::string getTimestamp() const;

        void setCartesian(const CartesianCoordinate& cartesian);
        CartesianCoordinate getCartesian() const;

        void setPolar(const PolarCoordinate& polar);
        PolarCoordinate getPolar() const;

        void setSourceType(const std::string& sourceType);
        std::string getSourceType() const;

    private:
        int id_;
        std::string label_;
        std::string timestamp_;
        CartesianCoordinate cartesian_;
        PolarCoordinate polar_;
        std::string sourceType_;
    };

    // Handles conversion between Cartesian and Polar coordinates
    class CoordinateConverter {
    public:
        CoordinateConverter();
        ~CoordinateConverter();

        PolarCoordinate cartesianToPolar(const CartesianCoordinate& cartesian) const;
        CartesianCoordinate polarToCartesian(const PolarCoordinate& polar) const;

    };

    // Validates coordinate input data
    class CoordinateValidationService {
    public:
        CoordinateValidationService();
        ~CoordinateValidationService();

        bool validateLabel(const std::string& label) const;
        bool validateCartesian(const CartesianCoordinate& cartesian) const;
        bool validatePolar(const PolarCoordinate& polar) const;
        bool validateCoordinateGroupDTO(const CoordinateGroupDTO& dto) const;

    };

    // Proxy that communicates with the PersistenceService microservice
    class PersistenceClientProxy {
    public:
        PersistenceClientProxy();
        PersistenceClientProxy(const std::string& persistenceServiceUrl);
        ~PersistenceClientProxy();

        void setServiceUrl(const std::string& url);
        std::string getServiceUrl() const;

        bool saveCoordinateGroup(const CoordinateGroupDTO& dto);
        bool updateCoordinateGroup(int id, const CoordinateGroupDTO& dto);
        bool removeCoordinateGroup(int id);
        std::vector<CoordinateGroupDTO> retrieveAllCoordinateGroups();
        std::vector<CoordinateGroupDTO> retrieveCoordinateGroupsByLabel(const std::string& label);

    private:
        std::string persistenceServiceUrl_;
    };

    // Manages coordinate group business logic
    class CoordinateGroupManager {
    public:
        CoordinateGroupManager();
        CoordinateGroupManager(CoordinateConverter* converter,
                               CoordinateValidationService* validator,
                               PersistenceClientProxy* persistenceProxy);
        ~CoordinateGroupManager();

        bool createCoordinateGroup(CoordinateGroupDTO& dto);
        bool modifyCoordinateGroup(int id, CoordinateGroupDTO& dto);
        bool deleteCoordinateGroup(int id);
        std::vector<CoordinateGroupDTO> getAllCoordinateGroups();
        std::vector<CoordinateGroupDTO> getCoordinateGroupsByLabel(const std::string& label);

    private:
        CoordinateConverter* converter_;
        CoordinateValidationService* validator_;
        PersistenceClientProxy* persistenceProxy_;

        void convertAndPopulate(CoordinateGroupDTO& dto);
    };

    // REST-like controller that exposes endpoints for the GatewayService
    class CoordinateServiceController {
    public:
        CoordinateServiceController();
        CoordinateServiceController(CoordinateGroupManager* manager);
        ~CoordinateServiceController();

        bool handleCreateRequest(CoordinateGroupDTO& dto);
        bool handleUpdateRequest(int id, CoordinateGroupDTO& dto);
        bool handleDeleteRequest(int id);
        std::vector<CoordinateGroupDTO> handleViewAllRequest();
        std::vector<CoordinateGroupDTO> handleFindByLabelRequest(const std::string& label);

        void start(int port);
        void stop();

    private:
        CoordinateGroupManager* manager_;
        int port_;
    };

} // namespace CoordinateService

// ============================================================================
// Namespace: PersistenceService
// ============================================================================
namespace PersistenceService {

    // Forward declarations within namespace
    class MySQLConnectionManager;
    class CoordinateGroupEntity;
    class CoordinateGroupRepository;
    class PersistenceServiceController;

    // Manages the MySQL database connection
    class MySQLConnectionManager {
    public:
        MySQLConnectionManager();
        MySQLConnectionManager(const std::string& host,
                               int port,
                               const std::string& database,
                               const std::string& username,
                               const std::string& password);
        ~MySQLConnectionManager();

        bool connect();
        bool disconnect();
        bool isConnected() const;

        void setHost(const std::string& host);
        std::string getHost() const;

        void setPort(int port);
        int getPort() const;

        void setDatabase(const std::string& database);
        std::string getDatabase() const;

        void setUsername(const std::string& username);
        void setPassword(const std::string& password);

    private:
        std::string host_;
        int port_;
        std::string database_;
        std::string username_;
        std::string password_;
        bool connected_;
    };

    // Entity class representing a coordinate group row in the database
    class CoordinateGroupEntity {
    public:
        CoordinateGroupEntity();
        CoordinateGroupEntity(int id,
                              const std::string& timestamp,
                              const std::string& label,
                              double x, double y,
                              double r, double theta);
        ~CoordinateGroupEntity();

        void setId(int id);
        int getId() const;

        void setTimestamp(const std::string& timestamp);
        std::string getTimestamp() const;

        void setLabel(const std::string& label);
        std::string getLabel() const;

        void setX(double x);
        double getX() const;

        void setY(double y);
        double getY() const;

        void setR(double r);
        double getR() const;

        void setTheta(double theta);
        double getTheta() const;

    private:
        int id_;
        std::string timestamp_;
        std::string label_;
        double x_;
        double y_;
        double r_;
        double theta_;
    };

    // Repository that performs CRUD operations on the CoordinateGroup table
    class CoordinateGroupRepository {
    public:
        CoordinateGroupRepository();
        CoordinateGroupRepository(MySQLConnectionManager* connectionManager);
        ~CoordinateGroupRepository();

        bool insert(const CoordinateGroupEntity& entity);
        bool update(int id, const CoordinateGroupEntity& entity);
        bool remove(int id);
        std::vector<CoordinateGroupEntity> findAll();
        std::vector<CoordinateGroupEntity> findByLabel(const std::string& label);
        CoordinateGroupEntity findById(int id);
        bool existsById(int id) const;

    private:
        MySQLConnectionManager* connectionManager_;
    };

    // REST-like controller that exposes persistence endpoints for the CoordinateService
    class PersistenceServiceController {
    public:
        PersistenceServiceController();
        PersistenceServiceController(CoordinateGroupRepository* repository);
        ~PersistenceServiceController();

        bool handleInsertRequest(const CoordinateGroupEntity& entity);
        bool handleUpdateRequest(int id, const CoordinateGroupEntity& entity);
        bool handleDeleteRequest(int id);
        std::vector<CoordinateGroupEntity> handleFindAllRequest();
        std::vector<CoordinateGroupEntity> handleFindByLabelRequest(const std::string& label);

        void start(int port);
        void stop();

    private:
        CoordinateGroupRepository* repository_;
        int port_;
    };

} // namespace PersistenceService

#endif // DCC_MICROSERVICES_H