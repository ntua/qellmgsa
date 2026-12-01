#ifndef DCC_APPLICATION_H
#define DCC_APPLICATION_H

#include <string>
#include <vector>
#include <ctime>

// ============================================================================
// Forward declarations for cross-namespace dependencies
// ============================================================================

namespace Data {
    class CoordinateGroupEntity;
    class DatabaseConnection;
    class CoordinateGroupRepository;
}

namespace Business {
    class CoordinateGroupDTO;
    class CartesianCoordinate;
    class PolarCoordinate;
    class CoordinateConverter;
    class CoordinateGroupService;
}

namespace Presentation {
    class MainWindow;
    class CoordinateInputPanel;
    class CoordinateGroupListPanel;
}

// ============================================================================
// Data Namespace — Data Access / Persistence Tier
// ============================================================================

namespace Data {

    // Represents the persistent entity stored in the MySQL database
    class CoordinateGroupEntity {
    public:
        int getId() const;
        void setId(int id);

        std::string getTimestamp() const;
        void setTimestamp(const std::string& timestamp);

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

    private:
        int id_;
        std::string timestamp_;
        std::string label_;
        double x_;
        double y_;
        double r_;
        double theta_;
    };

    // Manages the TCP/IP connection to the MySQL database
    class DatabaseConnection {
    public:
        DatabaseConnection(const std::string& host, int port,
                           const std::string& database,
                           const std::string& username,
                           const std::string& password);
        ~DatabaseConnection();

        bool connect();
        void disconnect();
        bool isConnected() const;

    private:
        std::string host_;
        int port_;
        std::string database_;
        std::string username_;
        std::string password_;
        bool connected_;
    };

    // Repository / DAO that performs CRUD operations on CoordinateGroupEntity
    class CoordinateGroupRepository {
    public:
        CoordinateGroupRepository(DatabaseConnection* connection);
        ~CoordinateGroupRepository();

        bool insert(const CoordinateGroupEntity& entity);
        bool update(const CoordinateGroupEntity& entity);
        bool deleteById(int id);
        CoordinateGroupEntity findById(int id) const;
        std::vector<CoordinateGroupEntity> findAll() const;
        std::vector<CoordinateGroupEntity> findByLabel(const std::string& label) const;

    private:
        DatabaseConnection* connection_;
    };

} // namespace Data

// ============================================================================
// Business Namespace — Business Logic / Service Tier
// ============================================================================

namespace Business {

    // Value object representing Cartesian coordinates
    class CartesianCoordinate {
    public:
        CartesianCoordinate();
        CartesianCoordinate(double x, double y);

        double getX() const;
        void setX(double x);

        double getY() const;
        void setY(double y);

    private:
        double x_;
        double y_;
    };

    // Value object representing Polar coordinates
    class PolarCoordinate {
    public:
        PolarCoordinate();
        PolarCoordinate(double r, double theta);

        double getR() const;
        void setR(double r);

        double getTheta() const;
        void setTheta(double theta);

    private:
        double r_;
        double theta_;
    };

    // Data Transfer Object used between Presentation and Business tiers
    class CoordinateGroupDTO {
    public:
        int getId() const;
        void setId(int id);

        std::string getTimestamp() const;
        void setTimestamp(const std::string& timestamp);

        std::string getLabel() const;
        void setLabel(const std::string& label);

        CartesianCoordinate getCartesian() const;
        void setCartesian(const CartesianCoordinate& cartesian);

        PolarCoordinate getPolar() const;
        void setPolar(const PolarCoordinate& polar);

    private:
        int id_;
        std::string timestamp_;
        std::string label_;
        CartesianCoordinate cartesian_;
        PolarCoordinate polar_;
    };

    // Utility class that converts between Cartesian and Polar coordinates
    class CoordinateConverter {
    public:
        static PolarCoordinate cartesianToPolar(const CartesianCoordinate& cartesian);
        static CartesianCoordinate polarToCartesian(const PolarCoordinate& polar);
    };

    // Enumeration for source coordinate type
    enum class SourceCoordinateType {
        Cartesian,
        Polar
    };

    // Service class encapsulating all business logic and use cases
    class CoordinateGroupService {
    public:
        CoordinateGroupService(Data::CoordinateGroupRepository* repository);
        ~CoordinateGroupService();

        bool createCoordinateGroup(const std::string& label,
                                   SourceCoordinateType sourceType,
                                   double value1, double value2);

        bool modifyCoordinateGroup(int id,
                                   const std::string& newLabel,
                                   SourceCoordinateType sourceType,
                                   double value1, double value2);

        bool deleteCoordinateGroup(int id);

        std::vector<CoordinateGroupDTO> viewAllCoordinateGroups() const;

        std::vector<CoordinateGroupDTO> viewCoordinateGroupsByLabel(const std::string& label) const;

        CoordinateGroupDTO getCoordinateGroupById(int id) const;

    private:
        Data::CoordinateGroupRepository* repository_;

        CoordinateGroupDTO entityToDTO(const Data::CoordinateGroupEntity& entity) const;
        Data::CoordinateGroupEntity dtoToEntity(const CoordinateGroupDTO& dto) const;
        bool validateInput(const std::string& label, double value1, double value2) const;
    };

} // namespace Business

// ============================================================================
// Presentation Namespace — User Interface / Presentation Tier
// ============================================================================

namespace Presentation {

    // Panel responsible for coordinate input fields and type selection
    class CoordinateInputPanel {
    public:
        CoordinateInputPanel();
        ~CoordinateInputPanel();

        void setSourceType(Business::SourceCoordinateType type);
        Business::SourceCoordinateType getSourceType() const;

        void setValue1(double value);
        double getValue1() const;

        void setValue2(double value);
        double getValue2() const;

        void setLabel(const std::string& label);
        std::string getLabel() const;

        void clearFields();
        void displayError(const std::string& message);

    private:
        Business::SourceCoordinateType sourceType_;
        double value1_;
        double value2_;
        std::string label_;
    };

    // Panel responsible for displaying the list of coordinate groups
    class CoordinateGroupListPanel {
    public:
        CoordinateGroupListPanel();
        ~CoordinateGroupListPanel();

        void displayCoordinateGroups(const std::vector<Business::CoordinateGroupDTO>& groups);
        void clearList();

        int getSelectedGroupId() const;
        Business::CoordinateGroupDTO getSelectedGroup() const;
        bool hasSelection() const;

    private:
        std::vector<Business::CoordinateGroupDTO> displayedGroups_;
        int selectedIndex_;
    };

    // Main application window — top-level GUI controller
    class MainWindow {
    public:
        MainWindow(Business::CoordinateGroupService* service);
        ~MainWindow();

        void initialize();
        void show();

        // Event handlers for user actions (use cases)
        void onAddButtonClicked();
        void onUpdateButtonClicked();
        void onDeleteButtonClicked();
        void onViewAllButtonClicked();
        void onFindByLabelButtonClicked();

    private:
        Business::CoordinateGroupService* service_;
        CoordinateInputPanel* inputPanel_;
        CoordinateGroupListPanel* listPanel_;

        void refreshList();
        void displayErrorMessage(const std::string& message);
        void displaySuccessMessage(const std::string& message);
    };

} // namespace Presentation

#endif // DCC_APPLICATION_H