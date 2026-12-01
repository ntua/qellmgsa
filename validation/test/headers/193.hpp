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
    class CoordinateGroupModel;
    class CoordinateConversionService;
    class CoordinateGroupManager;
}

namespace Presentation {
    class MainApplicationFrame;
    class CoordinateInputPanel;
    class CoordinateGroupTablePanel;
    class CoordinateModificationDialog;
}

// =============================================================================
// Data Tier - Persistence and database access
// =============================================================================
namespace Data {

    class DatabaseConnection {
    private:
        std::string host;
        std::string port;
        std::string databaseName;
        std::string username;
        std::string password;
        bool connected;

    public:
        DatabaseConnection(const std::string& host, const std::string& port,
                           const std::string& databaseName,
                           const std::string& username, const std::string& password);
        ~DatabaseConnection();

        bool open();
        bool close();
        bool isConnected() const;
    };

    class CoordinateGroupEntity {
    private:
        int id;
        std::string label;
        double cartesianX;
        double cartesianY;
        double polarR;
        double polarTheta;
        std::time_t timestamp;

    public:
        CoordinateGroupEntity();
        ~CoordinateGroupEntity();

        int getId() const;
        void setId(int id);

        std::string getLabel() const;
        void setLabel(const std::string& label);

        double getCartesianX() const;
        void setCartesianX(double x);

        double getCartesianY() const;
        void setCartesianY(double y);

        double getPolarR() const;
        void setPolarR(double r);

        double getPolarTheta() const;
        void setPolarTheta(double theta);

        std::time_t getTimestamp() const;
        void setTimestamp(std::time_t timestamp);
    };

    class CoordinateGroupRepository {
    private:
        DatabaseConnection* dbConnection;

    public:
        CoordinateGroupRepository(DatabaseConnection* connection);
        ~CoordinateGroupRepository();

        int insert(const CoordinateGroupEntity& entity);
        bool update(const CoordinateGroupEntity& entity);
        bool deleteById(int id);
        CoordinateGroupEntity* findById(int id);
        std::vector<CoordinateGroupEntity*> findByLabel(const std::string& label);
        std::vector<CoordinateGroupEntity*> findAll();
    };

} // namespace Data

// =============================================================================
// Business Tier - Business logic and coordinate conversion
// =============================================================================
namespace Business {

    class CartesianCoordinate {
    private:
        double x;
        double y;

    public:
        CartesianCoordinate();
        CartesianCoordinate(double x, double y);
        ~CartesianCoordinate();

        double getX() const;
        void setX(double x);

        double getY() const;
        void setY(double y);
    };

    class PolarCoordinate {
    private:
        double r;
        double theta;

    public:
        PolarCoordinate();
        PolarCoordinate(double r, double theta);
        ~PolarCoordinate();

        double getR() const;
        void setR(double r);

        double getTheta() const;
        void setTheta(double theta);
    };

    class CoordinateGroupModel {
    private:
        int id;
        std::string label;
        CartesianCoordinate cartesian;
        PolarCoordinate polar;
        std::time_t timestamp;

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
    };

    class CoordinateConversionService {
    public:
        CoordinateConversionService();
        ~CoordinateConversionService();

        PolarCoordinate cartesianToPolar(const CartesianCoordinate& cartesian);
        CartesianCoordinate polarToCartesian(const PolarCoordinate& polar);
    };

    class CoordinateGroupManager {
    private:
        Data::CoordinateGroupRepository* repository;
        CoordinateConversionService* conversionService;

    public:
        CoordinateGroupManager(Data::CoordinateGroupRepository* repository,
                               CoordinateConversionService* conversionService);
        ~CoordinateGroupManager();

        CoordinateGroupModel* createFromCartesian(double x, double y, const std::string& label);
        CoordinateGroupModel* createFromPolar(double r, double theta, const std::string& label);
        bool saveCoordinateGroup(CoordinateGroupModel* group);
        bool updateCoordinateGroup(CoordinateGroupModel* group);
        bool deleteCoordinateGroup(int id);
        CoordinateGroupModel* getCoordinateGroupById(int id);
        std::vector<CoordinateGroupModel*> getCoordinateGroupsByLabel(const std::string& label);
        std::vector<CoordinateGroupModel*> getAllCoordinateGroups();

    private:
        CoordinateGroupModel* entityToModel(Data::CoordinateGroupEntity* entity);
        Data::CoordinateGroupEntity* modelToEntity(CoordinateGroupModel* model);
    };

} // namespace Business

// =============================================================================
// Presentation Tier - User interface (Swing-based frontend described in C++ structure)
// =============================================================================
namespace Presentation {

    class CoordinateInputPanel {
    private:
        double cartesianXField;
        double cartesianYField;
        double polarRField;
        double polarThetaField;
        std::string labelField;
        bool inputModeCartesian;

    public:
        CoordinateInputPanel();
        ~CoordinateInputPanel();

        void setInputModeCartesian(bool cartesianMode);
        bool isInputModeCartesian() const;

        double getCartesianX() const;
        double getCartesianY() const;
        double getPolarR() const;
        double getPolarTheta() const;
        std::string getLabel() const;

        void setCartesianX(double x);
        void setCartesianY(double y);
        void setPolarR(double r);
        void setPolarTheta(double theta);
        void setLabel(const std::string& label);

        void clearFields();
    };

    class CoordinateGroupTablePanel {
    private:
        std::vector<Business::CoordinateGroupModel*> displayedGroups;

    public:
        CoordinateGroupTablePanel();
        ~CoordinateGroupTablePanel();

        void populateTable(const std::vector<Business::CoordinateGroupModel*>& groups);
        void clearTable();
        int getSelectedGroupId() const;
        Business::CoordinateGroupModel* getSelectedGroup() const;
    };

    class CoordinateModificationDialog {
    private:
        CoordinateInputPanel* inputPanel;
        Business::CoordinateGroupModel* currentGroup;

    public:
        CoordinateModificationDialog(Business::CoordinateGroupModel* group);
        ~CoordinateModificationDialog();

        void display();
        bool isConfirmed() const;
        double getModifiedCartesianX() const;
        double getModifiedCartesianY() const;
        double getModifiedPolarR() const;
        double getModifiedPolarTheta() const;
        std::string getModifiedLabel() const;
    };

    class MainApplicationFrame {
    private:
        Business::CoordinateGroupManager* groupManager;
        CoordinateInputPanel* inputPanel;
        CoordinateGroupTablePanel* tablePanel;

    public:
        MainApplicationFrame(Business::CoordinateGroupManager* manager);
        ~MainApplicationFrame();

        void initialize();
        void display();

        void onCreateCoordinateGroup();
        void onRetrieveByLabel();
        void onRetrieveAll();
        void onModifyCoordinateGroup();
        void onDeleteCoordinateGroup();

    private:
        void refreshTable();
        void showErrorMessage(const std::string& message);
        void showSuccessMessage(const std::string& message);
    };

} // namespace Presentation

#endif // DCC_APPLICATION_H