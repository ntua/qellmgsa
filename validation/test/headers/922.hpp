#include <string>
#include <vector>
#include <memory>
#include <chrono>

namespace Data {
    class CoordinateGroupEntity;
}

namespace Business {
    class CoordinateConverterService;
    class CoordinateGroupManager;
}

namespace Presentation {
    class MainFrame;
    class CoordinateGroupForm;
    class CoordinateGroupListViewer;
}

// ============================================================================
// DATA LAYER
// ============================================================================

namespace Data {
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
}

// ============================================================================
// BUSINESS LAYER
// ============================================================================

namespace Business {
    class CoordinateConverterService {
    public:
        CoordinateConverterService();
        virtual ~CoordinateConverterService();

        // Conversion methods
        void cartesianToPolar(double x, double y, double& r, double& theta) const;
        void polarToCartesian(double r, double theta, double& x, double& y) const;

        // Validation
        bool isValidCartesian(double x, double y) const;
        bool isValidPolar(double r, double theta) const;
    };

    class CoordinateGroupManager {
    public:
        CoordinateGroupManager();
        virtual ~CoordinateGroupManager();

        // Dependency injection
        void setRepository(Data::ICoordinateGroupRepository* repository);
        void setConverter(Business::CoordinateConverterService* converter);

        // CRUD operations
        bool createGroup(const std::string& label, 
                         const std::string& sourceType,
                         double coord1, double coord2);

        bool modifyGroup(int id,
                         const std::string& newLabel,
                         const std::string& sourceType,
                         double coord1, double coord2);

        bool deleteGroup(int id);
        std::vector<Data::CoordinateGroupEntity> getAllGroups() const;
        std::vector<Data::CoordinateGroupEntity> getGroupsByLabel(const std::string& label) const;

    private:
        Data::ICoordinateGroupRepository* repository_;
        Business::CoordinateConverterService* converter_;

        bool validateAndConvert(const std::string& sourceType,
                                double coord1, double coord2,
                                Data::CoordinateGroupEntity& entity) const;
    };
}

// ============================================================================
// PRESENTATION LAYER
// ============================================================================

namespace Presentation {
    class MainFrame {
    public:
        MainFrame();
        virtual ~MainFrame();

        void setManager(Business::CoordinateGroupManager* manager);

        // UI event handlers (declarations only)
        void onCreateButtonClicked();
        void onModifyButtonClicked();
        void onViewAllButtonClicked();
        void onViewByLabelButtonClicked();
        void onDeleteButtonClicked();

    private:
        Business::CoordinateGroupManager* manager_;
    };

    class CoordinateGroupForm {
    public:
        CoordinateGroupForm();
        virtual ~CoordinateGroupForm();

        void setManager(Business::CoordinateGroupManager* manager);

        // UI event handlers (declarations only)
        void onSubmitButtonClicked();
        void onCancelButtonClicked();

    private:
        Business::CoordinateGroupManager* manager_;
        std::string selectedLabel_;
        int selectedId_;
    };

    class CoordinateGroupListViewer {
    public:
        CoordinateGroupListViewer();
        virtual ~CoordinateGroupListViewer();

        void displayGroups(const std::vector<Data::CoordinateGroupEntity>& groups);
        void displaySingleGroup(const Data::CoordinateGroupEntity& group);

    private:
        std::string formatGroup(const Data::CoordinateGroupEntity& group) const;
    };
}