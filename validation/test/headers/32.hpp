#pragma once

#include <string>
#include <vector>
#include <memory>
#include <optional>
#include <cstdint>

namespace Server {
class ServerCoordinateGroup;
class ServerCoordinateGroupService;
class ServerCoordinateGroupRepository;
class ServerMySqlConnection;
class ServerCoordinateConverter;
}

namespace Client {

class ClientCoordinateGroupDTO final {
public:
    int id{0};
    std::string label;
    std::int64_t timestampEpochSeconds{0};

    double x{0.0};
    double y{0.0};
    double r{0.0};
    double theta{0.0}; // radians
};

class ClientCoordinateInputModel final {
public:
    enum class InputType { Cartesian, Polar };

    InputType type{InputType::Cartesian};

    // If Cartesian:
    double x{0.0};
    double y{0.0};

    // If Polar:
    double r{0.0};
    double theta{0.0}; // radians

    std::string label;
};

class ClientCoordinateGroupViewModel final {
public:
    std::vector<ClientCoordinateGroupDTO> groups;
    std::optional<ClientCoordinateGroupDTO> selected;
    std::string statusMessage;
};

class ClientServerApiProxy final {
public:
    explicit ClientServerApiProxy(Server::ServerCoordinateGroupService* service);

    ClientCoordinateGroupDTO createGroupFromCartesian(const std::string& label, double x, double y);
    ClientCoordinateGroupDTO createGroupFromPolar(const std::string& label, double r, double theta);

    std::optional<ClientCoordinateGroupDTO> getGroupByLabel(const std::string& label);
    std::vector<ClientCoordinateGroupDTO> getAllGroups();

    ClientCoordinateGroupDTO updateGroup(int id, const std::string& newLabel, double x, double y, double r, double theta);
    bool deleteGroup(int id);

private:
    Server::ServerCoordinateGroupService* service_{nullptr}; // direct method calls
};

class ClientCoordinateGroupController final {
public:
    explicit ClientCoordinateGroupController(std::shared_ptr<ClientServerApiProxy> api);

    ClientCoordinateGroupDTO createGroup(const ClientCoordinateInputModel& input);
    std::optional<ClientCoordinateGroupDTO> findByLabel(const std::string& label);
    std::vector<ClientCoordinateGroupDTO> listAll();
    ClientCoordinateGroupDTO modifyGroup(const ClientCoordinateGroupDTO& updated);
    bool removeGroup(int id);

private:
    std::shared_ptr<ClientServerApiProxy> api_;
};

class ClientSwingMainWindow final {
public:
    explicit ClientSwingMainWindow(std::shared_ptr<ClientCoordinateGroupController> controller);

    void show();
    void refreshAll();
    void searchByLabel(const std::string& label);
    void createFromInput(const ClientCoordinateInputModel& input);
    void updateSelected(const ClientCoordinateGroupDTO& updated);
    void deleteSelected(int id);

private:
    std::shared_ptr<ClientCoordinateGroupController> controller_;
    ClientCoordinateGroupViewModel viewModel_;
};

} // namespace Client

namespace Server {

class ServerCoordinateGroup final {
public:
    int id{0};
    std::string label;
    std::int64_t timestampEpochSeconds{0};

    double x{0.0};
    double y{0.0};
    double r{0.0};
    double theta{0.0}; // radians
};

class ServerCoordinateConverter final {
public:
    void cartesianToPolar(double x, double y, double& outR, double& outTheta) const;
    void polarToCartesian(double r, double theta, double& outX, double& outY) const;
};

class ServerMySqlConnection final {
public:
    ServerMySqlConnection(const std::string& host,
                          std::uint16_t port,
                          const std::string& database,
                          const std::string& user,
                          const std::string& password);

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

class ServerCoordinateGroupRepository final {
public:
    explicit ServerCoordinateGroupRepository(std::shared_ptr<ServerMySqlConnection> connection);

    ServerCoordinateGroup insert(const ServerCoordinateGroup& groupWithoutId);
    std::optional<ServerCoordinateGroup> findByLabel(const std::string& label) const;
    std::vector<ServerCoordinateGroup> findAll() const;
    ServerCoordinateGroup update(const ServerCoordinateGroup& group);
    bool removeById(int id);

private:
    std::shared_ptr<ServerMySqlConnection> connection_;
};

class ServerCoordinateGroupService final {
public:
    ServerCoordinateGroupService(std::shared_ptr<ServerCoordinateGroupRepository> repository,
                                 std::shared_ptr<ServerCoordinateConverter> converter);

    ServerCoordinateGroup createFromCartesian(const std::string& label, double x, double y);
    ServerCoordinateGroup createFromPolar(const std::string& label, double r, double theta);

    std::optional<ServerCoordinateGroup> getByLabel(const std::string& label) const;
    std::vector<ServerCoordinateGroup> getAll() const;

    ServerCoordinateGroup updateGroup(int id, const std::string& newLabel, double x, double y, double r, double theta);
    bool deleteGroup(int id);

private:
    std::shared_ptr<ServerCoordinateGroupRepository> repository_;
    std::shared_ptr<ServerCoordinateConverter> converter_;
};

} // namespace Server