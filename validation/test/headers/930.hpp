#include <string>
#include <vector>
#include <ctime>
#include <memory>

// Forward declarations to resolve cross-namespace dependencies
namespace Data {
    class CoordinateGroupEntity;
}
namespace Business {
    class CoordinateGroup;
}
namespace Presentation {
    class CoordinateConverterUI;
}

// ==================== DATA LAYER ====================
namespace Data {

    // Entity representing a coordinate group in the database
    class CoordinateGroupEntity {
    public:
        int id;
        std::time_t timestamp;
        std::string label;
        double polar_r;
        double polar_theta;  // in radians
        double cartesian_x;
        double cartesian_y;

        CoordinateGroupEntity();
        ~CoordinateGroupEntity();

        // Getters and setters
        int getId() const;
        void setId(int value);

        std::time_t getTimestamp() const;
        void setTimestamp(std::time_t value);

        const std::string& getLabel() const;
        void setLabel(const std::string& value);

        double getPolarR() const;
        void setPolarR(double value);

        double getPolarTheta() const;
        void setPolarTheta(double value);

        double getCartesianX() const;
        void setCartesianX(double value);

        double getCartesianY() const;
        void setCartesianY(double value);
    };

    // Repository interface for database operations
    class ICoordinateGroupRepository {
    public:
        virtual ~ICoordinateGroupRepository() = default;

        virtual void insert(const CoordinateGroupEntity& entity) = 0;
        virtual void update(const CoordinateGroupEntity& entity) = 0;
        virtual void remove(int id) = 0;
        virtual std::vector<CoordinateGroupEntity> findAll() const = 0;
        virtual std::vector<CoordinateGroupEntity> findByLabel(const std::string& label) const = 0;
        virtual CoordinateGroupEntity findById(int id) const = 0;
    };

    // Concrete database repository implementation (forward declaration only)
    class MySQLCoordinateGroupRepository : public ICoordinateGroupRepository {
    public:
        void insert(const CoordinateGroupEntity& entity) override;
        void update(const CoordinateGroupEntity& entity) override;
        void remove(int id) override;
        std::vector<CoordinateGroupEntity> findAll() const override;
        std::vector<CoordinateGroupEntity> findByLabel(const std::string& label) const override;
        CoordinateGroupEntity findById(int id) const override;
    };

}

// ==================== BUSINESS LAYER ====================
namespace Business {

    // Value object for coordinate pair (Cartesian)
    class CartesianCoordinate {
    public:
        double x;
        double y;

        CartesianCoordinate();
        CartesianCoordinate(double x, double y);
        ~CartesianCoordinate();

        // Conversion to Polar
        void toPolar(double& r, double& theta) const;
    };

    // Value object for coordinate pair (Polar)
    class PolarCoordinate {
    public:
        double r;
        double theta;  // in radians

        PolarCoordinate();
        PolarCoordinate(double r, double theta);
        ~PolarCoordinate();

        // Conversion to Cartesian
        void toCartesian(double& x, double& y) const;
    };

    // Business entity representing a coordinate group (aggregation of both formats)
    class CoordinateGroup {
    public:
        int id;
        std::time_t timestamp;
        std::string label;
        CartesianCoordinate cartesian;
        PolarCoordinate polar;

        CoordinateGroup();
        CoordinateGroup(const Data::CoordinateGroupEntity& entity);
        ~CoordinateGroup();

        // Factory methods
        static CoordinateGroup fromCartesian(const std::string& label, double x, double y);
        static CoordinateGroup fromPolar(const std::string& label, double r, double theta);

        // Update methods
        void updateFromCartesian(double x, double y);
        void updateFromPolar(double r, double theta);

        // Getters
        int getId() const;
        void setId(int value);

        std::time_t getTimestamp() const;
        void setTimestamp(std::time_t value);

        const std::string& getLabel() const;
        void setLabel(const std::string& value);

        const CartesianCoordinate& getCartesian() const;
        void setCartesian(const CartesianCoordinate& value);

        const PolarCoordinate& getPolar() const;
        void setPolar(const PolarCoordinate& value);

        // Conversion helper
        Data::CoordinateGroupEntity toEntity() const;
    };

    // Service class for coordinate group operations
    class CoordinateGroupService {
    public:
        CoordinateGroupService();
        ~CoordinateGroupService();

        // Use case methods
        void create(const std::string& label, const CartesianCoordinate& cartesian);
        void create(const std::string& label, const PolarCoordinate& polar);

        void modify(int id, const std::string& newLabel, const CartesianCoordinate& cartesian);
        void modify(int id, const std::string& newLabel, const PolarCoordinate& polar);

        std::vector<CoordinateGroup> viewAll() const;
        std::vector<CoordinateGroup> viewByLabel(const std::string& label) const;

        void deleteById(int id);

    private:
        // Repository dependency (injected)
        std::unique_ptr<Data::ICoordinateGroupRepository> repository;
    };

}

// ==================== PRESENTATION LAYER ====================
namespace Presentation {

    // UI model for coordinate group input (used by GUI)
    class CoordinateGroupFormModel {
    public:
        std::string label;
        std::string sourceType; // "Cartesian" or "Polar"
        double x, y;
        double r, theta;

        CoordinateGroupFormModel();
        ~CoordinateGroupFormModel();

        bool isValid() const;
    };

    // UI model for displaying coordinate groups
    class CoordinateGroupDisplayModel {
    public:
        std::vector<Business::CoordinateGroup> groups;

        CoordinateGroupDisplayModel();
        ~CoordinateGroupDisplayModel();

        void add(const Business::CoordinateGroup& group);
        void clear();
    };

    // Main UI controller class (manages GUI interactions)
    class CoordinateConverterUI {
    public:
        CoordinateConverterUI();
        ~CoordinateConverterUI();

        // UI event handlers (called by GUI framework)
        void onCreateButtonClicked();
        void onUpdateButtonClicked();
        void onViewAllButtonClicked();
        void onViewByLabelButtonClicked();
        void onDeleteButtonClicked();

    private:
        Business::CoordinateGroupService service;
        CoordinateGroupFormModel formModel;
        CoordinateGroupDisplayModel displayModel;

        // Helper methods
        void validateAndConvertFormToBusinessObject(Business::CoordinateGroup& group);
    };

}