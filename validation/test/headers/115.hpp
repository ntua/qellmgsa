#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <memory>
#include <optional>
#include <chrono>

namespace conversion {

// Value objects
struct ConversionCartesianCoord final {
    double x{0.0};
    double y{0.0};
};

struct ConversionPolarCoord final {
    double r{0.0};
    double theta{0.0};
};

enum class ConversionCoordType : std::uint8_t {
    Cartesian = 0,
    Polar = 1
};

// Conversion service interface + implementation
class ConversionCoordinateConverter final {
public:
    ConversionCoordinateConverter() = default;
    ~ConversionCoordinateConverter() = default;

    ConversionPolarCoord toPolar(const ConversionCartesianCoord& cart) const;
    ConversionCartesianCoord toCartesian(const ConversionPolarCoord& polar) const;
};

} // namespace conversion

namespace storage {

// Persistence model (DB entity)
class StorageCoordinateGroupEntity final {
public:
    using Id = std::int64_t;
    using TimePoint = std::chrono::system_clock::time_point;

    StorageCoordinateGroupEntity() = default;
    ~StorageCoordinateGroupEntity() = default;

    // Identity & metadata
    Id id() const;
    void setId(Id id);

    TimePoint createdAt() const;
    void setCreatedAt(TimePoint tp);

    const std::string& label() const;
    void setLabel(const std::string& label);

    // Stored coordinates (both representations)
    double cartX() const;
    double cartY() const;
    void setCartesian(double x, double y);

    double polarR() const;
    double polarTheta() const;
    void setPolar(double r, double theta);

private:
    Id id_{0};
    TimePoint createdAt_{};
    std::string label_{};

    double cartX_{0.0};
    double cartY_{0.0};
    double polarR_{0.0};
    double polarTheta_{0.0};
};

// DB connectivity
class StorageDbConfig final {
public:
    StorageDbConfig() = default;
    ~StorageDbConfig() = default;

    const std::string& host() const;
    void setHost(const std::string& host);

    std::uint16_t port() const;
    void setPort(std::uint16_t port);

    const std::string& database() const;
    void setDatabase(const std::string& database);

    const std::string& username() const;
    void setUsername(const std::string& username);

    const std::string& password() const;
    void setPassword(const std::string& password);

private:
    std::string host_{"127.0.0.1"};
    std::uint16_t port_{3306};
    std::string database_{};
    std::string username_{};
    std::string password_{};
};

class StorageMySqlConnection final {
public:
    explicit StorageMySqlConnection(const StorageDbConfig& cfg);
    ~StorageMySqlConnection();

    bool connect();
    void disconnect();
    bool isConnected() const;

private:
    StorageDbConfig cfg_;
    bool connected_{false};
};

// Repository abstraction
class StorageCoordinateGroupRepository final {
public:
    explicit StorageCoordinateGroupRepository(std::shared_ptr<StorageMySqlConnection> conn);
    ~StorageCoordinateGroupRepository() = default;

    StorageCoordinateGroupEntity::Id insert(const StorageCoordinateGroupEntity& entity);
    bool update(const StorageCoordinateGroupEntity& entity);
    bool removeById(StorageCoordinateGroupEntity::Id id);

    std::vector<StorageCoordinateGroupEntity> findAll() const;
    std::optional<StorageCoordinateGroupEntity> findById(StorageCoordinateGroupEntity::Id id) const;
    std::vector<StorageCoordinateGroupEntity> findByLabel(const std::string& label) const;

private:
    std::shared_ptr<StorageMySqlConnection> conn_;
};

} // namespace storage

namespace coordgroups {

// Cross-namespace forward declarations (only)
namespace conversion {
    struct ConversionCartesianCoord;
    struct ConversionPolarCoord;
    enum class ConversionCoordType : std::uint8_t;
    class ConversionCoordinateConverter;
}
namespace storage {
    class StorageCoordinateGroupRepository;
    class StorageCoordinateGroupEntity;
}

// Domain model (service-level DTO)
class CoordGroupsCoordinateGroupModel final {
public:
    using Id = std::int64_t;
    using TimePoint = std::chrono::system_clock::time_point;

    CoordGroupsCoordinateGroupModel() = default;
    ~CoordGroupsCoordinateGroupModel() = default;

    Id id() const;
    void setId(Id id);

    TimePoint createdAt() const;
    void setCreatedAt(TimePoint tp);

    const std::string& label() const;
    void setLabel(const std::string& label);

    double cartX() const;
    double cartY() const;
    void setCartesian(double x, double y);

    double polarR() const;
    double polarTheta() const;
    void setPolar(double r, double theta);

private:
    Id id_{0};
    TimePoint createdAt_{};
    std::string label_{};

    double cartX_{0.0};
    double cartY_{0.0};
    double polarR_{0.0};
    double polarTheta_{0.0};
};

// Input contracts (commands)
class CoordGroupsCreateGroupCommand final {
public:
    CoordGroupsCreateGroupCommand() = default;
    ~CoordGroupsCreateGroupCommand() = default;

    const std::string& label() const;
    void setLabel(const std::string& label);

    conversion::ConversionCoordType sourceType() const;
    void setSourceType(conversion::ConversionCoordType t);

    // For Cartesian source
    double x() const;
    double y() const;
    void setCartesian(double x, double y);

    // For Polar source
    double r() const;
    double theta() const;
    void setPolar(double r, double theta);

private:
    std::string label_{};
    conversion::ConversionCoordType sourceType_{static_cast<conversion::ConversionCoordType>(0)};
    double x_{0.0};
    double y_{0.0};
    double r_{0.0};
    double theta_{0.0};
};

class CoordGroupsModifyGroupCommand final {
public:
    using Id = std::int64_t;

    CoordGroupsModifyGroupCommand() = default;
    ~CoordGroupsModifyGroupCommand() = default;

    Id id() const;
    void setId(Id id);

    const std::string& newLabel() const;
    void setNewLabel(const std::string& label);

    conversion::ConversionCoordType sourceType() const;
    void setSourceType(conversion::ConversionCoordType t);

    // For Cartesian source
    double x() const;
    double y() const;
    void setCartesian(double x, double y);

    // For Polar source
    double r() const;
    double theta() const;
    void setPolar(double r, double theta);

private:
    Id id_{0};
    std::string newLabel_{};
    conversion::ConversionCoordType sourceType_{static_cast<conversion::ConversionCoordType>(0)};
    double x_{0.0};
    double y_{0.0};
    double r_{0.0};
    double theta_{0.0};
};

// Validation & errors
class CoordGroupsValidationError final {
public:
    CoordGroupsValidationError() = default;
    explicit CoordGroupsValidationError(const std::string& message);
    ~CoordGroupsValidationError() = default;

    const std::string& message() const;

private:
    std::string message_{};
};

class CoordGroupsInputValidator final {
public:
    CoordGroupsInputValidator() = default;
    ~CoordGroupsInputValidator() = default;

    std::vector<CoordGroupsValidationError> validateCreate(const CoordGroupsCreateGroupCommand& cmd) const;
    std::vector<CoordGroupsValidationError> validateModify(const CoordGroupsModifyGroupCommand& cmd) const;
    std::vector<CoordGroupsValidationError> validateLabelFilter(const std::string& label) const;
};

// Mapping between storage entity and domain model
class CoordGroupsEntityMapper final {
public:
    CoordGroupsEntityMapper() = default;
    ~CoordGroupsEntityMapper() = default;

    CoordGroupsCoordinateGroupModel toModel(const storage::StorageCoordinateGroupEntity& entity) const;
    storage::StorageCoordinateGroupEntity toEntity(const CoordGroupsCoordinateGroupModel& model) const;
};

// Application service (microservice boundary)
class CoordGroupsService final {
public:
    CoordGroupsService(std::shared_ptr<storage::StorageCoordinateGroupRepository> repo,
                       std::shared_ptr<conversion::ConversionCoordinateConverter> converter,
                       std::shared_ptr<CoordGroupsInputValidator> validator,
                       std::shared_ptr<CoordGroupsEntityMapper> mapper);
    ~CoordGroupsService() = default;

    CoordGroupsCoordinateGroupModel createGroup(const CoordGroupsCreateGroupCommand& cmd);
    CoordGroupsCoordinateGroupModel modifyGroup(const CoordGroupsModifyGroupCommand& cmd);
    bool deleteGroupById(CoordGroupsCoordinateGroupModel::Id id);

    std::vector<CoordGroupsCoordinateGroupModel> viewAllGroups() const;
    std::vector<CoordGroupsCoordinateGroupModel> viewGroupsByLabel(const std::string& label) const;
    std::optional<CoordGroupsCoordinateGroupModel> viewGroupById(CoordGroupsCoordinateGroupModel::Id id) const;

private:
    std::shared_ptr<storage::StorageCoordinateGroupRepository> repo_;
    std::shared_ptr<conversion::ConversionCoordinateConverter> converter_;
    std::shared_ptr<CoordGroupsInputValidator> validator_;
    std::shared_ptr<CoordGroupsEntityMapper> mapper_;
};

} // namespace coordgroups