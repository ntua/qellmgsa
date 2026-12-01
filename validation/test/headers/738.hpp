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

class DataCoordinateRepository {
public:
    virtual ~DataCoordinateRepository() = default;
    virtual bool create(const DataCoordinateGroup& group) = 0;
    virtual bool update(const DataCoordinateGroup& group) = 0;
    virtual bool remove(int id) = 0;
    virtual std::vector<DataCoordinateGroup> getAll() = 0;
    virtual std::vector<DataCoordinateGroup> getByLabel(const std::string& label) = 0;
    virtual std::unique_ptr<DataCoordinateGroup> getById(int id) = 0;
};

class DataMySQLRepository : public DataCoordinateRepository {
public:
    DataMySQLRepository(const std::string& connectionString);
    bool create(const DataCoordinateGroup& group) override;
    bool update(const DataCoordinateGroup& group) override;
    bool remove(int id) override;
    std::vector<DataCoordinateGroup> getAll() override;
    std::vector<DataCoordinateGroup> getByLabel(const std::string& label) override;
    std::unique_ptr<DataCoordinateGroup> getById(int id) override;
};

} // namespace Data

namespace Business {

class BusinessCoordinate {
public:
    enum class Type { CARTESIAN, POLAR };

    BusinessCoordinate(Type type, double first, double second);
    Type getType() const;
    double getFirst() const;
    double getSecond() const;
    void setFirst(double value);
    void setSecond(double value);

private:
    Type type;
    double first;
    double second;
};

class BusinessCoordinateGroup {
public:
    BusinessCoordinateGroup(int id, const std::string& label,
                           const BusinessCoordinate& cartesian,
                           const BusinessCoordinate& polar);
    int getId() const;
    std::string getLabel() const;
    BusinessCoordinate getCartesian() const;
    BusinessCoordinate getPolar() const;
    void setLabel(const std::string& label);
    void setCartesian(const BusinessCoordinate& coord);
    void setPolar(const BusinessCoordinate& coord);

private:
    int id;
    std::string label;
    BusinessCoordinate cartesian;
    BusinessCoordinate polar;
};

class BusinessCoordinateConverter {
public:
    static BusinessCoordinate convertToPolar(const BusinessCoordinate& cartesian);
    static BusinessCoordinate convertToCartesian(const BusinessCoordinate& polar);
};

class BusinessCoordinateService {
public:
    BusinessCoordinateService(std::unique_ptr<Data::DataCoordinateRepository> repository);
    bool createCoordinateGroup(const std::string& label,
                              BusinessCoordinate::Type sourceType,
                              double first, double second);
    bool modifyCoordinateGroup(int id, const std::string& newLabel,
                              BusinessCoordinate::Type sourceType,
                              double first, double second);
    bool deleteCoordinateGroup(int id);
    std::vector<BusinessCoordinateGroup> getAllCoordinateGroups();
    std::vector<BusinessCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
    std::unique_ptr<BusinessCoordinateGroup> getCoordinateGroupById(int id);

private:
    std::unique_ptr<Data::DataCoordinateRepository> repository;
};

} // namespace Business

namespace Presentation {

class PresentationCoordinate {
public:
    enum class Type { CARTESIAN, POLAR };

    PresentationCoordinate(Type type, double first, double second);
    Type getType() const;
    double getFirst() const;
    double getSecond() const;
    std::string toString() const;

private:
    Type type;
    double first;
    double second;
};

class PresentationCoordinateGroup {
public:
    PresentationCoordinateGroup(int id, const std::string& label,
                               const PresentationCoordinate& cartesian,
                               const PresentationCoordinate& polar);
    int getId() const;
    std::string getLabel() const;
    PresentationCoordinate getCartesian() const;
    PresentationCoordinate getPolar() const;
    std::string toString() const;

private:
    int id;
    std::string label;
    PresentationCoordinate cartesian;
    PresentationCoordinate polar;
};

class PresentationMainWindow {
public:
    PresentationMainWindow(std::unique_ptr<Business::BusinessCoordinateService> service);
    void show();
    void handleCreateCoordinateGroup(const std::string& label,
                                    PresentationCoordinate::Type type,
                                    double first, double second);
    void handleModifyCoordinateGroup(int id, const std::string& newLabel,
                                    PresentationCoordinate::Type type,
                                    double first, double second);
    void handleDeleteCoordinateGroup(int id);
    void handleViewAllCoordinateGroups();
    void handleViewCoordinateGroupByLabel(const std::string& label);
    void displayMessage(const std::string& message);
    void displayCoordinateGroups(const std::vector<PresentationCoordinateGroup>& groups);

private:
    std::unique_ptr<Business::BusinessCoordinateService> service;
};

} // namespace Presentation

#endif // DCC_APPLICATION_H