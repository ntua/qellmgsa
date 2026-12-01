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
    class CartesianCoordinate;
    class PolarCoordinate;
    class CoordinateGroup;
    class CoordinateConverter;
    class CoordinateGroupService;
}

namespace Presentation {
    class MainFrame;
    class CoordinateInputPanel;
    class CoordinateGroupTablePanel;
    class ModifyCoordinateDialog;
}

// ===========================================================================
// Data Tier - Persistence and database access
// ===========================================================================
namespace Data {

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

        std::string getTimestamp() const;
        void setTimestamp(const std::string& timestamp);

    private:
        int id;
        std::string label;
        double x;
        double y;
        double r;
        double theta;
        std::string timestamp;
    };

    class DatabaseConnection {
    public:
        DatabaseConnection();
        ~DatabaseConnection();

        bool connect(const std::string& host, const std::string& database,
                     const std::string& user, const std::string& password);
        void disconnect();
        bool isConnected() const;

    private:
        std::string host;
        std::string database;
        std::string user;
        std::string password;
        bool connected;
        void* connectionHandle; // opaque handle to MySQL connection
    };

    class CoordinateGroupRepository {
    public:
        CoordinateGroupRepository(DatabaseConnection* dbConnection);
        ~CoordinateGroupRepository();

        int insert(const CoordinateGroupEntity& entity);
        bool update(const CoordinateGroupEntity& entity);
        bool deleteById(int id);
        CoordinateGroupEntity* findById(int id);
        std::vector<CoordinateGroupEntity> findByLabel(const std::string& label);
        std::vector<CoordinateGroupEntity> findAll();

    private:
        DatabaseConnection* dbConnection; // association: repository uses connection
    };

} // namespace Data

// ===========================================================================
// Business Tier - Business logic, conversion, and service layer
// ===========================================================================
namespace Business {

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

    class CoordinateGroup {
    public:
        CoordinateGroup();
        ~CoordinateGroup();

        int getId() const;
        void setId(int id);

        std::string getLabel() const;
        void setLabel(const std::string& label);

        std::string getTimestamp() const;
        void setTimestamp(const std::string& timestamp);

        CartesianCoordinate getCartesian() const;
        void setCartesian(const CartesianCoordinate& cartesian);

        PolarCoordinate getPolar() const;
        void setPolar(const PolarCoordinate& polar);

    private:
        int id;
        std::string label;
        std::string timestamp;
        CartesianCoordinate cartesian; // composition: group contains cartesian
        PolarCoordinate polar;         // composition: group contains polar
    };

    class CoordinateConverter {
    public:
        static PolarCoordinate cartesianToPolar(const CartesianCoordinate& cartesian);
        static CartesianCoordinate polarToCartesian(const PolarCoordinate& polar);
    };

    class CoordinateGroupService {
    public:
        CoordinateGroupService(Data::CoordinateGroupRepository* repository);
        ~CoordinateGroupService();

        CoordinateGroup createFromCartesian(double x, double y, const std::string& label);
        CoordinateGroup createFromPolar(double r, double theta, const std::string& label);

        int saveCoordinateGroup(const CoordinateGroup& group);
        bool updateCoordinateGroup(const CoordinateGroup& group);
        bool deleteCoordinateGroup(int id);

        CoordinateGroup* getCoordinateGroupById(int id);
        std::vector<CoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
        std::vector<CoordinateGroup> getAllCoordinateGroups();

    private:
        Data::CoordinateGroupRepository* repository; // association: service uses repository

        CoordinateGroup mapEntityToGroup(const Data::CoordinateGroupEntity& entity);
        Data::CoordinateGroupEntity mapGroupToEntity(const CoordinateGroup& group);
    };

} // namespace Business

// ===========================================================================
// Presentation Tier - UI components (Swing-inspired, represented as classes)
// ===========================================================================
namespace Presentation {

    class CoordinateInputPanel {
    public:
        CoordinateInputPanel();
        ~CoordinateInputPanel();

        void initialize();

        double getXValue() const;
        double getYValue() const;
        double getRValue() const;
        double getThetaValue() const;
        std::string getLabelValue() const;

        void setXValue(double x);
        void setYValue(double y);
        void setRValue(double r);
        void setThetaValue(double theta);
        void setLabelValue(const std::string& label);

        bool isCartesianInputSelected() const;
        void clearFields();

    private:
        double xField;
        double yField;
        double rField;
        double thetaField;
        std::string labelField;
        bool cartesianInputSelected;
    };

    class CoordinateGroupTablePanel {
    public:
        CoordinateGroupTablePanel();
        ~CoordinateGroupTablePanel();

        void initialize();
        void displayCoordinateGroups(const std::vector<Business::CoordinateGroup>& groups);
        int getSelectedGroupId() const;
        Business::CoordinateGroup getSelectedGroup() const;
        void clearTable();
        void refreshTable();

    private:
        std::vector<Business::CoordinateGroup> displayedGroups;
        int selectedRowIndex;
    };

    class ModifyCoordinateDialog {
    public:
        ModifyCoordinateDialog();
        ~ModifyCoordinateDialog();

        void initialize(const Business::CoordinateGroup& group);
        void show();
        void hide();

        bool isConfirmed() const;
        Business::CoordinateGroup getModifiedGroup() const;

    private:
        Business::CoordinateGroup originalGroup;
        Business::CoordinateGroup modifiedGroup;
        bool confirmed;

        double xField;
        double yField;
        double rField;
        double thetaField;
        std::string labelField;
    };

    class MainFrame {
    public:
        MainFrame(Business::CoordinateGroupService* service);
        ~MainFrame();

        void initialize();
        void show();
        void hide();

    private:
        Business::CoordinateGroupService* coordinateGroupService; // association: UI uses service

        CoordinateInputPanel* inputPanel;       // composition: main frame owns input panel
        CoordinateGroupTablePanel* tablePanel;  // composition: main frame owns table panel
        ModifyCoordinateDialog* modifyDialog;   // composition: main frame owns modify dialog

        // Event handler methods
        void onCreateCoordinateGroup();
        void onRetrieveByLabel();
        void onRetrieveAll();
        void onModifyCoordinateGroup();
        void onDeleteCoordinateGroup();
        void onConvertCoordinates();

        void showErrorMessage(const std::string& message);
        void showSuccessMessage(const std::string& message);
    };

} // namespace Presentation

#endif // DCC_APPLICATION_H