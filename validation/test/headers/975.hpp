#include <string>
#include <vector>
#include <memory>
#include <ctime>

// Forward declarations to resolve cross-namespace dependencies
namespace Model {
    class Coordinate;
    class CartesianCoordinate;
    class PolarCoordinate;
    class CoordinateGroup;
    class CoordinateGroupRepository;
}

namespace View {
    class CoordinateConverterView;
}

namespace Controller {
    class CoordinateConverterController;
}

// ============================================================
// Namespace: Model
// ============================================================
namespace Model {

    // Base coordinate class (abstract)
    class Coordinate {
    public:
        virtual ~Coordinate() = default;
        virtual std::string toString() const = 0;
    };

    // Cartesian coordinate: (x, y)
    class CartesianCoordinate : public Coordinate {
    private:
        double x_;
        double y_;

    public:
        CartesianCoordinate(double x, double y);
        double getX() const;
        double getY() const;
        void setX(double x);
        void setY(double y);
        std::string toString() const override;
    };

    // Polar coordinate: (r, θ) in radians
    class PolarCoordinate : public Coordinate {
    private:
        double r_;
        double theta_; // in radians

    public:
        PolarCoordinate(double r, double theta);
        double getR() const;
        double getTheta() const;
        void setR(double r);
        void setTheta(double theta);
        std::string toString() const override;
    };

    // CoordinateGroup: holds one Cartesian and one Polar coordinate, plus metadata
    class CoordinateGroup {
    private:
        int id_;
        std::string label_;
        time_t timestamp_;
        std::unique_ptr<CartesianCoordinate> cartesian_;
        std::unique_ptr<PolarCoordinate> polar_;

    public:
        CoordinateGroup(int id, const std::string& label, time_t timestamp,
                        std::unique_ptr<CartesianCoordinate> cartesian,
                        std::unique_ptr<PolarCoordinate> polar);
        int getId() const;
        void setId(int id);
        std::string getLabel() const;
        void setLabel(const std::string& label);
        time_t getTimestamp() const;
        CartesianCoordinate* getCartesian();
        PolarCoordinate* getPolar();
        void setCartesian(std::unique_ptr<CartesianCoordinate> cartesian);
        void setPolar(std::unique_ptr<PolarCoordinate> polar);
    };

    // Repository interface for coordinate group persistence
    class CoordinateGroupRepository {
    public:
        virtual ~CoordinateGroupRepository() = default;
        virtual void save(CoordinateGroup& group) = 0;
        virtual std::vector<CoordinateGroup> findAll() = 0;
        virtual CoordinateGroup* findByLabel(const std::string& label) = 0;
        virtual void remove(int id) = 0;
    };

} // namespace Model


// ============================================================
// Namespace: View
// ============================================================
namespace View {

    // Abstract view interface (Swing-based UI)
    class CoordinateConverterView {
    public:
        virtual ~CoordinateConverterView() = default;

        // Input methods
        virtual void showInputForm(bool isCartesian) = 0;
        virtual std::string getLabelInput() = 0;
        virtual double getXInput() = 0;
        virtual double getYInput() = 0;
        virtual double getRInput() = 0;
        virtual double getThetaInput() = 0;

        // Output methods
        virtual void displayCoordinateGroup(const Model::CoordinateGroup& group) = 0;
        virtual void displayAllGroups(const std::vector<Model::CoordinateGroup>& groups) = 0;
        virtual void showMessage(const std::string& message) = 0;

        // Selection
        virtual int getSelectedGroupId() = 0;
    };

} // namespace View


// ============================================================
// Namespace: Controller
// ============================================================
namespace Controller {

    // Main controller orchestrating coordinate conversion and CRUD operations
    class CoordinateConverterController {
    private:
        std::unique_ptr<Model::CoordinateGroupRepository> repository_;
        View::CoordinateConverterView* view_;

    public:
        CoordinateConverterController(std::unique_ptr<Model::CoordinateGroupRepository> repository,
                                      View::CoordinateConverterView* view);
        ~CoordinateConverterController();

        // Coordinate conversion
        void convertAndCreateCartesian(double x, double y, const std::string& label);
        void convertAndCreatePolar(double r, double theta, const std::string& label);

        // CRUD operations
        void saveCoordinateGroup(Model::CoordinateGroup& group);
        void viewAllGroups();
        void findGroupByLabel(const std::string& label);
        void updateGroup(int id, const std::string& newLabel,
                         std::unique_ptr<Model::CartesianCoordinate> cartesian,
                         std::unique_ptr<Model::PolarCoordinate> polar);
        void deleteGroup(int id);

        // Utility
        Model::CartesianCoordinate* toCartesian(const Model::PolarCoordinate& polar);
        Model::PolarCoordinate* toPolar(const Model::CartesianCoordinate& cartesian);
    };

} // namespace Controller