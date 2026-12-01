#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <optional>

namespace Server {
class ServerApi;
struct ServerCoordinateGroupDTO;
}

namespace Client {

struct ClientCartesianCoord final {
    double x{0.0};
    double y{0.0};
};

struct ClientPolarCoord final {
    double r{0.0};
    double theta{0.0};
};

struct ClientCoordinateGroupViewModel final {
    std::int32_t id{0};
    std::string label;
    std::string timestampIso8601;
    ClientCartesianCoord cartesian;
    ClientPolarCoord polar;
};

class ClientCoordinateConverter final {
public:
    ClientCartesianCoord toCartesian(const ClientPolarCoord& polar) const;
    ClientPolarCoord toPolar(const ClientCartesianCoord& cartesian) const;
};

class ClientDtoMapper final {
public:
    ClientCoordinateGroupViewModel toViewModel(const Server::ServerCoordinateGroupDTO& dto) const;
    Server::ServerCoordinateGroupDTO toDtoForCreateFromCartesian(const std::string& label, const ClientCartesianCoord& cartesian) const;
    Server::ServerCoordinateGroupDTO toDtoForCreateFromPolar(const std::string& label, const ClientPolarCoord& polar) const;
    Server::ServerCoordinateGroupDTO toDtoForUpdate(const ClientCoordinateGroupViewModel& vm) const;
};

class ClientServerGateway final {
public:
    explicit ClientServerGateway(Server::ServerApi& serverApi);

    std::int32_t createGroupFromCartesian(const std::string& label, const ClientCartesianCoord& cartesian);
    std::int32_t createGroupFromPolar(const std::string& label, const ClientPolarCoord& polar);

    std::optional<ClientCoordinateGroupViewModel> getGroupByLabel(const std::string& label);
    std::vector<ClientCoordinateGroupViewModel> getAllGroups();

    bool updateGroup(const ClientCoordinateGroupViewModel& updated);
    bool deleteGroupById(std::int32_t id);

private:
    Server::ServerApi& serverApi_;
    ClientDtoMapper mapper_;
};

class ClientCoordinateController final {
public:
    explicit ClientCoordinateController(ClientServerGateway& gateway);

    std::int32_t createFromCartesian(const std::string& label, double x, double y);
    std::int32_t createFromPolar(const std::string& label, double r, double theta);

    std::optional<ClientCoordinateGroupViewModel> findByLabel(const std::string& label);
    std::vector<ClientCoordinateGroupViewModel> listAll();

    bool modifyGroup(const ClientCoordinateGroupViewModel& updated);
    bool removeGroup(std::int32_t id);

private:
    ClientServerGateway& gateway_;
};

class ClientSwingMainWindow final {
public:
    explicit ClientSwingMainWindow(ClientCoordinateController& controller);

    void show();
    void refreshList();
    void onCreateFromCartesian(const std::string& label, double x, double y);
    void onCreateFromPolar(const std::string& label, double r, double theta);
    void onSearchByLabel(const std::string& label);
    void onUpdateSelected(const ClientCoordinateGroupViewModel& updated);
    void onDeleteSelected(std::int32_t id);

private:
    ClientCoordinateController& controller_;
};

} // namespace Client

namespace Server {

struct ServerCartesianCoord final {
    double x{0.0};
    double y{0.0};
};

struct ServerPolarCoord final {
    double r{0.0};
    double theta{0.0};
};

struct ServerCoordinateGroupDTO final {
    std::int32_t id{0};
    std::string label;
    std::string timestampIso8601;
    ServerCartesianCoord cartesian;
    ServerPolarCoord polar;
};

class ServerCoordinateGroupEntity final {
public:
    ServerCoordinateGroupEntity();
    ServerCoordinateGroupEntity(std::int32_t id,
                                std::string label,
                                std::string timestampIso8601,
                                const ServerCartesianCoord& cartesian,
                                const ServerPolarCoord& polar);

    std::int32_t id() const;
    const std::string& label() const;
    const std::string& timestampIso8601() const;
    const ServerCartesianCoord& cartesian() const;
    const ServerPolarCoord& polar() const;

    void setLabel(const std::string& label);
    void setCartesian(const ServerCartesianCoord& cartesian);
    void setPolar(const ServerPolarCoord& polar);

private:
    std::int32_t id_{0};
    std::string label_;
    std::string timestampIso8601_;
    ServerCartesianCoord cartesian_;
    ServerPolarCoord polar_;
};

class ServerCoordinateConverter final {
public:
    ServerCartesianCoord toCartesian(const ServerPolarCoord& polar) const;
    ServerPolarCoord toPolar(const ServerCartesianCoord& cartesian) const;
};

class ServerTimestampProvider final {
public:
    std::string nowIso8601() const;
};

class ServerCoordinateGroupRepository final {
public:
    virtual ~ServerCoordinateGroupRepository() = default;

    virtual std::int32_t insert(const ServerCoordinateGroupEntity& entity) = 0;
    virtual std::optional<ServerCoordinateGroupEntity> findByLabel(const std::string& label) = 0;
    virtual std::vector<ServerCoordinateGroupEntity> findAll() = 0;
    virtual bool update(const ServerCoordinateGroupEntity& entity) = 0;
    virtual bool removeById(std::int32_t id) = 0;
};

class ServerMySqlConnection final {
public:
    ServerMySqlConnection(const std::string& host,
                          std::uint16_t port,
                          const std::string& database,
                          const std::string& user,
                          const std::string& password);

    bool isOpen() const;

private:
    std::string host_;
    std::uint16_t port_{0};
    std::string database_;
    std::string user_;
    std::string password_;
};

class ServerMySqlCoordinateGroupRepository final : public ServerCoordinateGroupRepository {
public:
    explicit ServerMySqlCoordinateGroupRepository(ServerMySqlConnection& connection);

    std::int32_t insert(const ServerCoordinateGroupEntity& entity) override;
    std::optional<ServerCoordinateGroupEntity> findByLabel(const std::string& label) override;
    std::vector<ServerCoordinateGroupEntity> findAll() override;
    bool update(const ServerCoordinateGroupEntity& entity) override;
    bool removeById(std::int32_t id) override;

private:
    ServerMySqlConnection& connection_;
};

class ServerDtoMapper final {
public:
    ServerCoordinateGroupDTO toDto(const ServerCoordinateGroupEntity& entity) const;
    ServerCoordinateGroupEntity toEntityForUpdate(const ServerCoordinateGroupDTO& dto) const;
};

class ServerCoordinateGroupService final {
public:
    ServerCoordinateGroupService(ServerCoordinateGroupRepository& repository,
                                 const ServerCoordinateConverter& converter,
                                 const ServerTimestampProvider& timestampProvider);

    std::int32_t createFromCartesian(const std::string& label, const ServerCartesianCoord& cartesian);
    std::int32_t createFromPolar(const std::string& label, const ServerPolarCoord& polar);

    std::optional<ServerCoordinateGroupDTO> getByLabel(const std::string& label);
    std::vector<ServerCoordinateGroupDTO> getAll();

    bool updateGroup(const ServerCoordinateGroupDTO& updated);
    bool deleteById(std::int32_t id);

private:
    ServerCoordinateGroupRepository& repository_;
    const ServerCoordinateConverter& converter_;
    const ServerTimestampProvider& timestampProvider_;
    ServerDtoMapper mapper_;
};

class ServerApi final {
public:
    explicit ServerApi(ServerCoordinateGroupService& service);

    std::int32_t createGroupFromCartesian(const std::string& label, double x, double y);
    std::int32_t createGroupFromPolar(const std::string& label, double r, double theta);

    std::optional<ServerCoordinateGroupDTO> getGroupByLabel(const std::string& label);
    std::vector<ServerCoordinateGroupDTO> getAllGroups();

    bool updateGroup(const ServerCoordinateGroupDTO& updated);
    bool deleteGroupById(std::int32_t id);

private:
    ServerCoordinateGroupService& service_;
};

} // namespace Server