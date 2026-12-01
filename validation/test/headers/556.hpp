#ifndef COORDINATE_CONVERTER_H
#define COORDINATE_CONVERTER_H

#include <vector>
#include <string>

namespace Data {

class DataCartesianCoordinate {
private:
    double x;
    double y;

public:
    DataCartesianCoordinate();
    DataCartesianCoordinate(double x, double y);
    double getX() const;
    double getY() const;
    void setX(double x);
    void setY(double y);
};

class DataPolarCoordinate {
private:
    double r;
    double theta;

public:
    DataPolarCoordinate();
    DataPolarCoordinate(double r, double theta);
    double getR() const;
    double getTheta() const;
    void setR(double r);
    void setTheta(double theta);
};

class DataCoordinateGroup {
private:
    int id;
    std::string timestamp;
    std::string label;
    DataPolarCoordinate polar;
    DataCartesianCoordinate cartesian;

public:
    DataCoordinateGroup();
    int getId() const;
    void setId(int id);
    std::string getTimestamp() const;
    void setTimestamp(const std::string& ts);
    std::string getLabel() const;
    void setLabel(const std::string& lbl);
    const DataPolarCoordinate& getPolar() const;
    void setPolar(const DataPolarCoordinate& pol);
    const DataCartesianCoordinate& getCartesian() const;
    void setCartesian(const DataCartesianCoordinate& cart);
};

class DataCoordinateGroupRepository {
public:
    DataCoordinateGroupRepository();
    void create(DataCoordinateGroup& group);
    void update(const DataCoordinateGroup& group);
    void remove(int id);
    std::vector<DataCoordinateGroup> findAll() const;
    std::vector<DataCoordinateGroup> findByLabel(const std::string& label) const;
};

} // namespace Data

namespace Business {

class BusinessCoordinateConverter {
public:
    static Data::DataPolarCoordinate toPolar(const Data::DataCartesianCoordinate& cartesian);
    static Data::DataCartesianCoordinate toCartesian(const Data::DataPolarCoordinate& polar);
};

class BusinessCoordinateService {
private:
    Data::DataCoordinateGroupRepository* repository;

public:
    BusinessCoordinateService(Data::DataCoordinateGroupRepository* repo);
    void createGroup(const std::string& label, const std::string& sourceType, double value1, double value2);
    void modifyGroup(int id, const std::string& newLabel, const std::string& sourceType, double value1, double value2);
    void deleteGroup(int id);
    std::vector<Data::DataCoordinateGroup> getAllGroups() const;
    std::vector<Data::DataCoordinateGroup> getGroupsByLabel(const std::string& label) const;
};

} // namespace Business

namespace Presentation {

class PresentationMainUI {
private:
    Business::BusinessCoordinateService* service;

public:
    PresentationMainUI(Business::BusinessCoordinateService* svc);
    void handleCreate();
    void handleModify();
    void handleDelete();
    void handleViewAll();
    void handleViewByLabel();
    void displayGroups(const std::vector<Data::DataCoordinateGroup>& groups);
};

} // namespace Presentation

#endif // COORDINATE_CONVERTER_H