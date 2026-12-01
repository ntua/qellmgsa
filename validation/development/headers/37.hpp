#pragma once

#include <string>
#include <vector>
#include <memory>
#include <optional>
#include <cstdint>

namespace Server {
class ServerApi;
struct ServerCoordinateGroupDTO;
}

namespace Client {

enum class ClientCoordinateInputType {
    Cartesian,
    Polar
};

struct ClientCartesianCoord {
    double x{};
    double y{};
};

struct ClientPolarCoord {
    double r{};
    double theta{};
};

struct ClientCoordinateGroupViewModel {
    int id{0};
    std::string label;
    std::int64_t timestampEpochMs{0};
    ClientCartesianCoord cartesian;
    ClientPolarCoord polar;
};

class ClientCoordinateConverter {
public:
    ClientCoordinateConverter() = default;
    ~ClientCoordinateConverter() = default;

    ClientPolarCoord toPolar(const ClientCartesianCoord& cart) const;
    ClientCartesianCoord toCartesian(const ClientPolarCoord& pol) const;
};

class ClientDtoMapper {
public:
    ClientDtoMapper() = default;
    ~ClientDtoMapper() = default;

    ClientCoordinateGroupViewModel toViewModel(const Server::ServerCoordinateGroupDTO& dto) const;
    Server::ServerCoordinateGroupDTO toDtoForCreate(const std::string& label,
                                                    const ClientCartesianCoord& cart,
                                                    const ClientPolarCoord& pol) const;
    Server::ServerCoordinateGroupDTO toDtoForUpdate(int id,
                                                    const std::string& label,
                                                    const ClientCartesianCoord& cart,
                                                    const ClientPolarCoord& pol,
                                                    std::int64_t timestampEpochMs) const;
};

class ClientServerGateway {
public:
    explicit ClientServerGateway(Server::ServerApi* serverApi);
    ~ClientServerGateway() = default;

    Server::ServerCoordinateGroupDTO create(const Server::ServerCoordinateGroupDTO& createDto);
    std::optional<Server::ServerCoordinateGroupDTO> getByLabel(const std::string& label);
    std::vector<Server::ServerCoordinateGroupDTO> getAll();
    Server::ServerCoordinateGroupDTO update(const Server::ServerCoordinateGroupDTO& updateDto);
    bool remove(int id);

private:
    Server::ServerApi* m_serverApi{nullptr}; // non-owning
};

class ClientCoordinateGroupController {
public:
    ClientCoordinateGroupController(ClientServerGateway* gateway,
                                    ClientCoordinateConverter* converter,
                                    ClientDtoMapper* mapper);
    ~ClientCoordinateGroupController() = default;

    ClientCoordinateGroupViewModel createGroupFromCartesian(const std::string& label, double x, double y);
    ClientCoordinateGroupViewModel createGroupFromPolar(const std::string& label, double r, double theta);

    std::optional<ClientCoordinateGroupViewModel> findByLabel(const std::string& label);
    std::vector<ClientCoordinateGroupViewModel> listAll();

    ClientCoordinateGroupViewModel modifyGroup(int id,
                                               const std::string& newLabel,
                                               ClientCoordinateInputType inputType,
                                               double a,
                                               double b);

    bool deleteGroup(int id);

private:
    ClientServerGateway* m_gateway{nullptr};           // non-owning
    ClientCoordinateConverter* m_converter{nullptr};   // non-owning
    ClientDtoMapper* m_mapper{nullptr};               // non-owning
};

class ClientSwingMainWindow {
public:
    explicit ClientSwingMainWindow(ClientCoordinateGroupController* controller);
    ~ClientSwingMainWindow() = default;

    void show();
    void onCreateFromCartesian(const std::string& label, double x, double y);
    void onCreateFromPolar(const std::string& label, double r, double theta);
    void onSearchByLabel(const std::string& label);
    void onViewAll();
    void onModify(int id, const std::string& newLabel, ClientCoordinateInputType inputType, double a, double b);
    void onDelete(int id);

private:
    ClientCoordinateGroupController* m_controller{nullptr}; // non-owning
};

} // namespace Client

namespace Server {

struct ServerCartesianCoord {
    double x{};
    double y{};
};

struct ServerPolarCoord {
    double r{};
    double theta{};
};

class ServerCoordinateGroupEntity {
public:
    ServerCoordinateGroupEntity() = default;
    ~ServerCoordinateGroupEntity() = default;

    int getId() const;
    void setId(int id);

    const std::string& getLabel() const;
    void setLabel(const std::string& label);

    std::int64_t getTimestampEpochMs() const;
    void setTimestampEpochMs(std::int64_t ts);

    const ServerCartesianCoord& getCartesian() const;
    void setCartesian(const ServerCartesianCoord& cart);

    const ServerPolarCoord& getPolar() const;
    void setPolar(const ServerPolarCoord& pol);

private:
    int m_id{0};
    std::string m_label;
    std::int64_t m_timestampEpochMs{0};
    ServerCartesianCoord m_cartesian;
    ServerPolarCoord m_polar;
};

struct ServerCoordinateGroupDTO {
    int id{0};
    std::string label;
    std::int64_t timestampEpochMs{0};
    ServerCartesianCoord cartesian;
    ServerPolarCoord polar;
};

class ServerCoordinateConverter {
public:
    ServerCoordinateConverter() = default;
    ~ServerCoordinateConverter() = default;

    ServerPolarCoord toPolar(const ServerCartesianCoord& cart) const;
    ServerCartesianCoord toCartesian(const ServerPolarCoord& pol) const;
};

class ServerTimestampProvider {
public:
    ServerTimestampProvider() = default;
    ~ServerTimestampProvider() = default;

    std::int64_t nowEpochMs() const;
};

class ServerCoordinateGroupValidator {
public:
    ServerCoordinateGroupValidator() = default;
    ~ServerCoordinateGroupValidator() = default;

    bool isValidLabel(const std::string& label) const;
    bool isValidCartesian(const ServerCartesianCoord& cart) const;
    bool isValidPolar(const ServerPolarCoord& pol) const;
};

class ServerMySqlConnection {
public:
    ServerMySqlConnection(const std::string& host,
                          std::uint16_t port,
                          const std::string& database,
                          const std::string& user,
                          const std::string& password);
    ~ServerMySqlConnection() = default;

    bool connect();
    void disconnect();
    bool isConnected() const;

private:
    std::string m_host;
    std::uint16_t m_port{0};
    std::string m_database;
    std::string m_user;
    std::string m_password;
    bool m_connected{false};
};

class ServerCoordinateGroupRepository {
public:
    explicit ServerCoordinateGroupRepository(ServerMySqlConnection* connection);
    ~ServerCoordinateGroupRepository() = default;

    ServerCoordinateGroupEntity insert(const ServerCoordinateGroupEntity& entity);
    std::optional<ServerCoordinateGroupEntity> findByLabel(const std::string& label);
    std::vector<ServerCoordinateGroupEntity> findAll();
    ServerCoordinateGroupEntity update(const ServerCoordinateGroupEntity& entity);
    bool removeById(int id);

private:
    ServerMySqlConnection* m_connection{nullptr}; // non-owning
};

class ServerDtoMapper {
public:
    ServerDtoMapper() = default;
    ~ServerDtoMapper() = default;

    ServerCoordinateGroupDTO toDto(const ServerCoordinateGroupEntity& entity) const;
    ServerCoordinateGroupEntity toEntity(const ServerCoordinateGroupDTO& dto) const;
};

class ServerCoordinateGroupService {
public:
    ServerCoordinateGroupService(ServerCoordinateGroupRepository* repo,
                                 ServerCoordinateConverter* converter,
                                 ServerTimestampProvider* timeProvider,
                                 ServerCoordinateGroupValidator* validator,
                                 ServerDtoMapper* mapper);
    ~ServerCoordinateGroupService() = default;

    ServerCoordinateGroupDTO createFromCartesian(const std::string& label, double x, double y);
    ServerCoordinateGroupDTO createFromPolar(const std::string& label, double r, double theta);

    std::optional<ServerCoordinateGroupDTO> getByLabel(const std::string& label);
    std::vector<ServerCoordinateGroupDTO> getAll();

    ServerCoordinateGroupDTO modify(int id,
                                    const std::string& newLabel,
                                    bool inputIsCartesian,
                                    double a,
                                    double b);

    bool remove(int id);

private:
    ServerCoordinateGroupRepository* m_repo{nullptr};         // non-owning
    ServerCoordinateConverter* m_converter{nullptr};         // non-owning
    ServerTimestampProvider* m_timeProvider{nullptr};        // non-owning
    ServerCoordinateGroupValidator* m_validator{nullptr};    // non-owning
    ServerDtoMapper* m_mapper{nullptr};                      // non-owning
};

class ServerApi {
public:
    explicit ServerApi(ServerCoordinateGroupService* service);
    ~ServerApi() = default;

    ServerCoordinateGroupDTO create(const ServerCoordinateGroupDTO& createDto);
    std::optional<ServerCoordinateGroupDTO> getByLabel(const std::string& label);
    std::vector<ServerCoordinateGroupDTO> getAll();
    ServerCoordinateGroupDTO update(const ServerCoordinateGroupDTO& updateDto);
    bool remove(int id);

private:
    ServerCoordinateGroupService* m_service{nullptr}; // non-owning
};

} // namespace Server