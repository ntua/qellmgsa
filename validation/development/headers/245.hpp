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
    class MainApplicationFrame;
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
        void populateFromGroup(const Model::CoordinateGroup& group);
    };

    class CoordinateDisplayPanel {
    private:
        Model::CoordinateGroup* displayedGroup;

    public:
        CoordinateDisplayPanel();

        void displayCoordinateGroup(const Model::CoordinateGroup& group);
        void clearDisplay();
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
        Model::CoordinateGroup* getSelectedGroup() const;
        void clearList();
        void refreshList(const std::vector<Model::CoordinateGroup>& groups);
    };

    class MainApplicationFrame {
    private:
        CoordinateInputPanel* inputPanel;
        CoordinateDisplayPanel* displayPanel;
        CoordinateGroupListView* listView;
        MessageDialogView* messageDialog;
        std::string searchField;

    public:
        MainApplicationFrame();

        void initialize();
        void show();
        void close();

        CoordinateInputPanel* getInputPanel() const;
        CoordinateDisplayPanel* getDisplayPanel() const;
        CoordinateGroupListView* getListView() const;
        MessageDialogView* getMessageDialog() const;

        std::string getSearchField() const;
        void setSearchField(const std::string& text);

        // Callback registration for controller binding
        void setOnCreateCallback(void* callback);
        void setOnUpdateCallback(void* callback);
        void setOnDeleteCallback(void* callback);
        void setOnSearchByLabelCallback(void* callback);
        void setOnViewAllCallback(void* callback);
        void setOnConvertCallback(void* callback);
    };

} // namespace View

// =============================================================================
// CONTROLLER NAMESPACE
// =============================================================================
namespace Controller {

    class ConversionController {
    private:
        Model::CoordinateConverter* converter;

    public:
        ConversionController(Model::CoordinateConverter* converter);

        Model::PolarCoordinate convertCartesianToPolar(const Model::CartesianCoordinate& cartesian) const;
        Model::CartesianCoordinate convertPolarToCartesian(const Model::PolarCoordinate& polar) const;
    };

    class CoordinateGroupController {
    private:
        Model::CoordinateGroupRepository* repository;
        ConversionController* conversionController;
        View::MainApplicationFrame* mainFrame;

    public:
        CoordinateGroupController(Model::CoordinateGroupRepository* repository,
                                  ConversionController* conversionController,
                                  View::MainApplicationFrame* mainFrame);

        void createCoordinateGroup();
        void updateCoordinateGroup();
        void deleteCoordinateGroup();
        void searchByLabel();
        void viewAllCoordinateGroups();
        void convertAndPopulate();

    private:
        Model::CoordinateGroup buildGroupFromInput() const;
        void displayGroupInView(const Model::CoordinateGroup& group) const;
        void displayGroupListInView(const std::vector<Model::CoordinateGroup>& groups) const;
        void showError(const std::string& message) const;
        void showSuccess(const std::string& message) const;
    };

    class NavigationController {
    private:
        View::MainApplicationFrame* mainFrame;
        CoordinateGroupController* groupController;
        ConversionController* conversionController;
        Model::DatabaseConnection* dbConnection;
        Model::CoordinateGroupRepository* repository;
        Model::CoordinateConverter* converter;

    public:
        NavigationController();

        void initializeApplication();
        void startApplication();
        void shutdownApplication();

    private:
        void setupDependencies();
        void bindCallbacks();
    };

} // namespace Controller

#endif // DCC_APPLICATION_H