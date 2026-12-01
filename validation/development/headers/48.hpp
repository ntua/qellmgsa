#pragma once

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace Server {

// ---------- Domain Models ----------
class ServerCartesianCoordinate final {
public:
    double x{0.0};
    double y{0.0};

    ServerCartesianCoordinate() = default;
    ServerCartesianCoordinate(double xVal, double yVal);
};

class ServerPolarCoordinate final {
public:
    double r{0.0};
    double theta{0.0}; // radians (server-side canonical)

    ServerPolarCoordinate() = default;
    ServerPolarCoordinate(double rVal, double thetaVal);
};

class ServerCoordinateGroup final {
private:
    std::int64_t id_{0};
    std::string createdAtIso8601_;
    std::string label_;
    ServerCartesianCoordinate cartesian_;
    ServerPolarCoordinate polar_;

public:
    ServerCoordinateGroup() = default;
    ServerCoordinateGroup(std::int64_t id,
                          std::string createdAtIso8601,
                          std::string label,
                          const ServerCartesianCoordinate& cartesian,
                          const ServerPolarCoordinate& polar);

    std::int64_t id() const;
    const std::string& createdAtIso8601() const;
    const std::string& label() const;
    const ServerCartesianCoordinate& cartesian() const;
    const ServerPolarCoordinate& polar() const;

    void setLabel(const std::string& newLabel);
    void setCartesian(const ServerCartesianCoordinate& c);
    void setPolar(const ServerPolarCoordinate& p);
};

// ---------- DTOs / Requests / Responses ----------
enum class ServerCoordinateType : std::uint8_t {
    Cartesian = 0,
    Polar = 1
};

class ServerCreateGroupRequest final {
public:
    ServerCoordinateType sourceType{ServerCoordinateType::Cartesian};
    std::string label;

    // If sourceType == Cartesian
    double x{0.0};
    double y{0.0};

    // If sourceType == Polar
    double r{0.0};
    double theta{0.0}; // radians

    ServerCreateGroupRequest() = default;
};

class ServerUpdateGroupRequest final {
public:
    std::int64_t id{0};
    ServerCoordinateType sourceType{ServerCoordinateType::Cartesian};
    std::string newLabel;

    // If sourceType == Cartesian
    double x{0.0};
    double y{0.0};

    // If sourceType == Polar
    double r{0.0};
    double theta{0.0}; // radians

    ServerUpdateGroupRequest() = default;
};

class ServerDeleteGroupRequest final {
public:
    std::int64_t id{0};
    ServerDeleteGroupRequest() = default;
    explicit ServerDeleteGroupRequest(std::int64_t idVal);
};

class ServerFindByLabelRequest final {
public:
    std::string label;
    ServerFindByLabelRequest() = default;
    explicit ServerFindByLabelRequest(std::string labelVal);
};

class ServerGroupDto final {
public:
    std::int64_t id{0};
    std::string createdAtIso8601;
    std::string label;
    double x{0.0};
    double y{0.0};
    double r{0.0};
    double theta{0.0}; // radians

    ServerGroupDto() = default;
};

class ServerOperationStatus final {
public:
    bool ok{false};
    std::string message;

    ServerOperationStatus() = default;
    ServerOperationStatus(bool okVal, std::string messageVal);
};

class ServerCreateGroupResponse final {
public:
    ServerOperationStatus status;
    std::optional<ServerGroupDto> created;

    ServerCreateGroupResponse() = default;
};

class ServerUpdateGroupResponse final {
public:
    ServerOperationStatus status;
    std::optional<ServerGroupDto> updated;

    ServerUpdateGroupResponse() = default;
};

class ServerDeleteGroupResponse final {
public:
    ServerOperationStatus status;

    ServerDeleteGroupResponse() = default;
};

class ServerListGroupsResponse final {
public:
    ServerOperationStatus status;
    std::vector<ServerGroupDto> groups;

    ServerListGroupsResponse() = default;
};

class ServerFindByLabelResponse final {
public:
    ServerOperationStatus status;
    std::vector<ServerGroupDto> groups;

    ServerFindByLabelResponse() = default;
};

// ---------- Services ----------
class ServerCoordinateConverter final {
public:
    ServerCoordinateConverter() = default;

    ServerPolarCoordinate toPolar(const ServerCartesianCoordinate& c) const;
    ServerCartesianCoordinate toCartesian(const ServerPolarCoordinate& p) const;
};

class ServerValidationService final {
public:
    ServerValidationService() = default;

    ServerOperationStatus validateCreate(const ServerCreateGroupRequest& req) const;
    ServerOperationStatus validateUpdate(const ServerUpdateGroupRequest& req) const;
    ServerOperationStatus validateFindByLabel(const ServerFindByLabelRequest& req) const;
    ServerOperationStatus validateDelete(const ServerDeleteGroupRequest& req) const;
};

// ---------- Persistence ----------
class ServerDbConnection final {
private:
    std::string host_;
    std::uint16_t port_{0};
    std::string database_;
    std::string user_;
    std::string password_;

public:
    ServerDbConnection() = default;
    ServerDbConnection(std::string host,
                       std::uint16_t port,
                       std::string database,
                       std::string user,
                       std::string password);

    bool connect();
    void disconnect();
    bool isConnected() const;

    const std::string& host() const;
    std::uint16_t port() const;
    const std::string& database() const;
};

class ServerCoordinateGroupRepository final {
private:
    std::shared_ptr<ServerDbConnection> db_;

public:
    explicit ServerCoordinateGroupRepository(std::shared_ptr<ServerDbConnection> db);

    std::optional<ServerCoordinateGroup> insert(const ServerCoordinateGroup& group);
    std::optional<ServerCoordinateGroup> update(const ServerCoordinateGroup& group);
    bool removeById(std::int64_t id);

    std::vector<ServerCoordinateGroup> findAll() const;
    std::vector<ServerCoordinateGroup> findByLabel(const std::string& label) const;
    std::optional<ServerCoordinateGroup> findById(std::int64_t id) const;

    bool labelExists(const std::string& label) const;
};

// ---------- Application Layer ----------
class ServerCoordinateGroupService final {
private:
    std::shared_ptr<ServerCoordinateGroupRepository> repo_;
    std::shared_ptr<ServerCoordinateConverter> converter_;
    std::shared_ptr<ServerValidationService> validator_;

    ServerGroupDto toDto(const ServerCoordinateGroup& group) const;

public:
    ServerCoordinateGroupService(std::shared_ptr<ServerCoordinateGroupRepository> repo,
                                 std::shared_ptr<ServerCoordinateConverter> converter,
                                 std::shared_ptr<ServerValidationService> validator);

    ServerCreateGroupResponse createGroup(const ServerCreateGroupRequest& req);
    ServerUpdateGroupResponse updateGroup(const ServerUpdateGroupRequest& req);
    ServerDeleteGroupResponse deleteGroup(const ServerDeleteGroupRequest& req);

    ServerListGroupsResponse listAllGroups() const;
    ServerFindByLabelResponse findGroupsByLabel(const ServerFindByLabelRequest& req) const;
};

// ---------- Server Transport / Controller ----------
class ServerApiController final {
private:
    std::shared_ptr<ServerCoordinateGroupService> service_;

public:
    explicit ServerApiController(std::shared_ptr<ServerCoordinateGroupService> service);

    ServerCreateGroupResponse handleCreate(const ServerCreateGroupRequest& req);
    ServerUpdateGroupResponse handleUpdate(const ServerUpdateGroupRequest& req);
    ServerDeleteGroupResponse handleDelete(const ServerDeleteGroupRequest& req);
    ServerListGroupsResponse handleListAll() const;
    ServerFindByLabelResponse handleFindByLabel(const ServerFindByLabelRequest& req) const;
};

class ServerTcpListener final {
private:
    std::string bindAddress_;
    std::uint16_t bindPort_{0};
    std::shared_ptr<ServerApiController> controller_;

public:
    ServerTcpListener(std::string bindAddress,
                      std::uint16_t bindPort,
                      std::shared_ptr<ServerApiController> controller);

    bool start();
    void stop();
    bool isRunning() const;

    const std::string& bindAddress() const;
    std::uint16_t bindPort() const;
};

} // namespace Server

namespace Client {

// Forward declarations for cross-namespace dependencies (client depends on server contracts)
class ClientServerGateway;
class ClientRequestSerializer;
class ClientResponseParser;

// ---------- Client Models ----------
class ClientCartesianCoordinate final {
public:
    double x{0.0};
    double y{0.0};

    ClientCartesianCoordinate() = default;
    ClientCartesianCoordinate(double xVal, double yVal);
};

class ClientPolarCoordinate final {
public:
    double r{0.0};
    double theta{0.0}; // UI may display degrees; client stores as entered

    ClientPolarCoordinate() = default;
    ClientPolarCoordinate(double rVal, double thetaVal);
};

enum class ClientCoordinateType : std::uint8_t {
    Cartesian = 0,
    Polar = 1
};

class ClientCoordinateGroupViewModel final {
public:
    std::int64_t id{0};
    std::string createdAtIso8601;
    std::string label;

    ClientCartesianCoordinate cartesian;
    ClientPolarCoordinate polar;

    ClientCoordinateGroupViewModel() = default;
};

// ---------- Client Validation / Mapping ----------
class ClientInputValidator final {
public:
    ClientInputValidator() = default;

    bool isNonEmpty(const std::string& s) const;
    bool isFiniteNumber(double v) const;

    std::string validateCreate(ClientCoordinateType type,
                               const std::string& label,
                               double a,
                               double b) const;

    std::string validateUpdate(std::int64_t id,
                               ClientCoordinateType type,
                               const std::string& newLabel,
                               double a,
                               double b) const;

    std::string validateFindByLabel(const std::string& label) const;
};

class ClientDtoMapper final {
public:
    ClientDtoMapper() = default;

    Server::ServerCoordinateType toServerType(ClientCoordinateType t) const;

    Server::ServerCreateGroupRequest toCreateRequest(ClientCoordinateType type,
                                                     const std::string& label,
                                                     double a,
                                                     double b,
                                                     bool thetaIsDegrees) const;

    Server::ServerUpdateGroupRequest toUpdateRequest(std::int64_t id,
                                                     ClientCoordinateType type,
                                                     const std::string& newLabel,
                                                     double a,
                                                     double b,
                                                     bool thetaIsDegrees) const;

    Server::ServerDeleteGroupRequest toDeleteRequest(std::int64_t id) const;
    Server::ServerFindByLabelRequest toFindByLabelRequest(const std::string& label) const;

    ClientCoordinateGroupViewModel fromServerDto(const Server::ServerGroupDto& dto,
                                                 bool thetaToDegrees) const;
};

// ---------- Client Networking ----------
class ClientTcpChannel final {
private:
    std::string host_;
    std::uint16_t port_{0};
    bool connected_{false};

public:
    ClientTcpChannel() = default;
    ClientTcpChannel(std::string host, std::uint16_t port);

    bool connect();
    void disconnect();
    bool isConnected() const;

    bool sendBytes(const std::vector<std::uint8_t>& bytes);
    std::vector<std::uint8_t> receiveBytes();

    const std::string& host() const;
    std::uint16_t port() const;
};

class ClientRequestSerializer final {
public:
    ClientRequestSerializer() = default;

    std::vector<std::uint8_t> serializeCreate(const Server::ServerCreateGroupRequest& req) const;
    std::vector<std::uint8_t> serializeUpdate(const Server::ServerUpdateGroupRequest& req) const;
    std::vector<std::uint8_t> serializeDelete(const Server::ServerDeleteGroupRequest& req) const;
    std::vector<std::uint8_t> serializeListAll() const;
    std::vector<std::uint8_t> serializeFindByLabel(const Server::ServerFindByLabelRequest& req) const;
};

class ClientResponseParser final {
public:
    ClientResponseParser() = default;

    Server::ServerCreateGroupResponse parseCreate(const std::vector<std::uint8_t>& bytes) const;
    Server::ServerUpdateGroupResponse parseUpdate(const std::vector<std::uint8_t>& bytes) const;
    Server::ServerDeleteGroupResponse parseDelete(const std::vector<std::uint8_t>& bytes) const;
    Server::ServerListGroupsResponse parseListAll(const std::vector<std::uint8_t>& bytes) const;
    Server::ServerFindByLabelResponse parseFindByLabel(const std::vector<std::uint8_t>& bytes) const;
};

class ClientServerGateway final {
private:
    std::shared_ptr<ClientTcpChannel> channel_;
    std::shared_ptr<ClientRequestSerializer> serializer_;
    std::shared_ptr<ClientResponseParser> parser_;

public:
    ClientServerGateway(std::shared_ptr<ClientTcpChannel> channel,
                        std::shared_ptr<ClientRequestSerializer> serializer,
                        std::shared_ptr<ClientResponseParser> parser);

    Server::ServerCreateGroupResponse createGroup(const Server::ServerCreateGroupRequest& req);
    Server::ServerUpdateGroupResponse updateGroup(const Server::ServerUpdateGroupRequest& req);
    Server::ServerDeleteGroupResponse deleteGroup(const Server::ServerDeleteGroupRequest& req);
    Server::ServerListGroupsResponse listAllGroups();
    Server::ServerFindByLabelResponse findByLabel(const Server::ServerFindByLabelRequest& req);
};

// ---------- Client Application Layer ----------
class ClientCoordinateGroupClientService final {
private:
    std::shared_ptr<ClientServerGateway> gateway_;
    std::shared_ptr<ClientDtoMapper> mapper_;
    std::shared_ptr<ClientInputValidator> validator_;

public:
    ClientCoordinateGroupClientService(std::shared_ptr<ClientServerGateway> gateway,
                                       std::shared_ptr<ClientDtoMapper> mapper,
                                       std::shared_ptr<ClientInputValidator> validator);

    Server::ServerOperationStatus create(ClientCoordinateType type,
                                         const std::string& label,
                                         double a,
                                         double b,
                                         bool thetaIsDegrees);

    Server::ServerOperationStatus update(std::int64_t id,
                                         ClientCoordinateType type,
                                         const std::string& newLabel,
                                         double a,
                                         double b,
                                         bool thetaIsDegrees);

    Server::ServerOperationStatus remove(std::int64_t id);

    std::vector<ClientCoordinateGroupViewModel> viewAll(bool thetaToDegrees);
    std::vector<ClientCoordinateGroupViewModel> viewByLabel(const std::string& label, bool thetaToDegrees);
};

// ---------- Client UI Layer (GUI abstraction) ----------
class ClientGuiView final {
public:
    virtual ~ClientGuiView() = default;

    virtual void showError(const std::string& message) = 0;
    virtual void showInfo(const std::string& message) = 0;

    virtual void displayGroups(const std::vector<ClientCoordinateGroupViewModel>& groups) = 0;

    virtual ClientCoordinateType selectedSourceType() const = 0;
    virtual std::string enteredLabel() const = 0;
    virtual double enteredA() const = 0; // x or r
    virtual double enteredB() const = 0; // y or theta
    virtual bool thetaIsDegrees() const = 0;

    virtual std::int64_t selectedGroupId() const = 0;
    virtual std::string enteredNewLabel() const = 0;
    virtual double enteredNewA() const = 0;
    virtual double enteredNewB() const = 0;
};

class ClientGuiController final {
private:
    std::shared_ptr<ClientGuiView> view_;
    std::shared_ptr<ClientCoordinateGroupClientService> app_;

public:
    ClientGuiController(std::shared_ptr<ClientGuiView> view,
                        std::shared_ptr<ClientCoordinateGroupClientService> app);

    void onAddClicked();
    void onUpdateClicked();
    void onDeleteClicked();
    void onViewAllClicked();
    void onViewByLabelClicked();
};

} // namespace Client