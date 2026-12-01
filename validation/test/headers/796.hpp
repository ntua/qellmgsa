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
    time_t getTimestamp() const;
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
    time_t timestamp_;
};

class CoordinateGroupDatabase {
public:
    CoordinateGroupDatabase();
    ~CoordinateGroupDatabase();

    bool addCoordinateGroup(const std::string& label, double x, double y, bool isCartesian);
    bool updateCoordinateGroup(int id, const std::string& label, double x, double y, bool isCartesian);
    bool deleteCoordinateGroup(int id);
    std::vector<std::shared_ptr<CoordinateGroup>> getAllCoordinateGroups() const;
    std::vector<std::shared_ptr<CoordinateGroup>> getCoordinateGroupsByLabel(const std::string& label) const;
    std::shared_ptr<CoordinateGroup> getCoordinateGroupById(int id) const;

private:
    void convertCartesianToPolar(double x, double y, double& r, double& theta);
    void convertPolarToCartesian(double r, double theta, double& x, double& y);
    int generateId() const;
};

} // namespace Model

namespace View {

class CoordinateGroupView {
public:
    CoordinateGroupView();
    ~CoordinateGroupView();

    void displayCoordinateGroup(const Model::CoordinateGroup& group) const;
    void displayCoordinateGroups(const std::vector<std::shared_ptr<Model::CoordinateGroup>>& groups) const;
    void displayMessage(const std::string& message) const;
    void displayError(const std::string& error) const;
};

class CoordinateGroupInput {
public:
    CoordinateGroupInput();
    ~CoordinateGroupInput();

    bool getCoordinateInput(std::string& label, double& val1, double& val2, bool& isCartesian) const;
    int getCoordinateGroupId() const;
    std::string getLabelForSearch() const;
    void showMainMenu() const;
};

} // namespace View

namespace Controller {

class CoordinateGroupController {
public:
    CoordinateGroupController(std::shared_ptr<Model::CoordinateGroupDatabase> db,
                             std::shared_ptr<View::CoordinateGroupView> view,
                             std::shared_ptr<View::CoordinateGroupInput> input);
    ~CoordinateGroupController();

    void createCoordinateGroup();
    void modifyCoordinateGroup();
    void viewAllCoordinateGroups();
    void viewCoordinateGroupByLabel();
    void deleteCoordinateGroup();

private:
    std::shared_ptr<Model::CoordinateGroupDatabase> db_;
    std::shared_ptr<View::CoordinateGroupView> view_;
    std::shared_ptr<View::CoordinateGroupInput> input_;
};

} // namespace Controller

#endif // DCC_APPLICATION_H