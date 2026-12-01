#pragma once

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace Server {
class ServerApiFacade;
struct ServerCoordinateGroupDTO;
} // namespace Server

namespace Client {

struct ClientCartesianCoord {
    double x{0.0};
    double y{0.0};
};

struct ClientPolarCoord {
    double r{0.0};
    double theta{0.0};
};

class ClientCoordinateConverter {
public:
    ClientCoordinateConverter() = default;
    ~ClientCoordinateConverter() = default;

    ClientPolarCoord toPolar(const ClientCartesianCoord& cart) const;
    ClientCartesianCoord toCartesian(const ClientPolarCoord& polar) const;
};

class ClientCoordinateGroupViewModel {
public:
    ClientCoordinateGroupViewModel() = default;
    ~ClientCoordinateGroupViewModel() = default;

    std::optional<std::int32_t> id;
    std::string label;
    std::string timestampIso8601;

    ClientCartesianCoord cartesian;
    ClientPolarCoord polar;
};

class ClientServerGateway {
public:
    explicit ClientServerGateway(std::shared_ptr<Server::ServerApiFacade> serverApi);
    ~ClientServerGateway() = default;

    std::int32_t createGroupFromCartesian(const std::string& label, const ClientCartesianCoord& cart);
    std::int32_t createGroupFromPolar(const std::string& label, const ClientPolarCoord& polar);

    std::optional<ClientCoordinateGroupViewModel> getGroupByLabel(const std::string& label) const;
    std::vector<ClientCoordinateGroupViewModel> getAllGroups() const;

    bool updateGroup(const ClientCoordinateGroupViewModel& group);
    bool deleteGroupById(std::int32_t id);

private:
    std::shared_ptr<Server::ServerApiFacade> serverApi_;
};

class ClientCoordinateGroupController {
public:
    explicit ClientCoordinateGroupController(std::shared_ptr<ClientServerGateway> gateway,
                                            std::shared_ptr<ClientCoordinateConverter> converter);
    ~ClientCoordinateGroupController() = default;

    std::int32_t createFromCartesian(const std::string& label, double x, double y);
    std::int32_t createFromPolar(const std::string& label, double r, double theta);

    std::optional<ClientCoordinateGroupViewModel> findByLabel(const std::string& label) const;
    std::vector<ClientCoordinateGroupViewModel> listAll() const;

    bool modifyGroup(std::int32_t id,
                     const std::string& newLabel,
                     std::optional<ClientCartesianCoord> newCartesian,
                     std::optional<ClientPolarCoord> newPolar);

    bool removeGroup(std::int32_t id);

private:
    std::shared_ptr<ClientServerGateway> gateway_;
    std::shared_ptr<ClientCoordinateConverter> converter_;
};

class ClientSwingMainFrame {
public:
    explicit ClientSwingMainFrame(std::shared_ptr<ClientCoordinateGroupController> controller);
    ~ClientSwingMainFrame() = default;

    void show();
    void refreshList();
    void onCreateFromCartesian(const std::string& label, double x, double y);
    void onCreateFromPolar(const std::string& label, double r, double theta);
    void onSearchByLabel(const std::string& label);
    void onUpdate(std::int32_t id,
                  const std::string& newLabel,
                  bool hasCartesian, double x, double y,
                  bool hasPolar, double r, double theta);
    void onDelete(std::int32_t id);

private:
    std::shared_ptr<ClientCoordinateGroupController> controller_;
};

} // namespace Client

namespace Server {

struct ServerCartesianCoord {
    double x{0.0};
    double y{0.0};
};

struct ServerPolarCoord {
    double r{0.0};
    double theta{0.0};
};

class ServerCoordinateConverter {
public:
    ServerCoordinateConverter() = default;
    ~ServerCoordinateConverter() = default;

    ServerPolarCoord toPolar(const ServerCartesianCoord& cart) const;
    ServerCartesianCoord toCartesian(const ServerPolarCoord& polar) const;
};

class ServerCoordinateGroupEntity {
public:
    ServerCoordinateGroupEntity() = default;
    ~ServerCoordinateGroupEntity() = default;

    std::int32_t id{0};
    std::string label;
    std::string timestampIso8601;

    ServerCartesianCoord cartesian;
    ServerPolarCoord polar;
};

struct ServerCoordinateGroupDTO {
    std::optional<std::int32_t> id;
    std::string label;
    std::string timestampIso8601;

    ServerCartesianCoord cartesian;
    ServerPolarCoord polar;
};

class ServerCoordinateGroupMapper {
public:
    ServerCoordinateGroupMapper() = default;
    ~ServerCoordinateGroupMapper() = default;

    ServerCoordinateGroupDTO toDto(const ServerCoordinateGroupEntity& entity) const;
    ServerCoordinateGroupEntity toEntity(const ServerCoordinateGroupDTO& dto) const;
};

class ServerMySqlConnectionProvider {
public:
    ServerMySqlConnectionProvider(const std::string& host,
                                  std::uint16_t port,
                                  const std::string& database,
                                  const std::string& user,
                                  const std::string& password);
    ~ServerMySqlConnectionProvider() = default;

    const std::string& host() const;
    std::uint16_t port() const;
    const std::string& database() const;
    const std::string& user() const;

private:
    std::string host_;
    std::uint16_t port_{0};
    std::string database_;
    std::string user_;
    std::string password_;
};

class ServerCoordinateGroupRepository {
public:
    explicit ServerCoordinateGroupRepository(std::shared_ptr<ServerMySqlConnectionProvider> connectionProvider);
    ~ServerCoordinateGroupRepository() = default;

    std::int32_t insert(const ServerCoordinateGroupEntity& entity);
    std::optional<ServerCoordinateGroupEntity> findByLabel(const std::string& label) const;
    std::vector<ServerCoordinateGroupEntity> findAll() const;
    bool update(const ServerCoordinateGroupEntity& entity);
    bool removeById(std::int32_t id);

private:
    std::shared_ptr<ServerMySqlConnectionProvider> connectionProvider_;
};

class ServerCoordinateGroupService {
public:
    ServerCoordinateGroupService(std::shared_ptr<ServerCoordinateGroupRepository> repository,
                                 std::shared_ptr<ServerCoordinateConverter> converter);
    ~ServerCoordinateGroupService() = default;

    std::int32_t createFromCartesian(const std::string& label, const ServerCartesianCoord& cart);
    std::int32_t createFromPolar(const std::string& label, const ServerPolarCoord& polar);

    std::optional<ServerCoordinateGroupEntity> getByLabel(const std::string& label) const;
    std::vector<ServerCoordinateGroupEntity> getAll() const;

    bool updateGroup(const ServerCoordinateGroupEntity& updated);
    bool deleteById(std::int32_t id);

private:
    std::shared_ptr<ServerCoordinateGroupRepository> repository_;
    std::shared_ptr<ServerCoordinateConverter> converter_;
};

class ServerApiFacade {
public:
    explicit ServerApiFacade(std::shared_ptr<ServerCoordinateGroupService> service,
                             std::shared_ptr<ServerCoordinateGroupMapper> mapper);
    ~ServerApiFacade() = default;

    std::int32_t createGroupFromCartesian(const std::string& label, const ServerCartesianCoord& cart);
    std::int32_t createGroupFromPolar(const std::string& label, const ServerPolarCoord& polar);

    std::optional<ServerCoordinateGroupDTO> getGroupByLabel(const std::string& label) const;
    std::vector<ServerCoordinateGroupDTO> getAllGroups() const;

    bool updateGroup(const ServerCoordinateGroupDTO& group);
    bool deleteGroupById(std::int32_t id);

private:
    std::shared_ptr<ServerCoordinateGroupService> service_;
    std::shared_ptr<ServerCoordinateGroupMapper> mapper_;
};

} // namespace Server