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

// ===========================================================================
// DATA TIER - Handles persistence and database interactions
// ===========================================================================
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
                           const std::string& databaseName, const std::string& username,
                           const std::string& password);
        ~DatabaseConnection();

        bool connect();
        void disconnect();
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

// ===========================================================================
// BUSINESS TIER - Handles logic, conversions, and coordination
// ===========================================================================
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
        int saveCoordinateGroup(CoordinateGroupModel* group);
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

// ===========================================================================
// PRESENTATION TIER - Handles user interface (Swing-based, modeled here)
// ===========================================================================
namespace Presentation {

    class CoordinateInputPanel {
    private:
        double inputX;
        double inputY;
        double inputR;
        double inputTheta;
        std::string inputLabel;
        bool isCartesianMode;

    public:
        CoordinateInputPanel();
        ~CoordinateInputPanel();

        void initialize();
        void setCartesianMode(bool cartesianMode);
        bool getCartesianMode() const;

        double getInputX() const;
        double getInputY() const;
        double getInputR() const;
        double getInputTheta() const;
        std::string getInputLabel() const;

        void clearInputFields();
    };

    class CoordinateGroupTablePanel {
    private:
        std::vector<Business::CoordinateGroupModel*> displayedGroups;
        int selectedRowIndex;

    public:
        CoordinateGroupTablePanel();
        ~CoordinateGroupTablePanel();

        void initialize();
        void refreshTable(const std::vector<Business::CoordinateGroupModel*>& groups);
        void clearTable();
        int getSelectedGroupId() const;
        Business::CoordinateGroupModel* getSelectedGroup() const;
    };

    class CoordinateModificationDialog {
    private:
        Business::CoordinateGroupModel* currentGroup;
        double modifiedX;
        double modifiedY;
        double modifiedR;
        double modifiedTheta;
        std::string modifiedLabel;
        bool confirmed;

    public:
        CoordinateModificationDialog();
        ~CoordinateModificationDialog();

        void initialize(Business::CoordinateGroupModel* group);
        void show();
        bool isConfirmed() const;

        double getModifiedX() const;
        double getModifiedY() const;
        double getModifiedR() const;
        double getModifiedTheta() const;
        std::string getModifiedLabel() const;
    };

    class MainApplicationFrame {
    private:
        Business::CoordinateGroupManager* groupManager;
        CoordinateInputPanel* inputPanel;
        CoordinateGroupTablePanel* tablePanel;
        CoordinateModificationDialog* modificationDialog;
        std::string searchLabel;

    public:
        MainApplicationFrame(Business::CoordinateGroupManager* manager);
        ~MainApplicationFrame();

        void initialize();
        void show();

        void onCreateCoordinateGroup();
        void onViewAllCoordinateGroups();
        void onSearchByLabel();
        void onModifyCoordinateGroup();
        void onDeleteCoordinateGroup();

    private:
        void displayMessage(const std::string& message);
        void displayError(const std::string& errorMessage);
        void refreshDisplay();
    };

} // namespace Presentation

#endif // DCC_APPLICATION_H