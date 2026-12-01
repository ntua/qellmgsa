#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <memory>
#include <optional>
#include <chrono>

namespace conversion_service {

// Value Objects
struct ConversionCartesianCoord final {
    double x{0.0};
    double y{0.0};
};

struct ConversionPolarCoord final {
    double r{0.0};
    double theta{0.0}; // radians
};

enum class ConversionCoordType : std::uint8_t {
    Cartesian = 0,
    Polar = 1
};

// DTOs
struct ConversionRequestDto final {
    ConversionCoordType sourceType{ConversionCoordType::Cartesian};
    ConversionCartesianCoord cartesian{};
    ConversionPolarCoord polar{};
};

struct ConversionResultDto final {
    ConversionCartesianCoord cartesian{};
    ConversionPolarCoord polar{};
};

// Domain Service
class ConversionCoordinateConverter final {
public:
    ConversionCoordinateConverter() = default;
    ~ConversionCoordinateConverter() = default;

    ConversionCoordinateConverter(const ConversionCoordinateConverter&) = default;
    ConversionCoordinateConverter& operator=(const ConversionCoordinateConverter&) = default;

    ConversionCoordinateConverter(ConversionCoordinateConverter&&) noexcept = default;
    ConversionCoordinateConverter& operator=(ConversionCoordinateConverter&&) noexcept = default;

    ConversionResultDto convert(const ConversionRequestDto& request) const;
};

} // namespace conversion_service

namespace storage_service {

// Value Objects
struct StorageCartesianCoord final {
    double x{0.0};
    double y{0.0};
};

struct StoragePolarCoord final {
    double r{0.0};
    double theta{0.0}; // radians
};

// Entity
class StorageCoordinateGroupEntity final {
public:
    using Id = std::int64_t;
    using Timestamp = std::chrono::system_clock::time_point;

    StorageCoordinateGroupEntity() = default;
    StorageCoordinateGroupEntity(Id id,
                                 Timestamp createdAt,
                                 std::string label,
                                 StorageCartesianCoord cartesian,
                                 StoragePolarCoord polar);
    ~StorageCoordinateGroupEntity() = default;

    StorageCoordinateGroupEntity(const StorageCoordinateGroupEntity&) = default;
    StorageCoordinateGroupEntity& operator=(const StorageCoordinateGroupEntity&) = default;

    StorageCoordinateGroupEntity(StorageCoordinateGroupEntity&&) noexcept = default;
    StorageCoordinateGroupEntity& operator=(StorageCoordinateGroupEntity&&) noexcept = default;

    Id id() const;
    const Timestamp& createdAt() const;
    const std::string& label() const;
    const StorageCartesianCoord& cartesian() const;
    const StoragePolarCoord& polar() const;

    void setLabel(std::string newLabel);
    void setCartesian(StorageCartesianCoord c);
    void setPolar(StoragePolarCoord p);

private:
    Id id_{0};
    Timestamp createdAt_{};
    std::string label_{};
    StorageCartesianCoord cartesian_{};
    StoragePolarCoord polar_{};
};

// Persistence Abstractions
class StorageDbConnection final {
public:
    StorageDbConnection() = default;
    ~StorageDbConnection() = default;

    StorageDbConnection(const StorageDbConnection&) = delete;
    StorageDbConnection& operator=(const StorageDbConnection&) = delete;

    StorageDbConnection(StorageDbConnection&&) noexcept = default;
    StorageDbConnection& operator=(StorageDbConnection&&) noexcept = default;

    void connectTcpIp(const std::string& host, std::uint16_t port,
                      const std::string& database,
                      const std::string& user,
                      const std::string& password);
    void disconnect();
    bool isConnected() const;
};

class StorageCoordinateGroupRepository final {
public:
    explicit StorageCoordinateGroupRepository(std::shared_ptr<StorageDbConnection> connection);
    ~StorageCoordinateGroupRepository() = default;

    StorageCoordinateGroupRepository(const StorageCoordinateGroupRepository&) = delete;
    StorageCoordinateGroupRepository& operator=(const StorageCoordinateGroupRepository&) = delete;

    StorageCoordinateGroupRepository(StorageCoordinateGroupRepository&&) noexcept = default;
    StorageCoordinateGroupRepository& operator=(StorageCoordinateGroupRepository&&) noexcept = default;

    StorageCoordinateGroupEntity::Id insert(const StorageCoordinateGroupEntity& group);
    bool update(const StorageCoordinateGroupEntity& group);
    bool removeById(StorageCoordinateGroupEntity::Id id);

    std::vector<StorageCoordinateGroupEntity> findAll() const;
    std::optional<StorageCoordinateGroupEntity> findById(StorageCoordinateGroupEntity::Id id) const;
    std::vector<StorageCoordinateGroupEntity> findByLabel(const std::string& label) const;

    bool labelExists(const std::string& label) const;

private:
    std::shared_ptr<StorageDbConnection> connection_;
};

} // namespace storage_service

namespace coordinate_group_service {

// Cross-namespace forward declarations (only)
namespace conversion_service {
    class ConversionCoordinateConverter;
    struct ConversionRequestDto;
    struct ConversionResultDto;
    enum class ConversionCoordType : std::uint8_t;
    struct ConversionCartesianCoord;
    struct ConversionPolarCoord;
}
namespace storage_service {
    class StorageCoordinateGroupRepository;
    class StorageCoordinateGroupEntity;
    struct StorageCartesianCoord;
    struct StoragePolarCoord;
}

// Value Objects / DTOs
enum class GroupSourceCoordType : std::uint8_t {
    Cartesian = 0,
    Polar = 1
};

struct GroupCreateRequestDto final {
    std::string label{};
    GroupSourceCoordType sourceType{GroupSourceCoordType::Cartesian};
    double a{0.0}; // x or r
    double b{0.0}; // y or theta
};

struct GroupUpdateRequestDto final {
    std::int64_t id{0};
    std::string newLabel{};
    GroupSourceCoordType sourceType{GroupSourceCoordType::Cartesian};
    double a{0.0}; // x or r
    double b{0.0}; // y or theta
};

struct GroupViewDto final {
    std::int64_t id{0};
    std::chrono::system_clock::time_point createdAt{};
    std::string label{};
    double x{0.0};
    double y{0.0};
    double r{0.0};
    double theta{0.0};
};

struct GroupDeleteRequestDto final {
    std::int64_t id{0};
};

// Validation / Errors
class GroupInputValidator final {
public:
    GroupInputValidator() = default;
    ~GroupInputValidator() = default;

    bool validateCreate(const GroupCreateRequestDto& req, std::string& error) const;
    bool validateUpdate(const GroupUpdateRequestDto& req, std::string& error) const;
    bool validateDelete(const GroupDeleteRequestDto& req, std::string& error) const;
    bool validateLabel(const std::string& label, std::string& error) const;
};

class GroupLabelUniquenessPolicy final {
public:
    explicit GroupLabelUniquenessPolicy(std::shared_ptr<storage_service::StorageCoordinateGroupRepository> repo);
    ~GroupLabelUniquenessPolicy() = default;

    bool isUniqueForCreate(const std::string& label) const;
    bool isUniqueForUpdate(std::int64_t id, const std::string& label) const;

private:
    std::shared_ptr<storage_service::StorageCoordinateGroupRepository> repo_;
};

// Application Service (Orchestrates conversion + storage)
class GroupCoordinateGroupAppService final {
public:
    GroupCoordinateGroupAppService(
        std::shared_ptr<conversion_service::ConversionCoordinateConverter> converter,
        std::shared_ptr<storage_service::StorageCoordinateGroupRepository> repository,
        std::shared_ptr<GroupInputValidator> validator,
        std::shared_ptr<GroupLabelUniquenessPolicy> uniquenessPolicy
    );
    ~GroupCoordinateGroupAppService() = default;

    GroupCoordinateGroupAppService(const GroupCoordinateGroupAppService&) = delete;
    GroupCoordinateGroupAppService& operator=(const GroupCoordinateGroupAppService&) = delete;

    GroupCoordinateGroupAppService(GroupCoordinateGroupAppService&&) noexcept = default;
    GroupCoordinateGroupAppService& operator=(GroupCoordinateGroupAppService&&) noexcept = default;

    std::optional<GroupViewDto> createGroup(const GroupCreateRequestDto& req, std::string& error);
    std::optional<GroupViewDto> modifyGroup(const GroupUpdateRequestDto& req, std::string& error);
    bool deleteGroup(const GroupDeleteRequestDto& req, std::string& error);

    std::vector<GroupViewDto> viewAllGroups(std::string& error) const;
    std::vector<GroupViewDto> viewGroupsByLabel(const std::string& label, std::string& error) const;

private:
    conversion_service::ConversionRequestDto toConversionRequest(const GroupSourceCoordType type, double a, double b) const;
    storage_service::StorageCartesianCoord toStorageCartesian(const conversion_service::ConversionResultDto& res) const;
    storage_service::StoragePolarCoord toStoragePolar(const conversion_service::ConversionResultDto& res) const;

    GroupViewDto toViewDto(const storage_service::StorageCoordinateGroupEntity& entity) const;

private:
    std::shared_ptr<conversion_service::ConversionCoordinateConverter> converter_;
    std::shared_ptr<storage_service::StorageCoordinateGroupRepository> repository_;
    std::shared_ptr<GroupInputValidator> validator_;
    std::shared_ptr<GroupLabelUniquenessPolicy> uniquenessPolicy_;
};

} // namespace coordinate_group_service