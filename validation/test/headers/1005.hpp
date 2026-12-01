#include <string>
#include <vector>
#include <chrono>
#include <memory>

namespace CoordService {
    // Represents a single coordinate in Cartesian form
    class CartesianCoordinate {
    public:
        double x;
        double y;

        CartesianCoordinate(double xVal, double yVal);
        // Conversion to polar
    };

    // Represents a single coordinate in Polar form
    class PolarCoordinate {
    public:
        double r;
        double theta; // in radians

        PolarCoordinate(double rVal, double thetaVal);
        // Conversion to cartesian
    };

    // Core entity representing a coordinate group (both forms)
    class CoordinateGroup {
    public:
        int id;
        std::string label;
        std::chrono::system_clock::time_point timestamp;
        CartesianCoordinate cartesian;
        PolarCoordinate polar;

        CoordinateGroup(int idVal, const std::string& labelVal,
                        const CartesianCoordinate& cart,
                        const PolarCoordinate& pol);
        CoordinateGroup(int idVal, const std::string& labelVal,
                        const PolarCoordinate& pol,
                        const CartesianCoordinate& cart);
    };

    // Abstract interface for coordinate group persistence
    class ICoordinateGroupRepository {
    public:
        virtual ~ICoordinateGroupRepository() = default;
        virtual int insert(const CoordinateGroup& group) = 0;
        virtual bool update(const CoordinateGroup& group) = 0;
        virtual bool remove(int id) = 0;
        virtual CoordinateGroup* findById(int id) = 0;
        virtual std::vector<CoordinateGroup*> findByLabel(const std::string& label) = 0;
        virtual std::vector<CoordinateGroup*> findAll() = 0;
    };

    // Service layer for coordinate group operations
    class CoordinateGroupService {
    public:
        CoordinateGroupService(ICoordinateGroupRepository* repo);
        int createCoordinateGroup(const std::string& label, const CartesianCoordinate& cart);
        int createCoordinateGroup(const std::string& label, const PolarCoordinate& pol);
        bool modifyCoordinateGroup(int id, const std::string& newLabel = "", 
                                   const CartesianCoordinate* newCart = nullptr,
                                   const PolarCoordinate* newPol = nullptr);
        bool deleteCoordinateGroup(int id);
        CoordinateGroup* getCoordinateGroupById(int id);
        std::vector<CoordinateGroup*> getCoordinateGroupsByLabel(const std::string& label);
        std::vector<CoordinateGroup*> getAllCoordinateGroups();

    private:
        ICoordinateGroupRepository* repository;
    };
}

namespace DatabaseService {
    // Concrete implementation of coordinate group repository using MySQL
    class MySqlCoordinateGroupRepository : public CoordService::ICoordinateGroupRepository {
    public:
        MySqlCoordinateGroupRepository(const std::string& host, const std::string& user,
                                       const std::string& password, const std::string& database);
        ~MySqlCoordinateGroupRepository() override;

        int insert(const CoordService::CoordinateGroup& group) override;
        bool update(const CoordService::CoordinateGroup& group) override;
        bool remove(int id) override;
        CoordService::CoordinateGroup* findById(int id) override;
        std::vector<CoordService::CoordinateGroup*> findByLabel(const std::string& label) override;
        std::vector<CoordService::CoordinateGroup*> findAll() override;

    private:
        void* connectionHandle; // Opaque pointer to MySQL connection (avoid dependency on mysql.h)
    };
}

namespace ApiGatewayService {
    // DTO for coordinate group requests
    class CoordinateGroupRequest {
    public:
        std::string label;
        double x, y; // Cartesian
        double r, theta; // Polar

        CoordinateGroupRequest();
    };

    // DTO for coordinate group responses
    class CoordinateGroupResponse {
    public:
        int id;
        std::string label;
        long timestampEpoch;
        double x, y; // Cartesian
        double r, theta; // Polar

        CoordinateGroupResponse();
    };

    // API facade to coordinate group service
    class CoordinationApi {
    public:
        CoordinationApi(CoordService::CoordinateGroupService* service);
        
        int createCoordinateGroup(const CoordinateGroupRequest& request);
        bool modifyCoordinateGroup(int id, const CoordinateGroupRequest& request);
        bool deleteCoordinateGroup(int id);
        CoordinateGroupResponse* getCoordinateGroupById(int id);
        std::vector<CoordinateGroupResponse*> getCoordinateGroupsByLabel(const std::string& label);
        std::vector<CoordinateGroupResponse*> getAllCoordinateGroups();

    private:
        CoordService::CoordinateGroupService* service;
    };
}

namespace FrontendService {
    // Swing-like Java abstraction simulation (for completeness, not actual Java code)
    class CoordinateGroupView {
    public:
        virtual ~CoordinateGroupView() = default;
        virtual void showCoordinateGroups(const std::vector<ApiGatewayService::CoordinateGroupResponse*>& groups) = 0;
        virtual void showSingleCoordinateGroup(const ApiGatewayService::CoordinateGroupResponse* group) = 0;
        virtual void showErrorMessage(const std::string& message) = 0;
    };

    // Controller to bridge view and API
    class CoordinateGroupController {
    public:
        CoordinateGroupController(ApiGatewayService::CoordinationApi* api, CoordinateGroupView* view);
        
        void onCreateCoordinateGroup(const ApiGatewayService::CoordinateGroupRequest& request);
        void onModifyCoordinateGroup(int id, const ApiGatewayService::CoordinateGroupRequest& request);
        void onDeleteCoordinateGroup(int id);
        void onViewCoordinateGroupById(int id);
        void onViewCoordinateGroupsByLabel(const std::string& label);
        void onViewAllCoordinateGroups();

    private:
        ApiGatewayService::CoordinationApi* api;
        CoordinateGroupView* view;
    };
}