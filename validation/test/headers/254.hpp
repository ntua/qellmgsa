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
    class CoordinateListPanel;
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
        bool isCartesianInput;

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
        bool getIsCartesianInput() const;
        void setIsCartesianInput(bool isCartesian);

        void clearFields();
        void populateFields(double x, double y, double r, double theta, const std::string& label);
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

        void displayCoordinateGroup(int id,
                                     const std::string& label,
                                     double x, double y,
                                     double r, double theta,
                                     const std::string& timestamp);
        void clearDisplay();

        int getDisplayedId() const;
        std::string getDisplayedLabel() const;
    };

    class CoordinateListPanel {
    private:
        std::vector<std::string> listEntries;
        int selectedIndex;

    public:
        CoordinateListPanel();

        void setListEntries(const std::vector<std::string>& entries);
        void clearList();
        int getSelectedIndex() const;
        void setSelectedIndex(int index);
        std::string getSelectedEntry() const;
    };

    class MainFrame {
    private:
        std::string title;
        int width;
        int height;
        CoordinateInputPanel* inputPanel;
        CoordinateDisplayPanel* displayPanel;
        CoordinateListPanel* listPanel;

    public:
        MainFrame();
        ~MainFrame();

        void initialize();
        void show();
        void close();

        CoordinateInputPanel* getInputPanel() const;
        CoordinateDisplayPanel* getDisplayPanel() const;
        CoordinateListPanel* getListPanel() const;

        void showErrorMessage(const std::string& message);
        void showSuccessMessage(const std::string& message);
        void showConfirmationDialog(const std::string& message);

        void setCreateListener(Controller::ApplicationController* controller);
        void setRetrieveListener(Controller::ApplicationController* controller);
        void setModifyListener(Controller::ApplicationController* controller);
        void setDeleteListener(Controller::ApplicationController* controller);
        void setConvertListener(Controller::ApplicationController* controller);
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
        ConversionController(Model::CoordinateConverter* converter);
        ~ConversionController();

        Model::PolarCoordinate convertCartesianToPolar(const Model::CartesianCoordinate& cartesian) const;
        Model::CartesianCoordinate convertPolarToCartesian(const Model::PolarCoordinate& polar) const;
    };

    class CoordinateGroupController {
    private:
        Model::DatabaseConnector* databaseConnector;

    public:
        CoordinateGroupController();
        CoordinateGroupController(Model::DatabaseConnector* databaseConnector);
        ~CoordinateGroupController();

        bool createCoordinateGroup(const Model::CoordinateGroup& group);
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

    public:
        ApplicationController();
        ApplicationController(View::MainFrame* mainFrame,
                              CoordinateGroupController* groupController,
                              ConversionController* conversionController);
        ~ApplicationController();

        void initialize();

        void onCreateCoordinateGroup();
        void onRetrieveByLabel(const std::string& label);
        void onRetrieveAll();
        void onModifyCoordinateGroup(int id);
        void onDeleteCoordinateGroup(int id);
        void onConvertCoordinates();

        void onSelectCoordinateGroup(int index);

        void refreshCoordinateList();
        void populateInputFromGroup(const Model::CoordinateGroup& group);
    };

} // namespace Controller

#endif // DCC_APPLICATION_H