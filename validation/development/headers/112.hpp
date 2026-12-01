#pragma once

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>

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

// Conversion request/response DTOs
struct ConversionConvertRequest final {
    ConversionCoordType sourceType{ConversionCoordType::Cartesian};
    ConversionCartesianCoord cartesian{};
    ConversionPolarCoord polar{};
};

struct ConversionConvertResponse final {
    ConversionCartesianCoord cartesian{};
    ConversionPolarCoord polar{};
};

// Service
class ConversionCoordinateConverter final {
public:
    ConversionCoordinateConverter() = default;
    ~ConversionCoordinateConverter() = default;

    ConversionConvertResponse convert(const ConversionConvertRequest& request) const;

    ConversionPolarCoord toPolar(const ConversionCartesianCoord& cart) const;
    ConversionCartesianCoord toCartesian(const ConversionPolarCoord& polar) const;
};

} // namespace conversion

namespace storage {

// Value objects
struct StorageCartesianCoord final {
    double x{0.0};
    double y{0.0};
};

struct StoragePolarCoord final {
    double r{0.0};
    double theta{0.0};
};

// Persistence model
class StorageCoordinateGroupEntity final {
public:
    StorageCoordinateGroupEntity() = default;
    ~StorageCoordinateGroupEntity() = default;

    std::int64_t id{0};                 // auto-generated primary key
    std::string createdAtIso8601;       // timestamp at creation
    std::string label;                  // unique user-defined label
    StoragePolarCoord polar{};
    StorageCartesianCoord cartesian{};
};

// Repository port
class StorageCoordinateGroupRepository final {
public:
    StorageCoordinateGroupRepository() = default;
    ~StorageCoordinateGroupRepository() = default;

    std::int64_t insert(const StorageCoordinateGroupEntity& entity);
    bool update(const StorageCoordinateGroupEntity& entity);
    bool removeById(std::int64_t id);

    std::vector<StorageCoordinateGroupEntity> findAll() const;
    std::vector<StorageCoordinateGroupEntity> findByLabel(const std::string& label) const;
    std::optional<StorageCoordinateGroupEntity> findById(std::int64_t id) const;
};

// MySQL infrastructure
class StorageMySqlConnection final {
public:
    StorageMySqlConnection() = default;
    ~StorageMySqlConnection() = default;

    bool connectTcpIp(const std::string& host, std::uint16_t port,
                      const std::string& user, const std::string& password,
                      const std::string& database);
    void disconnect();
    bool isConnected() const;
};

class StorageMySqlCoordinateGroupRepository final {
public:
    explicit StorageMySqlCoordinateGroupRepository(std::shared_ptr<StorageMySqlConnection> connection);
    ~StorageMySqlCoordinateGroupRepository() = default;

    std::int64_t insert(const StorageCoordinateGroupEntity& entity);
    bool update(const StorageCoordinateGroupEntity& entity);
    bool removeById(std::int64_t id);

    std::vector<StorageCoordinateGroupEntity> findAll() const;
    std::vector<StorageCoordinateGroupEntity> findByLabel(const std::string& label) const;
    std::optional<StorageCoordinateGroupEntity> findById(std::int64_t id) const;

private:
    std::shared_ptr<StorageMySqlConnection> connection_;
};

} // namespace storage

namespace management {

// Forward declarations for cross-namespace dependencies
namespace conversion {
    class ConversionCoordinateConverter;
    struct ConversionCartesianCoord;
    struct ConversionPolarCoord;
    enum class ConversionCoordType : std::uint8_t;
    struct ConversionConvertRequest;
    struct ConversionConvertResponse;
}

namespace storage {
    class StorageCoordinateGroupRepository;
    class StorageCoordinateGroupEntity;
    struct StorageCartesianCoord;
    struct StoragePolarCoord;
}

// Domain value objects (management service boundary)
struct ManagementCartesianCoord final {
    double x{0.0};
    double y{0.0};
};

struct ManagementPolarCoord final {
    double r{0.0};
    double theta{0.0};
};

enum class ManagementCoordType : std::uint8_t {
    Cartesian = 0,
    Polar = 1
};

// Domain aggregate
class ManagementCoordinateGroup final {
public:
    ManagementCoordinateGroup() = default;
    ~ManagementCoordinateGroup() = default;

    std::int64_t id{0};
    std::string createdAtIso8601;
    std::string label;
    ManagementPolarCoord polar{};
    ManagementCartesianCoord cartesian{};
};

// Use-case DTOs
struct ManagementCreateGroupCommand final {
    std::string label;
    ManagementCoordType sourceType{ManagementCoordType::Cartesian};
    ManagementCartesianCoord cartesian{};
    ManagementPolarCoord polar{};
};

struct ManagementUpdateGroupCommand final {
    std::int64_t id{0};
    std::string newLabel;
    ManagementCoordType sourceType{ManagementCoordType::Cartesian};
    ManagementCartesianCoord cartesian{};
    ManagementPolarCoord polar{};
};

struct ManagementDeleteGroupCommand final {
    std::int64_t id{0};
};

struct ManagementFindByLabelQuery final {
    std::string label;
};

struct ManagementGroupView final {
    std::int64_t id{0};
    std::string createdAtIso8601;
    std::string label;
    ManagementPolarCoord polar{};
    ManagementCartesianCoord cartesian{};
};

// Validation
class ManagementInputValidator final {
public:
    ManagementInputValidator() = default;
    ~ManagementInputValidator() = default;

    bool validateLabelUniqueNonEmpty(const std::string& label) const;
    bool validateCartesian(const ManagementCartesianCoord& c) const;
    bool validatePolar(const ManagementPolarCoord& p) const;
};

// Mapping between service boundaries
class ManagementConversionMapper final {
public:
    ManagementConversionMapper() = default;
    ~ManagementConversionMapper() = default;

    conversion::ConversionCoordType toConversionType(ManagementCoordType t) const;

    conversion::ConversionCartesianCoord toConversionCartesian(const ManagementCartesianCoord& c) const;
    conversion::ConversionPolarCoord toConversionPolar(const ManagementPolarCoord& p) const;

    ManagementCartesianCoord fromConversionCartesian(const conversion::ConversionCartesianCoord& c) const;
    ManagementPolarCoord fromConversionPolar(const conversion::ConversionPolarCoord& p) const;
};

class ManagementStorageMapper final {
public:
    ManagementStorageMapper() = default;
    ~ManagementStorageMapper() = default;

    storage::StorageCartesianCoord toStorageCartesian(const ManagementCartesianCoord& c) const;
    storage::StoragePolarCoord toStoragePolar(const ManagementPolarCoord& p) const;

    ManagementCartesianCoord fromStorageCartesian(const storage::StorageCartesianCoord& c) const;
    ManagementPolarCoord fromStoragePolar(const storage::StoragePolarCoord& p) const;

    storage::StorageCoordinateGroupEntity toStorageEntity(const ManagementCoordinateGroup& g) const;
    ManagementCoordinateGroup fromStorageEntity(const storage::StorageCoordinateGroupEntity& e) const;
};

// Application service (use cases)
class ManagementCoordinateGroupService final {
public:
    ManagementCoordinateGroupService(std::shared_ptr<conversion::ConversionCoordinateConverter> converter,
                                    std::shared_ptr<storage::StorageCoordinateGroupRepository> repository,
                                    std::shared_ptr<ManagementInputValidator> validator,
                                    std::shared_ptr<ManagementConversionMapper> conversionMapper,
                                    std::shared_ptr<ManagementStorageMapper> storageMapper);
    ~ManagementCoordinateGroupService() = default;

    ManagementGroupView createGroup(const ManagementCreateGroupCommand& cmd);
    ManagementGroupView modifyGroup(const ManagementUpdateGroupCommand& cmd);
    bool deleteGroup(const ManagementDeleteGroupCommand& cmd);

    std::vector<ManagementGroupView> viewAllGroups() const;
    std::vector<ManagementGroupView> viewGroupsByLabel(const ManagementFindByLabelQuery& query) const;

private:
    std::shared_ptr<conversion::ConversionCoordinateConverter> converter_;
    std::shared_ptr<storage::StorageCoordinateGroupRepository> repository_;
    std::shared_ptr<ManagementInputValidator> validator_;
    std::shared_ptr<ManagementConversionMapper> conversionMapper_;
    std::shared_ptr<ManagementStorageMapper> storageMapper_;
};

} // namespace management

namespace gateway {

// Forward declarations for cross-namespace dependencies
namespace management {
    class ManagementCoordinateGroupService;
    struct ManagementCreateGroupCommand;
    struct ManagementUpdateGroupCommand;
    struct ManagementDeleteGroupCommand;
    struct ManagementFindByLabelQuery;
    struct ManagementGroupView;
    enum class ManagementCoordType : std::uint8_t;
    struct ManagementCartesianCoord;
    struct ManagementPolarCoord;
}

// Transport DTOs (API boundary)
struct GatewayCartesianCoordDto final {
    double x{0.0};
    double y{0.0};
};

struct GatewayPolarCoordDto final {
    double r{0.0};
    double theta{0.0};
};

enum class GatewayCoordTypeDto : std::uint8_t {
    Cartesian = 0,
    Polar = 1
};

struct GatewayCreateGroupRequestDto final {
    std::string label;
    GatewayCoordTypeDto sourceType{GatewayCoordTypeDto::Cartesian};
    GatewayCartesianCoordDto cartesian{};
    GatewayPolarCoordDto polar{};
};

struct GatewayUpdateGroupRequestDto final {
    std::int64_t id{0};
    std::string newLabel;
    GatewayCoordTypeDto sourceType{GatewayCoordTypeDto::Cartesian};
    GatewayCartesianCoordDto cartesian{};
    GatewayPolarCoordDto polar{};
};

struct GatewayDeleteGroupRequestDto final {
    std::int64_t id{0};
};

struct GatewayFindByLabelRequestDto final {
    std::string label;
};

struct GatewayGroupResponseDto final {
    std::int64_t id{0};
    std::string createdAtIso8601;
    std::string label;
    GatewayPolarCoordDto polar{};
    GatewayCartesianCoordDto cartesian{};
};

// Mapping between API and management service
class GatewayManagementMapper final {
public:
    GatewayManagementMapper() = default;
    ~GatewayManagementMapper() = default;

    management::ManagementCoordType toManagementType(GatewayCoordTypeDto t) const;

    management::ManagementCartesianCoord toManagementCartesian(const GatewayCartesianCoordDto& c) const;
    management::ManagementPolarCoord toManagementPolar(const GatewayPolarCoordDto& p) const;

    management::ManagementCreateGroupCommand toCreateCommand(const GatewayCreateGroupRequestDto& dto) const;
    management::ManagementUpdateGroupCommand toUpdateCommand(const GatewayUpdateGroupRequestDto& dto) const;
    management::ManagementDeleteGroupCommand toDeleteCommand(const GatewayDeleteGroupRequestDto& dto) const;
    management::ManagementFindByLabelQuery toFindByLabelQuery(const GatewayFindByLabelRequestDto& dto) const;

    GatewayGroupResponseDto fromGroupView(const management::ManagementGroupView& view) const;
    std::vector<GatewayGroupResponseDto> fromGroupViews(const std::vector<management::ManagementGroupView>& views) const;
};

// API controller (represents GUI/HTTP boundary)
class GatewayCoordinateGroupController final {
public:
    GatewayCoordinateGroupController(std::shared_ptr<management::ManagementCoordinateGroupService> service,
                                    std::shared_ptr<GatewayManagementMapper> mapper);
    ~GatewayCoordinateGroupController() = default;

    GatewayGroupResponseDto addCoordinateGroup(const GatewayCreateGroupRequestDto& request);
    GatewayGroupResponseDto updateCoordinateGroup(const GatewayUpdateGroupRequestDto& request);
    bool deleteCoordinateGroup(const GatewayDeleteGroupRequestDto& request);

    std::vector<GatewayGroupResponseDto> viewAllCoordinateGroups() const;
    std::vector<GatewayGroupResponseDto> viewCoordinateGroupsByLabel(const GatewayFindByLabelRequestDto& request) const;

private:
    std::shared_ptr<management::ManagementCoordinateGroupService> service_;
    std::shared_ptr<GatewayManagementMapper> mapper_;
};

} // namespace gateway