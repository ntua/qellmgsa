#ifndef DCC_APPLICATION_H
#define DCC_APPLICATION_H

#include <string>
#include <vector>
#include <memory>
#include <ctime>

namespace Data {

class DataCoordinateGroup {
public:
    int id;
    std::time_t timestamp;
    std::string label;
    double polarR;
    double polarTheta;
    double cartesianX;
    double cartesianY;

    DataCoordinateGroup();
    ~DataCoordinateGroup();
};

class DataDatabaseConnector {
public:
    virtual bool connect() = 0;
    virtual bool disconnect() = 0;
    virtual bool insertCoordinateGroup(const DataCoordinateGroup& group) = 0;
    virtual bool updateCoordinateGroup(const DataCoordinateGroup& group) = 0;
    virtual bool deleteCoordinateGroup(int id) = 0;
    virtual std::vector<DataCoordinateGroup> getAllCoordinateGroups() = 0;
    virtual std::vector<DataCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label) = 0;
    virtual ~DataDatabaseConnector();
};

class DataMySQLDatabaseConnector : public DataDatabaseConnector {
public:
    DataMySQLDatabaseConnector(const std::string& host, const std::string& user,
                              const std::string& password, const std::string& database);
    bool connect() override;
    bool disconnect() override;
    bool insertCoordinateGroup(const DataCoordinateGroup& group) override;
    bool updateCoordinateGroup(const DataCoordinateGroup& group) override;
    bool deleteCoordinateGroup(int id) override;
    std::vector<DataCoordinateGroup> getAllCoordinateGroups() override;
    std::vector<DataCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label) override;
    ~DataMySQLDatabaseConnector();
};

} // namespace Data

namespace Business {

class BusinessCoordinateConverter {
public:
    static void convertCartesianToPolar(double x, double y, double& r, double& theta);
    static void convertPolarToCartesian(double r, double theta, double& x, double& y);
};

class BusinessCoordinateGroup {
public:
    int id;
    std::time_t timestamp;
    std::string label;
    double polarR;
    double polarTheta;
    double cartesianX;
    double cartesianY;

    BusinessCoordinateGroup();
    BusinessCoordinateGroup(const Data::DataCoordinateGroup& dataGroup);
    Data::DataCoordinateGroup toDataCoordinateGroup() const;
    void updateFromCartesian(double x, double y);
    void updateFromPolar(double r, double theta);
    ~BusinessCoordinateGroup();
};

class BusinessCoordinateManager {
private:
    std::unique_ptr<Data::DataDatabaseConnector> databaseConnector;

public:
    BusinessCoordinateManager(std::unique_ptr<Data::DataDatabaseConnector> connector);
    bool createCoordinateGroup(BusinessCoordinateGroup& group, bool isCartesian);
    bool modifyCoordinateGroup(BusinessCoordinateGroup& group, bool isCartesian);
    bool deleteCoordinateGroup(int id);
    std::vector<BusinessCoordinateGroup> getAllCoordinateGroups();
    std::vector<BusinessCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
    ~BusinessCoordinateManager();
};

} // namespace Business

namespace Presentation {

class PresentationCoordinateGroupView {
public:
    int id;
    std::string label;
    std::string polarCoordinates;
    std::string cartesianCoordinates;

    PresentationCoordinateGroupView();
    PresentationCoordinateGroupView(const Business::BusinessCoordinateGroup& businessGroup);
    ~PresentationCoordinateGroupView();
};

class PresentationMainWindow {
public:
    void show();
    void displayError(const std::string& message);
    void displaySuccess(const std::string& message);
    ~PresentationMainWindow();
};

class PresentationCoordinateController {
private:
    Business::BusinessCoordinateManager& manager;
    PresentationMainWindow& view;

public:
    PresentationCoordinateController(Business::BusinessCoordinateManager& mgr, PresentationMainWindow& win);
    void handleCreateCoordinateGroup(bool isCartesian, double val1, double val2, const std::string& label);
    void handleModifyCoordinateGroup(int id, bool isCartesian, double val1, double val2, const std::string& label);
    void handleDeleteCoordinateGroup(int id);
    void handleViewAllCoordinateGroups();
    void handleViewCoordinateGroupsByLabel(const std::string& label);
    ~PresentationCoordinateController();
};

} // namespace Presentation

#endif // DCC_APPLICATION_H