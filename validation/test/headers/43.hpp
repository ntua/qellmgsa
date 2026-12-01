#pragma once

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace Server {
class ServerApi;
struct ServerCoordinateGroupDTO;
struct ServerCreateGroupRequestDTO;
struct ServerUpdateGroupRequestDTO;
struct ServerSearchByLabelRequestDTO;
struct ServerDeleteGroupRequestDTO;
} // namespace Server

namespace Client {

// ---------------------------
// Client-side domain models
// ---------------------------

struct ClientCartesian {
    double x{0.0};
    double y{0.0};
};

struct ClientPolar {
    double r{0.0};
    double theta{0.0};
};

class ClientCoordinateGroupModel {
private:
    std::optional<std::int32_t> id_;
    std::string label_;
    std::string timestampIso8601_;
    ClientCartesian cartesian_;
    ClientPolar polar_;

public:
    ClientCoordinateGroupModel() = default;
    ClientCoordinateGroupModel(std::optional<std::int32_t> id,
                               std::string label,
                               std::string timestampIso8601,
                               const ClientCartesian& cartesian,
                               const ClientPolar& polar);

    const std::optional<std::int32_t>& id() const;
    void setId(std::optional<std::int32_t> id);

    const std::string& label() const;
    void setLabel(const std::string& label);

    const std::string& timestampIso8601() const;
    void setTimestampIso8601(const std::string& ts);

    const ClientCartesian& cartesian() const;
    void setCartesian(const ClientCartesian& c);

    const ClientPolar& polar() const;
    void setPolar(const ClientPolar& p);
};

class ClientCoordinateConverter {
public:
    ClientCoordinateConverter() = default;

    ClientPolar toPolar(const ClientCartesian& cartesian) const;
    ClientCartesian toCartesian(const ClientPolar& polar) const;
};

// ---------------------------
// Client-side application layer
// ---------------------------

class ClientServerGateway {
private:
    std::shared_ptr<Server::ServerApi> serverApi_;

public:
    explicit ClientServerGateway(std::shared_ptr<Server::ServerApi> serverApi);

    Server::ServerCoordinateGroupDTO createGroup(const Server::ServerCreateGroupRequestDTO& req);
    std::vector<Server::ServerCoordinateGroupDTO> getAllGroups();
    std::vector<Server::ServerCoordinateGroupDTO> findByLabel(const Server::ServerSearchByLabelRequestDTO& req);
    Server::ServerCoordinateGroupDTO updateGroup(const Server::ServerUpdateGroupRequestDTO& req);
    void deleteGroup(const Server::ServerDeleteGroupRequestDTO& req);
};

class ClientCoordinateGroupMapper {
public:
    ClientCoordinateGroupMapper() = default;

    ClientCoordinateGroupModel fromDto(const Server::ServerCoordinateGroupDTO& dto) const;
    Server::ServerCreateGroupRequestDTO toCreateRequestFromCartesian(const std::string& label, const ClientCartesian& c) const;
    Server::ServerCreateGroupRequestDTO toCreateRequestFromPolar(const std::string& label, const ClientPolar& p) const;
    Server::ServerUpdateGroupRequestDTO toUpdateRequest(const ClientCoordinateGroupModel& model) const;
    Server::ServerSearchByLabelRequestDTO toSearchByLabelRequest(const std::string& label) const;
    Server::ServerDeleteGroupRequestDTO toDeleteRequest(std::int32_t id) const;
};

class ClientCoordinateGroupService {
private:
    ClientServerGateway gateway_;
    ClientCoordinateConverter converter_;
    ClientCoordinateGroupMapper mapper_;

public:
    explicit ClientCoordinateGroupService(ClientServerGateway gateway);

    ClientCoordinateGroupModel createFromCartesian(const std::string& label, const ClientCartesian& cartesian);
    ClientCoordinateGroupModel createFromPolar(const std::string& label, const ClientPolar& polar);

    std::vector<ClientCoordinateGroupModel> getAll();
    std::vector<ClientCoordinateGroupModel> searchByLabel(const std::string& label);

    ClientCoordinateGroupModel update(const ClientCoordinateGroupModel& updated);
    void removeById(std::int32_t id);
};

// ---------------------------
// Client-side UI (Swing front-end represented as classes)
// ---------------------------

class ClientMainWindow {
private:
    ClientCoordinateGroupService service_;

public:
    explicit ClientMainWindow(ClientCoordinateGroupService service);

    void show();
    void refreshListAll();
    void searchAndDisplay(const std::string& label);
};

class ClientCoordinateGroupFormPanel {
private:
    ClientCoordinateConverter converter_;

public:
    ClientCoordinateGroupFormPanel();

    ClientCoordinateGroupModel buildModelFromCartesianInput(const std::string& label, double x, double y) const;
    ClientCoordinateGroupModel buildModelFromPolarInput(const std::string& label, double r, double theta) const;

    void populateFromModel(const ClientCoordinateGroupModel& model);
};

class ClientCoordinateGroupListPanel {
public:
    ClientCoordinateGroupListPanel();

    void displayAll(const std::vector<ClientCoordinateGroupModel>& groups);
    std::optional<std::int32_t> getSelectedId() const;
};

class ClientDialogFactory {
public:
    ClientDialogFactory() = default;

    void showError(const std::string& message) const;
    void showInfo(const std::string& message) const;
    bool confirmDelete(const std::string& label) const;
};

} // namespace Client

namespace Server {

// ---------------------------
// Server-side DTOs (API boundary)
// ---------------------------

struct ServerCoordinateGroupDTO {
    std::int32_t id{0};
    std::string label;
    std::string timestampIso8601;
    double x{0.0};
    double y{0.0};
    double r{0.0};
    double theta{0.0};
};

struct ServerCreateGroupRequestDTO {
    std::string label;

    // Exactly one of these should be provided by client; server will convert and store both.
    std::optional<double> x;
    std::optional<double> y;

    std::optional<double> r;
    std::optional<double> theta;
};

struct ServerUpdateGroupRequestDTO {
    std::int32_t id{0};
    std::string label;
    double x{0.0};
    double y{0.0};
    double r{0.0};
    double theta{0.0};
};

struct ServerSearchByLabelRequestDTO {
    std::string label;
};

struct ServerDeleteGroupRequestDTO {
    std::int32_t id{0};
};

// ---------------------------
// Server-side domain model
// ---------------------------

struct ServerCartesian {
    double x{0.0};
    double y{0.0};
};

struct ServerPolar {
    double r{0.0};
    double theta{0.0};
};

class ServerCoordinateGroupEntity {
private:
    std::int32_t id_{0};
    std::string label_;
    std::string timestampIso8601_;
    ServerCartesian cartesian_;
    ServerPolar polar_;

public:
    ServerCoordinateGroupEntity() = default;
    ServerCoordinateGroupEntity(std::int32_t id,
                                std::string label,
                                std::string timestampIso8601,
                                const ServerCartesian& cartesian,
                                const ServerPolar& polar);

    std::int32_t id() const;
    void setId(std::int32_t id);

    const std::string& label() const;
    void setLabel(const std::string& label);

    const std::string& timestampIso8601() const;
    void setTimestampIso8601(const std::string& ts);

    const ServerCartesian& cartesian() const;
    void setCartesian(const ServerCartesian& c);

    const ServerPolar& polar() const;
    void setPolar(const ServerPolar& p);
};

// ---------------------------
// Server-side utilities/services
// ---------------------------

class ServerTimeProvider {
public:
    ServerTimeProvider() = default;
    std::string nowIso8601() const;
};

class ServerCoordinateConverter {
public:
    ServerCoordinateConverter() = default;

    ServerPolar toPolar(const ServerCartesian& cartesian) const;
    ServerCartesian toCartesian(const ServerPolar& polar) const;
};

class ServerCoordinateGroupValidator {
public:
    ServerCoordinateGroupValidator() = default;

    void validateCreate(const ServerCreateGroupRequestDTO& req) const;
    void validateUpdate(const ServerUpdateGroupRequestDTO& req) const;
    void validateLabelQuery(const ServerSearchByLabelRequestDTO& req) const;
    void validateDelete(const ServerDeleteGroupRequestDTO& req) const;
};

class ServerCoordinateGroupMapper {
public:
    ServerCoordinateGroupMapper() = default;

    ServerCoordinateGroupDTO toDto(const ServerCoordinateGroupEntity& entity) const;
    ServerCoordinateGroupEntity fromCreateRequest(const ServerCreateGroupRequestDTO& req,
                                                 const std::string& timestampIso8601,
                                                 const ServerCartesian& cartesian,
                                                 const ServerPolar& polar) const;
};

class ServerCoordinateGroupService {
private:
    std::shared_ptr<class ServerCoordinateGroupRepository> repository_;
    ServerCoordinateConverter converter_;
    ServerTimeProvider timeProvider_;
    ServerCoordinateGroupValidator validator_;
    ServerCoordinateGroupMapper mapper_;

public:
    explicit ServerCoordinateGroupService(std::shared_ptr<class ServerCoordinateGroupRepository> repository);

    ServerCoordinateGroupDTO create(const ServerCreateGroupRequestDTO& req);
    std::vector<ServerCoordinateGroupDTO> getAll();
    std::vector<ServerCoordinateGroupDTO> findByLabel(const ServerSearchByLabelRequestDTO& req);
    ServerCoordinateGroupDTO update(const ServerUpdateGroupRequestDTO& req);
    void remove(const ServerDeleteGroupRequestDTO& req);
};

// ---------------------------
// Server-side persistence (MySQL)
// ---------------------------

class ServerMySqlConnection {
private:
    std::string host_;
    std::uint16_t port_{3306};
    std::string database_;
    std::string user_;
    std::string password_;

public:
    ServerMySqlConnection(std::string host,
                          std::uint16_t port,
                          std::string database,
                          std::string user,
                          std::string password);

    void open();
    void close();
    bool isOpen() const;
};

class ServerCoordinateGroupRepository {
public:
    virtual ~ServerCoordinateGroupRepository() = default;

    virtual ServerCoordinateGroupEntity insert(const ServerCoordinateGroupEntity& entity) = 0;
    virtual std::vector<ServerCoordinateGroupEntity> selectAll() = 0;
    virtual std::vector<ServerCoordinateGroupEntity> selectByLabel(const std::string& label) = 0;
    virtual ServerCoordinateGroupEntity update(const ServerCoordinateGroupEntity& entity) = 0;
    virtual void removeById(std::int32_t id) = 0;
};

class ServerMySqlCoordinateGroupRepository final : public ServerCoordinateGroupRepository {
private:
    std::shared_ptr<ServerMySqlConnection> connection_;

public:
    explicit ServerMySqlCoordinateGroupRepository(std::shared_ptr<ServerMySqlConnection> connection);

    ServerCoordinateGroupEntity insert(const ServerCoordinateGroupEntity& entity) override;
    std::vector<ServerCoordinateGroupEntity> selectAll() override;
    std::vector<ServerCoordinateGroupEntity> selectByLabel(const std::string& label) override;
    ServerCoordinateGroupEntity update(const ServerCoordinateGroupEntity& entity) override;
    void removeById(std::int32_t id) override;
};

// ---------------------------
// Server-side API (direct method calls from client)
// ---------------------------

class ServerApi {
private:
    ServerCoordinateGroupService service_;

public:
    explicit ServerApi(ServerCoordinateGroupService service);

    ServerCoordinateGroupDTO createGroup(const ServerCreateGroupRequestDTO& req);
    std::vector<ServerCoordinateGroupDTO> getAllGroups();
    std::vector<ServerCoordinateGroupDTO> findGroupsByLabel(const ServerSearchByLabelRequestDTO& req);
    ServerCoordinateGroupDTO updateGroup(const ServerUpdateGroupRequestDTO& req);
    void deleteGroup(const ServerDeleteGroupRequestDTO& req);
};

} // namespace Server