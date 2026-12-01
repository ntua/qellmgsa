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

        void setLabel(const std::string& label);
        void setCartesianCoordinates(double x, double y);
        void setPolarCoordinates(double r, double theta);

        void convertCartesianToPolar();
        void convertPolarToCartesian();
    };

    class DatabaseManager {
    private:
        std::string connectionString;

    public:
        DatabaseManager(const std::string& connStr);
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

    class CoordinateGroupDialog {
    public:
        void showCreateDialog();
        void showEditDialog(const Model::CoordinateGroup& group);
        std::string getLabelInput() const;
        double getCartesianXInput() const;
        double getCartesianYInput() const;
        double getPolarRInput() const;
        double getPolarThetaInput() const;
        bool isConfirmed() const;
    };

    class CoordinateGroupListPanel {
    public:
        void displayGroups(const std::vector<Model::CoordinateGroup>& groups);
        int getSelectedGroupId() const;
    };

    class SearchPanel {
    public:
        void display();
        std::string getSearchLabel() const;
    };

}

namespace Controller {

    class CoordinateConversionController {
    private:
        Model::DatabaseManager& dbManager;
        View::MainWindow& mainWindow;
        View::CoordinateGroupDialog& groupDialog;
        View::CoordinateGroupListPanel& listPanel;
        View::SearchPanel& searchPanel;

    public:
        CoordinateConversionController(Model::DatabaseManager& dbManager,
                                      View::MainWindow& mainWindow,
                                      View::CoordinateGroupDialog& groupDialog,
                                      View::CoordinateGroupListPanel& listPanel,
                                      View::SearchPanel& searchPanel);

        void handleCreateCoordinateGroup();
        void handleEditCoordinateGroup(int id);
        void handleDeleteCoordinateGroup(int id);
        void handleSearchByLabel();
        void handleViewAllGroups();
        void handleCoordinateConversion(Model::CoordinateGroup& group);
    };

}

#endif // DCC_APPLICATION_H