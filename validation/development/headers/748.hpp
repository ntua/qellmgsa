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
    double polarRadius;
    double polarAngle;
    double cartesianX;
    double cartesianY;

    DataCoordinateGroup();
    ~DataCoordinateGroup();
};

class DataDatabaseConnector {
public:
    bool connect();
    bool disconnect();
    bool insertCoordinateGroup(const DataCoordinateGroup& group);
    bool updateCoordinateGroup(const DataCoordinateGroup& group);
    bool deleteCoordinateGroup(int id);
    std::vector<DataCoordinateGroup> getAllCoordinateGroups();
    std::vector<DataCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
    DataCoordinateGroup getCoordinateGroupById(int id);
};

class DataCoordinateConverter {
public:
    void convertCartesianToPolar(double x, double y, double& r, double& theta);
    void convertPolarToCartesian(double r, double theta, double& x, double& y);
};

} // namespace Data

namespace Business {

class BusinessCoordinateGroup {
public:
    int id;
    std::time_t timestamp;
    std::string label;
    double polarRadius;
    double polarAngle;
    double cartesianX;
    double cartesianY;

    BusinessCoordinateGroup();
    ~BusinessCoordinateGroup();
    void updateFromData(const Data::DataCoordinateGroup& dataGroup);
    Data::DataCoordinateGroup toData() const;
};

class BusinessCoordinateManager {
public:
    BusinessCoordinateManager();
    ~BusinessCoordinateManager();

    bool createCoordinateGroup(const std::string& label,
                              bool isCartesian,
                              double firstValue,
                              double secondValue);
    bool modifyCoordinateGroup(int id,
                              const std::string& newLabel,
                              bool isCartesian,
                              double firstValue,
                              double secondValue);
    bool deleteCoordinateGroup(int id);
    std::vector<BusinessCoordinateGroup> getAllCoordinateGroups();
    std::vector<BusinessCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
    BusinessCoordinateGroup getCoordinateGroupById(int id);

private:
    std::unique_ptr<Data::DataDatabaseConnector> dbConnector;
    std::unique_ptr<Data::DataCoordinateConverter> converter;
};

} // namespace Business

namespace Presentation {

class PresentationCoordinateGroup {
public:
    int id;
    std::string label;
    std::string cartesianCoords;
    std::string polarCoords;
    std::string timestamp;

    PresentationCoordinateGroup();
    ~PresentationCoordinateGroup();
    void updateFromBusiness(const Business::BusinessCoordinateGroup& businessGroup);
};

class PresentationMainWindow {
public:
    PresentationMainWindow();
    ~PresentationMainWindow();

    void show();
    void createCoordinateGroup(const std::string& label,
                              bool isCartesian,
                              double firstValue,
                              double secondValue);
    void modifyCoordinateGroup(int id,
                              const std::string& newLabel,
                              bool isCartesian,
                              double firstValue,
                              double secondValue);
    void deleteCoordinateGroup(int id);
    void viewAllCoordinateGroups();
    void viewCoordinateGroupByLabel(const std::string& label);

private:
    std::unique_ptr<Business::BusinessCoordinateManager> coordinateManager;
    void displayCoordinateGroups(const std::vector<PresentationCoordinateGroup>& groups);
    void displayError(const std::string& message);
};

} // namespace Presentation

#endif // DCC_APPLICATION_H