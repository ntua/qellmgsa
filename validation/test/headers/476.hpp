#ifndef DCC_CLASS_DIAGRAM_HPP
#define DCC_CLASS_DIAGRAM_HPP

#include <string>
#include <vector>
#include <memory>   // For std::shared_ptr
#include <optional> // For std::optional
#include <utility>  // For std::pair

// Forward declarations for cross-namespace dependencies
namespace PersistenceService {
    class CoordinateGroupRepository;
}

namespace CoordinateService {
    class CoordinateGroupManager;
    class CartesianCoordinate;
    class PolarCoordinate;
    class CoordinateGroupEntity;
}

namespace ClientService {
    class DCCUserInterface;
}

// Microservice 1: CoordinateService - Handles core business logic and coordinate conversions
namespace CoordinateService {

    /**
     * @brief Represents Cartesian coordinates (x, y).
     */
    class CartesianCoordinate {
    public:
        double x;
        double y;

        CartesianCoordinate(double x, double y);

        double getX() const;
        double getY() const;
    };

    /**
     * @brief Represents Polar coordinates (r, theta).
     */
    class PolarCoordinate {
    public:
        double r;
        double theta; // Angle in radians

        PolarCoordinate(double r, double theta);

        double getR() const;
        double getTheta() const;
    };

    /**
     * @brief Represents a Coordinate Group, containing both Cartesian and Polar forms,
     *        along with a label, ID, and timestamp. This is the core data entity.
     */
    class CoordinateGroupEntity {
    public:
        int id;
        std::string label;
        std::string timestamp; // Automatically assigned creation date and time
        CartesianCoordinate cartesian;
        PolarCoordinate polar;

        CoordinateGroupEntity(int id, const std::string& label, const std::string& timestamp,
                              const CartesianCoordinate& cartesian, const PolarCoordinate& polar);

        int getId() const;
        const std::string& getLabel() const;
        const std::string& getTimestamp() const;
        const CartesianCoordinate& getCartesian() const;
        const PolarCoordinate& getPolar() const;

        void setLabel(const std::string& newLabel);
        void setCartesian(const CartesianCoordinate& newCartesian);
        void setPolar(const PolarCoordinate& newPolar);
    };

    /**
     * @brief Provides methods for converting between Cartesian and Polar coordinate systems.
     */
    class CoordinateConverter {
    public:
        PolarCoordinate convertToPolar(const CartesianCoordinate& cartesian) const;
        CartesianCoordinate convertToCartesian(const PolarCoordinate& polar) const;
    };

    /**
     * @brief Manages the business logic for CoordinateGroupEntity operations (CRUD and conversion).
     *        Orchestrates interactions with the PersistenceService for data storage.
     */
    class CoordinateGroupManager {
    private:
        std::shared_ptr<PersistenceService::CoordinateGroupRepository> repository;
        std::shared_ptr<CoordinateConverter> converter;

    public:
        CoordinateGroupManager(std::shared_ptr<PersistenceService::CoordinateGroupRepository> repository,
                               std::shared_ptr<CoordinateConverter> converter);

        CoordinateGroupEntity createGroup(const std::string& label, const CartesianCoordinate& sourceCartesian);
        CoordinateGroupEntity createGroup(const std::string& label, const PolarCoordinate& sourcePolar);
        
        void modifyGroup(int id, const std::string& newLabel, const CartesianCoordinate& newCartesian);
        void modifyGroup(int id, const std::string& newLabel, const PolarCoordinate& newPolar);
        
        void deleteGroup(int id);
        
        std::vector<CoordinateGroupEntity> getAllGroups() const;
        std::optional<CoordinateGroupEntity> getGroupByLabel(const std::string& label) const;
    };

} // namespace CoordinateService

// Microservice 2: PersistenceService - Handles database interactions
namespace PersistenceService {

    /**
     * @brief Manages the connection to the MySQL database.
     */
    class DatabaseConnection {
    public:
        std::string host;
        std::string user;
        std::string password;
        std::string dbName;

        DatabaseConnection(const std::string& host, const std::string& user,
                           const std::string& password, const std::string& dbName);

        bool connect();
        void disconnect();
        // Placeholder for generic query execution, actual implementation would use a MySQL driver
        // For class diagram, we can abstract this.
        // std::unique_ptr<ResultSet> executeQuery(const std::string& query);
        // int executeUpdate(const std::string& query);
    };

    /**
     * @brief Provides data access operations (CRUD) for CoordinateGroupEntity objects
     *        to and from the database.
     */
    class CoordinateGroupRepository {
    private:
        std::shared_ptr<DatabaseConnection> dbConnection;

    public:
        CoordinateGroupRepository(std::shared_ptr<DatabaseConnection> dbConnection);

        void save(const CoordinateService::CoordinateGroupEntity& group);
        void update(const CoordinateService::CoordinateGroupEntity& group);
        void remove(int id);
        
        std::optional<CoordinateService::CoordinateGroupEntity> findById(int id) const;
        std::optional<CoordinateService::CoordinateGroupEntity> findByLabel(const std::string& label) const;
        std::vector<CoordinateService::CoordinateGroupEntity> findAll() const;
    };

} // namespace PersistenceService

// Microservice 3: ClientService - Represents the client-side application logic (GUI interaction)
namespace ClientService {

    /**
     * @brief Helper class to encapsulate input data received from the user interface.
     *        Uses std::optional to indicate if coordinate types are provided.
     */
    class ClientInputData {
    public:
        std::string label;
        std::optional<CoordinateService::CartesianCoordinate> cartesian;
        std::optional<CoordinateService::PolarCoordinate> polar;

        // Constructor for Cartesian input
        ClientInputData(const std::string& label, const CoordinateService::CartesianCoordinate& cartesian);
        // Constructor for Polar input
        ClientInputData(const std::string& label, const CoordinateService::PolarCoordinate& polar);
        // Default constructor for cases where only label is needed or no coordinates
        ClientInputData(const std::string& label = "");
    };

    /**
     * @brief Abstracts the graphical user interface (GUI) interactions,
     *        handling input prompts and output displays.
     */
    class DCCUserInterface {
    public:
        void displayMessage(const std::string& message) const;
        void displayError(const std::string& errorMessage) const;
        
        ClientInputData getCreateGroupInput() const;
        // Returns ID of group to modify and new data (label and/or coordinates)
        std::pair<int, ClientInputData> getModifyGroupInput() const; 
        int getDeleteGroupSelection() const; // Returns ID of group to delete
        std::string getLabelForSearch() const;
        
        void displayCoordinateGroups(const std::vector<CoordinateService::CoordinateGroupEntity>& groups) const;
        void displayCoordinateGroup(const CoordinateService::CoordinateGroupEntity& group) const;
    };

    /**
     * @brief The main client-side application logic, coordinating user interface
     *        interactions with the CoordinateService.
     */
    class DCCClientApplication {
    private:
        std::shared_ptr<DCCUserInterface> ui;
        std::shared_ptr<CoordinateService::CoordinateGroupManager> groupManager;

    public:
        DCCClientApplication(std::shared_ptr<DCCUserInterface> ui,
                             std::shared_ptr<CoordinateService::CoordinateGroupManager> groupManager);

        void run();
        void handleCreateGroup();
        void handleModifyGroup();
        void handleDeleteGroup();
        void handleViewAllGroups();
        void handleViewGroupByLabel();
    };

} // namespace ClientService

#endif // DCC_CLASS_DIAGRAM_HPP