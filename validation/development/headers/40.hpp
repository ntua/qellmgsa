#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <optional>

namespace Server {
class ServerApi;
struct ServerCoordinateGroupDTO;
struct ServerCoordinateInputDTO;
struct ServerCoordinateUpdateDTO;
} // namespace Server

namespace Client {

enum class ClientCoordinateInputType : std::uint8_t {
    Cartesian = 0,
    Polar = 1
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

    ClientPolarCoord cartesianToPolar(const ClientCartesianCoord& c) const;
    ClientCartesianCoord polarToCartesian(const ClientPolarCoord& p) const;
};

class ClientInputValidator {
public:
    ClientInputValidator() = default;
    ~ClientInputValidator() = default;

    bool isValidLabel(const std::string& label) const;
    bool isFinite(double v) const;
    bool isValidCartesian(const ClientCartesianCoord& c) const;
    bool isValidPolar(const ClientPolarCoord& p) const;
};

class ClientServerGateway {
public:
    explicit ClientServerGateway(Server::ServerApi* api);
    ~ClientServerGateway() = default;

    int createGroupFromCartesian(const std::string& label, const ClientCartesianCoord& cartesian);
    int createGroupFromPolar(const std::string& label, const ClientPolarCoord& polar);

    std::optional<ClientCoordinateGroupViewModel> getGroupByLabel(const std::string& label);
    std::vector<ClientCoordinateGroupViewModel> getAllGroups();

    bool updateGroup(int id,
                     const std::optional<std::string>& newLabel,
                     const std::optional<ClientCartesianCoord>& newCartesian,
                     const std::optional<ClientPolarCoord>& newPolar);

    bool deleteGroup(int id);

private:
    Server::ServerApi* m_api{nullptr};

private:
    ClientCoordinateGroupViewModel mapFromDto(const Server::ServerCoordinateGroupDTO& dto) const;
};

class ClientCoordinateController {
public:
    ClientCoordinateController(ClientServerGateway* gateway,
                               ClientCoordinateConverter* converter,
                               ClientInputValidator* validator);
    ~ClientCoordinateController() = default;

    int createGroup(const std::string& label,
                    ClientCoordinateInputType inputType,
                    const ClientCartesianCoord& cartesian,
                    const ClientPolarCoord& polar);

    std::optional<ClientCoordinateGroupViewModel> findByLabel(const std::string& label);
    std::vector<ClientCoordinateGroupViewModel> listAll();

    bool modifyGroup(int id,
                     const std::optional<std::string>& newLabel,
                     const std::optional<ClientCoordinateInputType>& inputType,
                     const std::optional<ClientCartesianCoord>& newCartesian,
                     const std::optional<ClientPolarCoord>& newPolar);

    bool removeGroup(int id);

private:
    ClientServerGateway* m_gateway{nullptr};
    ClientCoordinateConverter* m_converter{nullptr};
    ClientInputValidator* m_validator{nullptr};
};

class ClientSwingMainWindow {
public:
    explicit ClientSwingMainWindow(ClientCoordinateController* controller);
    ~ClientSwingMainWindow() = default;

    void show();
    void refreshAll();
    void showError(const std::string& message);
    void showInfo(const std::string& message);

private:
    ClientCoordinateController* m_controller{nullptr};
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

struct ServerCoordinateGroup {
    int id{0};
    std::string label;
    std::int64_t timestampEpochMs{0};
    ServerCartesianCoord cartesian;
    ServerPolarCoord polar;
};

struct ServerCoordinateInputDTO {
    std::string label;
    bool isCartesian{true};
    ServerCartesianCoord cartesian;
    ServerPolarCoord polar;
};

struct ServerCoordinateUpdateDTO {
    std::optional<std::string> newLabel;
    std::optional<ServerCartesianCoord> newCartesian;
    std::optional<ServerPolarCoord> newPolar;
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

    ServerPolarCoord cartesianToPolar(const ServerCartesianCoord& c) const;
    ServerCartesianCoord polarToCartesian(const ServerPolarCoord& p) const;
};

class ServerTimestampProvider {
public:
    ServerTimestampProvider() = default;
    ~ServerTimestampProvider() = default;

    std::int64_t nowEpochMs() const;
};

class ServerDbConnection {
public:
    ServerDbConnection(const std::string& host,
                       std::uint16_t port,
                       const std::string& database,
                       const std::string& user,
                       const std::string& password);
    ~ServerDbConnection() = default;

    bool open();
    void close();
    bool isOpen() const;

private:
    std::string m_host;
    std::uint16_t m_port{0};
    std::string m_database;
    std::string m_user;
    std::string m_password;
    bool m_open{false};
};

class ServerCoordinateGroupRepository {
public:
    explicit ServerCoordinateGroupRepository(ServerDbConnection* connection);
    ~ServerCoordinateGroupRepository() = default;

    int insert(const ServerCoordinateGroup& group);
    bool update(const ServerCoordinateGroup& group);
    bool removeById(int id);

    std::optional<ServerCoordinateGroup> findByLabel(const std::string& label);
    std::vector<ServerCoordinateGroup> findAll();
    std::optional<ServerCoordinateGroup> findById(int id);

private:
    ServerDbConnection* m_connection{nullptr};
};

class ServerCoordinateGroupService {
public:
    ServerCoordinateGroupService(ServerCoordinateGroupRepository* repo,
                                 ServerCoordinateConverter* converter,
                                 ServerTimestampProvider* timeProvider);
    ~ServerCoordinateGroupService() = default;

    int createGroup(const ServerCoordinateInputDTO& input);
    std::optional<ServerCoordinateGroupDTO> getByLabel(const std::string& label);
    std::vector<ServerCoordinateGroupDTO> getAll();
    bool updateGroup(int id, const ServerCoordinateUpdateDTO& update);
    bool deleteGroup(int id);

private:
    ServerCoordinateGroupRepository* m_repo{nullptr};
    ServerCoordinateConverter* m_converter{nullptr};
    ServerTimestampProvider* m_timeProvider{nullptr};

private:
    ServerCoordinateGroupDTO toDto(const ServerCoordinateGroup& group) const;
};

class ServerApi {
public:
    explicit ServerApi(ServerCoordinateGroupService* service);
    ~ServerApi() = default;

    int createGroup(const ServerCoordinateInputDTO& input);
    std::optional<ServerCoordinateGroupDTO> getGroupByLabel(const std::string& label);
    std::vector<ServerCoordinateGroupDTO> getAllGroups();
    bool updateGroup(int id, const ServerCoordinateUpdateDTO& update);
    bool deleteGroup(int id);

private:
    ServerCoordinateGroupService* m_service{nullptr};
};

} // namespace Server