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
    class ClientCoordinateConverter;
    class MainWindow;
}

// Data Tier
namespace Data {
    using Timestamp = std::chrono::system_clock::time_point;

    class CoordinateGroupEntity {
    public:
        int id;
        Timestamp timestamp;
        std::string label;
        double polarR;
        double polarTheta; // in radians
        double cartesianX;
        double cartesianY;

        CoordinateGroupEntity();
        ~CoordinateGroupEntity();

    private:
        // Utility methods for internal use
        void normalizePolarAngle();
    };

    class CoordinateGroupRepository {
    public:
        virtual ~CoordinateGroupRepository() = default;
        virtual bool insert(const CoordinateGroupEntity& group) = 0;
        virtual bool update(const CoordinateGroupEntity& group) = 0;
        virtual bool remove(int id) = 0;
        virtual std::vector<CoordinateGroupEntity> getAll() const = 0;
        virtual std::vector<CoordinateGroupEntity> getByLabel(const std::string& label) const = 0;
        virtual CoordinateGroupEntity getById(int id) const = 0;

    protected:
        CoordinateGroupRepository() = default;
    };
}

// Business Tier
namespace Business {
    class CartesianCoordinate {
    public:
        double x;
        double y;

        CartesianCoordinate(double xVal = 0.0, double yVal = 0.0);
        ~CartesianCoordinate();
    };

    class PolarCoordinate {
    public:
        double r;
        double theta; // in radians

        PolarCoordinate(double rVal = 0.0, double thetaVal = 0.0);
        ~PolarCoordinate();

    private:
        void normalizeAngle();
    };

    class CoordinateConverter {
    public:
        static PolarCoordinate cartesianToPolar(const CartesianCoordinate& cart);
        static CartesianCoordinate polarToCartesian(const PolarCoordinate& pol);

    private:
        CoordinateConverter() = default;
        ~CoordinateConverter();
    };

    class CoordinateGroup {
    public:
        int id;
        Timestamp timestamp;
        std::string label;
        CartesianCoordinate cartesian;
        PolarCoordinate polar;

        CoordinateGroup();
        ~CoordinateGroup();

    private:
        void updateFromCartesian();
        void updateFromPolar();
    };

    class CoordinateGroupService {
    public:
        virtual ~CoordinateGroupService() = default;
        virtual bool create(const std::string& label, const CartesianCoordinate& cart) = 0;
        virtual bool create(const std::string& label, const PolarCoordinate& pol) = 0;
        virtual bool modify(int id, const std::string& newLabel, const CartesianCoordinate& cart) = 0;
        virtual bool modify(int id, const std::string& newLabel, const PolarCoordinate& pol) = 0;
        virtual bool remove(int id) = 0;
        virtual std::vector<CoordinateGroup> getAll() const = 0;
        virtual std::vector<CoordinateGroup> getByLabel(const std::string& label) const = 0;
        virtual CoordinateGroup getById(int id) const = 0;

    protected:
        CoordinateGroupService() = default;
    };

    class InMemoryCoordinateGroupRepository : public Data::CoordinateGroupRepository {
    public:
        InMemoryCoordinateGroupRepository();
        ~InMemoryCoordinateGroupRepository();

        bool insert(const Data::CoordinateGroupEntity& group) override;
        bool update(const Data::CoordinateGroupEntity& group) override;
        bool remove(int id) override;
        std::vector<Data::CoordinateGroupEntity> getAll() const override;
        std::vector<Data::CoordinateGroupEntity> getByLabel(const std::string& label) const override;
        Data::CoordinateGroupEntity getById(int id) const override;

    private:
        std::vector<Data::CoordinateGroupEntity> groups_;
        int nextId_;
    };

    class DatabaseCoordinateGroupRepository : public Data::CoordinateGroupRepository {
    public:
        DatabaseCoordinateGroupRepository();
        ~DatabaseCoordinateGroupRepository();

        bool insert(const Data::CoordinateGroupEntity& group) override;
        bool update(const Data::CoordinateGroupEntity& group) override;
        bool remove(int id) override;
        std::vector<Data::CoordinateGroupEntity> getAll() const override;
        std::vector<Data::CoordinateGroupEntity> getByLabel(const std::string& label) const override;
        Data::CoordinateGroupEntity getById(int id) const override;

    private:
        // Placeholder for database connection handle
        void* dbHandle_;
    };

    class SimpleCoordinateGroupService : public CoordinateGroupService {
    public:
        explicit SimpleCoordinateGroupService(std::shared_ptr<Data::CoordinateGroupRepository> repository);
        ~SimpleCoordinateGroupService();

        bool create(const std::string& label, const CartesianCoordinate& cart) override;
        bool create(const std::string& label, const PolarCoordinate& pol) override;
        bool modify(int id, const std::string& newLabel, const CartesianCoordinate& cart) override;
        bool modify(int id, const std::string& newLabel, const PolarCoordinate& pol) override;
        bool remove(int id) override;
        std::vector<CoordinateGroup> getAll() const override;
        std::vector<CoordinateGroup> getByLabel(const std::string& label) const override;
        CoordinateGroup getById(int id) const override;

    private:
        std::shared_ptr<Data::CoordinateGroupRepository> repository_;
    };
}

// Presentation Tier
namespace Presentation {
    class MainWindow {
    public:
        MainWindow();
        ~MainWindow();

        void show();
        void refreshAllGroupsView();
        void refreshGroupByLabelView(const std::string& label);

    private:
        Business::CoordinateGroupService* service_;
        // Placeholder for UI components
        void* uiContainer_;
    };

    class ClientCoordinateConverter {
    public:
        static int main(int argc, char* argv[]);
        static std::unique_ptr<MainWindow> createMainWindow();

    private:
        ClientCoordinateConverter() = default;
        ~ClientCoordinateConverter();
    };
}