#include <string>
#include <vector>
#include <memory>
#include <chrono>

namespace Model {
    class CoordinateGroup;
}

namespace Controller {
    class CoordinateConverterController;
}

namespace View {
    class CoordinateConverterView;
}

namespace Model {

class CartesianCoordinate {
public:
    double x;
    double y;

    CartesianCoordinate(double x_val, double y_val);
    ~CartesianCoordinate();

    std::string toString() const;
};

class PolarCoordinate {
public:
    double r;
    double theta;

    PolarCoordinate(double r_val, double theta_val);
    ~PolarCoordinate();

    std::string toString() const;
};

class CoordinateGroup {
public:
    int id;
    std::chrono::system_clock::time_point timestamp;
    std::string label;
    std::unique_ptr<CartesianCoordinate> cartesian;
    std::unique_ptr<PolarCoordinate> polar;

    CoordinateGroup(int id_val, const std::string& label_val,
                    std::unique_ptr<CartesianCoordinate> cart_coord,
                    std::unique_ptr<PolarCoordinate> polar_coord);
    ~CoordinateGroup();

    int getId() const;
    std::string getLabel() const;
    void setLabel(const std::string& new_label);
    CartesianCoordinate* getCartesian();
    PolarCoordinate* getPolar();
    std::string toString() const;
};

class CoordinateGroupRepository {
public:
    virtual ~CoordinateGroupRepository();
    
    virtual void insert(CoordinateGroup& group) = 0;
    virtual void update(CoordinateGroup& group) = 0;
    virtual void remove(int id) = 0;
    virtual std::vector<CoordinateGroup> findAll() = 0;
    virtual std::vector<CoordinateGroup> findByLabel(const std::string& label) = 0;
    virtual CoordinateGroup* findById(int id);
};

class MySQLCoordinateGroupRepository : public CoordinateGroupRepository {
public:
    MySQLCoordinateGroupRepository();
    ~MySQLCoordinateGroupRepository();

    void insert(CoordinateGroup& group) override;
    void update(CoordinateGroup& group) override;
    void remove(int id) override;
    std::vector<CoordinateGroup> findAll() override;
    std::vector<CoordinateGroup> findByLabel(const std::string& label) override;

private:
    // connection details would be stored here in real implementation
};

} // namespace Model

namespace View {

class CoordinateConverterView {
public:
    enum class CoordinateType { CARTESIAN, POLAR };

    virtual ~CoordinateConverterView();

    // UI interaction methods
    virtual CoordinateType getSelectedCoordinateType() const = 0;
    virtual double getXValue() const = 0;
    virtual double getYValue() const = 0;
    virtual double getRValue() const = 0;
    virtual double getThetaValue() const = 0;
    virtual std::string getLabelInput() const = 0;

    virtual void showCoordinateGroups(const std::vector<Model::CoordinateGroup>& groups) = 0;
    virtual void showSingleCoordinateGroup(const Model::CoordinateGroup& group) = 0;
    virtual void showMessage(const std::string& message) = 0;

    // Navigation events
    virtual int getSelectedGroupId() const = 0;
    virtual std::string getSearchLabelInput() const = 0;

    // Button press handlers
    virtual void onAddClicked() = 0;
    virtual void onUpdateClicked() = 0;
    virtual void onViewAllClicked() = 0;
    virtual void onViewByLabelClicked() = 0;
    virtual void onDeleteClicked() = 0;

    // UI updates
    virtual void setCartesianFieldsEnabled(bool enabled) = 0;
    virtual void setPolarFieldsEnabled(bool enabled) = 0;

protected:
    CoordinateConverterView();
};

} // namespace View

namespace Controller {

class CoordinateConverterController {
public:
    explicit CoordinateConverterController(std::unique_ptr<Model::CoordinateGroupRepository> repo);
    ~CoordinateConverterController();

    void setView(std::unique_ptr<View::CoordinateConverterView> view);

    // Actions triggered by View
    void handleAddCoordinateGroup();
    void handleUpdateCoordinateGroup();
    void handleViewAllCoordinateGroups();
    void handleViewByLabel();
    void handleDeleteCoordinateGroup();

private:
    std::unique_ptr<Model::CoordinateGroupRepository> repository_;
    std::unique_ptr<View::CoordinateConverterView> view_;

    void convertAndStoreGroup(const std::string& label,
                              View::CoordinateConverterView::CoordinateType type,
                              double x, double y, double r, double theta);
    void updateGroupFromInput(int groupId,
                              const std::string& newLabel,
                              View::CoordinateConverterView::CoordinateType type,
                              double x, double y, double r, double theta);
    void displayError(const std::string& errorMessage);

    // Helper to create coordinate objects
    static std::unique_ptr<Model::CartesianCoordinate> makeCartesian(double x, double y);
    static std::unique_ptr<Model::PolarCoordinate> makePolar(double r, double theta);
    static void convertCartesianToPolar(const Model::CartesianCoordinate& cart, double& r, double& theta);
    static void convertPolarToCartesian(double r, double theta, double& x, double& y);
};

} // namespace Controller