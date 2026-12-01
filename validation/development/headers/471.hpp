#ifndef DCC_APPLICATION_CLASSES_HPP
#define DCC_APPLICATION_CLASSES_HPP

#include <string>
#include <vector>
#include <memory> // Included for completeness, though not strictly used for raw references/pointers in this header.

// Forward declarations for cross-namespace dependencies
namespace CoordinateConversionService {
    class CartesianCoordinate;
    class PolarCoordinate;
    class CoordinateConverter;
    class ConversionResult;
}

namespace DataPersistenceService {
    class DatabaseConnector;
    class CoordinateGroupRepository;
}

namespace CoordinateGroupService {
    class CoordinateGroupEntity;
    class CoordinateGroupManager;
    class CoordinateGroupRequest;
    class CoordinateGroupResponse;
    class CreateGroupRequest;
    class ModifyGroupRequest;
    class ViewGroupByLabelRequest;
    class DeleteGroupRequest;
    class GroupListResponse;
    class SingleGroupResponse;
}

namespace ApiService {
    class ApiGatewayController;
}

// Microservice 1: Coordinate Conversion Service
namespace CoordinateConversionService {

    class CartesianCoordinate {
    public:
        // Attributes
        double x;
        double y;

        // Methods
        CartesianCoordinate(double x_val = 0.0, double y_val = 0.0);
        double getX() const;
        double getY() const;
        void setX(double new_x);
        void setY(double new_y);
        std::string toString() const;
    };

    class PolarCoordinate {
    public:
        // Attributes
        double r;     // radius
        double theta; // angle in radians

        // Methods
        PolarCoordinate(double r_val = 0.0, double theta_val = 0.0);
        double getR() const;
        double getTheta() const;
        void setR(double new_r);
        void setTheta(double new_theta);
        std::string toString() const;
    };

    class ConversionResult {
    public:
        // Attributes
        CartesianCoordinate cartesian;
        PolarCoordinate polar;

        // Methods
        ConversionResult(const CartesianCoordinate& cart, const PolarCoordinate& pol);
        const CartesianCoordinate& getCartesian() const;
        const PolarCoordinate& getPolar() const;
    };

    class CoordinateConverter {
    public:
        // Methods
        PolarCoordinate convertToPolar(const CartesianCoordinate& cartesian) const;
        CartesianCoordinate convertToCartesian(const PolarCoordinate& polar) const;
    };

} // namespace CoordinateConversionService


// Microservice 2: Coordinate Group Management Service
namespace CoordinateGroupService {

    class CoordinateGroupEntity {
    public:
        // Attributes
        int id;
        std::string label;
        std::string timestamp; // e.g., "YYYY-MM-DD HH:MM:SS"
        CoordinateConversionService::CartesianCoordinate cartesian;
        CoordinateConversionService::PolarCoordinate polar;

        // Methods
        CoordinateGroupEntity(int id_val = 0, const std::string& label_val = "",
                              const std::string& timestamp_val = "",
                              const CoordinateConversionService::CartesianCoordinate& cart_val = CoordinateConversionService::CartesianCoordinate(),
                              const CoordinateConversionService::PolarCoordinate& pol_val = CoordinateConversionService::PolarCoordinate());
        int getId() const;
        const std::string& getLabel() const;
        const std::string& getTimestamp() const;
        const CoordinateConversionService::CartesianCoordinate& getCartesian() const;
        const CoordinateConversionService::PolarCoordinate& getPolar() const;

        void setId(int new_id);
        void setLabel(const std::string& new_label);
        void setTimestamp(const std::string& new_timestamp);
        void setCartesian(const CoordinateConversionService::CartesianCoordinate& new_cartesian);
        void setPolar(const CoordinateConversionService::PolarCoordinate& new_polar);
    };

    class CoordinateGroupRequest {
    public:
        // Attributes
        std::string label;
        std::string sourceType; // "Cartesian" or "Polar"
        double val1;
        double val2;

        // Methods
        CoordinateGroupRequest(const std::string& label_val = "", const std::string& sourceType_val = "",
                               double v1 = 0.0, double v2 = 0.0);
        virtual ~CoordinateGroupRequest() = default; // Virtual destructor for base class
        const std::string& getLabel() const;
        const std::string& getSourceType() const;
        double getVal1() const;
        double getVal2() const;
    };

    class CreateGroupRequest : public CoordinateGroupRequest {
    public:
        CreateGroupRequest(const std::string& label_val = "", const std::string& sourceType_val = "",
                           double v1 = 0.0, double v2 = 0.0);
    };

    class ModifyGroupRequest : public CoordinateGroupRequest {
    public:
        // Attributes
        int groupId;

        // Methods
        ModifyGroupRequest(int id_val = 0, const std::string& label_val = "",
                           const std::string& sourceType_val = "", double v1 = 0.0, double v2 = 0.0);
        int getGroupId() const;
    };

    class ViewGroupByLabelRequest {
    public:
        // Attributes
        std::string label;

        // Methods
        ViewGroupByLabelRequest(const std::string& label_val = "");
        const std::string& getLabel() const;
    };

    class DeleteGroupRequest {
    public:
        // Attributes
        int groupId;

        // Methods
        DeleteGroupRequest(int id_val = 0);
        int getGroupId() const;
    };

    class CoordinateGroupResponse {
    public:
        // Attributes
        bool success;
        std::string message;

        // Methods
        CoordinateGroupResponse(bool success_val = false, const std::string& message_val = "");
        virtual ~CoordinateGroupResponse() = default; // Virtual destructor for base class
        bool isSuccess() const;
        const std::string& getMessage() const;
    };

    class GroupListResponse : public CoordinateGroupResponse {
    public:
        // Attributes
        std::vector<CoordinateGroupEntity> groups;

        // Methods
        GroupListResponse(bool success_val = false, const std::string& message_val = "",
                          const std::vector<CoordinateGroupEntity>& groups_val = {});
        const std::vector<CoordinateGroupEntity>& getGroups() const;
    };

    class SingleGroupResponse : public CoordinateGroupResponse {
    public:
        // Attributes
        CoordinateGroupEntity group;

        // Methods
        SingleGroupResponse(bool success_val = false, const std::string& message_val = "",
                            const CoordinateGroupEntity& group_val = CoordinateGroupEntity());
        const CoordinateGroupEntity& getGroup() const;
    };

    class CoordinateGroupManager {
    public:
        // Attributes (dependencies)
        DataPersistenceService::CoordinateGroupRepository& repository;
        CoordinateConversionService::CoordinateConverter& converter;

        // Methods
        CoordinateGroupManager(DataPersistenceService::CoordinateGroupRepository& repo,
                               CoordinateConversionService::CoordinateConverter& conv);

        SingleGroupResponse createGroup(const CreateGroupRequest& request);
        SingleGroupResponse modifyGroup(const ModifyGroupRequest& request);
        CoordinateGroupResponse deleteGroup(const DeleteGroupRequest& request);
        GroupListResponse viewAllGroups();
        GroupListResponse viewGroupByLabel(const ViewGroupByLabelRequest& request);
    };

} // namespace CoordinateGroupService


// Microservice 3: Data Persistence Service
namespace DataPersistenceService {

    class DatabaseConnector {
    public:
        // Methods
        DatabaseConnector();
        bool connect(const std::string& dbUrl, const std::string& user, const std::string& password);
        void disconnect();
        // Placeholder for query execution methods. In a real scenario, these would handle
        // SQL queries and return appropriate results (e.g., result sets, affected rows).
        bool executeQuery(const std::string& query) const;
        int executeInsert(const std::string& query) const; // Returns auto-generated ID
        bool executeUpdate(const std::string& query) const;
        bool executeDelete(const std::string& query) const;
        // A method to simulate fetching data, returning a vector of string vectors (rows/columns)
        std::vector<std::vector<std::string>> fetchResults(const std::string& query) const;
    };

    class CoordinateGroupRepository {
    public:
        // Attributes (dependency)
        DatabaseConnector& connector;

        // Methods
        CoordinateGroupRepository(DatabaseConnector& conn);

        // CRUD operations
        int save(const CoordinateGroupService::CoordinateGroupEntity& group); // Returns ID of saved group
        bool update(const CoordinateGroupService::CoordinateGroupEntity& group);
        bool remove(int id);
        std::vector<CoordinateGroupService::CoordinateGroupEntity> findAll();
        CoordinateGroupService::CoordinateGroupEntity findById(int id); // Returns a default-constructed entity if not found
        std::vector<CoordinateGroupService::CoordinateGroupEntity> findByLabel(const std::string& label);
    };

} // namespace DataPersistenceService


// Microservice 4: API Service
namespace ApiService {

    class ApiGatewayController {
    public:
        // Attributes (dependency)
        CoordinateGroupService::CoordinateGroupManager& groupManager;

        // Methods
        ApiGatewayController(CoordinateGroupService::CoordinateGroupManager& manager);

        CoordinateGroupService::SingleGroupResponse handleCreateGroup(const CoordinateGroupService::CreateGroupRequest& request);
        CoordinateGroupService::SingleGroupResponse handleModifyGroup(const CoordinateGroupService::ModifyGroupRequest& request);
        CoordinateGroupService::CoordinateGroupResponse handleDeleteGroup(const CoordinateGroupService::DeleteGroupRequest& request);
        CoordinateGroupService::GroupListResponse handleViewAllGroups();
        CoordinateGroupService::GroupListResponse handleViewGroupByLabel(const CoordinateGroupService::ViewGroupByLabelRequest& request);
    };

} // namespace ApiService

#endif // DCC_APPLICATION_CLASSES_HPP