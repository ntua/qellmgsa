#ifndef DCC_APPLICATION_H
#define DCC_APPLICATION_H

#include <string>
#include <vector>
#include <memory>
#include <ctime>

namespace Model {

    class CoordinateGroup {
    private:
        int id;
        std::string label;
        std::time_t timestamp;
        double cartesianX;
        double cartesianY;
        double polarR;
        double polarTheta;

    public:
        CoordinateGroup(int id, const std::string& label, std::time_t timestamp,
                        double x, double y, double r, double theta);
        CoordinateGroup(const std::string& label, double x, double y);
        CoordinateGroup(const std::string& label, double r, double theta);

        int getId() const;
        std::string getLabel() const;
        std::time_t getTimestamp() const;
        double getCartesianX() const;
        double getCartesianY() const;
        double getPolarR() const;
        double getPolarTheta() const;

        void setLabel(const std::string& newLabel);
        void setCartesianCoordinates(double x, double y);
        void setPolarCoordinates(double r, double theta);

        void convertToPolar();
        void convertToCartesian();
    };

    class DatabaseManager {
    private:
        // Database connection details would be here
    public:
        DatabaseManager();
        ~DatabaseManager();

        bool connect();
        bool disconnect();

        bool storeCoordinateGroup(const CoordinateGroup& group);
        std::vector<CoordinateGroup> retrieveCoordinateGroupsByLabel(const std::string& label);
        std::vector<CoordinateGroup> retrieveAllCoordinateGroups();
        bool updateCoordinateGroup(const CoordinateGroup& group);
        bool deleteCoordinateGroup(int id);
    };

}

namespace View {

    class MainWindow {
    public:
        void display();
        void showMessage(const std::string& message);
        void updateCoordinateGroupList(const std::vector<Model::CoordinateGroup>& groups);
    };

    class CoordinateGroupCreationDialog {
    public:
        void display();
        std::string getLabelInput() const;
        bool isCartesianSelected() const;
        double getCartesianXInput() const;
        double getCartesianYInput() const;
        double getPolarRInput() const;
        double getPolarThetaInput() const;
    };

    class CoordinateGroupModificationDialog {
    public:
        void display(const Model::CoordinateGroup& group);
        std::string getNewLabelInput() const;
        bool isCartesianSelected() const;
        double getCartesianXInput() const;
        double getCartesianYInput() const;
        double getPolarRInput() const;
        double getPolarThetaInput() const;
    };

    class CoordinateGroupSelectionDialog {
    public:
        void display(const std::vector<Model::CoordinateGroup>& groups);
        int getSelectedGroupId() const;
    };

}

namespace Controller {

    class CoordinateConversionController {
    private:
        Model::DatabaseManager& dbManager;
        View::MainWindow& mainWindow;

    public:
        CoordinateConversionController(Model::DatabaseManager& dbManager, View::MainWindow& mainWindow);

        void createCoordinateGroup(const std::string& label, bool isCartesian,
                                  double firstValue, double secondValue);
        void retrieveCoordinateGroupsByLabel(const std::string& label);
        void retrieveAllCoordinateGroups();
        void modifyCoordinateGroup(int id, const std::string& newLabel, bool isCartesian,
                                  double firstValue, double secondValue);
        void deleteCoordinateGroup(int id);
    };

    class UserInterfaceController {
    private:
        CoordinateConversionController& conversionController;
        View::MainWindow& mainWindow;
        View::CoordinateGroupCreationDialog& creationDialog;
        View::CoordinateGroupModificationDialog& modificationDialog;
        View::CoordinateGroupSelectionDialog& selectionDialog;

    public:
        UserInterfaceController(CoordinateConversionController& conversionController,
                              View::MainWindow& mainWindow,
                              View::CoordinateGroupCreationDialog& creationDialog,
                              View::CoordinateGroupModificationDialog& modificationDialog,
                              View::CoordinateGroupSelectionDialog& selectionDialog);

        void handleCreateCoordinateGroup();
        void handleRetrieveByLabel();
        void handleRetrieveAll();
        void handleModifyCoordinateGroup();
        void handleDeleteCoordinateGroup();
    };

}

#endif // DCC_APPLICATION_H