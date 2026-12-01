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
    class CoordinateGroupListPanel;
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

    enum class CoordinateType {
        CARTESIAN,
        POLAR
    };

    class CartesianCoordinate {
    public:
        CartesianCoordinate();
        CartesianCoordinate(double x, double y);
        ~CartesianCoordinate();

        double getX() const;
        void setX(double x);
        double getY() const;
        void setY(double y);

    private:
        double x_;
        double y_;
    };

    class PolarCoordinate {
    public:
        PolarCoordinate();
        PolarCoordinate(double r, double theta);
        ~PolarCoordinate();

        double getR() const;
        void setR(double r);
        double getTheta() const;
        void setTheta(double theta);

    private:
        double r_;
        double theta_;
    };

    class CoordinateGroup {
    public:
        CoordinateGroup();
        CoordinateGroup(int id, const std::string& label,
                        const CartesianCoordinate& cartesian,
                        const PolarCoordinate& polar,
                        std::time_t timestamp);
        ~CoordinateGroup();

        int getId() const;
        void setId(int id);

        std::string getLabel() const;
        void setLabel(const std::string& label);

        std::time_t getTimestamp() const;
        void setTimestamp(std::time_t timestamp);

        CartesianCoordinate getCartesianCoordinate() const;
        void setCartesianCoordinate(const CartesianCoordinate& cartesian);

        PolarCoordinate getPolarCoordinate() const;
        void setPolarCoordinate(const PolarCoordinate& polar);

        CoordinateType getSourceType() const;
        void setSourceType(CoordinateType type);

    private:
        int id_;
        std::string label_;
        std::time_t timestamp_;
        CartesianCoordinate cartesian_;
        PolarCoordinate polar_;
        CoordinateType sourceType_;
    };

    class CoordinateConverter {
    public:
        CoordinateConverter();
        ~CoordinateConverter();

        PolarCoordinate cartesianToPolar(const CartesianCoordinate& cartesian) const;
        CartesianCoordinate polarToCartesian(const PolarCoordinate& polar) const;

    private:
        // No state needed
    };

    class DatabaseConnection {
    public:
        DatabaseConnection();
        DatabaseConnection(const std::string& host, int port,
                           const std::string& database,
                           const std::string& username,
                           const std::string& password);
        ~DatabaseConnection();

        bool connect();
        bool disconnect();
        bool isConnected() const;

        std::string getHost() const;
        void setHost(const std::string& host);
        int getPort() const;
        void setPort(int port);
        std::string getDatabase() const;
        void setDatabase(const std::string& database);
        std::string getUsername() const;
        void setUsername(const std::string& username);
        std::string getPassword() const;
        void setPassword(const std::string& password);

    private:
        std::string host_;
        int port_;
        std::string database_;
        std::string username_;
        std::string password_;
        bool connected_;
    };

    class CoordinateGroupRepository {
    public:
        CoordinateGroupRepository();
        CoordinateGroupRepository(DatabaseConnection* dbConnection);
        ~CoordinateGroupRepository();

        bool insert(const CoordinateGroup& group);
        bool update(const CoordinateGroup& group);
        bool deleteById(int id);
        CoordinateGroup findById(int id) const;
        std::vector<CoordinateGroup> findByLabel(const std::string& label) const;
        std::vector<CoordinateGroup> findAll() const;

    private:
        DatabaseConnection* dbConnection_;
    };

} // namespace Model

// ============================================================================
// View Namespace
// ============================================================================

namespace View {

    class ErrorDisplayDialog {
    public:
        ErrorDisplayDialog();
        ~ErrorDisplayDialog();

        void showError(const std::string& message);
        void showWarning(const std::string& message);
        void showInfo(const std::string& message);

    private:
        std::string currentMessage_;
    };

    class CoordinateInputPanel {
    public:
        CoordinateInputPanel();
        ~CoordinateInputPanel();

        Model::CoordinateType getSelectedCoordinateType() const;
        void setSelectedCoordinateType(Model::CoordinateType type);

        double getXValue() const;
        void setXValue(double x);
        double getYValue() const;
        void setYValue(double y);

        double getRValue() const;
        void setRValue(double r);
        double getThetaValue() const;
        void setThetaValue(double theta);

        std::string getLabelValue() const;
        void setLabelValue(const std::string& label);

        void clearFields();
        void enableFields(bool enable);
        void toggleFieldsByType(Model::CoordinateType type);

    private:
        Model::CoordinateType selectedType_;
        double xValue_;
        double yValue_;
        double rValue_;
        double thetaValue_;
        std::string labelValue_;
    };

    class CoordinateGroupListPanel {
    public:
        CoordinateGroupListPanel();
        ~CoordinateGroupListPanel();

        void displayGroups(const std::vector<Model::CoordinateGroup>& groups);
        void clearList();
        int getSelectedGroupId() const;
        Model::CoordinateGroup getSelectedGroup() const;
        bool hasSelection() const;
        void setGroups(const std::vector<Model::CoordinateGroup>& groups);

    private:
        std::vector<Model::CoordinateGroup> displayedGroups_;
        int selectedIndex_;
    };

    class MainWindow {
    public:
        MainWindow();
        ~MainWindow();

        void initialize();
        void show();
        void close();

        CoordinateInputPanel* getInputPanel() const;
        CoordinateGroupListPanel* getListPanel() const;
        ErrorDisplayDialog* getErrorDialog() const;

        void setController(Controller::CoordinateGroupController* controller);

        void onAddButtonClicked();
        void onUpdateButtonClicked();
        void onDeleteButtonClicked();
        void onViewAllButtonClicked();
        void onFindByLabelButtonClicked();

    private:
        CoordinateInputPanel* inputPanel_;
        CoordinateGroupListPanel* listPanel_;
        ErrorDisplayDialog* errorDialog_;
        Controller::CoordinateGroupController* controller_;
    };

} // namespace View

// ============================================================================
// Controller Namespace
// ============================================================================

namespace Controller {

    class CoordinateGroupController {
    public:
        CoordinateGroupController();
        CoordinateGroupController(Model::CoordinateGroupRepository* repository,
                                  Model::CoordinateConverter* converter,
                                  View::MainWindow* mainWindow);
        ~CoordinateGroupController();

        void createCoordinateGroup(const std::string& label,
                                   Model::CoordinateType sourceType,
                                   double value1, double value2);

        void modifyCoordinateGroup(int id,
                                   const std::string& newLabel,
                                   Model::CoordinateType sourceType,
                                   double value1, double value2);

        void deleteCoordinateGroup(int id);

        void viewAllCoordinateGroups();

        void viewCoordinateGroupsByLabel(const std::string& label);

        void onAddRequested();
        void onUpdateRequested();
        void onDeleteRequested();
        void onViewAllRequested();
        void onFindByLabelRequested();

    private:
        bool validateInput(const std::string& label, double value1, double value2) const;
        Model::CoordinateGroup buildCoordinateGroup(const std::string& label,
                                                     Model::CoordinateType sourceType,
                                                     double value1, double value2) const;

        Model::CoordinateGroupRepository* repository_;
        Model::CoordinateConverter* converter_;
        View::MainWindow* mainWindow_;
    };

    class ApplicationController {
    public:
        ApplicationController();
        ~ApplicationController();

        void initialize();
        void run();
        void shutdown();

    private:
        Model::DatabaseConnection* dbConnection_;
        Model::CoordinateGroupRepository* repository_;
        Model::CoordinateConverter* converter_;
        View::MainWindow* mainWindow_;
        CoordinateGroupController* coordinateGroupController_;
    };

} // namespace Controller

#endif // DCC_APPLICATION_H