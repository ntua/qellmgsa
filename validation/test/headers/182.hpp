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
    class CoordinateGroupService;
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
        int port;
        std::string databaseName;
        std::string username;
        std::string password;
        bool connected;

    public:
        DatabaseConnection(const std::string& host, int port,
                           const std::string& databaseName,
                           const std::string& username,
                           const std::string& password);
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

    class CoordinateGroupService {
    private:
        Data::CoordinateGroupRepository* repository;
        CoordinateConversionService* conversionService;

    public:
        CoordinateGroupService(Data::CoordinateGroupRepository* repository,
                               CoordinateConversionService* conversionService);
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
        CoordinateGroupModel* entityToModel(const Data::CoordinateGroupEntity* entity);
        Data::CoordinateGroupEntity* modelToEntity(const CoordinateGroupModel& model);
    };

} // namespace Business

// =============================================================================
// Presentation Tier - User interface (Swing-style panels and frames)
// =============================================================================
namespace Presentation {

    class CoordinateInputPanel {
    private:
        double cartesianXInput;
        double cartesianYInput;
        double polarRInput;
        double polarThetaInput;
        std::string labelInput;
        bool inputModeCartesian;

    public:
        CoordinateInputPanel();
        ~CoordinateInputPanel();

        void initialize();
        void setInputModeCartesian(bool cartesian);
        bool isInputModeCartesian() const;

        double getCartesianXInput() const;
        double getCartesianYInput() const;
        double getPolarRInput() const;
        double getPolarThetaInput() const;
        std::string getLabelInput() const;

        void clearInputs();
        bool validateInputs() const;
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
        void setSelectedRow(int index);
    };

    class CoordinateModificationDialog {
    private:
        Business::CoordinateGroupModel* currentModel;
        double modifiedCartesianX;
        double modifiedCartesianY;
        double modifiedPolarR;
        double modifiedPolarTheta;
        std::string modifiedLabel;
        bool confirmed;

    public:
        CoordinateModificationDialog();
        ~CoordinateModificationDialog();

        void initialize(Business::CoordinateGroupModel* model);
        void show();
        void hide();

        bool isConfirmed() const;
        double getModifiedCartesianX() const;
        double getModifiedCartesianY() const;
        double getModifiedPolarR() const;
        double getModifiedPolarTheta() const;
        std::string getModifiedLabel() const;
        bool validateModifiedInputs() const;
    };

    class MainApplicationFrame {
    private:
        Business::CoordinateGroupService* coordinateGroupService;
        CoordinateInputPanel* inputPanel;
        CoordinateGroupTablePanel* tablePanel;
        CoordinateModificationDialog* modificationDialog;

    public:
        MainApplicationFrame(Business::CoordinateGroupService* service);
        ~MainApplicationFrame();

        void initialize();
        void show();
        void dispose();

        void onCreateCoordinateGroup();
        void onSearchByLabel();
        void onViewAllCoordinateGroups();
        void onModifyCoordinateGroup();
        void onDeleteCoordinateGroup();

    private:
        void displayMessage(const std::string& message);
        void displayError(const std::string& errorMessage);
        void refreshDisplay();
    };

} // namespace Presentation

#endif // DCC_APPLICATION_H