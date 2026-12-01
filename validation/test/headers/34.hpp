#pragma once

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace Server {
class ServerCoordinateGroupService;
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

struct ClientCoordinateGroupDTO final {
    std::optional<std::int32_t> id;
    std::string label;
    std::string timestampIso8601;
    ClientCartesianCoord cartesian;
    ClientPolarCoord polar;
};

class ClientCoordinateConverter final {
public:
    ClientCoordinateConverter() = default;

    ClientPolarCoord toPolar(const ClientCartesianCoord& cart) const;
    ClientCartesianCoord toCartesian(const ClientPolarCoord& polar) const;
};

class ClientCoordinateGroupValidator final {
public:
    ClientCoordinateGroupValidator() = default;

    bool validateLabel(const std::string& label) const;
    bool validateCartesian(const ClientCartesianCoord& cart) const;
    bool validatePolar(const ClientPolarCoord& polar) const;
};

class ClientServerGateway final {
public:
    explicit ClientServerGateway(Server::ServerCoordinateGroupService& service);

    ClientCoordinateGroupDTO createFromCartesian(const std::string& label, const ClientCartesianCoord& cart);
    ClientCoordinateGroupDTO createFromPolar(const std::string& label, const ClientPolarCoord& polar);

    std::optional<ClientCoordinateGroupDTO> getByLabel(const std::string& label);
    std::vector<ClientCoordinateGroupDTO> getAll();

    ClientCoordinateGroupDTO updateGroup(const ClientCoordinateGroupDTO& updated);
    bool deleteById(std::int32_t id);

private:
    Server::ServerCoordinateGroupService& service_;
};

class ClientCoordinateGroupController final {
public:
    ClientCoordinateGroupController(ClientServerGateway& gateway,
                                    ClientCoordinateConverter& converter,
                                    ClientCoordinateGroupValidator& validator);

    ClientCoordinateGroupDTO createGroupFromCartesian(const std::string& label, const ClientCartesianCoord& cart);
    ClientCoordinateGroupDTO createGroupFromPolar(const std::string& label, const ClientPolarCoord& polar);

    std::optional<ClientCoordinateGroupDTO> findGroupByLabel(const std::string& label);
    std::vector<ClientCoordinateGroupDTO> listAllGroups();

    ClientCoordinateGroupDTO modifyGroup(const ClientCoordinateGroupDTO& updated);
    bool removeGroup(std::int32_t id);

private:
    ClientServerGateway& gateway_;
    ClientCoordinateConverter& converter_;
    ClientCoordinateGroupValidator& validator_;
};

class ClientSwingMainWindow final {
public:
    explicit ClientSwingMainWindow(ClientCoordinateGroupController& controller);

    void show();
    void refreshListView();
    void onCreateFromCartesian(const std::string& label, double x, double y);
    void onCreateFromPolar(const std::string& label, double r, double theta);
    void onSearchByLabel(const std::string& label);
    void onUpdateGroup(const ClientCoordinateGroupDTO& updated);
    void onDeleteGroup(std::int32_t id);

private:
    ClientCoordinateGroupController& controller_;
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

class ServerCoordinateGroupEntity final {
public:
    ServerCoordinateGroupEntity() = default;

    std::int32_t getId() const;
    void setId(std::int32_t id);

    const std::string& getLabel() const;
    void setLabel(const std::string& label);

    const std::string& getTimestampIso8601() const;
    void setTimestampIso8601(const std::string& ts);

    const ServerCartesianCoord& getCartesian() const;
    void setCartesian(const ServerCartesianCoord& cart);

    const ServerPolarCoord& getPolar() const;
    void setPolar(const ServerPolarCoord& polar);

private:
    std::int32_t id_{0};
    std::string label_;
    std::string timestampIso8601_;
    ServerCartesianCoord cartesian_{};
    ServerPolarCoord polar_{};
};

class ServerCoordinateConverter final {
public:
    ServerCoordinateConverter() = default;

    ServerPolarCoord toPolar(const ServerCartesianCoord& cart) const;
    ServerCartesianCoord toCartesian(const ServerPolarCoord& polar) const;
};

class ServerTimestampProvider final {
public:
    ServerTimestampProvider() = default;

    std::string nowIso8601() const;
};

class ServerCoordinateGroupRepository final {
public:
    virtual ~ServerCoordinateGroupRepository() = default;

    virtual ServerCoordinateGroupEntity insert(const ServerCoordinateGroupEntity& entity) = 0;
    virtual std::optional<ServerCoordinateGroupEntity> findByLabel(const std::string& label) = 0;
    virtual std::vector<ServerCoordinateGroupEntity> findAll() = 0;
    virtual ServerCoordinateGroupEntity update(const ServerCoordinateGroupEntity& entity) = 0;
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
    explicit ServerMySqlCoordinateGroupRepository(std::shared_ptr<ServerMySqlConnection> connection);

    ServerCoordinateGroupEntity insert(const ServerCoordinateGroupEntity& entity) override;
    std::optional<ServerCoordinateGroupEntity> findByLabel(const std::string& label) override;
    std::vector<ServerCoordinateGroupEntity> findAll() override;
    ServerCoordinateGroupEntity update(const ServerCoordinateGroupEntity& entity) override;
    bool removeById(std::int32_t id) override;

private:
    std::shared_ptr<ServerMySqlConnection> connection_;
};

class ServerCoordinateGroupService final {
public:
    ServerCoordinateGroupService(ServerCoordinateGroupRepository& repo,
                                 ServerCoordinateConverter& converter,
                                 ServerTimestampProvider& timeProvider);

    ServerCoordinateGroupEntity createFromCartesian(const std::string& label, const ServerCartesianCoord& cart);
    ServerCoordinateGroupEntity createFromPolar(const std::string& label, const ServerPolarCoord& polar);

    std::optional<ServerCoordinateGroupEntity> getByLabel(const std::string& label);
    std::vector<ServerCoordinateGroupEntity> getAll();

    ServerCoordinateGroupEntity updateGroup(const ServerCoordinateGroupEntity& updated);
    bool deleteById(std::int32_t id);

private:
    ServerCoordinateGroupRepository& repo_;
    ServerCoordinateConverter& converter_;
    ServerTimestampProvider& timeProvider_;
};

} // namespace Server