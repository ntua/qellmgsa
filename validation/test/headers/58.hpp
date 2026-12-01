#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <optional>
#include <chrono>

namespace Server {
class ServerCoordinateGroup;
class ServerCoordinateGroupService;
class ServerCoordinateGroupRepository;
class ServerMySqlConnection;
class ServerCoordinateConverter;
class ServerValidationService;
}

namespace Client {

enum class ClientCoordinateType : std::uint8_t {
    Cartesian = 0,
    Polar = 1
};

struct ClientCartesianCoord {
    double x{0.0};
    double y{0.0};
};

struct ClientPolarCoord {
    double r{0.0};
    double theta{0.0};
};

struct ClientCoordinateGroupViewModel {
    std::int32_t id{0};
    std::chrono::system_clock::time_point createdAt{};
    std::string label;
    ClientCartesianCoord cartesian;
    ClientPolarCoord polar;
    ClientCoordinateType sourceType{ClientCoordinateType::Cartesian};
};

struct ClientCreateGroupRequest {
    std::string label;
    ClientCoordinateType sourceType{ClientCoordinateType::Cartesian};
    ClientCartesianCoord cartesian;
    ClientPolarCoord polar;
};

struct ClientUpdateGroupRequest {
    std::int32_t id{0};
    std::string newLabel;
    ClientCoordinateType sourceType{ClientCoordinateType::Cartesian};
    ClientCartesianCoord cartesian;
    ClientPolarCoord polar;
};

struct ClientDeleteGroupRequest {
    std::int32_t id{0};
};

struct ClientFindByLabelRequest {
    std::string label;
};

struct ClientError {
    std::string message;
};

template <typename T>
struct ClientResult {
    bool ok{false};
    std::optional<T> value;
    std::optional<ClientError> error;
};

class ClientDccGuiController {
public:
    explicit ClientDccGuiController(class ClientCoordinateGroupApiClient& apiClient);

    ClientResult<ClientCoordinateGroupViewModel> onAddClicked(const ClientCreateGroupRequest& request);
    ClientResult<ClientCoordinateGroupViewModel> onUpdateClicked(const ClientUpdateGroupRequest& request);
    ClientResult<bool> onDeleteClicked(const ClientDeleteGroupRequest& request);
    ClientResult<std::vector<ClientCoordinateGroupViewModel>> onViewAllClicked();
    ClientResult<std::vector<ClientCoordinateGroupViewModel>> onViewByLabelClicked(const ClientFindByLabelRequest& request);

private:
    class ClientCoordinateGroupApiClient& apiClient_;
};

class ClientCoordinateGroupApiClient {
public:
    explicit ClientCoordinateGroupApiClient(class ClientTcpTransport& transport);

    ClientResult<ClientCoordinateGroupViewModel> createGroup(const ClientCreateGroupRequest& request);
    ClientResult<ClientCoordinateGroupViewModel> updateGroup(const ClientUpdateGroupRequest& request);
    ClientResult<bool> deleteGroup(const ClientDeleteGroupRequest& request);
    ClientResult<std::vector<ClientCoordinateGroupViewModel>> viewAllGroups();
    ClientResult<std::vector<ClientCoordinateGroupViewModel>> findGroupsByLabel(const ClientFindByLabelRequest& request);

private:
    class ClientTcpTransport& transport_;
};

class ClientTcpTransport {
public:
    ClientTcpTransport(std::string host, std::uint16_t port);

    bool connect();
    void disconnect();
    bool isConnected() const;

    // Request/response are modeled as opaque serialized payloads (e.g., JSON).
    ClientResult<std::string> sendRequest(const std::string& serializedRequest);

private:
    std::string host_;
    std::uint16_t port_{0};
    bool connected_{false};
};

class ClientDtoMapper {
public:
    static ClientCoordinateGroupViewModel toViewModel(const Server::ServerCoordinateGroup& serverModel);
    static ClientCreateGroupRequest toCreateRequest(const ClientCoordinateGroupViewModel& vm);
    static ClientUpdateGroupRequest toUpdateRequest(const ClientCoordinateGroupViewModel& vm);
};

} // namespace Client

namespace Server {

enum class ServerCoordinateType : std::uint8_t {
    Cartesian = 0,
    Polar = 1
};

struct ServerCartesianCoord {
    double x{0.0};
    double y{0.0};
};

struct ServerPolarCoord {
    double r{0.0};
    double theta{0.0};
};

class ServerCoordinateGroup {
public:
    ServerCoordinateGroup() = default;

    std::int32_t id{0};
    std::chrono::system_clock::time_point createdAt{};
    std::string label;
    ServerCartesianCoord cartesian;
    ServerPolarCoord polar;
    ServerCoordinateType sourceType{ServerCoordinateType::Cartesian};
};

struct ServerCreateGroupCommand {
    std::string label;
    ServerCoordinateType sourceType{ServerCoordinateType::Cartesian};
    ServerCartesianCoord cartesian;
    ServerPolarCoord polar;
};

struct ServerUpdateGroupCommand {
    std::int32_t id{0};
    std::string newLabel;
    ServerCoordinateType sourceType{ServerCoordinateType::Cartesian};
    ServerCartesianCoord cartesian;
    ServerPolarCoord polar;
};

struct ServerDeleteGroupCommand {
    std::int32_t id{0};
};

struct ServerFindByLabelQuery {
    std::string label;
};

struct ServerError {
    std::string message;
};

template <typename T>
struct ServerResult {
    bool ok{false};
    std::optional<T> value;
    std::optional<ServerError> error;
};

class ServerValidationService {
public:
    ServerResult<bool> validateCreate(const ServerCreateGroupCommand& cmd) const;
    ServerResult<bool> validateUpdate(const ServerUpdateGroupCommand& cmd) const;
    ServerResult<bool> validateDelete(const ServerDeleteGroupCommand& cmd) const;
    ServerResult<bool> validateFindByLabel(const ServerFindByLabelQuery& query) const;
};

class ServerCoordinateConverter {
public:
    ServerCartesianCoord toCartesian(const ServerPolarCoord& polar) const;
    ServerPolarCoord toPolar(const ServerCartesianCoord& cartesian) const;
};

class ServerMySqlConnection {
public:
    ServerMySqlConnection(std::string host, std::uint16_t port, std::string database, std::string user, std::string password);

    bool open();
    void close();
    bool isOpen() const;

private:
    std::string host_;
    std::uint16_t port_{0};
    std::string database_;
    std::string user_;
    std::string password_;
    bool open_{false};
};

class ServerCoordinateGroupRepository {
public:
    explicit ServerCoordinateGroupRepository(ServerMySqlConnection& connection);

    ServerResult<ServerCoordinateGroup> insert(const ServerCoordinateGroup& group);
    ServerResult<ServerCoordinateGroup> update(const ServerCoordinateGroup& group);
    ServerResult<bool> removeById(std::int32_t id);

    ServerResult<std::vector<ServerCoordinateGroup>> findAll();
    ServerResult<std::vector<ServerCoordinateGroup>> findByLabel(const std::string& label);
    ServerResult<std::optional<ServerCoordinateGroup>> findById(std::int32_t id);

private:
    ServerMySqlConnection& connection_;
};

class ServerCoordinateGroupService {
public:
    ServerCoordinateGroupService(ServerCoordinateGroupRepository& repo,
                                 ServerCoordinateConverter& converter,
                                 ServerValidationService& validator);

    ServerResult<ServerCoordinateGroup> createGroup(const ServerCreateGroupCommand& cmd);
    ServerResult<ServerCoordinateGroup> modifyGroup(const ServerUpdateGroupCommand& cmd);
    ServerResult<bool> deleteGroup(const ServerDeleteGroupCommand& cmd);
    ServerResult<std::vector<ServerCoordinateGroup>> viewAllGroups();
    ServerResult<std::vector<ServerCoordinateGroup>> viewGroupsByLabel(const ServerFindByLabelQuery& query);

private:
    ServerCoordinateGroupRepository& repo_;
    ServerCoordinateConverter& converter_;
    ServerValidationService& validator_;
};

class ServerTcpSession {
public:
    explicit ServerTcpSession(ServerCoordinateGroupService& service);

    // Opaque payloads (e.g., JSON) representing requests/responses over TCP/IP.
    std::string handleRequest(const std::string& serializedRequest);

private:
    ServerCoordinateGroupService& service_;
};

class ServerTcpListener {
public:
    ServerTcpListener(std::uint16_t port, ServerCoordinateGroupService& service);

    bool start();
    void stop();
    bool isRunning() const;

private:
    std::uint16_t port_{0};
    bool running_{false};
    ServerCoordinateGroupService& service_;
};

class ServerDtoMapper {
public:
    static ServerCreateGroupCommand toCreateCommand(const std::string& serializedRequest);
    static ServerUpdateGroupCommand toUpdateCommand(const std::string& serializedRequest);
    static ServerDeleteGroupCommand toDeleteCommand(const std::string& serializedRequest);
    static ServerFindByLabelQuery toFindByLabelQuery(const std::string& serializedRequest);

    static std::string toSerializedResponse(const ServerResult<ServerCoordinateGroup>& result);
    static std::string toSerializedResponse(const ServerResult<std::vector<ServerCoordinateGroup>>& result);
    static std::string toSerializedResponse(const ServerResult<bool>& result);
};

} // namespace Server

// -------------------- Associations (as comments) --------------------
// Client::ClientDccGuiController  --> Client::ClientCoordinateGroupApiClient (uses)
// Client::ClientCoordinateGroupApiClient --> Client::ClientTcpTransport (uses)
// Client::ClientDtoMapper <..> Server::ServerCoordinateGroup (maps; forward-declared)
//
// Server::ServerTcpListener --> Server::ServerCoordinateGroupService (uses)
// Server::ServerTcpSession  --> Server::ServerCoordinateGroupService (uses)
// Server::ServerCoordinateGroupService --> Server::ServerCoordinateGroupRepository (uses)
// Server::ServerCoordinateGroupService --> Server::ServerCoordinateConverter (uses)
// Server::ServerCoordinateGroupService --> Server::ServerValidationService (uses)
// Server::ServerCoordinateGroupRepository --> Server::ServerMySqlConnection (uses)