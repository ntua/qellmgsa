#include <string>
#include <vector>
#include <memory>
#include <chrono>

namespace Data {
    class CoordinateGroupEntity;
}

namespace Business {
    class CoordinateConverter;
    class CoordinateGroupService;
}

namespace Presentation {
    class MainFrame;
    class CoordinateGroupForm;
}

// ============================================================================
// Data Tier
// ============================================================================

namespace Data {
    // Forward declarations for cross-namespace dependencies
    class CoordinateGroupEntity;

    class CoordinateGroupEntity {
    public:
        int id;
        std::chrono::system_clock::time_point timestamp;
        std::string label;
        double cartesianX;
        double cartesianY;
        double polarR;
        double polarTheta;

        CoordinateGroupEntity();
        virtual ~CoordinateGroupEntity();

        // Getters and setters
        int getId() const;
        void setId(int value);

        std::chrono::system_clock::time_point getTimestamp() const;
        void setTimestamp(const std::chrono::system_clock::time_point& value);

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
    };

    class CoordinateGroupRepository {
    public:
        virtual ~CoordinateGroupRepository();

        virtual void insert(const std::shared_ptr<CoordinateGroupEntity>& entity) = 0;
        virtual void update(const std::shared_ptr<CoordinateGroupEntity>& entity) = 0;
        virtual void remove(int id) = 0;
        virtual std::vector<std::shared_ptr<CoordinateGroupEntity>> findAll() = 0;
        virtual std::vector<std::shared_ptr<CoordinateGroupEntity>> findByLabel(const std::string& label) = 0;
        virtual std::shared_ptr<CoordinateGroupEntity> findById(int id) = 0;
    };
}

// ============================================================================
// Business Tier
// ============================================================================

namespace Business {
    // Forward declarations for cross-namespace dependencies
    class CoordinateGroupService;

    class CoordinateConverter {
    public:
        virtual ~CoordinateConverter();

        // Cartesian to Polar conversion
        static void cartesianToPolar(double x, double y, double& r, double& theta);

        // Polar to Cartesian conversion
        static void polarToCartesian(double r, double theta, double& x, double& y);
    };

    class CoordinateGroupService {
    public:
        virtual ~CoordinateGroupService();

        // CRUD operations
        void create(const std::string& label, const std::string& sourceType,
                    double val1, double val2);

        void update(int id, const std::string& label,
                    const std::string& sourceType, double val1, double val2);

        void remove(int id);

        std::vector<std::shared_ptr<Data::CoordinateGroupEntity>> getAll();

        std::vector<std::shared_ptr<Data::CoordinateGroupEntity>> getByLabel(const std::string& label);

        // Dependency injection
        void setRepository(std::unique_ptr<Data::CoordinateGroupRepository> repository);
    private:
        std::unique_ptr<Data::CoordinateGroupRepository> repository;
    };
}

// ============================================================================
// Presentation Tier
// ============================================================================

namespace Presentation {
    // Forward declarations for cross-namespace dependencies
    class MainFrame;
    class CoordinateGroupForm;

    class MainFrame {
    public:
        virtual ~MainFrame();

        void show();
        void hide();

        // Event handlers (to be connected to GUI events)
        virtual void onCreateCoordinateGroup();
        virtual void onModifyCoordinateGroup();
        virtual void onViewAllCoordinateGroups();
        virtual void onViewByLabel(const std::string& label);
        virtual void onDeleteCoordinateGroup();

    private:
        Business::CoordinateGroupService* service;
    };

    class CoordinateGroupForm {
    public:
        virtual ~CoordinateGroupForm();

        void setService(Business::CoordinateGroupService* service);
        void showCreateForm();
        void showModifyForm(int id);
        void showViewAllForm(const std::vector<std::shared_ptr<Data::CoordinateGroupEntity>>& groups);
        void showFindByLabelForm(const std::vector<std::shared_ptr<Data::CoordinateGroupEntity>>& groups);

        // UI event handlers
        virtual void onAdd();
        virtual void onUpdate();
        virtual void onDelete();

    private:
        Business::CoordinateGroupService* service;
        std::vector<std::shared_ptr<Data::CoordinateGroupEntity>> currentGroups;
    };
}