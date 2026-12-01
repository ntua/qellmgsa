#ifndef DCC_APPLICATION_H
#define DCC_APPLICATION_H

#include <string>
#include <vector>
#include <memory>
#include <ctime>

// Forward declarations for cross-namespace dependencies
namespace Data {
    class DataCoordinateGroup;
    class DataDatabaseManager;
}

namespace Business {
    class BusinessCoordinateConverter;
    class BusinessCoordinateManager;
    class BusinessDatabaseService;
}

namespace Presentation {
    class PresentationMainWindow;
    class PresentationCoordinateGroupForm;
    class PresentationCoordinateGroupTableModel;
    class PresentationCoordinateGroupController;
}

// Data Layer
namespace Data {

class DataCoordinate {
public:
    virtual ~DataCoordinate() = default;
};

class DataCartesianCoordinate : public DataCoordinate {
public:
    double x;
    double y;

    DataCartesianCoordinate(double x, double y);
};

class DataPolarCoordinate : public DataCoordinate {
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
    std::unique_ptr<DataCartesianCoordinate> cartesian;
    std::unique_ptr<DataPolarCoordinate> polar;

    DataCoordinateGroup(int id, const std::string& label, std::time_t timestamp,
                       std::unique_ptr<DataCartesianCoordinate> cartesian,
                       std::unique_ptr<DataPolarCoordinate> polar);
};

class DataDatabaseManager {
public:
    bool connect();
    bool disconnect();

    bool createCoordinateGroup(const DataCoordinateGroup& group);
    std::vector<DataCoordinateGroup> getAllCoordinateGroups();
    std::vector<DataCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
    bool updateCoordinateGroup(const DataCoordinateGroup& group);
    bool deleteCoordinateGroup(int id);
};

} // namespace Data

// Business Layer
namespace Business {

class BusinessCoordinateConverter {
public:
    static Data::DataCartesianCoordinate convertPolarToCartesian(const Data::DataPolarCoordinate& polar);
    static Data::DataPolarCoordinate convertCartesianToPolar(const Data::DataCartesianCoordinate& cartesian);
};

class BusinessCoordinateManager {
public:
    std::unique_ptr<Data::DataCoordinateGroup> createCoordinateGroup(
        const std::string& label,
        std::unique_ptr<Data::DataCoordinate> coordinate);

    bool updateCoordinateGroup(std::unique_ptr<Data::DataCoordinateGroup> group);
};

class BusinessDatabaseService {
private:
    Data::DataDatabaseManager databaseManager;

public:
    BusinessDatabaseService();

    bool saveCoordinateGroup(const Data::DataCoordinateGroup& group);
    std::vector<Data::DataCoordinateGroup> loadAllCoordinateGroups();
    std::vector<Data::DataCoordinateGroup> searchCoordinateGroupsByLabel(const std::string& label);
    bool modifyCoordinateGroup(const Data::DataCoordinateGroup& group);
    bool removeCoordinateGroup(int id);
};

} // namespace Business

// Presentation Layer
namespace Presentation {

class PresentationMainWindow {
public:
    void show();
    void close();
};

class PresentationCoordinateGroupForm {
public:
    void display();
    void clear();
    void setCartesianFields(double x, double y);
    void setPolarFields(double r, double theta);
    void setLabel(const std::string& label);
    std::string getLabel() const;
    std::pair<double, double> getCartesianInput() const;
    std::pair<double, double> getPolarInput() const;
};

class PresentationCoordinateGroupTableModel {
public:
    void setCoordinateGroups(const std::vector<Data::DataCoordinateGroup>& groups);
    Data::DataCoordinateGroup getCoordinateGroupAt(int row) const;
    int getRowCount() const;
    std::vector<std::string> getColumnNames() const;
    std::vector<std::string> getRowData(int row) const;
};

class PresentationCoordinateGroupController {
private:
    Business::BusinessCoordinateManager coordinateManager;
    Business::BusinessDatabaseService databaseService;
    PresentationCoordinateGroupForm* form;
    PresentationCoordinateGroupTableModel* tableModel;

public:
    PresentationCoordinateGroupController(
        PresentationCoordinateGroupForm* form,
        PresentationCoordinateGroupTableModel* tableModel);

    void createCoordinateGroup();
    void loadAllCoordinateGroups();
    void searchCoordinateGroups(const std::string& label);
    void updateCoordinateGroup(int id);
    void deleteCoordinateGroup(int id);
};

} // namespace Presentation

#endif // DCC_APPLICATION_H