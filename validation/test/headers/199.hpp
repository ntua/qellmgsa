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
    class CoordinateInputPanel;
    class CoordinateListPanel;
}

// ===========================================================================
// Data Tier - Responsible for database access and persistence
// ===========================================================================
namespace Data {

    class CoordinateGroupEntity {
    public:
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

    private:
        int id_;
        std::string timestamp_;
        std::string label_;
        double polarR_;
        double polarTheta_;
        double cartesianX_;
        double cartesianY_;
    };

    class DatabaseConnection {
    public:
        DatabaseConnection();
        ~DatabaseConnection();

        bool connect(const std::string& host, int port, const std::string& database,
                     const std::string& username, const std::string& password);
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
        DatabaseConnection* dbConnection_;
    };

} // namespace Data

// ===========================================================================
// Business Tier - Responsible for business logic and coordinate conversion
// ===========================================================================
namespace Business {

    class CoordinateGroupModel {
    public:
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

        std::string getSourceType() const;
        void setSourceType(const std::string& sourceType);

    private:
        int id_;
        std::string timestamp_;
        std::string label_;
        double polarR_;
        double polarTheta_;
        double cartesianX_;
        double cartesianY_;
        std::string sourceType_; // "Cartesian" or "Polar"
    };

    class CoordinateConverter {
    public:
        static void cartesianToPolar(double x, double y, double& r, double& theta);
        static void polarToCartesian(double r, double theta, double& x, double& y);
    };

    class ValidationResult {
    public:
        bool isValid() const;
        void setValid(bool valid);

        std::string getErrorMessage() const;
        void setErrorMessage(const std::string& message);

    private:
        bool valid_;
        std::string errorMessage_;
    };

    class InputValidator {
    public:
        static ValidationResult validateCoordinateInput(const std::string& sourceType,
                                                        const std::string& value1,
                                                        const std::string& value2,
                                                        const std::string& label);
    };

    class CoordinateGroupService {
    public:
        CoordinateGroupService(Data::CoordinateGroupRepository* repository);
        ~CoordinateGroupService();

        bool createCoordinateGroup(const std::string& sourceType,
                                   double value1, double value2,
                                   const std::string& label);

        bool modifyCoordinateGroup(int id,
                                   const std::string& sourceType,
                                   double value1, double value2,
                                   const std::string& newLabel);

        bool deleteCoordinateGroup(int id);

        std::vector<CoordinateGroupModel> getAllCoordinateGroups() const;

        std::vector<CoordinateGroupModel> getCoordinateGroupsByLabel(const std::string& label) const;

        CoordinateGroupModel getCoordinateGroupById(int id) const;

    private:
        Data::CoordinateGroupRepository* repository_;

        CoordinateGroupModel entityToModel(const Data::CoordinateGroupEntity& entity) const;
        Data::CoordinateGroupEntity modelToEntity(const CoordinateGroupModel& model) const;
    };

} // namespace Business

// ===========================================================================
// Presentation Tier - Responsible for the GUI and user interaction
// ===========================================================================
namespace Presentation {

    class CoordinateInputPanel {
    public:
        CoordinateInputPanel();
        ~CoordinateInputPanel();

        std::string getSelectedCoordinateType() const;
        void setSelectedCoordinateType(const std::string& type);

        std::string getValue1Text() const;
        void setValue1Text(const std::string& text);

        std::string getValue2Text() const;
        void setValue2Text(const std::string& text);

        std::string getLabelText() const;
        void setLabelText(const std::string& text);

        void clearFields();
        void updateFieldLabels(const std::string& coordinateType);

    private:
        std::string selectedCoordinateType_;
        std::string value1Text_;
        std::string value2Text_;
        std::string labelText_;
    };

    class CoordinateListPanel {
    public:
        CoordinateListPanel();
        ~CoordinateListPanel();

        void displayCoordinateGroups(const std::vector<Business::CoordinateGroupModel>& groups);
        void clearList();

        int getSelectedGroupId() const;
        Business::CoordinateGroupModel getSelectedGroup() const;
        bool hasSelection() const;

    private:
        std::vector<Business::CoordinateGroupModel> displayedGroups_;
        int selectedIndex_;
    };

    class SearchPanel {
    public:
        SearchPanel();
        ~SearchPanel();

        std::string getSearchLabel() const;
        void setSearchLabel(const std::string& label);
        void clearSearchField();

    private:
        std::string searchLabel_;
    };

    class MessageDisplay {
    public:
        static void showErrorMessage(const std::string& title, const std::string& message);
        static void showInfoMessage(const std::string& title, const std::string& message);
        static bool showConfirmDialog(const std::string& title, const std::string& message);
    };

    class MainWindow {
    public:
        MainWindow(Business::CoordinateGroupService* service);
        ~MainWindow();

        void initialize();
        void show();
        void close();

    private:
        Business::CoordinateGroupService* coordinateGroupService_;
        CoordinateInputPanel* inputPanel_;
        CoordinateListPanel* listPanel_;
        SearchPanel* searchPanel_;

        void onAddButtonClicked();
        void onUpdateButtonClicked();
        void onDeleteButtonClicked();
        void onViewAllButtonClicked();
        void onFindByLabelButtonClicked();
        void onCoordinateTypeChanged();
        void onListSelectionChanged();
        void refreshCoordinateList();
    };

    class ApplicationLauncher {
    public:
        ApplicationLauncher();
        ~ApplicationLauncher();

        void run();

    private:
        Data::DatabaseConnection* dbConnection_;
        Data::CoordinateGroupRepository* repository_;
        Business::CoordinateGroupService* service_;
        MainWindow* mainWindow_;

        void initializeDataLayer();
        void initializeBusinessLayer();
        void initializePresentationLayer();
        void shutdown();
    };

} // namespace Presentation

#endif // DCC_APPLICATION_H