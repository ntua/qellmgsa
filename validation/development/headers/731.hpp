#ifndef DCC_APPLICATION_H
#define DCC_APPLICATION_H

#include <string>
#include <vector>
#include <memory>
#include <ctime>

// Forward declarations for cross-namespace dependencies
namespace Data {
    class DataCoordinateGroup;
    class DataCoordinateRepository;
}

namespace Business {
    class BusinessCoordinateConverter;
    class BusinessCoordinateGroup;
    class BusinessCoordinateService;
}

namespace Presentation {
    class PresentationMainWindow;
    class PresentationCoordinateGroupForm;
    class PresentationCoordinateGroupTableModel;
    class PresentationCoordinateGroupController;
}

// Data Layer
namespace Data {

class DataCartesianCoordinate {
public:
    double x;
    double y;

    DataCartesianCoordinate(double x, double y);
};

class DataPolarCoordinate {
public:
    double r;
    double theta;

    DataPolarCoordinate(double r, double theta);
};

class DataCoordinateGroup {
public:
    int id;
    std::string label;
    std::time_t timestamp;
    DataCartesianCoordinate cartesian;
    DataPolarCoordinate polar;

    DataCoordinateGroup(int id, const std::string& label, std::time_t timestamp,
                       const DataCartesianCoordinate& cartesian, const DataPolarCoordinate& polar);
};

class DataCoordinateRepository {
public:
    virtual ~DataCoordinateRepository() = default;

    virtual int createCoordinateGroup(const DataCoordinateGroup& group) = 0;
    virtual std::unique_ptr<DataCoordinateGroup> getCoordinateGroupById(int id) = 0;
    virtual std::vector<DataCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label) = 0;
    virtual std::vector<DataCoordinateGroup> getAllCoordinateGroups() = 0;
    virtual bool updateCoordinateGroup(const DataCoordinateGroup& group) = 0;
    virtual bool deleteCoordinateGroup(int id) = 0;
};

class DataMySQLCoordinateRepository : public DataCoordinateRepository {
public:
    int createCoordinateGroup(const DataCoordinateGroup& group) override;
    std::unique_ptr<DataCoordinateGroup> getCoordinateGroupById(int id) override;
    std::vector<DataCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label) override;
    std::vector<DataCoordinateGroup> getAllCoordinateGroups() override;
    bool updateCoordinateGroup(const DataCoordinateGroup& group) override;
    bool deleteCoordinateGroup(int id) override;
};

}

// Business Layer
namespace Business {

class BusinessCoordinateConverter {
public:
    static Data::DataPolarCoordinate convertCartesianToPolar(const Data::DataCartesianCoordinate& cartesian);
    static Data::DataCartesianCoordinate convertPolarToCartesian(const Data::DataPolarCoordinate& polar);
};

class BusinessCoordinateGroup {
private:
    int id;
    std::string label;
    std::time_t timestamp;
    Data::DataCartesianCoordinate cartesian;
    Data::DataPolarCoordinate polar;

public:
    BusinessCoordinateGroup(int id, const std::string& label, std::time_t timestamp,
                          const Data::DataCartesianCoordinate& cartesian,
                          const Data::DataPolarCoordinate& polar);

    int getId() const;
    std::string getLabel() const;
    std::time_t getTimestamp() const;
    Data::DataCartesianCoordinate getCartesian() const;
    Data::DataPolarCoordinate getPolar() const;

    void setLabel(const std::string& newLabel);
    void setCartesian(const Data::DataCartesianCoordinate& newCartesian);
    void setPolar(const Data::DataPolarCoordinate& newPolar);
};

class BusinessCoordinateService {
private:
    Data::DataCoordinateRepository* repository;

public:
    explicit BusinessCoordinateService(Data::DataCoordinateRepository* repo);
    ~BusinessCoordinateService();

    int createCoordinateGroup(const std::string& label,
                            const Data::DataCartesianCoordinate& cartesian);
    int createCoordinateGroup(const std::string& label,
                            const Data::DataPolarCoordinate& polar);
    std::unique_ptr<BusinessCoordinateGroup> getCoordinateGroupById(int id);
    std::vector<BusinessCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
    std::vector<BusinessCoordinateGroup> getAllCoordinateGroups();
    bool updateCoordinateGroup(const BusinessCoordinateGroup& group);
    bool deleteCoordinateGroup(int id);
};

}

// Presentation Layer
namespace Presentation {

class PresentationCoordinateGroupForm {
public:
    void display();
    void clear();
    std::string getLabelInput() const;
    Data::DataCartesianCoordinate getCartesianInput() const;
    Data::DataPolarCoordinate getPolarInput() const;
    void setCoordinateGroup(const Business::BusinessCoordinateGroup& group);
};

class PresentationCoordinateGroupTableModel {
private:
    std::vector<Business::BusinessCoordinateGroup> coordinateGroups;

public:
    void setCoordinateGroups(const std::vector<Business::BusinessCoordinateGroup>& groups);
    int getRowCount() const;
    int getColumnCount() const;
    std::string getColumnName(int column) const;
    std::string getValueAt(int row, int column) const;
};

class PresentationCoordinateGroupController {
private:
    Business::BusinessCoordinateService* service;
    PresentationCoordinateGroupForm* form;
    PresentationCoordinateGroupTableModel* tableModel;
    PresentationMainWindow* mainWindow;

public:
    PresentationCoordinateGroupController(Business::BusinessCoordinateService* svc,
                                        PresentationCoordinateGroupForm* frm,
                                        PresentationCoordinateGroupTableModel* model,
                                        PresentationMainWindow* window);

    void createCoordinateGroup();
    void searchCoordinateGroupsByLabel();
    void loadAllCoordinateGroups();
    void updateCoordinateGroup();
    void deleteCoordinateGroup();
    void displayCoordinateGroupDetails(int id);
};

class PresentationMainWindow {
public:
    void show();
    void updateTable();
    void showMessage(const std::string& message);
    void showError(const std::string& error);
};

}

#endif // DCC_APPLICATION_H