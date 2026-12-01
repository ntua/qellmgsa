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

class CoordinateGroupRepository {
public:
    CoordinateGroupRepository();
    ~CoordinateGroupRepository();

    bool addCoordinateGroup(const CoordinateGroup& group);
    bool updateCoordinateGroup(const CoordinateGroup& group);
    bool deleteCoordinateGroup(int id);
    std::vector<CoordinateGroup> getAllCoordinateGroups() const;
    std::vector<CoordinateGroup> getCoordinateGroupsByLabel(const std::string& label) const;
    std::unique_ptr<CoordinateGroup> getCoordinateGroupById(int id) const;
};

} // namespace Model

namespace View {

class MainWindow {
public:
    MainWindow();
    ~MainWindow();

    void show();
    void displayCoordinateGroups(const std::vector<Model::CoordinateGroup>& groups);
    void displayError(const std::string& message);
    void clearInputFields();

    // Signal methods (simulated for C++)
    void onCreateRequested();
    void onModifyRequested();
    void onDeleteRequested();
    void onViewAllRequested();
    void onViewByLabelRequested();

    // Getters for input data
    std::string getInputLabel() const;
    std::string getInputCoordinateType() const;
    double getInputX() const;
    double getInputY() const;
    double getInputR() const;
    double getInputTheta() const;
    int getSelectedGroupId() const;

private:
    // UI elements would be represented here in a real implementation
};

} // namespace View

namespace Controller {

class CoordinateGroupController {
public:
    CoordinateGroupController(Model::CoordinateGroupRepository& repository, View::MainWindow& view);
    ~CoordinateGroupController();

    void handleCreateCoordinateGroup();
    void handleModifyCoordinateGroup();
    void handleDeleteCoordinateGroup();
    void handleViewAllCoordinateGroups();
    void handleViewCoordinateGroupByLabel();

private:
    Model::CoordinateGroupRepository& repository_;
    View::MainWindow& view_;
};

} // namespace Controller

#endif // DCC_APPLICATION_H