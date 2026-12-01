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
    class DatabaseConnector;
    class CoordinateConverter;
}

namespace View {
    class MainFrame;
    class CoordinateInputPanel;
    class CoordinateDisplayPanel;
    class CoordinateListView;
}

namespace Controller {
    class ApplicationController;
    class CoordinateGroupController;
    class ConversionController;
}

// =============================================================================
// Model Namespace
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

    class DatabaseConnector {
    private:
        std::string host;
        std::string databaseName;
        std::string username;
        std::string password;
        int port;
        bool connected;

    public:
        DatabaseConnector();
        DatabaseConnector(const std::string& host,
                          const std::string& databaseName,
                          const std::string& username,
                          const std::string& password,
                          int port);

        bool connect();
        bool disconnect();
        bool isConnected() const;

        bool insertCoordinateGroup(const CoordinateGroup& group);
        bool updateCoordinateGroup(const CoordinateGroup& group);
        bool deleteCoordinateGroup(int id);
        CoordinateGroup findCoordinateGroupById(int id) const;
        std::vector<CoordinateGroup> findCoordinateGroupsByLabel(const std::string& label) const;
        std::vector<CoordinateGroup> findAllCoordinateGroups() const;
    };

} // namespace Model

// =============================================================================
// View Namespace
// =============================================================================
namespace View {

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
    };

    class CoordinateDisplayPanel {
    private:
        int displayedId;
        std::string displayedLabel;
        double displayedX;
        double displayedY;
        double displayedR;
        double displayedTheta;
        std::string displayedTimestamp;

    public:
        CoordinateDisplayPanel();

        void displayCoordinateGroup(const Model::CoordinateGroup& group);
        void clearDisplay();

        int getDisplayedId() const;
        std::string getDisplayedLabel() const;
    };

    class CoordinateListView {
    private:
        std::vector<Model::CoordinateGroup> coordinateGroups;
        int selectedIndex;

    public:
        CoordinateListView();

        void setCoordinateGroups(const std::vector<Model::CoordinateGroup>& groups);
        void clearList();
        int getSelectedIndex() const;
        void setSelectedIndex(int index);
        Model::CoordinateGroup getSelectedCoordinateGroup() const;
        bool hasSelection() const;
    };

    class MainFrame {
    private:
        CoordinateInputPanel* inputPanel;
        CoordinateDisplayPanel* displayPanel;
        CoordinateListView* listView;
        std::string searchField;
        Controller::ApplicationController* controller;

    public:
        MainFrame();
        ~MainFrame();

        void initialize();
        void show();
        void close();

        CoordinateInputPanel* getInputPanel() const;
        CoordinateDisplayPanel* getDisplayPanel() const;
        CoordinateListView* getListView() const;

        std::string getSearchField() const;
        void setSearchField(const std::string& text);

        void setController(Controller::ApplicationController* controller);

        void showMessage(const std::string& message);
        void showError(const std::string& errorMessage);
        bool showConfirmation(const std::string& message);

        void onCreateButtonClicked();
        void onSearchByLabelButtonClicked();
        void onViewAllButtonClicked();
        void onModifyButtonClicked();
        void onDeleteButtonClicked();
        void onConvertButtonClicked();
    };

} // namespace View

// =============================================================================
// Controller Namespace
// =============================================================================
namespace Controller {

    class ConversionController {
    private:
        Model::CoordinateConverter* converter;

    public:
        ConversionController();
        ~ConversionController();

        Model::PolarCoordinate convertCartesianToPolar(const Model::CartesianCoordinate& cartesian) const;
        Model::CartesianCoordinate convertPolarToCartesian(const Model::PolarCoordinate& polar) const;
        Model::CoordinateGroup createGroupFromCartesian(double x, double y, const std::string& label);
        Model::CoordinateGroup createGroupFromPolar(double r, double theta, const std::string& label);
    };

    class CoordinateGroupController {
    private:
        Model::DatabaseConnector* databaseConnector;

    public:
        CoordinateGroupController();
        ~CoordinateGroupController();

        void setDatabaseConnector(Model::DatabaseConnector* connector);

        bool saveCoordinateGroup(const Model::CoordinateGroup& group);
        bool updateCoordinateGroup(const Model::CoordinateGroup& group);
        bool deleteCoordinateGroup(int id);
        Model::CoordinateGroup getCoordinateGroupById(int id) const;
        std::vector<Model::CoordinateGroup> getCoordinateGroupsByLabel(const std::string& label) const;
        std::vector<Model::CoordinateGroup> getAllCoordinateGroups() const;
    };

    class ApplicationController {
    private:
        View::MainFrame* mainFrame;
        CoordinateGroupController* groupController;
        ConversionController* conversionController;
        Model::DatabaseConnector* databaseConnector;

    public:
        ApplicationController();
        ~ApplicationController();

        void initialize();
        void start();
        void shutdown();

        void setMainFrame(View::MainFrame* frame);
        void setGroupController(CoordinateGroupController* controller);
        void setConversionController(ConversionController* controller);
        void setDatabaseConnector(Model::DatabaseConnector* connector);

        void handleCreateCoordinateGroup(bool fromCartesian,
                                         double val1,
                                         double val2,
                                         const std::string& label);
        void handleSearchByLabel(const std::string& label);
        void handleViewAll();
        void handleModifyCoordinateGroup(int id,
                                         const std::string& newLabel,
                                         bool fromCartesian,
                                         double val1,
                                         double val2);
        void handleDeleteCoordinateGroup(int id);
        void handleConvert(bool fromCartesian, double val1, double val2);
    };

} // namespace Controller

#endif // DCC_APPLICATION_H