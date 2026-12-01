#ifndef DCC_CLASS_DIAGRAM_HPP
#define DCC_CLASS_DIAGRAM_HPP

#include <string>
#include <vector>
// No other headers like <memory> are strictly needed for just declarations,
// but often used in real C++ code for managing dependencies.

// Forward declarations for cross-namespace dependencies
// These declarations allow classes to refer to types defined in other namespaces
// without including their full definitions, adhering to header file best practices.

namespace ConversionService {
    class ConversionCartesianCoordinate;
    class ConversionPolarCoordinate;
    class ConversionCoordinateConverter;
}

namespace PersistenceService {
    class PersistenceDatabaseConnection;
    class PersistenceCoordinateGroupEntity;
    class PersistenceCoordinateGroupRepository;
}

namespace GroupManagementService {
    class GroupManagementCoordinateGroup;
    class GroupManagementGroupManager;
}

namespace ClientService {
    class ClientCoordinateGroupDisplay;
    class ClientCoordinateConverter;
}


// ------------------------------------------------------------------------------------
// ConversionService Namespace
// This microservice is responsible for handling the conversion between
// Cartesian and Polar coordinate formats.
namespace ConversionService {

class ConversionCartesianCoordinate {
public:
    // Attributes
    double x;
    double y;

    // Methods
    ConversionCartesianCoordinate(double x_val, double y_val);
    double getX() const;
    double getY() const;
};

class ConversionPolarCoordinate {
public:
    // Attributes
    double r;
    double theta; // Angle in radians

    // Methods
    ConversionPolarCoordinate(double r_val, double theta_val);
    double getR() const;
    double getTheta() const;
};

class ConversionCoordinateConverter {
public:
    // Methods
    ConversionPolarCoordinate convertToPolar(const ConversionCartesianCoordinate& cartesian) const;
    ConversionCartesianCoordinate convertToCartesian(const ConversionPolarCoordinate& polar) const;
};

} // namespace ConversionService


// ------------------------------------------------------------------------------------
// PersistenceService Namespace
// This microservice manages all interactions with the underlying MySQL database,
// abstracting data storage details from other services.
namespace PersistenceService {

class PersistenceDatabaseConnection {
public:
    // Attributes (simplified for diagram, actual connection object would be more complex)
    std::string host;
    std::string port;
    std::string user;
    std::string password;
    std::string db_name;

    // Methods
    PersistenceDatabaseConnection(const std::string& host, const std::string& port,
                                  const std::string& user, const std::string& password,
                                  const std::string& db_name);
    bool connect();
    void disconnect();
    // Simplified method for executing database queries.
    // In a real system, this would return a result set or indicate success/failure more robustly.
    bool execute(const std::string& query);
};

class PersistenceCoordinateGroupEntity {
public:
    // Attributes directly mapping to database table columns
    int id; // Auto-generated unique primary key
    std::string timestamp; // Automatically assigned date and time of creation
    std::string label; // Unique user-defined label
    double polar_r;
    double polar_theta;
    double cartesian_x;
    double cartesian_y;

    // Methods
    PersistenceCoordinateGroupEntity(int id, const std::string& timestamp, const std::string& label,
                                     double polar_r, double polar_theta,
                                     double cartesian_x, double cartesian_y);
    // Getters
    int getId() const;
    const std::string& getTimestamp() const;
    const std::string& getLabel() const;
    double getPolarR() const;
    double getPolarTheta() const;
    double getCartesianX() const;
    double getCartesianY() const;
    // Setters (for updating entity data before persistence)
    void setTimestamp(const std::string& timestamp);
    void setLabel(const std::string& label);
    void setPolarR(double r);
    void setPolarTheta(double theta);
    void setCartesianX(double x);
    void setCartesianY(double y);
};

class PersistenceCoordinateGroupRepository {
public:
    // Attributes
    // Aggregation: The repository uses a database connection but doesn't own its lifetime.
    PersistenceDatabaseConnection* dbConnection;

    // Methods
    PersistenceCoordinateGroupRepository(PersistenceDatabaseConnection* connection);
    bool save(const PersistenceCoordinateGroupEntity& entity);
    bool update(const PersistenceCoordinateGroupEntity& entity);
    bool remove(int id);
    // Returns a copy of the entity or a default-constructed one/throws if not found.
    PersistenceCoordinateGroupEntity findById(int id);
    std::vector<PersistenceCoordinateGroupEntity> findByLabel(const std::string& label);
    std::vector<PersistenceCoordinateGroupEntity> findAll();
};

} // namespace PersistenceService


// ------------------------------------------------------------------------------------
// GroupManagementService Namespace
// This microservice encapsulates the core business logic for managing
// coordinate groups, including CRUD operations and coordinating conversions.
namespace GroupManagementService {

class GroupManagementCoordinateGroup {
public:
    // Attributes
    int id;
    std::string label;
    std::string timestamp;
    // Composition: A CoordinateGroup inherently contains its Cartesian and Polar representations.
    ConversionService::ConversionCartesianCoordinate cartesianCoords;
    ConversionService::ConversionPolarCoordinate polarCoords;

    // Methods
    GroupManagementCoordinateGroup(int id, const std::string& label, const std::string& timestamp,
                                   const ConversionService::ConversionCartesianCoordinate& cartesian,
                                   const ConversionService::ConversionPolarCoordinate& polar);
    // Getters
    int getId() const;
    const std::string& getLabel() const;
    const std::string& getTimestamp() const;
    const ConversionService::ConversionCartesianCoordinate& getCartesianCoords() const;
    const ConversionService::ConversionPolarCoordinate& getPolarCoords() const;
    // Setters
    void setLabel(const std::string& newLabel);
    void setCartesianCoords(const ConversionService::ConversionCartesianCoordinate& newCartesian);
    void setPolarCoords(const ConversionService::ConversionPolarCoordinate& newPolar);
};

class GroupManagementGroupManager {
public:
    // Attributes
    // Dependencies: The manager relies on other services to perform its functions.
    ConversionService::ConversionCoordinateConverter* converter;
    PersistenceService::PersistenceCoordinateGroupRepository* repository;

    // Methods
    GroupManagementGroupManager(ConversionService::ConversionCoordinateConverter* converter,
                                PersistenceService::PersistenceCoordinateGroupRepository* repository);

    // Use Case 1: Create Coordinate Group
    // Overloaded to accept either Cartesian or Polar as source.
    GroupManagementCoordinateGroup createGroup(const std::string& label,
                                               const ConversionService::ConversionCartesianCoordinate& sourceCartesian);
    GroupManagementCoordinateGroup createGroup(const std::string& label,
                                               const ConversionService::ConversionPolarCoordinate& sourcePolar);

    // Use Case 2: Modify Coordinate Group
    // Overloaded to accept either Cartesian or Polar as new source.
    bool modifyGroup(int id, const std::string& newLabel,
                     const ConversionService::ConversionCartesianCoordinate& newCartesian);
    bool modifyGroup(int id, const std::string& newLabel,
                     const ConversionService::ConversionPolarCoordinate& newPolar);

    // Use Case 5: Delete Coordinate Group
    bool deleteGroup(int id);

    // Use Case 3: View All Coordinate Groups
    std::vector<GroupManagementCoordinateGroup> getAllGroups();

    // Use Case 4: View Coordinate Group by Label
    std::vector<GroupManagementCoordinateGroup> getGroupByLabel(const std::string& label);
};

} // namespace GroupManagementService


// ------------------------------------------------------------------------------------
// ClientService Namespace
// This microservice represents the client-facing API that the GUI (Java Swing)
// would interact with. It translates GUI requests into calls to the GroupManagementService.
namespace ClientService {

class ClientCoordinateGroupDisplay {
public:
    // Attributes for displaying a coordinate group in the GUI
    int id;
    std::string label;
    std::string timestamp;
    double cartesian_x;
    double cartesian_y;
    double polar_r;
    double polar_theta;

    // Methods
    ClientCoordinateGroupDisplay(int id, const std::string& label, const std::string& timestamp,
                                 double cartesian_x, double cartesian_y,
                                 double polar_r, double polar_theta);
    // Getters
    int getId() const;
    const std::string& getLabel() const;
    const std::string& getTimestamp() const;
    double getCartesianX() const;
    double getCartesianY() const;
    double getPolarR() const;
    double getPolarTheta() const;
};

class ClientCoordinateConverter {
public:
    // Attributes
    // Dependency: The client service interacts with the GroupManagementService.
    GroupManagementService::GroupManagementGroupManager* groupManager;

    // Methods
    ClientCoordinateConverter(GroupManagementService::GroupManagementGroupManager* manager);

    // Methods corresponding to Use Cases, designed for GUI interaction.
    // 'val1' and 'val2' represent x, y or r, theta based on 'isCartesian'.
    ClientCoordinateGroupDisplay handleCreateGroup(const std::string& label, double val1, double val2, bool isCartesian);

    bool handleModifyGroup(int id, const std::string& newLabel, double val1, double val2, bool isCartesian);

    bool handleDeleteGroup(int id);

    std::vector<ClientCoordinateGroupDisplay> handleViewAllGroups();

    std::vector<ClientCoordinateGroupDisplay> handleViewGroupByLabel(const std::string& label);
};

} // namespace ClientService

#endif // DCC_CLASS_DIAGRAM_HPP