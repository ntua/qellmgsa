#include <string>
#include <vector>
#include <memory>
#include <chrono>

namespace Model {
    class CoordinateGroup {
    public:
        int id;
        std::chrono::system_clock::time_point timestamp;
        std::string label;
        double cartesianX;
        double cartesianY;
        double polarRadius;
        double polarAngle;

        CoordinateGroup();
        CoordinateGroup(int id, 
                        const std::string& label,
                        double cartesianX, 
                        double cartesianY,
                        double polarRadius, 
                        double polarAngle);
        CoordinateGroup(int id,
                        const std::string& label,
                        const std::chrono::system_clock::time_point& timestamp,
                        double cartesianX, 
                        double cartesianY,
                        double polarRadius, 
                        double polarAngle);
    };

    class CoordinateGroupDAO {
    public:
        virtual ~CoordinateGroupDAO() = default;
        virtual int insert(const CoordinateGroup& group) = 0;
        virtual bool update(const CoordinateGroup& group) = 0;
        virtual bool remove(int id) = 0;
        virtual std::vector<CoordinateGroup> findAll() const = 0;
        virtual std::vector<CoordinateGroup> findByLabel(const std::string& label) const = 0;
        virtual CoordinateGroup findById(int id) const = 0;
    };
}

namespace View {
    class CoordinateConverterView {
    public:
        virtual ~CoordinateConverterView() = default;
        
        // Input methods
        virtual std::string getSelectedCoordinateType() const = 0;
        virtual double getCartesianXValue() const = 0;
        virtual double getCartesianYValue() const = 0;
        virtual double getPolarRadiusValue() const = 0;
        virtual double getPolarAngleValue() const = 0;
        virtual std::string getLabelInput() const = 0;
        
        // Output methods
        virtual void showMessage(const std::string& message) const = 0;
        virtual void showError(const std::string& errorMessage) const = 0;
        
        // Display methods
        virtual void displayCoordinateGroups(const std::vector<std::shared_ptr<Model::CoordinateGroup>>& groups) const = 0;
        virtual void displaySelectedCoordinateGroup(const std::shared_ptr<Model::CoordinateGroup>& group) const = 0;
        
        // UI control methods
        virtual void enableAddButton(bool enabled) = 0;
        virtual void enableUpdateButton(bool enabled) = 0;
        virtual void enableDeleteButton(bool enabled) = 0;
        
        // Event handlers
        virtual void onAddClicked() = 0;
        virtual void onUpdateClicked() = 0;
        virtual void onDeleteClicked() = 0;
        virtual void onViewAllClicked() = 0;
        virtual void onViewByLabelClicked() = 0;
        
        // Initialization
        virtual void initialize() = 0;
    };
}

namespace Controller {
    class CoordinateConverterController {
    public:
        virtual ~CoordinateConverterController() = default;
        
        // Core operations
        virtual void addCoordinateGroup() = 0;
        virtual void updateCoordinateGroup() = 0;
        virtual void deleteCoordinateGroup() = 0;
        virtual void viewAllCoordinateGroups() = 0;
        virtual void viewCoordinateGroupByLabel(const std::string& label) = 0;
        
        // Utility methods
        virtual void convertCartesianToPolar(double x, double y, double& r, double& theta) = 0;
        virtual void convertPolarToCartesian(double r, double theta, double& x, double& y) = 0;
    };

    class MySQLCoordinateGroupDAO : public Model::CoordinateGroupDAO {
    public:
        ~MySQLCoordinateGroupDAO() override = default;
        
        int insert(const Model::CoordinateGroup& group) override;
        bool update(const Model::CoordinateGroup& group) override;
        bool remove(int id) override;
        std::vector<Model::CoordinateGroup> findAll() const override;
        std::vector<Model::CoordinateGroup> findByLabel(const std::string& label) const override;
        Model::CoordinateGroup findById(int id) const override;
    };

    class SwingBasedController : public CoordinateConverterController {
    public:
        ~SwingBasedController() override = default;
        
        void addCoordinateGroup() override;
        void updateCoordinateGroup() override;
        void deleteCoordinateGroup() override;
        void viewAllCoordinateGroups() override;
        void viewCoordinateGroupByLabel(const std::string& label) override;
        
        void convertCartesianToPolar(double x, double y, double& r, double& theta) override;
        void convertPolarToCartesian(double r, double theta, double& x, double& y) override;
    };
}