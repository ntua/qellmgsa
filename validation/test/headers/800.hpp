#ifndef DCC_APPLICATION_H
#define DCC_APPLICATION_H

#include <string>
#include <vector>
#include <memory>
#include <ctime>

namespace Model {

class CoordinateGroup {
public:
    CoordinateGroup(int id, const std::string& label,
                   double x, double y, double r, double theta,
                   std::time_t timestamp);
    ~CoordinateGroup();

    int getId() const;
    std::string getLabel() const;
    std::time_t getTimestamp() const;
    void getCartesianCoordinates(double& x, double& y) const;
    void getPolarCoordinates(double& r, double& theta) const;

    void setLabel(const std::string& label);
    void setCartesianCoordinates(double x, double y);
    void setPolarCoordinates(double r, double theta);

private:
    int id_;
    std::string label_;
    double x_;
    double y_;
    double r_;
    double theta_;
    std::time_t timestamp_;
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

    bool connect(const std::string& host, const std::string& user,
                 const std::string& password, const std::string& database);
    void disconnect();

    bool createCoordinateGroup(const std::string& label,
                              double x, double y, double r, double theta);
    bool updateCoordinateGroup(int id, const std::string& label,
                              double x, double y, double r, double theta);
    bool deleteCoordinateGroup(int id);
    std::vector<std::shared_ptr<CoordinateGroup>> getAllCoordinateGroups();
    std::vector<std::shared_ptr<CoordinateGroup>> getCoordinateGroupsByLabel(
        const std::string& label);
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

    void displayCoordinateGroups(const std::vector<std::shared_ptr<Model::CoordinateGroup>>& groups);
    void displayErrorMessage(const std::string& message);
    void clearInputFields();

    // Signal handlers (would be connected to actual GUI events)
    void onCreateButtonClicked();
    void onModifyButtonClicked();
    void onDeleteButtonClicked();
    void onViewAllButtonClicked();
    void onViewByLabelButtonClicked();

    // Getters for input values
    std::string getInputLabel() const;
    std::string getInputCoordinateType() const;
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
    CoordinateController(std::shared_ptr<Model::DatabaseManager> dbManager,
                        std::shared_ptr<View::MainWindow> mainWindow);
    ~CoordinateController();

    void handleCreateCoordinateGroup();
    void handleModifyCoordinateGroup();
    void handleDeleteCoordinateGroup();
    void handleViewAllCoordinateGroups();
    void handleViewCoordinateGroupByLabel();

private:
    std::shared_ptr<Model::DatabaseManager> dbManager_;
    std::shared_ptr<View::MainWindow> mainWindow_;
};

} // namespace Controller

#endif // DCC_APPLICATION_H