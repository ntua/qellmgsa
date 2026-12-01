#ifndef DCC_APPLICATION_H
#define DCC_APPLICATION_H

#include <string>
#include <vector>
#include <ctime>

// Forward declarations for cross-namespace dependencies
namespace Model {
    class CartesianCoordinate;
    class PolarCoordinate;
    class CoordinateGroup;
    class CoordinateConverter;
    class DatabaseConnection;
    class CoordinateGroupRepository;
}

namespace View {
    class MainApplicationView;
    class CoordinateInputPanel;
    class CoordinateDisplayPanel;
    class CoordinateGroupListView;
    class MessageDialogView;
}

namespace Controller {
    class CoordinateGroupController;
    class ConversionController;
    class NavigationController;
}

// =============================================================================
// MODEL NAMESPACE
// =============================================================================
namespace Model {

    class CartesianCoordinate {
    private:
        double x;
        double y;

    public:
        CartesianCoordinate();
        CartesianCoordinate(double x, double y);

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

        double getR() const;
        void setR(double r);
        double getTheta() const;
        void setTheta(double theta);
    };

    class CoordinateGroup {
    private:
        int id;
        std::string label;
        std::time_t timestamp;
        CartesianCoordinate cartesian;
        PolarCoordinate polar;

    public:
        CoordinateGroup();
        CoordinateGroup(const std::string& label,
                        const CartesianCoordinate& cartesian,
                        const PolarCoordinate& polar);

        int getId() const;
        void setId(int id);
        std::string getLabel() const;
        void setLabel(const std::string& label);
        std::time_t getTimestamp() const;
        void setTimestamp(std::time_t timestamp);
        CartesianCoordinate getCartesian() const;
        void setCartesian(const CartesianCoordinate& cartesian);
        PolarCoordinate getPolar() const;
        void setPolar(const PolarCoordinate& polar);
    };

    class CoordinateConverter {
    public:
        CoordinateConverter();

        PolarCoordinate cartesianToPolar(const CartesianCoordinate& cartesian) const;
        CartesianCoordinate polarToCartesian(const PolarCoordinate& polar) const;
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
        DatabaseConnection(const std::string& host, int port,
                           const std::string& databaseName,
                           const std::string& username,
                           const std::string& password);

        bool connect();
        bool disconnect();
        bool isConnected() const;
    };

    class CoordinateGroupRepository {
    private:
        DatabaseConnection* dbConnection;

    public:
        CoordinateGroupRepository(DatabaseConnection* dbConnection);

        bool save(const CoordinateGroup& group);
        bool update(const CoordinateGroup& group);
        bool deleteById(int id);
        CoordinateGroup* findById(int id) const;
        std::vector<CoordinateGroup> findByLabel(const std::string& label) const;
        std::vector<CoordinateGroup> findAll() const;
    };

} // namespace Model

// =============================================================================
// VIEW NAMESPACE
// =============================================================================
namespace View {

    class MessageDialogView {
    public:
        MessageDialogView();

        void showInfoMessage(const std::string& title, const std::string& message);
        void showErrorMessage(const std::string& title, const std::string& message);
        bool showConfirmDialog(const std::string& title, const std::string& message);
    };

    class CoordinateInputPanel {
    private:
        double cartesianXField;
        double cartesianYField;
        double polarRField;
        double polarThetaField;
        std::string labelField;
        bool cartesianInputMode;

    public:
        CoordinateInputPanel();

        double getCartesianX() const;
        void setCartesianX(double x);
        double getCartesianY() const;
        void setCartesianY(double y);
        double getPolarR() const;
        void setPolarR(double r);
        double getPolarTheta() const;
        void setPolarTheta(double theta);
        std::string getLabel() const;
        void setLabel(const std::string& label);
        bool isCartesianInputMode() const;
        void setCartesianInputMode(bool mode);
        void clearFields();
        void populateFields(const Model::CoordinateGroup& group);
    };

    class CoordinateDisplayPanel {
    private:
        Model::CoordinateGroup* displayedGroup;

    public:
        CoordinateDisplayPanel();

        void displayCoordinateGroup(const Model::CoordinateGroup& group);
        void clear();
    };

    class CoordinateGroupListView {
    private:
        std::vector<Model::CoordinateGroup> groupList;
        int selectedIndex;

    public:
        CoordinateGroupListView();

        void setGroupList(const std::vector<Model::CoordinateGroup>& groups);
        std::vector<Model::CoordinateGroup> getGroupList() const;
        int getSelectedIndex() const;
        void setSelectedIndex(int index);
        Model::CoordinateGroup* getSelectedGroup();
        void refresh();
        void clear();
    };

    class MainApplicationView {
    private:
        CoordinateInputPanel* inputPanel;
        CoordinateDisplayPanel* displayPanel;
        CoordinateGroupListView* listView;
        MessageDialogView* messageDialog;
        std::string windowTitle;
        int windowWidth;
        int windowHeight;

    public:
        MainApplicationView();
        ~MainApplicationView();

        void initialize();
        void show();
        void close();

        CoordinateInputPanel* getInputPanel() const;
        CoordinateDisplayPanel* getDisplayPanel() const;
        CoordinateGroupListView* getListView() const;
        MessageDialogView* getMessageDialog() const;

        void setOnCreateListener(Controller::CoordinateGroupController* controller);
        void setOnRetrieveByLabelListener(Controller::CoordinateGroupController* controller);
        void setOnRetrieveAllListener(Controller::CoordinateGroupController* controller);
        void setOnModifyListener(Controller::CoordinateGroupController* controller);
        void setOnDeleteListener(Controller::CoordinateGroupController* controller);
        void setOnConvertListener(Controller::ConversionController* controller);
    };

} // namespace View

// =============================================================================
// CONTROLLER NAMESPACE
// =============================================================================
namespace Controller {

    class ConversionController {
    private:
        Model::CoordinateConverter* converter;
        View::MainApplicationView* view;

    public:
        ConversionController(Model::CoordinateConverter* converter,
                             View::MainApplicationView* view);

        void convertCartesianToPolar(double x, double y);
        void convertPolarToCartesian(double r, double theta);
        void handleConvertAction();
    };

    class CoordinateGroupController {
    private:
        Model::CoordinateGroupRepository* repository;
        Model::CoordinateConverter* converter;
        View::MainApplicationView* view;

    public:
        CoordinateGroupController(Model::CoordinateGroupRepository* repository,
                                  Model::CoordinateConverter* converter,
                                  View::MainApplicationView* view);

        void createCoordinateGroup();
        void retrieveByLabel(const std::string& label);
        void retrieveAll();
        void modifyCoordinateGroup(int id);
        void deleteCoordinateGroup(int id);

        void handleCreateAction();
        void handleRetrieveByLabelAction();
        void handleRetrieveAllAction();
        void handleModifyAction();
        void handleDeleteAction();
    };

    class NavigationController {
    private:
        View::MainApplicationView* view;
        CoordinateGroupController* groupController;
        ConversionController* conversionController;
        Model::DatabaseConnection* dbConnection;
        Model::CoordinateGroupRepository* repository;
        Model::CoordinateConverter* converter;

    public:
        NavigationController();
        ~NavigationController();

        void initializeApplication();
        void startApplication();
        void shutdownApplication();

        CoordinateGroupController* getGroupController() const;
        ConversionController* getConversionController() const;
        View::MainApplicationView* getView() const;
    };

} // namespace Controller

#endif // DCC_APPLICATION_H