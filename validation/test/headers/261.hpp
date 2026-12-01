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
    class CoordinateRepository;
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

    class CoordinateRepository {
    private:
        DatabaseConnection* dbConnection;

    public:
        CoordinateRepository(DatabaseConnection* dbConnection);

        bool insertCoordinateGroup(const CoordinateGroup& group);
        bool updateCoordinateGroup(const CoordinateGroup& group);
        bool deleteCoordinateGroup(int id);
        CoordinateGroup findCoordinateGroupById(int id) const;
        std::vector<CoordinateGroup> findCoordinateGroupsByLabel(const std::string& label) const;
        std::vector<CoordinateGroup> findAllCoordinateGroups() const;
        bool coordinateGroupExists(int id) const;
    };

} // namespace Model

// ============================================================================
// View Namespace
// ============================================================================
namespace View {

    class ErrorDisplayDialog {
    public:
        ErrorDisplayDialog();

        void showErrorMessage(const std::string& title, const std::string& message);
        void showInfoMessage(const std::string& title, const std::string& message);
    };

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
        bool validateInput() const;
        void updateFieldLabels(const std::string& coordinateType);
    };

    class CoordinateListPanel {
    private:
        std::vector<Model::CoordinateGroup> displayedGroups;
        int selectedIndex;

    public:
        CoordinateListPanel();

        void displayCoordinateGroups(const std::vector<Model::CoordinateGroup>& groups);
        void clearList();
        int getSelectedIndex() const;
        void setSelectedIndex(int index);
        Model::CoordinateGroup getSelectedCoordinateGroup() const;
        bool hasSelection() const;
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
        void show();
        void close();

        void setController(Controller::CoordinateGroupController* controller);

        CoordinateInputPanel* getInputPanel() const;
        CoordinateListPanel* getListPanel() const;
        ErrorDisplayDialog* getErrorDialog() const;

        void onAddButtonClicked();
        void onUpdateButtonClicked();
        void onDeleteButtonClicked();
        void onViewAllButtonClicked();
        void onFindByLabelButtonClicked();
        void onCoordinateTypeChanged();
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
        Model::CoordinateRepository* repository;
        Model::CoordinateConverter* converter;
        View::MainWindow* mainWindow;

    public:
        CoordinateGroupController(Model::CoordinateRepository* repository,
                                  Model::CoordinateConverter* converter,
                                  View::MainWindow* mainWindow);

        void createCoordinateGroup(const std::string& sourceType,
                                   double value1, double value2,
                                   const std::string& label);

        void modifyCoordinateGroup(int id,
                                   const std::string& sourceType,
                                   double value1, double value2,
                                   const std::string& newLabel);

        void deleteCoordinateGroup(int id);

        void viewAllCoordinateGroups();

        void viewCoordinateGroupsByLabel(const std::string& label);

        void handleAddRequest();
        void handleUpdateRequest();
        void handleDeleteRequest();
        void handleViewAllRequest();
        void handleFindByLabelRequest();

    private:
        Model::CoordinateGroup buildCoordinateGroup(const std::string& sourceType,
                                                     double value1, double value2,
                                                     const std::string& label);
        bool validateInput(const std::string& sourceType,
                           double value1, double value2,
                           const std::string& label) const;
    };

    class ApplicationController {
    private:
        Model::DatabaseConnection* dbConnection;
        Model::CoordinateRepository* repository;
        Model::CoordinateConverter* converter;
        View::MainWindow* mainWindow;
        CoordinateGroupController* groupController;

    public:
        ApplicationController();
        ~ApplicationController();

        void initialize();
        void run();
        void shutdown();

    private:
        void initializeDatabase();
        void initializeModel();
        void initializeView();
        void initializeController();
    };

} // namespace Controller

#endif // DCC_APPLICATION_H