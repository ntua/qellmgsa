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
    class CartesianCoordinate;
    class PolarCoordinate;
    class CoordinateConverter;
    class CoordinateGroupService;
}

namespace Presentation {
    class MainWindow;
    class CoordinateInputPanel;
    class CoordinateGroupListPanel;
    class GUIController;
}

// =============================================================================
// Data Tier - Responsible for database access and persistence
// =============================================================================
namespace Data {

    class CoordinateGroupEntity {
    public:
        int id;
        std::string timestamp;
        std::string label;
        double polarR;
        double polarTheta;
        double cartesianX;
        double cartesianY;

        CoordinateGroupEntity();
        ~CoordinateGroupEntity();

        int getId() const;
        void setId(int id);

        std::string getTimestamp() const;
        void setTimestamp(const std::string& timestamp);

        std::string getLabel() const;
        void setLabel(const std::string& label);

        double getPolarR() const;
        void setPolarR(double r);

        double getPolarTheta() const;
        void setPolarTheta(double theta);

        double getCartesianX() const;
        void setCartesianX(double x);

        double getCartesianY() const;
        void setCartesianY(double y);
    };

    class DatabaseConnection {
    private:
        std::string host;
        int port;
        std::string databaseName;
        std::string username;
        std::string password;
        bool connected;

    public:
        DatabaseConnection();
        ~DatabaseConnection();

        bool connect(const std::string& host, int port,
                     const std::string& dbName,
                     const std::string& user,
                     const std::string& pass);
        void disconnect();
        bool isConnected() const;

        std::string getHost() const;
        int getPort() const;
        std::string getDatabaseName() const;
    };

    class CoordinateGroupRepository {
    private:
        DatabaseConnection* dbConnection;

    public:
        CoordinateGroupRepository(DatabaseConnection* connection);
        ~CoordinateGroupRepository();

        bool insert(const CoordinateGroupEntity& entity);
        bool update(const CoordinateGroupEntity& entity);
        bool deleteById(int id);
        CoordinateGroupEntity findById(int id) const;
        std::vector<CoordinateGroupEntity> findAll() const;
        std::vector<CoordinateGroupEntity> findByLabel(const std::string& label) const;
        bool existsById(int id) const;
        bool existsByLabel(const std::string& label) const;
    };

} // namespace Data

// =============================================================================
// Business Tier - Responsible for business logic and coordinate conversion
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
        std::string timestamp;
        std::string label;
        PolarCoordinate polar;
        CartesianCoordinate cartesian;

    public:
        CoordinateGroupModel();
        ~CoordinateGroupModel();

        int getId() const;
        void setId(int id);

        std::string getTimestamp() const;
        void setTimestamp(const std::string& timestamp);

        std::string getLabel() const;
        void setLabel(const std::string& label);

        PolarCoordinate getPolar() const;
        void setPolar(const PolarCoordinate& polar);

        CartesianCoordinate getCartesian() const;
        void setCartesian(const CartesianCoordinate& cartesian);
    };

    class CoordinateConverter {
    public:
        CoordinateConverter();
        ~CoordinateConverter();

        static CartesianCoordinate polarToCartesian(const PolarCoordinate& polar);
        static PolarCoordinate cartesianToPolar(const CartesianCoordinate& cartesian);
    };

    class CoordinateGroupService {
    private:
        Data::CoordinateGroupRepository* repository;
        CoordinateConverter converter;

        Data::CoordinateGroupEntity modelToEntity(const CoordinateGroupModel& model) const;
        CoordinateGroupModel entityToModel(const Data::CoordinateGroupEntity& entity) const;

    public:
        CoordinateGroupService(Data::CoordinateGroupRepository* repository);
        ~CoordinateGroupService();

        bool createFromCartesian(const std::string& label, double x, double y);
        bool createFromPolar(const std::string& label, double r, double theta);

        bool modifyFromCartesian(int id, const std::string& newLabel, double x, double y);
        bool modifyFromPolar(int id, const std::string& newLabel, double r, double theta);

        bool deleteCoordinateGroup(int id);

        std::vector<CoordinateGroupModel> getAllCoordinateGroups() const;
        std::vector<CoordinateGroupModel> getCoordinateGroupsByLabel(const std::string& label) const;
        CoordinateGroupModel getCoordinateGroupById(int id) const;

        bool validateInput(const std::string& label, double value1, double value2) const;
    };

} // namespace Business

// =============================================================================
// Presentation Tier - Responsible for GUI and user interaction
// =============================================================================
namespace Presentation {

    class CoordinateInputPanel {
    private:
        std::string selectedCoordinateType;
        std::string labelField;
        double field1Value;
        double field2Value;

    public:
        CoordinateInputPanel();
        ~CoordinateInputPanel();

        void setCoordinateType(const std::string& type);
        std::string getCoordinateType() const;

        void setLabel(const std::string& label);
        std::string getLabel() const;

        void setField1(double value);
        double getField1() const;

        void setField2(double value);
        double getField2() const;

        void clearFields();
        void displayError(const std::string& message);
    };

    class CoordinateGroupListPanel {
    private:
        std::vector<Business::CoordinateGroupModel> displayedGroups;
        int selectedIndex;

    public:
        CoordinateGroupListPanel();
        ~CoordinateGroupListPanel();

        void setCoordinateGroups(const std::vector<Business::CoordinateGroupModel>& groups);
        std::vector<Business::CoordinateGroupModel> getDisplayedGroups() const;

        void setSelectedIndex(int index);
        int getSelectedIndex() const;

        Business::CoordinateGroupModel getSelectedGroup() const;
        bool hasSelection() const;

        void clearList();
        void refreshDisplay();
    };

    class GUIController {
    private:
        Business::CoordinateGroupService* service;
        CoordinateInputPanel* inputPanel;
        CoordinateGroupListPanel* listPanel;

    public:
        GUIController(Business::CoordinateGroupService* service,
                      CoordinateInputPanel* inputPanel,
                      CoordinateGroupListPanel* listPanel);
        ~GUIController();

        void onAddButtonClicked();
        void onUpdateButtonClicked();
        void onDeleteButtonClicked();
        void onViewAllButtonClicked();
        void onFindByLabelButtonClicked();
        void onCoordinateTypeChanged();
        void onListSelectionChanged();

        void displayErrorMessage(const std::string& message);
        void displaySuccessMessage(const std::string& message);
    };

    class MainWindow {
    private:
        GUIController* controller;
        CoordinateInputPanel* inputPanel;
        CoordinateGroupListPanel* listPanel;
        std::string windowTitle;
        int width;
        int height;

    public:
        MainWindow();
        ~MainWindow();

        void initialize(Business::CoordinateGroupService* service);
        void show();
        void close();

        GUIController* getController() const;
        CoordinateInputPanel* getInputPanel() const;
        CoordinateGroupListPanel* getListPanel() const;

        void setTitle(const std::string& title);
        std::string getTitle() const;

        void setSize(int width, int height);
    };

} // namespace Presentation

#endif // DCC_APPLICATION_H