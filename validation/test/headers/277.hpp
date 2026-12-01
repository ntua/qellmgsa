#ifndef DCC_MICROSERVICES_H
#define DCC_MICROSERVICES_H

#include <string>
#include <vector>
#include <cstdint>

// ============================================================================
// Microservice 1: CoordinateConversionService
//   Responsible for coordinate representation and conversion logic
// ============================================================================

// Forward declarations for cross-namespace dependencies
namespace CoordinateStorageService {
    class StorageCoordinateGroup;
}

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

    class ConversionCoordinateGroup {
    private:
        CartesianCoordinate cartesian;
        PolarCoordinate polar;
    public:
        ConversionCoordinateGroup();
        ConversionCoordinateGroup(const CartesianCoordinate& cartesian, const PolarCoordinate& polar);
        const CartesianCoordinate& getCartesian() const;
        const PolarCoordinate& getPolar() const;
        void setCartesian(const CartesianCoordinate& cartesian);
        void setPolar(const PolarCoordinate& polar);
    };

    class CoordinateConverter {
    public:
        PolarCoordinate cartesianToPolar(const CartesianCoordinate& cartesian) const;
        CartesianCoordinate polarToCartesian(const PolarCoordinate& polar) const;
    };

    class ConversionRequestDTO {
    private:
        double value1;
        double value2;
        std::string sourceType; // "cartesian" or "polar"
    public:
        ConversionRequestDTO();
        ConversionRequestDTO(double value1, double value2, const std::string& sourceType);
        double getValue1() const;
        double getValue2() const;
        std::string getSourceType() const;
        void setValue1(double value1);
        void setValue2(double value2);
        void setSourceType(const std::string& sourceType);
    };

    class ConversionResponseDTO {
    private:
        CartesianCoordinate cartesian;
        PolarCoordinate polar;
    public:
        ConversionResponseDTO();
        ConversionResponseDTO(const CartesianCoordinate& cartesian, const PolarCoordinate& polar);
        const CartesianCoordinate& getCartesian() const;
        const PolarCoordinate& getPolar() const;
    };

    class ConversionServiceController {
    private:
        CoordinateConverter converter;
    public:
        ConversionServiceController();
        ConversionResponseDTO convert(const ConversionRequestDTO& request) const;
        ConversionCoordinateGroup createCoordinateGroup(const ConversionRequestDTO& request) const;
    };

} // namespace CoordinateConversionService


// ============================================================================
// Microservice 2: CoordinateStorageService
//   Responsible for persistence (CRUD) of coordinate groups in MySQL
// ============================================================================

namespace CoordinateStorageService {

    class MySQLConnectionManager {
    private:
        std::string host;
        std::string port;
        std::string databaseName;
        std::string username;
        std::string password;
        bool connected;
    public:
        MySQLConnectionManager();
        MySQLConnectionManager(const std::string& host, const std::string& port,
                               const std::string& databaseName, const std::string& username,
                               const std::string& password);
        bool connect();
        bool disconnect();
        bool isConnected() const;
        std::string getHost() const;
        std::string getDatabaseName() const;
    };

    class StorageCoordinateGroup {
    private:
        int id;
        std::string label;
        std::string timestamp;
        double cartesianX;
        double cartesianY;
        double polarR;
        double polarTheta;
    public:
        StorageCoordinateGroup();
        StorageCoordinateGroup(int id, const std::string& label, const std::string& timestamp,
                               double cartesianX, double cartesianY,
                               double polarR, double polarTheta);
        int getId() const;
        std::string getLabel() const;
        std::string getTimestamp() const;
        double getCartesianX() const;
        double getCartesianY() const;
        double getPolarR() const;
        double getPolarTheta() const;
        void setId(int id);
        void setLabel(const std::string& label);
        void setTimestamp(const std::string& timestamp);
        void setCartesianX(double x);
        void setCartesianY(double y);
        void setPolarR(double r);
        void setPolarTheta(double theta);
    };

    class CoordinateGroupRepository {
    private:
        MySQLConnectionManager* connectionManager;
    public:
        CoordinateGroupRepository(MySQLConnectionManager* connectionManager);
        int insert(const StorageCoordinateGroup& group);
        bool update(const StorageCoordinateGroup& group);
        bool deleteById(int id);
        StorageCoordinateGroup findById(int id) const;
        std::vector<StorageCoordinateGroup> findByLabel(const std::string& label) const;
        std::vector<StorageCoordinateGroup> findAll() const;
    };

    class StorageRequestDTO {
    private:
        std::string label;
        double cartesianX;
        double cartesianY;
        double polarR;
        double polarTheta;
    public:
        StorageRequestDTO();
        StorageRequestDTO(const std::string& label, double cartesianX, double cartesianY,
                          double polarR, double polarTheta);
        std::string getLabel() const;
        double getCartesianX() const;
        double getCartesianY() const;
        double getPolarR() const;
        double getPolarTheta() const;
        void setLabel(const std::string& label);
        void setCartesianX(double x);
        void setCartesianY(double y);
        void setPolarR(double r);
        void setPolarTheta(double theta);
    };

    class StorageUpdateRequestDTO {
    private:
        int id;
        std::string label;
        double cartesianX;
        double cartesianY;
        double polarR;
        double polarTheta;
    public:
        StorageUpdateRequestDTO();
        StorageUpdateRequestDTO(int id, const std::string& label,
                                double cartesianX, double cartesianY,
                                double polarR, double polarTheta);
        int getId() const;
        std::string getLabel() const;
        double getCartesianX() const;
        double getCartesianY() const;
        double getPolarR() const;
        double getPolarTheta() const;
        void setId(int id);
        void setLabel(const std::string& label);
    };

    class StorageServiceController {
    private:
        CoordinateGroupRepository* repository;
    public:
        StorageServiceController(CoordinateGroupRepository* repository);
        int storeCoordinateGroup(const StorageRequestDTO& request);
        std::vector<StorageCoordinateGroup> retrieveAll() const;
        std::vector<StorageCoordinateGroup> retrieveByLabel(const std::string& label) const;
        StorageCoordinateGroup retrieveById(int id) const;
        bool modifyCoordinateGroup(const StorageUpdateRequestDTO& request);
        bool deleteCoordinateGroup(int id);
    };

} // namespace CoordinateStorageService


// ============================================================================
// Microservice 3: CoordinateGatewayService
//   API Gateway / Frontend-facing service that orchestrates calls to the
//   conversion and storage microservices. Also contains the Swing UI layer
//   (represented here as C++ classes modeling the Java Swing frontend).
// ============================================================================

// Forward declarations for cross-namespace dependencies
namespace CoordinateConversionService {
    class ConversionServiceController;
    class ConversionRequestDTO;
    class ConversionResponseDTO;
    class ConversionCoordinateGroup;
}

namespace CoordinateStorageService {
    class StorageServiceController;
    class StorageRequestDTO;
    class StorageUpdateRequestDTO;
    class StorageCoordinateGroup;
}

namespace CoordinateGatewayService {

    class GatewayCoordinateGroupDTO {
    private:
        int id;
        std::string label;
        std::string timestamp;
        double cartesianX;
        double cartesianY;
        double polarR;
        double polarTheta;
    public:
        GatewayCoordinateGroupDTO();
        GatewayCoordinateGroupDTO(int id, const std::string& label, const std::string& timestamp,
                                  double cartesianX, double cartesianY,
                                  double polarR, double polarTheta);
        int getId() const;
        std::string getLabel() const;
        std::string getTimestamp() const;
        double getCartesianX() const;
        double getCartesianY() const;
        double getPolarR() const;
        double getPolarTheta() const;
        void setId(int id);
        void setLabel(const std::string& label);
        void setTimestamp(const std::string& timestamp);
        void setCartesianX(double x);
        void setCartesianY(double y);
        void setPolarR(double r);
        void setPolarTheta(double theta);
    };

    class GatewayOrchestrator {
    private:
        CoordinateConversionService::ConversionServiceController* conversionService;
        CoordinateStorageService::StorageServiceController* storageService;
    public:
        GatewayOrchestrator(
            CoordinateConversionService::ConversionServiceController* conversionService,
            CoordinateStorageService::StorageServiceController* storageService);

        GatewayCoordinateGroupDTO createAndStoreFromCartesian(double x, double y, const std::string& label);
        GatewayCoordinateGroupDTO createAndStoreFromPolar(double r, double theta, const std::string& label);
        std::vector<GatewayCoordinateGroupDTO> getAllCoordinateGroups() const;
        std::vector<GatewayCoordinateGroupDTO> getCoordinateGroupsByLabel(const std::string& label) const;
        GatewayCoordinateGroupDTO getCoordinateGroupById(int id) const;
        bool updateCoordinateGroup(int id, const std::string& label,
                                   double cartesianX, double cartesianY,
                                   double polarR, double polarTheta);
        bool deleteCoordinateGroup(int id);
    };

    // --- Swing UI layer (modeled as C++ classes) ---

    class SwingCoordinateInputPanel {
    private:
        double inputValue1;
        double inputValue2;
        std::string selectedCoordinateType; // "cartesian" or "polar"
        std::string labelText;
    public:
        SwingCoordinateInputPanel();
        double getInputValue1() const;
        double getInputValue2() const;
        std::string getSelectedCoordinateType() const;
        std::string getLabelText() const;
        void setInputValue1(double value);
        void setInputValue2(double value);
        void setSelectedCoordinateType(const std::string& type);
        void setLabelText(const std::string& label);
        void clearFields();
    };

    class SwingCoordinateTablePanel {
    private:
        std::vector<GatewayCoordinateGroupDTO> displayedGroups;
        int selectedRowIndex;
    public:
        SwingCoordinateTablePanel();
        void setDisplayedGroups(const std::vector<GatewayCoordinateGroupDTO>& groups);
        std::vector<GatewayCoordinateGroupDTO> getDisplayedGroups() const;
        int getSelectedRowIndex() const;
        GatewayCoordinateGroupDTO getSelectedGroup() const;
        void refreshTable(const std::vector<GatewayCoordinateGroupDTO>& groups);
    };

    class SwingSearchPanel {
    private:
        std::string searchLabel;
    public:
        SwingSearchPanel();
        std::string getSearchLabel() const;
        void setSearchLabel(const std::string& label);
        void clearSearch();
    };

    class SwingMainFrame {
    private:
        SwingCoordinateInputPanel* inputPanel;
        SwingCoordinateTablePanel* tablePanel;
        SwingSearchPanel* searchPanel;
        GatewayOrchestrator* orchestrator;
    public:
        SwingMainFrame(GatewayOrchestrator* orchestrator);
        ~SwingMainFrame();
        void initialize();
        void onCreateButtonClicked();
        void onViewAllButtonClicked();
        void onSearchByLabelButtonClicked();
        void onModifyButtonClicked();
        void onDeleteButtonClicked();
        void displayMessage(const std::string& message);
        void displayError(const std::string& error);
    };

    class GatewayApplication {
    private:
        GatewayOrchestrator* orchestrator;
        SwingMainFrame* mainFrame;
    public:
        GatewayApplication();
        ~GatewayApplication();
        void start();
        void stop();
    };

} // namespace CoordinateGatewayService

#endif // DCC_MICROSERVICES_H