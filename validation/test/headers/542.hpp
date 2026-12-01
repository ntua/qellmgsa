#include <string>
#include <vector>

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
    std::string label;
    std::string timestamp;
    DataCartesianCoordinate cartesian;
    DataPolarCoordinate polar;

  public:
    DataCoordinateGroup();
    int getId() const;
    std::string getLabel() const;
    std::string getTimestamp() const;
    DataCartesianCoordinate getCartesian() const;
    DataPolarCoordinate getPolar() const;
    void setId(int id);
    void setLabel(const std::string& label);
    void setTimestamp(const std::string& timestamp);
    void setCartesian(const DataCartesianCoordinate& cartesian);
    void setPolar(const DataPolarCoordinate& polar);
  };

  class DataCoordinateRepository {
  public:
    void create(const DataCoordinateGroup& group);
    DataCoordinateGroup retrieveById(int id);
    std::vector<DataCoordinateGroup> retrieveByLabel(const std::string& label);
    std::vector<DataCoordinateGroup> retrieveAll();
    void update(const DataCoordinateGroup& group);
    void deleteById(int id);
  };
}

namespace Business {
  class BusinessCoordinateConverter {
  public:
    Data::DataPolarCoordinate convertToPolar(const Data::DataCartesianCoordinate& cart) const;
    Data::DataCartesianCoordinate convertToCartesian(const Data::DataPolarCoordinate& pol) const;
  };

  class BusinessCoordinateService {
  private:
    Data::DataCoordinateRepository repository;
    BusinessCoordinateConverter converter;

  public:
    void createGroupFromCartesian(const std::string& label, double x, double y);
    void createGroupFromPolar(const std::string& label, double r, double theta);
    std::vector<Data::DataCoordinateGroup> getAllGroups();
    std::vector<Data::DataCoordinateGroup> getGroupsByLabel(const std::string& label);
    Data::DataCoordinateGroup getGroupById(int id);
    void updateLabel(int id, const std::string& newLabel);
    void updateCartesian(int id, double x, double y);
    void updatePolar(int id, double r, double theta);
    void deleteGroup(int id);
  };
}

namespace Presentation {
  class PresentationUI {
  private:
    Business::BusinessCoordinateService service;

  public:
    void run();
    void createCoordinateGroup();
    void retrieveCoordinateGroups();
    void modifyCoordinateGroup();
    void deleteCoordinateGroup();
  };
}