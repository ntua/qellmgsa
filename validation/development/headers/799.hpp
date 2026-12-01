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
    void setX(double x);
    double getY() const;
    void setY(double y);
    double getR() const;
    void setR(double r);
    double getTheta() const;
    void setTheta(double theta);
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
    virtual ~CoordinateGroupRepository() = default;
    virtual bool addCoordinateGroup(const CoordinateGroup& group) = 0;
    virtual bool updateCoordinateGroup(const CoordinateGroup& group) = 0;
    virtual bool deleteCoordinateGroup(int id) = 0;
    virtual std::vector<CoordinateGroup> getAllCoordinateGroups() const = 0;
    virtual std::vector<CoordinateGroup> getCoordinateGroupsByLabel(const std::string& label) const = 0;
    virtual std::unique_ptr<CoordinateGroup> getCoordinateGroupById(int id) const = 0;
};

class MySQLCoordinateGroupRepository : public CoordinateGroupRepository {
public:
    MySQLCoordinateGroupRepository(const std::string& connectionString);
    ~MySQLCoordinateGroupRepository();

    bool addCoordinateGroup(const CoordinateGroup& group) override;
    bool updateCoordinateGroup(const CoordinateGroup& group) override;
    bool deleteCoordinateGroup(int id) override;
    std::vector<CoordinateGroup> getAllCoordinateGroups() const override;
    std::vector<CoordinateGroup> getCoordinateGroupsByLabel(const std::string& label) const override;
    std::unique_ptr<CoordinateGroup> getCoordinateGroupById(int id) const override;

private:
    std::string connectionString_;
};

} // namespace Model

namespace View {

class CoordinateGroupView {
public:
    virtual ~CoordinateGroupView() = default;
    virtual void displayCoordinateGroups(const std::vector<Model::CoordinateGroup>& groups) = 0;
    virtual void displayMessage(const std::string& message) = 0;
    virtual void clearInputFields() = 0;
};

class SwingCoordinateGroupView : public CoordinateGroupView {
public:
    SwingCoordinateGroupView();
    ~SwingCoordinateGroupView();

    void displayCoordinateGroups(const std::vector<Model::CoordinateGroup>& groups) override;
    void displayMessage(const std::string& message) override;
    void clearInputFields() override;

    // GUI specific methods
    void setCreateButtonCallback(std::function<void()> callback);
    void setModifyButtonCallback(std::function<void()> callback);
    void setDeleteButtonCallback(std::function<void()> callback);
    void setViewAllButtonCallback(std::function<void()> callback);
    void setViewByLabelButtonCallback(std::function<void()> callback);

    std::string getSelectedCoordinateType() const;
    std::pair<double, double> getCartesianCoordinates() const;
    std::pair<double, double> getPolarCoordinates() const;
    std::string getLabel() const;
    int getSelectedCoordinateGroupId() const;
};

} // namespace View

namespace Controller {

class CoordinateGroupController {
public:
    CoordinateGroupController(
        std::unique_ptr<Model::CoordinateGroupRepository> repository,
        std::unique_ptr<View::CoordinateGroupView> view
    );
    ~CoordinateGroupController();

    void createCoordinateGroup();
    void modifyCoordinateGroup();
    void deleteCoordinateGroup();
    void viewAllCoordinateGroups();
    void viewCoordinateGroupsByLabel();

private:
    std::unique_ptr<Model::CoordinateGroupRepository> repository_;
    std::unique_ptr<View::CoordinateGroupView> view_;

    void convertAndStoreCoordinateGroup(
        const std::string& label,
        const std::string& coordinateType,
        double val1,
        double val2
    );
};

} // namespace Controller

#endif // DCC_APPLICATION_H