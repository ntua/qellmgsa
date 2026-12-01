#ifndef DCC_APPLICATION_H
#define DCC_APPLICATION_H

#include <string>
#include <vector>
#include <memory>
#include <ctime>

namespace Model {

    class Coordinate {
    public:
        virtual ~Coordinate() = default;
    };

    class CartesianCoordinate : public Coordinate {
    private:
        double x;
        double y;
    public:
        CartesianCoordinate(double x, double y);
        double getX() const;
        double getY() const;
        void setX(double x);
        void setY(double y);
    };

    class PolarCoordinate : public Coordinate {
    private:
        double r;
        double theta;
    public:
        PolarCoordinate(double r, double theta);
        double getR() const;
        double getTheta() const;
        void setR(double r);
        void setTheta(double theta);
    };

    class CoordinateGroup {
    private:
        int id;
        std::time_t timestamp;
        std::string label;
        std::unique_ptr<CartesianCoordinate> cartesian;
        std::unique_ptr<PolarCoordinate> polar;
    public:
        CoordinateGroup(int id, const std::string& label,
                        std::unique_ptr<CartesianCoordinate> cartesian,
                        std::unique_ptr<PolarCoordinate> polar);
        int getId() const;
        std::time_t getTimestamp() const;
        std::string getLabel() const;
        CartesianCoordinate* getCartesian() const;
        PolarCoordinate* getPolar() const;
        void setLabel(const std::string& label);
        void setCartesian(std::unique_ptr<CartesianCoordinate> cartesian);
        void setPolar(std::unique_ptr<PolarCoordinate> polar);
    };

    class CoordinateConverter {
    public:
        static std::unique_ptr<CartesianCoordinate> polarToCartesian(const PolarCoordinate& polar);
        static std::unique_ptr<PolarCoordinate> cartesianToPolar(const CartesianCoordinate& cartesian);
    };

    class DatabaseInterface {
    public:
        virtual ~DatabaseInterface() = default;
        virtual bool connect() = 0;
        virtual bool disconnect() = 0;
        virtual bool insertCoordinateGroup(const CoordinateGroup& group) = 0;
        virtual bool updateCoordinateGroup(const CoordinateGroup& group) = 0;
        virtual bool deleteCoordinateGroup(int id) = 0;
        virtual std::vector<CoordinateGroup> getAllCoordinateGroups() = 0;
        virtual std::vector<CoordinateGroup> getCoordinateGroupsByLabel(const std::string& label) = 0;
    };

    class MySQLDatabase : public DatabaseInterface {
    public:
        bool connect() override;
        bool disconnect() override;
        bool insertCoordinateGroup(const CoordinateGroup& group) override;
        bool updateCoordinateGroup(const CoordinateGroup& group) override;
        bool deleteCoordinateGroup(int id) override;
        std::vector<CoordinateGroup> getAllCoordinateGroups() override;
        std::vector<CoordinateGroup> getCoordinateGroupsByLabel(const std::string& label) override;
    };

}

namespace View {

    class MainWindow {
    public:
        void display();
        void showError(const std::string& message);
    };

    class CoordinateGroupForm {
    public:
        void display();
        void setCartesianFieldsEnabled(bool enabled);
        void setPolarFieldsEnabled(bool enabled);
        std::string getLabelInput() const;
        double getXInput() const;
        double getYInput() const;
        double getRInput() const;
        double getThetaInput() const;
        void setLabelInput(const std::string& label);
        void setXInput(double x);
        void setYInput(double y);
        void setRInput(double r);
        void setThetaInput(double theta);
        void clearInputs();
    };

    class CoordinateGroupList {
    public:
        void display(const std::vector<Model::CoordinateGroup>& groups);
        int getSelectedGroupId() const;
    };

    class CoordinateGroupViewer {
    public:
        void display(const Model::CoordinateGroup& group);
    };

}

namespace Controller {

    class CoordinateGroupController {
    private:
        Model::DatabaseInterface* database;
        View::MainWindow* mainWindow;
        View::CoordinateGroupForm* form;
        View::CoordinateGroupList* list;
        View::CoordinateGroupViewer* viewer;
    public:
        CoordinateGroupController(Model::DatabaseInterface* db,
                                 View::MainWindow* window,
                                 View::CoordinateGroupForm* form,
                                 View::CoordinateGroupList* list,
                                 View::CoordinateGroupViewer* viewer);
        void createCoordinateGroup();
        void modifyCoordinateGroup();
        void deleteCoordinateGroup();
        void viewAllCoordinateGroups();
        void viewCoordinateGroupByLabel();
    };

    class ApplicationController {
    private:
        Model::DatabaseInterface* database;
        CoordinateGroupController* coordinateGroupController;
    public:
        ApplicationController(Model::DatabaseInterface* db);
        void run();
    };

}

#endif // DCC_APPLICATION_H