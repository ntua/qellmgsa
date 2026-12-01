#ifndef DCC_ARCHITECTURE_H
#define DCC_ARCHITECTURE_H

#include <string>
#include <vector>

namespace Model {
    class CartesianCoordinate {
    public:
        CartesianCoordinate(double xx = 0.0, double yy = 0.0);
        double getX() const;
        double getY() const;
        void setX(double xx);
        void setY(double yy);
    private:
        double x;
        double y;
    };

    class PolarCoordinate {
    public:
        PolarCoordinate(double rr = 0.0, double th = 0.0);
        double getR() const;
        double getTheta() const;
        void setR(double rr);
        void setTheta(double th);
    private:
        double r;
        double theta;
    };

    class CoordinateGroup {
    public:
        CoordinateGroup();
        CoordinateGroup(double x, double y, std::string lbl);
        CoordinateGroup(double r, double theta, std::string lbl);
        int getId() const;
        std::string getLabel() const;
        std::string getTimestamp() const;
        CartesianCoordinate getCartesian() const;
        PolarCoordinate getPolar() const;
        void updateFromCartesian(double x, double y);
        void updateFromPolar(double r, double theta);
        void setLabel(std::string lbl);
        void setId(int newId);
        void setTimestamp(std::string ts);
    private:
        int id;
        std::string label;
        std::string timestamp;
        CartesianCoordinate cartesian;
        PolarCoordinate polar;
        void computePolar();
        void computeCartesian();
    };

    class DatabaseManager {
    public:
        DatabaseManager();
        ~DatabaseManager();
        bool connect(const std::string& host, const std::string& user, const std::string& pass, const std::string& db);
        int store(CoordinateGroup& group);
        std::vector<CoordinateGroup> retrieveAll();
        std::vector<CoordinateGroup> retrieveByLabel(const std::string& label);
        CoordinateGroup retrieveById(int id);
        void update(const CoordinateGroup& group);
        void remove(int id);
    private:
        std::string connectionString;
    };
}

namespace Controller {
    class MainController;
    class CreationController;
    class RetrievalController;
    class ModificationController;
    class DeletionController;
}

namespace View {
    class MainMenuView {
    private:
        Controller::MainController* controller;
    public:
        void setController(Controller::MainController* ctrl);
        void showMenu();
        int getUserChoice();
    };

    class CoordinateCreationView {
    private:
        Controller::CreationController* controller;
    public:
        void setController(Controller::CreationController* ctrl);
        void show();
        std::string getLabel();
        bool isCartesian();
        double getVal1();
        double getVal2();
        void displaySuccess(int id);
        void displayError(std::string msg);
    };

    class CoordinateRetrievalView {
    private:
        Controller::RetrievalController* controller;
    public:
        void setController(Controller::RetrievalController* ctrl);
        void show();
        bool isSearchByLabel();
        std::string getSearchLabel();
        void displayGroups(const std::vector<Model::CoordinateGroup>& groups);
        void displayError(std::string msg);
    };

    class CoordinateModificationView {
    private:
        Controller::ModificationController* controller;
    public:
        void setController(Controller::ModificationController* ctrl);
        void show();
        int getIdToModify();
        std::string getNewLabel();
        bool getNewTypeIsCartesian();
        double getNewVal1();
        double getNewVal2();
        void displayCurrentGroup(const Model::CoordinateGroup& group);
        void displaySuccess();
        void displayError(std::string msg);
    };

    class CoordinateDeletionView {
    private:
        Controller::DeletionController* controller;
    public:
        void setController(Controller::DeletionController* ctrl);
        void show();
        int getIdToDelete();
        void confirmDeletion();
        void displaySuccess();
        void displayError(std::string msg);
    };
}

namespace Controller {
    class CreationController {
    private:
        View::CoordinateCreationView* view;
        Model::DatabaseManager* db;
    public:
        CreationController(Model::DatabaseManager* database, View::CoordinateCreationView* v);
        void processCreation();
    };

    class RetrievalController {
    private:
        View::CoordinateRetrievalView* view;
        Model::DatabaseManager* db;
    public:
        RetrievalController(Model::DatabaseManager* database, View::CoordinateRetrievalView* v);
        void processRetrieval();
    };

    class ModificationController {
    private:
        View::CoordinateModificationView* view;
        Model::DatabaseManager* db;
    public:
        ModificationController(Model::DatabaseManager* database, View::CoordinateModificationView* v);
        void processModification();
    };

    class DeletionController {
    private:
        View::CoordinateDeletionView* view;
        Model::DatabaseManager* db;
    public:
        DeletionController(Model::DatabaseManager* database, View::CoordinateDeletionView* v);
        void processDeletion();
    };

    class MainController {
    private:
        View::MainMenuView* mainView;
        Model::DatabaseManager* db;
        CreationController* creationCtrl;
        RetrievalController* retrievalCtrl;
        ModificationController* modCtrl;
        DeletionController* delCtrl;
    public:
        MainController(Model::DatabaseManager* database);
        ~MainController();
        void setMainView(View::MainMenuView* mv);
        void run();
    };
}

#endif // DCC_ARCHITECTURE_H