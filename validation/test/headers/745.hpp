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
    DataCoordinateGroup(int id, std::time_t timestamp, const std::string& label,
                        double polarR, double polarTheta, double cartesianX, double cartesianY);
};

class DataDatabaseConnector {
public:
    virtual ~DataDatabaseConnector() = default;
    virtual bool connect() = 0;
    virtual bool disconnect() = 0;
    virtual bool insertCoordinateGroup(const DataCoordinateGroup& group) = 0;
    virtual bool updateCoordinateGroup(const DataCoordinateGroup& group) = 0;
    virtual bool deleteCoordinateGroup(int id) = 0;
    virtual std::vector<DataCoordinateGroup> getAllCoordinateGroups() = 0;
    virtual std::vector<DataCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label) = 0;
    virtual DataCoordinateGroup getCoordinateGroupById(int id) = 0;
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
    DataCoordinateGroup getCoordinateGroupById(int id) override;

private:
    std::string host_;
    std::string user_;
    std::string password_;
    std::string database_;
    void* connection_;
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
    BusinessCoordinateGroup(int id, std::time_t timestamp, const std::string& label,
                           double polarR, double polarTheta, double cartesianX, double cartesianY);
    void updateFromCartesian(double x, double y);
    void updateFromPolar(double r, double theta);
};

class BusinessCoordinateManager {
public:
    BusinessCoordinateManager(std::unique_ptr<Data::DataDatabaseConnector> dbConnector);
    bool createCoordinateGroup(const std::string& label, double x, double y, bool isCartesian);
    bool createCoordinateGroup(const std::string& label, double r, double theta);
    bool modifyCoordinateGroup(int id, const std::string& newLabel, double x, double y, bool isCartesian);
    bool modifyCoordinateGroup(int id, const std::string& newLabel, double r, double theta);
    bool deleteCoordinateGroup(int id);
    std::vector<BusinessCoordinateGroup> getAllCoordinateGroups();
    std::vector<BusinessCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
    BusinessCoordinateGroup getCoordinateGroupById(int id);

private:
    std::unique_ptr<Data::DataDatabaseConnector> dbConnector_;
    BusinessCoordinateGroup convertToBusinessGroup(const Data::DataCoordinateGroup& dataGroup);
    Data::DataCoordinateGroup convertToDataGroup(const BusinessCoordinateGroup& businessGroup);
};

} // namespace Business

namespace Presentation {

class PresentationCoordinateGroup {
public:
    int id;
    std::string label;
    std::string polarCoordinates;
    std::string cartesianCoordinates;
    std::string timestamp;

    PresentationCoordinateGroup();
    PresentationCoordinateGroup(int id, const std::string& label,
                               const std::string& polarCoords, const std::string& cartesianCoords,
                               const std::string& timestamp);
};

class PresentationMainWindow {
public:
    PresentationMainWindow(Business::BusinessCoordinateManager& manager);
    void show();
    void createCoordinateGroup(const std::string& label, const std::string& type,
                              double val1, double val2);
    void modifyCoordinateGroup(int id, const std::string& newLabel, const std::string& type,
                              double val1, double val2);
    void deleteCoordinateGroup(int id);
    void viewAllCoordinateGroups();
    void viewCoordinateGroupByLabel(const std::string& label);

private:
    Business::BusinessCoordinateManager& manager_;
    void displayCoordinateGroups(const std::vector<PresentationCoordinateGroup>& groups);
    PresentationCoordinateGroup convertToPresentationGroup(const Business::BusinessCoordinateGroup& businessGroup);
};

} // namespace Presentation

#endif // DCC_APPLICATION_H