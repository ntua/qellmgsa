#ifndef DCC_APPLICATION_H
#define DCC_APPLICATION_H

#include <string>
#include <vector>
#include <ctime>

// Forward declarations for cross-namespace dependencies
namespace Data {
    class CoordinateGroupEntity;
    class DatabaseConnection;
    class CoordinateGroupRepository;
}

namespace Business {
    class CoordinateGroupDTO;
    class CoordinateConverter;
    class CoordinateGroupService;
}

namespace Presentation {
    class MainWindow;
    class CoordinateGroupForm;
    class CoordinateGroupListView;
}

// ===========================================================================
// Data Tier (Persistence / Data Access Layer)
// ===========================================================================
namespace Data {

    // Entity class representing a coordinate group row in the database
    class CoordinateGroupEntity {
    public:
        int getId() const;
        void setId(int id);

        std::string getTimestamp() const;
        void setTimestamp(const std::string& timestamp);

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

    private:
        int id_;
        std::string timestamp_;
        std::string label_;
        double x_;
        double y_;
        double r_;
        double theta_;
    };

    // Manages the TCP/IP connection to the MySQL database
    class DatabaseConnection {
    public:
        DatabaseConnection();
        ~DatabaseConnection();

        bool connect(const std::string& host, int port,
                     const std::string& database,
                     const std::string& username,
                     const std::string& password);
        void disconnect();
        bool isConnected() const;

    private:
        std::string host_;
        int port_;
        std::string database_;
        std::string username_;
        std::string password_;
        bool connected_;
    };

    // Repository / DAO for CRUD operations on CoordinateGroupEntity
    class CoordinateGroupRepository {
    public:
        CoordinateGroupRepository(DatabaseConnection* connection);
        ~CoordinateGroupRepository();

        bool insert(const CoordinateGroupEntity& entity);
        bool update(const CoordinateGroupEntity& entity);
        bool deleteById(int id);
        CoordinateGroupEntity findById(int id) const;
        std::vector<CoordinateGroupEntity> findAll() const;
        std::vector<CoordinateGroupEntity> findByLabel(const std::string& label) const;

    private:
        DatabaseConnection* connection_;
    };

} // namespace Data

// ===========================================================================
// Business Tier (Logic / Service Layer)
// ===========================================================================
namespace Business {

    // Data Transfer Object used between Presentation and Business tiers
    class CoordinateGroupDTO {
    public:
        int getId() const;
        void setId(int id);

        std::string getTimestamp() const;
        void setTimestamp(const std::string& timestamp);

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

        std::string getSourceType() const;
        void setSourceType(const std::string& sourceType);

    private:
        int id_;
        std::string timestamp_;
        std::string label_;
        double x_;
        double y_;
        double r_;
        double theta_;
        std::string sourceType_; // "Cartesian" or "Polar"
    };

    // Utility class that performs conversions between Cartesian and Polar
    class CoordinateConverter {
    public:
        static void cartesianToPolar(double x, double y, double& r, double& theta);
        static void polarToCartesian(double r, double theta, double& x, double& y);
    };

    // Service class encapsulating all business logic and use cases
    class CoordinateGroupService {
    public:
        CoordinateGroupService(Data::CoordinateGroupRepository* repository);
        ~CoordinateGroupService();

        bool createCoordinateGroup(const CoordinateGroupDTO& dto);
        bool modifyCoordinateGroup(const CoordinateGroupDTO& dto);
        bool deleteCoordinateGroup(int id);
        std::vector<CoordinateGroupDTO> viewAllCoordinateGroups() const;
        std::vector<CoordinateGroupDTO> viewCoordinateGroupsByLabel(const std::string& label) const;
        CoordinateGroupDTO getCoordinateGroupById(int id) const;

    private:
        Data::CoordinateGroupRepository* repository_;

        CoordinateGroupDTO entityToDTO(const Data::CoordinateGroupEntity& entity) const;
        Data::CoordinateGroupEntity dtoToEntity(const CoordinateGroupDTO& dto) const;
        bool validateInput(const CoordinateGroupDTO& dto) const;
    };

} // namespace Business

// ===========================================================================
// Presentation Tier (GUI / User Interface Layer)
// ===========================================================================
namespace Presentation {

    // Form component for inputting / editing coordinate group data
    class CoordinateGroupForm {
    public:
        CoordinateGroupForm();
        ~CoordinateGroupForm();

        void setSourceType(const std::string& type);
        std::string getSourceType() const;

        void setLabel(const std::string& label);
        std::string getLabel() const;

        void setXValue(double x);
        double getXValue() const;

        void setYValue(double y);
        double getYValue() const;

        void setRValue(double r);
        double getRValue() const;

        void setThetaValue(double theta);
        double getThetaValue() const;

        void clearFields();
        bool validateFields() const;

    private:
        std::string sourceType_;
        std::string label_;
        double xValue_;
        double yValue_;
        double rValue_;
        double thetaValue_;
    };

    // List view component for displaying coordinate groups
    class CoordinateGroupListView {
    public:
        CoordinateGroupListView();
        ~CoordinateGroupListView();

        void displayGroups(const std::vector<Business::CoordinateGroupDTO>& groups);
        void clearList();
        int getSelectedGroupId() const;
        Business::CoordinateGroupDTO getSelectedGroup() const;
        bool hasSelection() const;

    private:
        std::vector<Business::CoordinateGroupDTO> displayedGroups_;
        int selectedIndex_;
    };

    // Main application window that orchestrates all UI components
    class MainWindow {
    public:
        MainWindow(Business::CoordinateGroupService* service);
        ~MainWindow();

        void initialize();
        void show();

        // Event handlers for user actions
        void onAddButtonClicked();
        void onUpdateButtonClicked();
        void onDeleteButtonClicked();
        void onViewAllButtonClicked();
        void onFindByLabelButtonClicked();

    private:
        Business::CoordinateGroupService* service_;
        CoordinateGroupForm* form_;
        CoordinateGroupListView* listView_;

        void displayErrorMessage(const std::string& message);
        void displaySuccessMessage(const std::string& message);
        void refreshList();
    };

} // namespace Presentation

#endif // DCC_APPLICATION_H
