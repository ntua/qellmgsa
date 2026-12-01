#ifndef DCC_APPLICATION_H
#define DCC_APPLICATION_H

#include <string>
#include <vector>
#include <ctime>

// ============================================================================
// Forward declarations for cross-namespace dependencies
// ============================================================================
namespace Model {
    class CartesianCoordinate;
    class PolarCoordinate;
    class CoordinateGroup;
    class CoordinateGroupRepository;
    class CoordinateConverter;
    class DatabaseConnection;
}

namespace View {
    class MainWindow;
    class CoordinateInputPanel;
    class CoordinateListPanel;
    class ErrorDisplayDialog;
}

namespace Controller {
    class CoordinateGroupController;
    class ApplicationController;
}

// ============================================================================
// Model Namespace
// ============================================================================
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
        std::string timestamp;
        std::string label;
        PolarCoordinate polarCoordinate;
        CartesianCoordinate cartesianCoordinate;
        std::string sourceType;

    public:
        CoordinateGroup();
        CoordinateGroup(int id, const std::string& timestamp, const std::string& label,
                        const PolarCoordinate& polar, const CartesianCoordinate& cartesian,
                        const std::string& sourceType);

        int getId() const;
        void setId(int id);
        std::string getTimestamp() const;
        void setTimestamp(const std::string& timestamp);
        std::string getLabel() const;
        void setLabel(const std::string& label);
        PolarCoordinate getPolarCoordinate() const;
        void setPolarCoordinate(const PolarCoordinate& polar);
        CartesianCoordinate getCartesianCoordinate() const;
        void setCartesianCoordinate(const CartesianCoordinate& cartesian);
        std::string getSourceType() const;
        void setSourceType(const std::string& sourceType);
    };

    class CoordinateConverter {
    public:
        CoordinateConverter();

        CartesianCoordinate polarToCartesian(const PolarCoordinate& polar) const;
        PolarCoordinate cartesianToPolar(const CartesianCoordinate& cartesian) const;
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

        std::string getHost() const;
        void setHost(const std::string& host);
        int getPort() const;
        void setPort(int port);
        std::string getDatabaseName() const;
        void setDatabaseName(const std::string& databaseName);
    };

    class CoordinateGroupRepository {
    private:
        DatabaseConnection* dbConnection;

    public:
        CoordinateGroupRepository(DatabaseConnection* dbConnection);

        bool insert(const CoordinateGroup& group);
        bool update(const CoordinateGroup& group);
        bool deleteById(int id);
        CoordinateGroup findById(int id) const;
        std::vector<CoordinateGroup> findAll() const;
        std::vector<CoordinateGroup> findByLabel(const std::string& label) const;
    };

} // namespace Model

// ============================================================================
// View Namespace
// ============================================================================
namespace View {

    class CoordinateInputPanel {
    private:
        std::string selectedCoordinateType;
        std::string labelField;
        double field1Value;
        double field2Value;

    public:
        CoordinateInputPanel();

        std::string getSelectedCoordinateType() const;
        void setSelectedCoordinateType(const std::string& type);
        std::string getLabelField() const;
        void setLabelField(const std::string& label);
        double getField1Value() const;
        void setField1Value(double value);
        double getField2Value() const;
        void setField2Value(double value);
        void clearFields();
        void populateFields(const std::string& type, const std::string& label,
                            double val1, double val2);
    };

    class CoordinateListPanel {
    private:
        std::vector<Model::CoordinateGroup> displayedGroups;
        int selectedIndex;

    public:
        CoordinateListPanel();

        void setCoordinateGroups(const std::vector<Model::CoordinateGroup>& groups);
        std::vector<Model::CoordinateGroup> getCoordinateGroups() const;
        int getSelectedIndex() const;
        void setSelectedIndex(int index);
        Model::CoordinateGroup getSelectedGroup() const;
        bool hasSelection() const;
        void clearList();
    };

    class ErrorDisplayDialog {
    public:
        ErrorDisplayDialog();

        void showError(const std::string& title, const std::string& message);
        void showInfo(const std::string& title, const std::string& message);
        bool showConfirmation(const std::string& title, const std::string& message);
    };

    class MainWindow {
    private:
        CoordinateInputPanel* inputPanel;
        CoordinateListPanel* listPanel;
        ErrorDisplayDialog* errorDialog;
        Controller::CoordinateGroupController* controller;

    public:
        MainWindow();
        ~MainWindow();

        void initialize();
        void display();
        void close();

        CoordinateInputPanel* getInputPanel() const;
        CoordinateListPanel* getListPanel() const;
        ErrorDisplayDialog* getErrorDialog() const;

        void setController(Controller::CoordinateGroupController* controller);

        void onAddButtonClicked();
        void onUpdateButtonClicked();
        void onDeleteButtonClicked();
        void onViewAllButtonClicked();
        void onFindByLabelButtonClicked();
        void onListSelectionChanged();

        void refreshCoordinateList(const std::vector<Model::CoordinateGroup>& groups);
        void displayError(const std::string& message);
        void displayInfo(const std::string& message);
    };

} // namespace View

// ============================================================================
// Controller Namespace
// ============================================================================
namespace Controller {

    class CoordinateGroupController {
    private:
        Model::CoordinateGroupRepository* repository;
        Model::CoordinateConverter* converter;
        View::MainWindow* mainWindow;

    public:
        CoordinateGroupController(Model::CoordinateGroupRepository* repository,
                                  Model::CoordinateConverter* converter,
                                  View::MainWindow* mainWindow);

        void createCoordinateGroup(const std::string& sourceType,
                                   double value1, double value2,
                                   const std::string& label);
        void modifyCoordinateGroup(int id, const std::string& sourceType,
                                   double value1, double value2,
                                   const std::string& newLabel);
        void deleteCoordinateGroup(int id);
        void viewAllCoordinateGroups();
        void viewCoordinateGroupsByLabel(const std::string& label);

    private:
        bool validateInput(const std::string& sourceType, double value1,
                           double value2, const std::string& label) const;
        Model::CoordinateGroup buildCoordinateGroup(const std::string& sourceType,
                                                     double value1, double value2,
                                                     const std::string& label) const;
        std::string generateTimestamp() const;
    };

    class ApplicationController {
    private:
        Model::DatabaseConnection* dbConnection;
        Model::CoordinateGroupRepository* repository;
        Model::CoordinateConverter* converter;
        View::MainWindow* mainWindow;
        CoordinateGroupController* coordinateGroupController;

    public:
        ApplicationController();
        ~ApplicationController();

        void initialize(const std::string& dbHost, int dbPort,
                        const std::string& dbName,
                        const std::string& dbUser,
                        const std::string& dbPassword);
        void start();
        void shutdown();
    };

} // namespace Controller

#endif // DCC_APPLICATION_H