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
    class CartesianCoordinate;
    class PolarCoordinate;
    class CoordinateGroupModel;
    class CoordinateConverter;
    class CoordinateGroupService;
}

namespace Presentation {
    class CartesianInputPanel;
    class PolarInputPanel;
    class CoordinateGroupTableView;
    class MainApplicationFrame;
    class CoordinateGroupFormController;
}

// ============================================================================
// Data Tier - Persistence and database access
// ============================================================================

namespace Data {

    // Represents a coordinate group row stored in the MySQL database
    class CoordinateGroupEntity {
    public:
        int getId() const;
        void setId(int id);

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

        std::time_t getTimestamp() const;
        void setTimestamp(std::time_t timestamp);

    private:
        int id;
        std::string label;
        double x;
        double y;
        double r;
        double theta;
        std::time_t timestamp;
    };

    // Manages the MySQL database connection lifecycle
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
        void* getRawConnection() const; // Returns underlying MySQL connection handle

    private:
        std::string host;
        int port;
        std::string database;
        std::string username;
        std::string password;
        void* connection; // Opaque pointer to MySQL connection
        bool connected;
    };

    // Data access object for CRUD operations on coordinate groups in MySQL
    class CoordinateGroupRepository {
    public:
        CoordinateGroupRepository(DatabaseConnection* dbConnection);
        ~CoordinateGroupRepository();

        int insert(const CoordinateGroupEntity& entity);
        bool update(const CoordinateGroupEntity& entity);
        bool deleteById(int id);
        CoordinateGroupEntity* findById(int id);
        std::vector<CoordinateGroupEntity*> findByLabel(const std::string& label);
        std::vector<CoordinateGroupEntity*> findAll();

    private:
        DatabaseConnection* dbConnection; // association: uses DatabaseConnection
    };

} // namespace Data

// ============================================================================
// Business Tier - Business logic, conversion, and service layer
// ============================================================================

namespace Business {

    // Represents a Cartesian coordinate pair (x, y)
    class CartesianCoordinate {
    public:
        CartesianCoordinate();
        CartesianCoordinate(double x, double y);

        double getX() const;
        void setX(double x);

        double getY() const;
        void setY(double y);

    private:
        double x;
        double y;
    };

    // Represents a Polar coordinate pair (r, theta)
    class PolarCoordinate {
    public:
        PolarCoordinate();
        PolarCoordinate(double r, double theta);

        double getR() const;
        void setR(double r);

        double getTheta() const;
        void setTheta(double theta);

    private:
        double r;
        double theta;
    };

    // Represents a coordinate group in the business domain
    class CoordinateGroupModel {
    public:
        CoordinateGroupModel();
        ~CoordinateGroupModel();

        int getId() const;
        void setId(int id);

        std::string getLabel() const;
        void setLabel(const std::string& label);

        CartesianCoordinate getCartesian() const;
        void setCartesian(const CartesianCoordinate& cartesian);

        PolarCoordinate getPolar() const;
        void setPolar(const PolarCoordinate& polar);

        std::time_t getTimestamp() const;
        void setTimestamp(std::time_t timestamp);

    private:
        int id;
        std::string label;
        CartesianCoordinate cartesian; // composition: contains CartesianCoordinate
        PolarCoordinate polar;         // composition: contains PolarCoordinate
        std::time_t timestamp;
    };

    // Handles conversion between Cartesian and Polar coordinates
    class CoordinateConverter {
    public:
        static PolarCoordinate cartesianToPolar(const CartesianCoordinate& cartesian);
        static CartesianCoordinate polarToCartesian(const PolarCoordinate& polar);
    };

    // Service layer orchestrating business operations and data access
    class CoordinateGroupService {
    public:
        CoordinateGroupService(Data::CoordinateGroupRepository* repository);
        ~CoordinateGroupService();

        CoordinateGroupModel* createFromCartesian(double x, double y, const std::string& label);
        CoordinateGroupModel* createFromPolar(double r, double theta, const std::string& label);
        bool saveCoordinateGroup(const CoordinateGroupModel& model);
        bool updateCoordinateGroup(const CoordinateGroupModel& model);
        bool deleteCoordinateGroup(int id);
        CoordinateGroupModel* getCoordinateGroupById(int id);
        std::vector<CoordinateGroupModel*> getCoordinateGroupsByLabel(const std::string& label);
        std::vector<CoordinateGroupModel*> getAllCoordinateGroups();

    private:
        Data::CoordinateGroupRepository* repository; // association: uses repository from Data tier
        CoordinateGroupModel* entityToModel(Data::CoordinateGroupEntity* entity);
        Data::CoordinateGroupEntity* modelToEntity(const CoordinateGroupModel& model);
    };

} // namespace Business

// ============================================================================
// Presentation Tier - UI components (Swing-inspired, modeled in C++)
// ============================================================================

namespace Presentation {

    // Panel for inputting Cartesian coordinates (x, y)
    class CartesianInputPanel {
    public:
        CartesianInputPanel();
        ~CartesianInputPanel();

        void setX(double x);
        double getX() const;

        void setY(double y);
        double getY() const;

        void clear();
        void setEditable(bool editable);

    private:
        double xValue;
        double yValue;
    };

    // Panel for inputting Polar coordinates (r, theta)
    class PolarInputPanel {
    public:
        PolarInputPanel();
        ~PolarInputPanel();

        void setR(double r);
        double getR() const;

        void setTheta(double theta);
        double getTheta() const;

        void clear();
        void setEditable(bool editable);

    private:
        double rValue;
        double thetaValue;
    };

    // Table view displaying all coordinate groups
    class CoordinateGroupTableView {
    public:
        CoordinateGroupTableView();
        ~CoordinateGroupTableView();

        void populateTable(const std::vector<Business::CoordinateGroupModel*>& groups);
        void clearTable();
        int getSelectedRowId() const;
        void refreshView();

    private:
        std::vector<Business::CoordinateGroupModel*> displayedGroups;
        int selectedRowIndex;
    };

    // Controller handling user interactions and coordinating with the business layer
    class CoordinateGroupFormController {
    public:
        CoordinateGroupFormController(Business::CoordinateGroupService* service);
        ~CoordinateGroupFormController();

        void onCreateFromCartesian(double x, double y, const std::string& label);
        void onCreateFromPolar(double r, double theta, const std::string& label);
        void onRetrieveByLabel(const std::string& label);
        void onRetrieveAll();
        void onModifyCoordinateGroup(int id, double x, double y,
                                     double r, double theta,
                                     const std::string& label);
        void onDeleteCoordinateGroup(int id);

    private:
        Business::CoordinateGroupService* service; // association: uses service from Business tier
    };

    // Main application window (JFrame equivalent)
    class MainApplicationFrame {
    public:
        MainApplicationFrame(CoordinateGroupFormController* controller);
        ~MainApplicationFrame();

        void initialize();
        void show();
        void close();
        void displayMessage(const std::string& message);
        void displayError(const std::string& error);

    private:
        CoordinateGroupFormController* controller;     // association: delegates to controller
        CartesianInputPanel* cartesianPanel;           // composition: owns CartesianInputPanel
        PolarInputPanel* polarPanel;                   // composition: owns PolarInputPanel
        CoordinateGroupTableView* tableView;           // composition: owns CoordinateGroupTableView
        std::string title;
    };

} // namespace Presentation

#endif // DCC_APPLICATION_H