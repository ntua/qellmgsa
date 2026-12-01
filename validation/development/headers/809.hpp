#ifndef DCC_APPLICATION_H
#define DCC_APPLICATION_H

#include <string>
#include <vector>
#include <memory>
#include <ctime>

namespace Model {

class CoordinateGroup {
public:
    CoordinateGroup(int id, const std::string& label, double x, double y, double r, double theta, time_t timestamp);
    ~CoordinateGroup();

    int getId() const;
    std::string getLabel() const;
    void setLabel(const std::string& label);
    double getX() const;
    double getY() const;
    void setCartesian(double x, double y);
    double getR() const;
    double getTheta() const;
    void setPolar(double r, double theta);
    time_t getTimestamp() const;

private:
    int id_;
    std::string label_;
    double x_;
    double y_;
    double r_;
    double theta_;
    time_t timestamp_;
};

class CoordinateConverter {
public:
    static void cartesianToPolar(double x, double y, double& r, double& theta);
    static void polarToCartesian(double r, double theta, double& x, double& y);
};

class DatabaseManager {
public:
    DatabaseManager();
    ~DatabaseManager();

    bool connect(const std::string& host, const std::string& user, const std::string& password, const std::string& database);
    void disconnect();

    bool createCoordinateGroup(const std::string& label, double x, double y, double r, double theta);
    bool updateCoordinateGroup(int id, const std::string& label, double x, double y, double r, double theta);
    bool deleteCoordinateGroup(int id);
    std::vector<std::shared_ptr<CoordinateGroup>> getAllCoordinateGroups();
    std::vector<std::shared_ptr<CoordinateGroup>> getCoordinateGroupsByLabel(const std::string& label);
    std::shared_ptr<CoordinateGroup> getCoordinateGroupById(int id);

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace Model

namespace View {

class MainWindow {
public:
    MainWindow();
    ~MainWindow();

    void show();
    void close();

    void setController(class Controller::CoordinateController* controller);

    void displayCoordinateGroups(const std::vector<std::shared_ptr<Model::CoordinateGroup>>& groups);
    void displayError(const std::string& message);
    void clearInputFields();

    std::string getSelectedCoordinateType() const;
    std::string getInputLabel() const;
    double getInputX() const;
    double getInputY() const;
    double getInputR() const;
    double getInputTheta() const;
    int getSelectedGroupId() const;

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace View

namespace Controller {

class CoordinateController {
public:
    CoordinateController(Model::DatabaseManager* dbManager, View::MainWindow* view);
    ~CoordinateController();

    void createCoordinateGroup();
    void modifyCoordinateGroup();
    void deleteCoordinateGroup();
    void viewAllCoordinateGroups();
    void viewCoordinateGroupByLabel();

private:
    Model::DatabaseManager* dbManager_;
    View::MainWindow* view_;
    void convertAndStoreCoordinates(const std::string& label, const std::string& type, double val1, double val2);
};

} // namespace Controller

#endif // DCC_APPLICATION_H