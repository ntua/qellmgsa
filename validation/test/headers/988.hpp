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
    class CoordinateListView;
    class CoordinateDetailView;
}

namespace Controller {
    class CoordinateConverterController;
}

// Forward declarations for cross-namespace dependencies
namespace Model {
    class CoordinateGroup {
    private:
        int id_;
        std::chrono::system_clock::time_point timestamp_;
        std::string label_;
        double cartesianX_;
        double cartesianY_;
        double polarR_;
        double polarTheta_;

    public:
        CoordinateGroup();
        CoordinateGroup(int id, const std::string& label, double cartesianX, double cartesianY, double polarR, double polarTheta);
        
        // Getters
        int getId() const;
        std::string getLabel() const;
        double getCartesianX() const;
        double getCartesianY() const;
        double getPolarR() const;
        double getPolarTheta() const;

        // Setters
        void setId(int id);
        void setLabel(const std::string& label);
        void setCartesian(double x, double y);
        void setPolar(double r, double theta);
        void setCartesianX(double x);
        void setCartesianY(double y);
        void setPolarR(double r);
        void setPolarTheta(double theta);

        // Utility methods
        void convertCartesianToPolar();
        void convertPolarToCartesian();
    };

    class CoordinateGroupRepository {
    public:
        virtual ~CoordinateGroupRepository() = default;
        
        virtual void add(const CoordinateGroup& group) = 0;
        virtual void update(const CoordinateGroup& group) = 0;
        virtual void remove(int id) = 0;
        virtual std::vector<CoordinateGroup> getAll() const = 0;
        virtual std::vector<CoordinateGroup> getByLabel(const std::string& label) const = 0;
        virtual CoordinateGroup getById(int id) const = 0;
    };
}

namespace View {
    class MainWindow {
    private:
        std::unique_ptr<Controller::CoordinateConverterController> controller_;
        
    public:
        MainWindow();
        ~MainWindow();

        void show();
        void hide();
        void notifyController(const std::string& action, const std::vector<std::string>& params = {});
    };

    class CoordinateForm {
    private:
        std::vector<std::string> availableLabels_;
        
    public:
        CoordinateForm();
        ~CoordinateForm();

        void setCartesianValues(double x, double y);
        void setPolarValues(double r, double theta);
        std::string getSelectedType() const;
        double getCartesianX() const;
        double getCartesianY() const;
        double getPolarR() const;
        double getPolarTheta() const;
        std::string getLabel() const;
    };

    class CoordinateListView {
    private:
        std::vector<Model::CoordinateGroup> groups_;
        
    public:
        CoordinateListView();
        ~CoordinateListView();

        void setGroups(const std::vector<Model::CoordinateGroup>& groups);
        std::vector<Model::CoordinateGroup> getSelectedGroups() const;
    };

    class CoordinateDetailView {
    private:
        Model::CoordinateGroup group_;
        
    public:
        CoordinateDetailView();
        ~CoordinateDetailView();

        void setGroup(const Model::CoordinateGroup& group);
        const Model::CoordinateGroup& getGroup() const;
    };
}

namespace Controller {
    class CoordinateConverterController {
    private:
        std::unique_ptr<Model::CoordinateGroupRepository> repository_;
        
    public:
        CoordinateConverterController();
        ~CoordinateConverterController();

        void onCreate(const std::string& type, double x, double y, double r, double theta, const std::string& label);
        void onUpdate(int id, const std::string& type, double x, double y, double r, double theta, const std::string& label);
        void onDelete(int id);
        std::vector<Model::CoordinateGroup> onViewAll();
        std::vector<Model::CoordinateGroup> onViewByLabel(const std::string& label);
    };
}