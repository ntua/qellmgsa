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
    class CoordinateGroupModel;
    class CoordinateConverter;
    class CoordinateGroupService;
}

namespace Presentation {
    class MainWindow;
    class CoordinateGroupForm;
    class CoordinateGroupListView;
}

// ===========================================================================
// Data Tier - Responsible for database access and persistence
// ===========================================================================
namespace Data {

    class DatabaseConnection {
    private:
        std::string host;
        std::string port;
        std::string databaseName;
        std::string username;
        std::string password;
        bool connected;

    public:
        DatabaseConnection(const std::string& host, const std::string& port,
                           const std::string& databaseName,
                           const std::string& username, const std::string& password);
        ~DatabaseConnection();

        bool open();
        bool close();
        bool isConnected() const;
    };

    class CoordinateGroupEntity {
    private:
        int id;
        std::string timestamp;
        std::string label;
        double polarR;
        double polarTheta;
        double cartesianX;
        double cartesianY;

    public:
        CoordinateGroupEntity();
        ~CoordinateGroupEntity();

        int getId() const;
        void setId(int id);

        std::string getTimestamp() const;
        void setTimestamp(const std::string& timestamp);

        std::string getLabel() const;
        void setLabel(const std::string& label);

        double getPolarR() const;
        void setPolarR(double r);

        double getPolarTheta() const;
        void setPolarTheta(double theta);

        double getCartesianX() const;
        void setCartesianX(double x);

        double getCartesianY() const;
        void setCartesianY(double y);
    };

    class CoordinateGroupRepository {
    private:
        DatabaseConnection* dbConnection;

    public:
        CoordinateGroupRepository(DatabaseConnection* connection);
        ~CoordinateGroupRepository();

        bool insert(const CoordinateGroupEntity& entity);
        bool update(const CoordinateGroupEntity& entity);
        bool deleteById(int id);
        CoordinateGroupEntity findById(int id) const;
        std::vector<CoordinateGroupEntity> findAll() const;
        std::vector<CoordinateGroupEntity> findByLabel(const std::string& label) const;
    };

} // namespace Data

// ===========================================================================
// Business Tier - Responsible for business logic and coordinate conversion
// ===========================================================================
namespace Business {

    enum class CoordinateType {
        CARTESIAN,
        POLAR
    };

    class CoordinateGroupModel {
    private:
        int id;
        std::string timestamp;
        std::string label;
        double polarR;
        double polarTheta;
        double cartesianX;
        double cartesianY;

    public:
        CoordinateGroupModel();
        ~CoordinateGroupModel();

        int getId() const;
        void setId(int id);

        std::string getTimestamp() const;
        void setTimestamp(const std::string& timestamp);

        std::string getLabel() const;
        void setLabel(const std::string& label);

        double getPolarR() const;
        void setPolarR(double r);

        double getPolarTheta() const;
        void setPolarTheta(double theta);

        double getCartesianX() const;
        void setCartesianX(double x);

        double getCartesianY() const;
        void setCartesianY(double y);
    };

    class CoordinateConverter {
    public:
        CoordinateConverter();
        ~CoordinateConverter();

        void cartesianToPolar(double x, double y, double& r, double& theta) const;
        void polarToCartesian(double r, double theta, double& x, double& y) const;
    };

    class ValidationResult {
    private:
        bool valid;
        std::string errorMessage;

    public:
        ValidationResult();
        ValidationResult(bool valid, const std::string& errorMessage);
        ~ValidationResult();

        bool isValid() const;
        std::string getErrorMessage() const;
    };

    class CoordinateGroupService {
    private:
        Data::CoordinateGroupRepository* repository;
        CoordinateConverter* converter;

        CoordinateGroupModel entityToModel(const Data::CoordinateGroupEntity& entity) const;
        Data::CoordinateGroupEntity modelToEntity(const CoordinateGroupModel& model) const;

    public:
        CoordinateGroupService(Data::CoordinateGroupRepository* repository,
                               CoordinateConverter* converter);
        ~CoordinateGroupService();

        ValidationResult validateInput(const std::string& label, CoordinateType sourceType,
                                       double value1, double value2) const;

        bool createCoordinateGroup(const std::string& label, CoordinateType sourceType,
                                   double value1, double value2);

        bool modifyCoordinateGroup(int id, const std::string& newLabel,
                                   CoordinateType sourceType,
                                   double value1, double value2);

        bool deleteCoordinateGroup(int id);

        std::vector<CoordinateGroupModel> getAllCoordinateGroups() const;

        std::vector<CoordinateGroupModel> getCoordinateGroupsByLabel(const std::string& label) const;

        CoordinateGroupModel getCoordinateGroupById(int id) const;
    };

} // namespace Business

// ===========================================================================
// Presentation Tier - Responsible for the GUI and user interaction
// ===========================================================================
namespace Presentation {

    class CoordinateGroupForm {
    private:
        std::string selectedCoordinateType;
        std::string labelField;
        std::string value1Field;
        std::string value2Field;
        std::string searchLabelField;

    public:
        CoordinateGroupForm();
        ~CoordinateGroupForm();

        std::string getSelectedCoordinateType() const;
        void setSelectedCoordinateType(const std::string& type);

        std::string getLabelField() const;
        void setLabelField(const std::string& label);

        std::string getValue1Field() const;
        void setValue1Field(const std::string& value);

        std::string getValue2Field() const;
        void setValue2Field(const std::string& value);

        std::string getSearchLabelField() const;
        void setSearchLabelField(const std::string& label);

        void clearFields();
        bool validateFields() const;
    };

    class CoordinateGroupListView {
    private:
        std::vector<Business::CoordinateGroupModel> displayedGroups;
        int selectedIndex;

    public:
        CoordinateGroupListView();
        ~CoordinateGroupListView();

        void setDisplayedGroups(const std::vector<Business::CoordinateGroupModel>& groups);
        std::vector<Business::CoordinateGroupModel> getDisplayedGroups() const;

        int getSelectedIndex() const;
        void setSelectedIndex(int index);

        Business::CoordinateGroupModel getSelectedGroup() const;
        bool hasSelection() const;

        void clearList();
        void refreshList(const std::vector<Business::CoordinateGroupModel>& groups);
    };

    class ErrorDisplay {
    public:
        ErrorDisplay();
        ~ErrorDisplay();

        void showErrorMessage(const std::string& message);
        void showSuccessMessage(const std::string& message);
        void showInfoMessage(const std::string& message);
    };

    class MainWindow {
    private:
        Business::CoordinateGroupService* coordinateGroupService;
        CoordinateGroupForm* form;
        CoordinateGroupListView* listView;
        ErrorDisplay* errorDisplay;

    public:
        MainWindow(Business::CoordinateGroupService* service);
        ~MainWindow();

        void initialize();
        void show();
        void close();

        void onAddButtonClicked();
        void onUpdateButtonClicked();
        void onDeleteButtonClicked();
        void onViewAllButtonClicked();
        void onFindByLabelButtonClicked();
        void onListItemSelected(int index);

        void populateFormFromSelection();
        void refreshCoordinateGroupList();
    };

} // namespace Presentation

#endif // DCC_APPLICATION_H