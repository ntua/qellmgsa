#pragma once

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace Server {
class ServerCoordinateGroup;
class ServerCoordinateGroupService;
class ServerCoordinateRepository;
class ServerMySqlConnection;
class ServerCoordinateConverter;
class ServerCoordinateValidator;
class ServerTimestampProvider;
class ServerIdGenerator;
class ServerRequestRouter;
class ServerApiController;
class ServerCreateGroupRequest;
class ServerModifyGroupRequest;
class ServerDeleteGroupRequest;
class ServerFindByLabelRequest;
class ServerViewAllRequest;
class ServerCoordinateGroupResponse;
class ServerCoordinateGroupListResponse;
class ServerErrorResponse;
} // namespace Server

namespace Client {

enum class ClientCoordinateType : std::uint8_t {
    Cartesian = 0,
    Polar = 1
};

class ClientCartesianCoordinate final {
public:
    ClientCartesianCoordinate() = default;
    ClientCartesianCoordinate(double x, double y);

    double getX() const;
    double getY() const;

    void setX(double x);
    void setY(double y);

private:
    double m_x{0.0};
    double m_y{0.0};
};

class ClientPolarCoordinate final {
public:
    ClientPolarCoordinate() = default;
    ClientPolarCoordinate(double r, double theta);

    double getR() const;
    double getTheta() const;

    void setR(double r);
    void setTheta(double theta);

private:
    double m_r{0.0};
    double m_theta{0.0};
};

class ClientCoordinateGroupDto final {
public:
    ClientCoordinateGroupDto() = default;

    std::int32_t getId() const;
    const std::string& getTimestampIso8601() const;
    const std::string& getLabel() const;
    const ClientCartesianCoordinate& getCartesian() const;
    const ClientPolarCoordinate& getPolar() const;

    void setId(std::int32_t id);
    void setTimestampIso8601(std::string timestampIso8601);
    void setLabel(std::string label);
    void setCartesian(ClientCartesianCoordinate cartesian);
    void setPolar(ClientPolarCoordinate polar);

private:
    std::int32_t m_id{0};
    std::string m_timestampIso8601;
    std::string m_label;
    ClientCartesianCoordinate m_cartesian;
    ClientPolarCoordinate m_polar;
};

class ClientValidationError final {
public:
    ClientValidationError() = default;
    ClientValidationError(std::string field, std::string message);

    const std::string& getField() const;
    const std::string& getMessage() const;

private:
    std::string m_field;
    std::string m_message;
};

class ClientInputValidator final {
public:
    ClientInputValidator() = default;

    std::vector<ClientValidationError> validateCreate(
        ClientCoordinateType sourceType,
        const std::string& label,
        const std::optional<ClientCartesianCoordinate>& cartesian,
        const std::optional<ClientPolarCoordinate>& polar
    ) const;

    std::vector<ClientValidationError> validateModify(
        std::int32_t id,
        ClientCoordinateType sourceType,
        const std::string& newLabel,
        const std::optional<ClientCartesianCoordinate>& cartesian,
        const std::optional<ClientPolarCoordinate>& polar
    ) const;

    std::vector<ClientValidationError> validateLabelFilter(const std::string& label) const;
};

class ClientCreateGroupCommand final {
public:
    ClientCreateGroupCommand() = default;

    ClientCoordinateType getSourceType() const;
    const std::string& getLabel() const;
    const std::optional<ClientCartesianCoordinate>& getCartesian() const;
    const std::optional<ClientPolarCoordinate>& getPolar() const;

    void setSourceType(ClientCoordinateType type);
    void setLabel(std::string label);
    void setCartesian(std::optional<ClientCartesianCoordinate> cartesian);
    void setPolar(std::optional<ClientPolarCoordinate> polar);

private:
    ClientCoordinateType m_sourceType{ClientCoordinateType::Cartesian};
    std::string m_label;
    std::optional<ClientCartesianCoordinate> m_cartesian;
    std::optional<ClientPolarCoordinate> m_polar;
};

class ClientModifyGroupCommand final {
public:
    ClientModifyGroupCommand() = default;

    std::int32_t getId() const;
    ClientCoordinateType getSourceType() const;
    const std::string& getNewLabel() const;
    const std::optional<ClientCartesianCoordinate>& getCartesian() const;
    const std::optional<ClientPolarCoordinate>& getPolar() const;

    void setId(std::int32_t id);
    void setSourceType(ClientCoordinateType type);
    void setNewLabel(std::string newLabel);
    void setCartesian(std::optional<ClientCartesianCoordinate> cartesian);
    void setPolar(std::optional<ClientPolarCoordinate> polar);

private:
    std::int32_t m_id{0};
    ClientCoordinateType m_sourceType{ClientCoordinateType::Cartesian};
    std::string m_newLabel;
    std::optional<ClientCartesianCoordinate> m_cartesian;
    std::optional<ClientPolarCoordinate> m_polar;
};

class ClientDeleteGroupCommand final {
public:
    ClientDeleteGroupCommand() = default;
    explicit ClientDeleteGroupCommand(std::int32_t id);

    std::int32_t getId() const;
    void setId(std::int32_t id);

private:
    std::int32_t m_id{0};
};

class ClientFindByLabelQuery final {
public:
    ClientFindByLabelQuery() = default;
    explicit ClientFindByLabelQuery(std::string label);

    const std::string& getLabel() const;
    void setLabel(std::string label);

private:
    std::string m_label;
};

class ClientViewAllQuery final {
public:
    ClientViewAllQuery() = default;
};

class ClientApiResult final {
public:
    ClientApiResult() = default;

    bool isSuccess() const;
    const std::string& getErrorMessage() const;
    const std::vector<ClientCoordinateGroupDto>& getGroups() const;

    void setSuccess(bool success);
    void setErrorMessage(std::string message);
    void setGroups(std::vector<ClientCoordinateGroupDto> groups);

private:
    bool m_success{false};
    std::string m_errorMessage;
    std::vector<ClientCoordinateGroupDto> m_groups;
};

class ClientServerTransport final {
public:
    ClientServerTransport() = default;
    explicit ClientServerTransport(std::shared_ptr<Server::ServerRequestRouter> serverRouter);

    ClientApiResult createGroup(const ClientCreateGroupCommand& cmd);
    ClientApiResult modifyGroup(const ClientModifyGroupCommand& cmd);
    ClientApiResult deleteGroup(const ClientDeleteGroupCommand& cmd);
    ClientApiResult viewAll(const ClientViewAllQuery& query);
    ClientApiResult findByLabel(const ClientFindByLabelQuery& query);

private:
    std::shared_ptr<Server::ServerRequestRouter> m_serverRouter;
};

class ClientCoordinateGroupController final {
public:
    ClientCoordinateGroupController(
        std::shared_ptr<ClientServerTransport> transport,
        std::shared_ptr<ClientInputValidator> validator
    );

    ClientApiResult onAddPressed(const ClientCreateGroupCommand& cmd);
    ClientApiResult onUpdatePressed(const ClientModifyGroupCommand& cmd);
    ClientApiResult onDeletePressed(const ClientDeleteGroupCommand& cmd);
    ClientApiResult onViewAllPressed(const ClientViewAllQuery& query);
    ClientApiResult onViewByLabelPressed(const ClientFindByLabelQuery& query);

private:
    std::shared_ptr<ClientServerTransport> m_transport;
    std::shared_ptr<ClientInputValidator> m_validator;
};

class ClientCoordinateGroupView final {
public:
    ClientCoordinateGroupView() = default;

    void showGroups(const std::vector<ClientCoordinateGroupDto>& groups);
    void showError(const std::string& message);
    void clearList();

    ClientCreateGroupCommand readCreateForm() const;
    ClientModifyGroupCommand readModifyForm() const;
    ClientDeleteGroupCommand readDeleteSelection() const;
    ClientFindByLabelQuery readLabelFilter() const;

    void bindController(std::shared_ptr<ClientCoordinateGroupController> controller);

private:
    std::shared_ptr<ClientCoordinateGroupController> m_controller;
};

class ClientApplication final {
public:
    ClientApplication(
        std::shared_ptr<ClientCoordinateGroupView> view,
        std::shared_ptr<ClientCoordinateGroupController> controller
    );

    void run();

private:
    std::shared_ptr<ClientCoordinateGroupView> m_view;
    std::shared_ptr<ClientCoordinateGroupController> m_controller;
};

} // namespace Client

namespace Server {

class ServerCartesianCoordinate final {
public:
    ServerCartesianCoordinate() = default;
    ServerCartesianCoordinate(double x, double y);

    double getX() const;
    double getY() const;

    void setX(double x);
    void setY(double y);

private:
    double m_x{0.0};
    double m_y{0.0};
};

class ServerPolarCoordinate final {
public:
    ServerPolarCoordinate() = default;
    ServerPolarCoordinate(double r, double theta);

    double getR() const;
    double getTheta() const;

    void setR(double r);
    void setTheta(double theta);

private:
    double m_r{0.0};
    double m_theta{0.0};
};

class ServerCoordinateGroup final {
public:
    ServerCoordinateGroup() = default;

    std::int32_t getId() const;
    const std::string& getTimestampIso8601() const;
    const std::string& getLabel() const;
    const ServerCartesianCoordinate& getCartesian() const;
    const ServerPolarCoordinate& getPolar() const;

    void setId(std::int32_t id);
    void setTimestampIso8601(std::string timestampIso8601);
    void setLabel(std::string label);
    void setCartesian(ServerCartesianCoordinate cartesian);
    void setPolar(ServerPolarCoordinate polar);

private:
    std::int32_t m_id{0};
    std::string m_timestampIso8601;
    std::string m_label;
    ServerCartesianCoordinate m_cartesian;
    ServerPolarCoordinate m_polar;
};

class ServerCreateGroupRequest final {
public:
    ServerCreateGroupRequest() = default;

    const std::string& getLabel() const;
    bool isSourceCartesian() const;
    bool isSourcePolar() const;

    const std::optional<ServerCartesianCoordinate>& getCartesian() const;
    const std::optional<ServerPolarCoordinate>& getPolar() const;

    void setLabel(std::string label);
    void setSourceCartesian(bool v);
    void setSourcePolar(bool v);
    void setCartesian(std::optional<ServerCartesianCoordinate> cartesian);
    void setPolar(std::optional<ServerPolarCoordinate> polar);

private:
    std::string m_label;
    bool m_sourceCartesian{true};
    bool m_sourcePolar{false};
    std::optional<ServerCartesianCoordinate> m_cartesian;
    std::optional<ServerPolarCoordinate> m_polar;
};

class ServerModifyGroupRequest final {
public:
    ServerModifyGroupRequest() = default;

    std::int32_t getId() const;
    const std::string& getNewLabel() const;
    bool isSourceCartesian() const;
    bool isSourcePolar() const;

    const std::optional<ServerCartesianCoordinate>& getCartesian() const;
    const std::optional<ServerPolarCoordinate>& getPolar() const;

    void setId(std::int32_t id);
    void setNewLabel(std::string newLabel);
    void setSourceCartesian(bool v);
    void setSourcePolar(bool v);
    void setCartesian(std::optional<ServerCartesianCoordinate> cartesian);
    void setPolar(std::optional<ServerPolarCoordinate> polar);

private:
    std::int32_t m_id{0};
    std::string m_newLabel;
    bool m_sourceCartesian{true};
    bool m_sourcePolar{false};
    std::optional<ServerCartesianCoordinate> m_cartesian;
    std::optional<ServerPolarCoordinate> m_polar;
};

class ServerDeleteGroupRequest final {
public:
    ServerDeleteGroupRequest() = default;
    explicit ServerDeleteGroupRequest(std::int32_t id);

    std::int32_t getId() const;
    void setId(std::int32_t id);

private:
    std::int32_t m_id{0};
};

class ServerFindByLabelRequest final {
public:
    ServerFindByLabelRequest() = default;
    explicit ServerFindByLabelRequest(std::string label);

    const std::string& getLabel() const;
    void setLabel(std::string label);

private:
    std::string m_label;
};

class ServerViewAllRequest final {
public:
    ServerViewAllRequest() = default;
};

class ServerCoordinateGroupResponse final {
public:
    ServerCoordinateGroupResponse() = default;

    bool isSuccess() const;
    const std::string& getErrorMessage() const;
    const std::optional<ServerCoordinateGroup>& getGroup() const;

    void setSuccess(bool success);
    void setErrorMessage(std::string message);
    void setGroup(std::optional<ServerCoordinateGroup> group);

private:
    bool m_success{false};
    std::string m_errorMessage;
    std::optional<ServerCoordinateGroup> m_group;
};

class ServerCoordinateGroupListResponse final {
public:
    ServerCoordinateGroupListResponse() = default;

    bool isSuccess() const;
    const std::string& getErrorMessage() const;
    const std::vector<ServerCoordinateGroup>& getGroups() const;

    void setSuccess(bool success);
    void setErrorMessage(std::string message);
    void setGroups(std::vector<ServerCoordinateGroup> groups);

private:
    bool m_success{false};
    std::string m_errorMessage;
    std::vector<ServerCoordinateGroup> m_groups;
};

class ServerErrorResponse final {
public:
    ServerErrorResponse() = default;
    explicit ServerErrorResponse(std::string message);

    const std::string& getMessage() const;

private:
    std::string m_message;
};

class ServerCoordinateConverter final {
public:
    ServerCoordinateConverter() = default;

    ServerPolarCoordinate toPolar(const ServerCartesianCoordinate& cartesian) const;
    ServerCartesianCoordinate toCartesian(const ServerPolarCoordinate& polar) const;
};

class ServerCoordinateValidator final {
public:
    ServerCoordinateValidator() = default;

    std::optional<std::string> validateLabel(const std::string& label) const;
    std::optional<std::string> validateCartesian(const ServerCartesianCoordinate& cartesian) const;
    std::optional<std::string> validatePolar(const ServerPolarCoordinate& polar) const;
};

class ServerTimestampProvider final {
public:
    ServerTimestampProvider() = default;

    std::string nowIso8601() const;
};

class ServerIdGenerator final {
public:
    ServerIdGenerator() = default;

    std::int32_t nextId() const;
};

class ServerMySqlConnection final {
public:
    ServerMySqlConnection() = default;
    ServerMySqlConnection(std::string host, std::uint16_t port, std::string database, std::string user, std::string password);

    bool connect();
    void disconnect();
    bool isConnected() const;

private:
    std::string m_host;
    std::uint16_t m_port{3306};
    std::string m_database;
    std::string m_user;
    std::string m_password;
    bool m_connected{false};
};

class ServerCoordinateRepository final {
public:
    explicit ServerCoordinateRepository(std::shared_ptr<ServerMySqlConnection> connection);

    bool insert(const ServerCoordinateGroup& group);
    bool update(const ServerCoordinateGroup& group);
    bool removeById(std::int32_t id);

    std::vector<ServerCoordinateGroup> findAll() const;
    std::vector<ServerCoordinateGroup> findByLabel(const std::string& label) const;
    std::optional<ServerCoordinateGroup> findById(std::int32_t id) const;

    bool labelExists(const std::string& label) const;

private:
    std::shared_ptr<ServerMySqlConnection> m_connection;
};

class ServerCoordinateGroupService final {
public:
    ServerCoordinateGroupService(
        std::shared_ptr<ServerCoordinateRepository> repository,
        std::shared_ptr<ServerCoordinateConverter> converter,
        std::shared_ptr<ServerCoordinateValidator> validator,
        std::shared_ptr<ServerTimestampProvider> timestampProvider,
        std::shared_ptr<ServerIdGenerator> idGenerator
    );

    ServerCoordinateGroupResponse createGroup(const ServerCreateGroupRequest& request);
    ServerCoordinateGroupResponse modifyGroup(const ServerModifyGroupRequest& request);
    ServerCoordinateGroupResponse deleteGroup(const ServerDeleteGroupRequest& request);

    ServerCoordinateGroupListResponse viewAll(const ServerViewAllRequest& request);
    ServerCoordinateGroupListResponse findByLabel(const ServerFindByLabelRequest& request);

private:
    std::shared_ptr<ServerCoordinateRepository> m_repository;
    std::shared_ptr<ServerCoordinateConverter> m_converter;
    std::shared_ptr<ServerCoordinateValidator> m_validator;
    std::shared_ptr<ServerTimestampProvider> m_timestampProvider;
    std::shared_ptr<ServerIdGenerator> m_idGenerator;
};

class ServerApiController final {
public:
    explicit ServerApiController(std::shared_ptr<ServerCoordinateGroupService> service);

    ServerCoordinateGroupResponse handleCreate(const ServerCreateGroupRequest& request);
    ServerCoordinateGroupResponse handleModify(const ServerModifyGroupRequest& request);
    ServerCoordinateGroupResponse handleDelete(const ServerDeleteGroupRequest& request);

    ServerCoordinateGroupListResponse handleViewAll(const ServerViewAllRequest& request);
    ServerCoordinateGroupListResponse handleFindByLabel(const ServerFindByLabelRequest& request);

private:
    std::shared_ptr<ServerCoordinateGroupService> m_service;
};

class ServerRequestRouter final {
public:
    explicit ServerRequestRouter(std::shared_ptr<ServerApiController> controller);

    ServerCoordinateGroupResponse routeCreate(const ServerCreateGroupRequest& request);
    ServerCoordinateGroupResponse routeModify(const ServerModifyGroupRequest& request);
    ServerCoordinateGroupResponse routeDelete(const ServerDeleteGroupRequest& request);

    ServerCoordinateGroupListResponse routeViewAll(const ServerViewAllRequest& request);
    ServerCoordinateGroupListResponse routeFindByLabel(const ServerFindByLabelRequest& request);

private:
    std::shared_ptr<ServerApiController> m_controller;
};

class ServerApplication final {
public:
    ServerApplication(
        std::shared_ptr<ServerMySqlConnection> connection,
        std::shared_ptr<ServerRequestRouter> router
    );

    bool start();
    void stop();

    std::shared_ptr<ServerRequestRouter> getRouter() const;

private:
    std::shared_ptr<ServerMySqlConnection> m_connection;
    std::shared_ptr<ServerRequestRouter> m_router;
};

} // namespace Server