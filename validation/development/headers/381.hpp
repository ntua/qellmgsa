#ifndef DCC_APPLICATION_HPP
#define DCC_APPLICATION_HPP

#include <string>
#include <vector>
#include <memory> // For std::unique_ptr to represent composition/ownership

// Forward declarations for cross-namespace dependencies
namespace Data {
    class DataCartesianCoordinate;
    class DataPolarCoordinate;
    class DataCoordinateGroup;
    class DataRepository;
}

namespace Business {
    class BusinessCartesianCoordinate;
    class BusinessPolarCoordinate;
    class BusinessCoordinateConverter;
    class BusinessCoordinateGroup;
    class BusinessService;
}

namespace Presentation {
    class PresentationCoordinateGroupView;
}

// --------------------------------------------------------------------------
// Data Layer
// --------------------------------------------------------------------------
namespace Data {

// Represents a Cartesian coordinate pair for data storage
class DataCartesianCoordinate {
public:
    double x;
    double y;

    DataCartesianCoordinate(double x_val = 0.0, double y_val = 0.0);
};

// Represents a Polar coordinate pair for data storage
class DataPolarCoordinate {
public:
    double r;
    double theta; // Angle in radians

    DataPolarCoordinate(double r_val = 0.0, double theta_val = 0.0);
};

// Represents a Coordinate Group as stored in the database
class DataCoordinateGroup {
public:
    int id;
    std::string timestamp; // Stored as string for simplicity (e.g., "YYYY-MM-DD HH:MM:SS")
    std::string label;
    DataCartesianCoordinate cartesian;
    DataPolarCoordinate polar;

    DataCoordinateGroup(int id_val = 0, const std::string& timestamp_val = "", const std::string& label_val = "",
                        const DataCartesianCoordinate& cartesian_val = DataCartesianCoordinate(),
                        const DataPolarCoordinate& polar_val = DataPolarCoordinate());
};

// Manages CRUD operations for DataCoordinateGroup objects in the database
class DataRepository {
public:
    DataRepository(); // Constructor might take connection details
    ~DataRepository();

    bool connect(const std::string& connectionString);
    void disconnect();

    // CRUD operations
    // Returns the ID of the newly inserted group, or -1 on failure
    int insertDataCoordinateGroup(const DataCoordinateGroup& group);
    bool updateDataCoordinateGroup(const DataCoordinateGroup& group);
    bool deleteDataCoordinateGroup(int id);
    DataCoordinateGroup findDataCoordinateGroupById(int id);
    std::vector<DataCoordinateGroup> findDataCoordinateGroupByLabel(const std::string& label);
    std::vector<DataCoordinateGroup> findAllDataCoordinateGroups();

private:
    // Placeholder for database connection object (e.g., a pointer to a MySQL connection)
    // void* dbConnection;
    bool isConnected;
};

} // namespace Data

// --------------------------------------------------------------------------
// Business Layer
// --------------------------------------------------------------------------
namespace Business {

// Represents a Cartesian coordinate pair for business logic
class BusinessCartesianCoordinate {
public:
    double x;
    double y;

    BusinessCartesianCoordinate(double x_val = 0.0, double y_val = 0.0);
};

// Represents a Polar coordinate pair for business logic
class BusinessPolarCoordinate {
public:
    double r;
    double theta; // Angle in radians

    BusinessPolarCoordinate(double r_val = 0.0, double theta_val = 0.0);
};

// Handles conversion between Cartesian and Polar coordinates
class BusinessCoordinateConverter {
public:
    BusinessPolarCoordinate toPolar(const BusinessCartesianCoordinate& cartesian);
    BusinessCartesianCoordinate toCartesian(const BusinessPolarCoordinate& polar);
};

// Represents a Coordinate Group with business logic and validation
class BusinessCoordinateGroup {
public:
    int id; // Unique identifier, typically managed by the data layer
    std::string timestamp; // Creation timestamp
    std::string label;
    BusinessCartesianCoordinate cartesian;
    BusinessPolarCoordinate polar;

    BusinessCoordinateGroup(int id_val = 0, const std::string& timestamp_val = "", const std::string& label_val = "",
                            const BusinessCartesianCoordinate& cartesian_val = BusinessCartesianCoordinate(),
                            const BusinessPolarCoordinate& polar_val = BusinessPolarCoordinate());

    // Business logic methods, e.g., validation
    bool isValid() const;
};

// Orchestrates the application's core business logic and data access
class BusinessService {
public:
    // Dependency injection for DataRepository and BusinessCoordinateConverter
    BusinessService(std::unique_ptr<Data::DataRepository> dataRepo,
                    std::unique_ptr<BusinessCoordinateConverter> converter);
    ~BusinessService();

    // Use Case methods for creating coordinate groups
    // Input can be either Cartesian or Polar, the service handles conversion
    BusinessCoordinateGroup createBusinessCoordinateGroup(const std::string& label,
                                                          const BusinessCartesianCoordinate& sourceCartesian);
    BusinessCoordinateGroup createBusinessCoordinateGroup(const std::string& label,
                                                          const BusinessPolarCoordinate& sourcePolar);

    // Use Case methods for modifying coordinate groups
    bool modifyBusinessCoordinateGroup(int id, const std::string& newLabel,
                                       const BusinessCartesianCoordinate& newSourceCartesian);
    bool modifyBusinessCoordinateGroup(int id, const std::string& newLabel,
                                       const BusinessPolarCoordinate& newSourcePolar);

    // Use Case method for deleting a coordinate group
    bool deleteBusinessCoordinateGroup(int id);

    // Use Case methods for viewing coordinate groups
    std::vector<BusinessCoordinateGroup> findAllBusinessCoordinateGroups();
    std::vector<BusinessCoordinateGroup> findBusinessCoordinateGroupByLabel(const std::string& label);

private:
    std::unique_ptr<Data::DataRepository> dataRepository;
    std::unique_ptr<BusinessCoordinateConverter> coordinateConverter;

    // Helper methods for converting between Business and Data layer objects
    Data::DataCoordinateGroup toDataCoordinateGroup(const BusinessCoordinateGroup& businessGroup);
    BusinessCoordinateGroup toBusinessCoordinateGroup(const Data::DataCoordinateGroup& dataGroup);
};

} // namespace Business

// --------------------------------------------------------------------------
// Presentation Layer
// --------------------------------------------------------------------------
namespace Presentation {

// A simple data structure to pass coordinate group data to the GUI for display
class PresentationCoordinateGroupView {
public:
    int id;
    std::string timestamp;
    std::string label;
    double cartesianX;
    double cartesianY;
    double polarR;
    double polarTheta;

    PresentationCoordinateGroupView(int id_val = 0, const std::string& timestamp_val = "", const std::string& label_val = "",
                                    double x_val = 0.0, double y_val = 0.0, double r_val = 0.0, double theta_val = 0.0);
};

// Acts as the interface between the GUI (Java Swing) and the Business layer (C++)
class PresentationController {
public:
    // Dependency injection for BusinessService
    PresentationController(std::unique_ptr<Business::BusinessService> businessSvc);
    ~PresentationController();

    // Handlers for GUI actions (Use Cases)
    // isCartesian: true if val1, val2 are (x,y); false if (r,theta)
    bool handleCreateCoordinateGroup(const std::string& label, double val1, double val2, bool isCartesian);
    bool handleModifyCoordinateGroup(int id, const std::string& newLabel, double val1, double val2, bool isCartesian);
    bool handleDeleteCoordinateGroup(int id);
    std::vector<PresentationCoordinateGroupView> handleViewAllCoordinateGroups();
    std::vector<PresentationCoordinateGroupView> handleViewCoordinateGroupByLabel(const std::string& label);

private:
    std::unique_ptr<Business::BusinessService> businessService;

    // Helper method for converting Business layer objects to Presentation layer view objects
    PresentationCoordinateGroupView toPresentationCoordinateGroupView(const Business::BusinessCoordinateGroup& businessGroup);
};

} // namespace Presentation

#endif // DCC_APPLICATION_HPP