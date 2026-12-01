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
    };

    class DatabaseManager {
    private:
        // Database connection details would be here
    public:
        DatabaseManager();
        bool connect();
        bool disconnect();

        int createCoordinateGroup(const CoordinateGroup& group);
        std::unique_ptr<CoordinateGroup> retrieveCoordinateGroupById(int id);
        std::vector<std::unique_ptr<CoordinateGroup>> retrieveCoordinateGroupsByLabel(const std::string& label);
        std::vector<std::unique_ptr<CoordinateGroup>> retrieveAllCoordinateGroups();
        bool updateCoordinateGroup(const CoordinateGroup& group);
        bool deleteCoordinateGroup(int id);
    };

    class CoordinateConverter {
    public:
        static void cartesianToPolar(double x, double y, double& r, double& theta);
        static void polarToCartesian(double r, double theta, double& x, double& y);
    };

}

namespace View {

    class MainWindow {
    public:
        void display();
        void showMessage(const std::string& message);
        void showError(const std::string& error);
    };

    class CoordinateGroupCreationView {
    public:
        void display();
        std::string getLabelInput();
        bool getCoordinateTypeInput();
        double getCartesianXInput();
        double getCartesianYInput();
        double getPolarRInput();
        double getPolarThetaInput();
    };

    class CoordinateGroupRetrievalView {
    public:
        void display();
        std::string getSearchLabelInput();
        void displayCoordinateGroups(const std::vector<Model::CoordinateGroup*>& groups);
    };

    class CoordinateGroupModificationView {
    public:
        void display();
        int getGroupIdInput();
        std::string getNewLabelInput();
        bool getCoordinateTypeToModify();
        double getNewCartesianXInput();
        double getNewCartesianYInput();
        double getNewPolarRInput();
        double getNewPolarThetaInput();
    };

    class CoordinateGroupDeletionView {
    public:
        void display();
        int getGroupIdInput();
    };

}

namespace Controller {

    class CoordinateGroupController {
    private:
        Model::DatabaseManager databaseManager;
        View::MainWindow* mainWindow;
        View::CoordinateGroupCreationView* creationView;
        View::CoordinateGroupRetrievalView* retrievalView;
        View::CoordinateGroupModificationView* modificationView;
        View::CoordinateGroupDeletionView* deletionView;

    public:
        CoordinateGroupController(View::MainWindow* mainWindow,
                                 View::CoordinateGroupCreationView* creationView,
                                 View::CoordinateGroupRetrievalView* retrievalView,
                                 View::CoordinateGroupModificationView* modificationView,
                                 View::CoordinateGroupDeletionView* deletionView);

        void createCoordinateGroup();
        void retrieveCoordinateGroups();
        void modifyCoordinateGroup();
        void deleteCoordinateGroup();
    };

}

#endif // DCC_APPLICATION_H