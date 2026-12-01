#ifndef DCC_APPLICATION_H
#define DCC_APPLICATION_H

#include <string>
#include <vector>
#include <ctime>

// Forward declarations for cross-namespace dependencies
namespace Data {
    class CoordinateGroupEntity;
    class DatabaseConnection;
    class CoordinateGroupRepository;
}

namespace Business {
    class CoordinateGroupModel;
    class CoordinateConverter;
    class CoordinateGroupService;
}

namespace Presentation {
    class MainWindow;
    class CoordinateInputPanel;
    class CoordinateListPanel;
}

// ===========================================================================
// Data Tier - Responsible for database access and persistence
// ===========================================================================
namespace Data {

    // Represents a single coordinate group record as stored in the database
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
        DatabaseConnection();
        ~DatabaseConnection();

        bool connect(const std::string& host, int port,
                     const std::string& database,
                     const std::string& username,
                     const std::string& password);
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

    // Data Access Object (DAO) for CoordinateGroupEntity CRUD operations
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
        DatabaseConnection* connection_; // association: Repository uses Connection
    };

} // namespace Data

// ===========================================================================
// Business Tier - Responsible for business logic and coordinate conversion
// ===========================================================================
namespace Business {

    // Domain model representing a coordinate group within the business layer
    class CoordinateGroupModel {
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

        std::string getSourceType() const;
        void setSourceType(const std::string& sourceType);

    private:
        int id_;
        std::string timestamp_;
        std::string label_;
        double x_;
        double y_;
        double r_;
        double theta_;
        std::string sourceType_; // "Cartesian" or "Polar"
    };

    // Performs conversions between Cartesian and Polar coordinate formats
    class CoordinateConverter {
    public:
        // Converts Cartesian (x, y) to Polar (r, theta)
        static void cartesianToPolar(double x, double y, double& r, double& theta);

        // Converts Polar (r, theta) to Cartesian (x, y)
        static void polarToCartesian(double r, double theta, double& x, double& y);
    };

    // Service layer: orchestrates business logic, conversion, and data access
    class CoordinateGroupService {
    public:
        CoordinateGroupService(Data::CoordinateGroupRepository* repository);
        ~CoordinateGroupService();

        bool createCoordinateGroup(const std::string& label,
                                   const std::string& sourceType,
                                   double value1, double value2);

        bool modifyCoordinateGroup(int id,
                                   const std::string& newLabel,
                                   const std::string& sourceType,
                                   double value1, double value2);

        bool deleteCoordinateGroup(int id);

        std::vector<CoordinateGroupModel> getAllCoordinateGroups() const;

        std::vector<CoordinateGroupModel> getCoordinateGroupsByLabel(const std::string& label) const;

        CoordinateGroupModel getCoordinateGroupById(int id) const;

    private:
        Data::CoordinateGroupRepository* repository_; // association: Service uses Repository

        CoordinateGroupModel entityToModel(const Data::CoordinateGroupEntity& entity) const;
        Data::CoordinateGroupEntity modelToEntity(const CoordinateGroupModel& model) const;
    };

} // namespace Business

// ===========================================================================
// Presentation Tier - Responsible for the GUI and user interaction
// ===========================================================================
namespace Presentation {

    // Panel for inputting coordinate data (type selection, values, label)
    class CoordinateInputPanel {
    public:
        CoordinateInputPanel();
        ~CoordinateInputPanel();

        std::string getSelectedCoordinateType() const;
        void setSelectedCoordinateType(const std::string& type);

        double getValue1() const;
        void setValue1(double value);

        double getValue2() const;
        void setValue2(double value);

        std::string getLabel() const;
        void setLabel(const std::string& label);

        void clearFields();
        void displayError(const std::string& message);

    private:
        std::string selectedCoordinateType_; // "Cartesian" or "Polar"
        double value1_; // x or r
        double value2_; // y or theta
        std::string label_;
    };

    // Panel for displaying coordinate groups in a list/table
    class CoordinateListPanel {
    public:
        CoordinateListPanel();
        ~CoordinateListPanel();

        void displayCoordinateGroups(const std::vector<Business::CoordinateGroupModel>& groups);
        void clearList();
        int getSelectedGroupId() const;
        Business::CoordinateGroupModel getSelectedGroup() const;

    private:
        std::vector<Business::CoordinateGroupModel> displayedGroups_;
        int selectedIndex_;
    };

    // Main application window: composes input and list panels, handles user actions
    class MainWindow {
    public:
        MainWindow(Business::CoordinateGroupService* service);
        ~MainWindow();

        void initialize();
        void show();

    private:
        Business::CoordinateGroupService* service_; // association: Window uses Service

        CoordinateInputPanel* inputPanel_;   // composition: MainWindow owns InputPanel
        CoordinateListPanel* listPanel_;     // composition: MainWindow owns ListPanel

        // Event handlers for GUI buttons
        void onAddButtonClicked();
        void onUpdateButtonClicked();
        void onDeleteButtonClicked();
        void onViewAllButtonClicked();
        void onFindByLabelButtonClicked();
    };

} // namespace Presentation

#endif // DCC_APPLICATION_H