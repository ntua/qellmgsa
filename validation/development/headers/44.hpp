#pragma once

#include <string>
#include <vector>
#include <memory>
#include <optional>
#include <cstdint>

namespace Server {
class ServerCoordinateGroup;
class ServerCoordinateGroupService;
class ServerCoordinateConverter;
class ServerCoordinateGroupRepository;
class ServerMySqlConnection;
class ServerTimestampProvider;
}

namespace Client {

class ClientCartesianCoord final {
public:
    double x{0.0};
    double y{0.0};
};

class ClientPolarCoord final {
public:
    double r{0.0};
    double theta{0.0};
};

class ClientCoordinateGroupDTO final {
public:
    int id{0};
    std::string label;
    std::int64_t timestampEpochMs{0};

    ClientCartesianCoord cartesian;
    ClientPolarCoord polar;
};

class ClientCoordinateInput final {
public:
    enum class Type { Cartesian, Polar };

    Type type{Type::Cartesian};
    ClientCartesianCoord cartesian;
    ClientPolarCoord polar;
};

class ClientValidationResult final {
public:
    bool ok{true};
    std::string message;
};

class ClientInputValidator final {
public:
    ClientValidationResult validateLabel(const std::string& label) const;
    ClientValidationResult validateCartesian(const ClientCartesianCoord& c) const;
    ClientValidationResult validatePolar(const ClientPolarCoord& p) const;
    ClientValidationResult validateInput(const ClientCoordinateInput& input) const;
};

class ClientServerApiProxy final {
public:
    explicit ClientServerApiProxy(Server::ServerCoordinateGroupService* service);

    ClientCoordinateGroupDTO createGroup(const std::string& label, const ClientCoordinateInput& input);
    std::optional<ClientCoordinateGroupDTO> getGroupByLabel(const std::string& label) const;
    std::vector<ClientCoordinateGroupDTO> getAllGroups() const;
    ClientCoordinateGroupDTO updateGroup(int id, const std::string& newLabel, const ClientCoordinateInput& input);
    bool deleteGroup(int id);

private:
    Server::ServerCoordinateGroupService* service_{nullptr}; // direct method calls
};

class ClientCoordinateController final {
public:
    ClientCoordinateController(ClientServerApiProxy* api, ClientInputValidator* validator);

    ClientCoordinateGroupDTO onCreateRequested(const std::string& label, const ClientCoordinateInput& input);
    std::optional<ClientCoordinateGroupDTO> onSearchByLabelRequested(const std::string& label) const;
    std::vector<ClientCoordinateGroupDTO> onViewAllRequested() const;
    ClientCoordinateGroupDTO onUpdateRequested(int id, const std::string& newLabel, const ClientCoordinateInput& input);
    bool onDeleteRequested(int id);

private:
    ClientServerApiProxy* api_{nullptr};
    ClientInputValidator* validator_{nullptr};
};

class ClientSwingMainWindow final {
public:
    explicit ClientSwingMainWindow(ClientCoordinateController* controller);

    void show();
    void refreshAll();
    void showError(const std::string& message);
    void showInfo(const std::string& message);

private:
    ClientCoordinateController* controller_{nullptr};
};

} // namespace Client

namespace Server {

class ServerCartesianCoord final {
public:
    double x{0.0};
    double y{0.0};
};

class ServerPolarCoord final {
public:
    double r{0.0};
    double theta{0.0};
};

class ServerCoordinateGroup final {
public:
    int id{0};
    std::string label;
    std::int64_t timestampEpochMs{0};

    ServerCartesianCoord cartesian;
    ServerPolarCoord polar;
};

class ServerCoordinateConverter final {
public:
    ServerPolarCoord toPolar(const ServerCartesianCoord& c) const;
    ServerCartesianCoord toCartesian(const ServerPolarCoord& p) const;
};

class ServerTimestampProvider final {
public:
    std::int64_t nowEpochMs() const;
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

class ServerCoordinateGroupRepository final {
public:
    explicit ServerCoordinateGroupRepository(ServerMySqlConnection* connection);

    ServerCoordinateGroup insert(const ServerCoordinateGroup& group);
    std::optional<ServerCoordinateGroup> findByLabel(const std::string& label) const;
    std::vector<ServerCoordinateGroup> findAll() const;
    ServerCoordinateGroup update(const ServerCoordinateGroup& group);
    bool removeById(int id);

private:
    ServerMySqlConnection* connection_{nullptr};
};

class ServerCoordinateGroupService final {
public:
    ServerCoordinateGroupService(ServerCoordinateGroupRepository* repo,
                                 ServerCoordinateConverter* converter,
                                 ServerTimestampProvider* timeProvider);

    ServerCoordinateGroup createFromCartesian(const std::string& label, const ServerCartesianCoord& cartesian);
    ServerCoordinateGroup createFromPolar(const std::string& label, const ServerPolarCoord& polar);

    std::optional<ServerCoordinateGroup> getByLabel(const std::string& label) const;
    std::vector<ServerCoordinateGroup> getAll() const;

    ServerCoordinateGroup updateFromCartesian(int id, const std::string& newLabel, const ServerCartesianCoord& cartesian);
    ServerCoordinateGroup updateFromPolar(int id, const std::string& newLabel, const ServerPolarCoord& polar);

    bool deleteById(int id);

private:
    ServerCoordinateGroupRepository* repo_{nullptr};
    ServerCoordinateConverter* converter_{nullptr};
    ServerTimestampProvider* timeProvider_{nullptr};
};

} // namespace Server