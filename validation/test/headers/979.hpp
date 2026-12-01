#include <string>
#include <vector>
#include <memory>
#include <chrono>

namespace Model {
    class CoordinateGroup;
}

namespace View {
    class MainWindow;
    class CoordinateForm;
    class CoordinateListDisplay;
}

namespace Controller {
    class CoordinateConverterController;
}

// Forward declarations to resolve cross-namespace dependencies
namespace Model {
    class CoordinateGroup {
    public:
        int id;
        std::chrono::system_clock::time_point timestamp;
        std::string label;
        double cartesianX;
        double cartesianY;
        double polarR;
        double polarTheta;

        CoordinateGroup();
        CoordinateGroup(int id, const std::string& label, double x, double y, double r, double theta);
        CoordinateGroup(int id, const std::string& label, double x, double y);

        int getId() const;
        void setId(int value);
        
        std::string getLabel() const;
        void setLabel(const std::string& value);
        
        double getCartesianX() const;
        void setCartesianX(double value);
        
        double getCartesianY() const;
        void setCartesianY(double value);
        
        double getPolarR() const;
        void setPolarR(double value);
        
        double getPolarTheta() const;
        void setPolarTheta(double value);

        std::chrono::system_clock::time_point getTimestamp() const;
    };
}

namespace View {
    class MainWindow {
    public:
        virtual ~MainWindow() = default;
        
        virtual void showCoordinateForm() = 0;
        virtual void showCoordinateList(const std::vector<std::shared_ptr<Model::CoordinateGroup>>& groups) = 0;
        virtual void showSingleCoordinateGroup(const std::shared_ptr<Model::CoordinateGroup>& group) = 0;
        virtual void showErrorMessage(const std::string& message) = 0;
        
        // Event handlers to be implemented by concrete view
        virtual void onAddCoordinateGroup(double x, double y, const std::string& label) = 0;
        virtual void onUpdateCoordinateGroup(int id, double x, double y, const std::string& label) = 0;
        virtual void onDeleteCoordinateGroup(int id) = 0;
        virtual void onViewAllCoordinateGroups() = 0;
        virtual void onViewByLabel(const std::string& label) = 0;
    };

    class CoordinateForm {
    public:
        virtual ~CoordinateForm() = default;
        
        enum class CoordinateType { Cartesian, Polar };
        
        virtual void setCartesianValues(double x, double y) = 0;
        virtual void setPolarValues(double r, double theta) = 0;
        virtual void setLabel(const std::string& label) = 0;
        
        virtual CoordinateType getCoordinateType() const = 0;
        virtual double getCartesianX() const = 0;
        virtual double getCartesianY() const = 0;
        virtual double getPolarR() const = 0;
        virtual double getPolarTheta() const = 0;
        virtual std::string getLabel() const = 0;
        
        virtual void showCartesianFields(bool visible) = 0;
        virtual void showPolarFields(bool visible) = 0;
        
        virtual void clear() = 0;
    };

    class CoordinateListDisplay {
    public:
        virtual ~CoordinateListDisplay() = default;
        
        virtual void displayGroups(const std::vector<std::shared_ptr<Model::CoordinateGroup>>& groups) = 0;
        virtual void clear() = 0;
        
        virtual int getSelectedGroupId() const = 0;
    };
}

namespace Controller {
    class CoordinateConverterController {
    public:
        virtual ~CoordinateConverterController() = default;
        
        // Use case methods
        virtual void createCoordinateGroup(double x, double y, const std::string& label) = 0;
        virtual void modifyCoordinateGroup(int id, double x, double y, const std::string& label) = 0;
        virtual void deleteCoordinateGroup(int id) = 0;
        virtual std::vector<std::shared_ptr<Model::CoordinateGroup>> viewAllCoordinateGroups() = 0;
        virtual std::vector<std::shared_ptr<Model::CoordinateGroup>> viewByLabel(const std::string& label) = 0;
        
        // Utility methods
        virtual void convertCartesianToPolar(double x, double y, double& r, double& theta) = 0;
        virtual void convertPolarToCartesian(double r, double theta, double& x, double& y) = 0;
        
        // View management
        virtual void setMainWindow(std::shared_ptr<View::MainWindow> window) = 0;
    };
}