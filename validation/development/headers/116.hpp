#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <optional>
#include <memory>
#include <chrono>

namespace gateway {
class GatewayCoordinateGroupController;
class GatewayCreateCoordinateGroupRequest;
class GatewayModifyCoordinateGroupRequest;
class GatewayCoordinateGroupViewModel;
} // namespace gateway

namespace conversion {
class ConversionCoordinateConverterService;
class ConversionCartesianCoord;
class ConversionPolarCoord;
class ConversionConversionResult;
} // namespace conversion

namespace storage {
class StorageCoordinateGroupRepository;
class StorageCoordinateGroupEntity;
class StorageMySqlConnection;
class StorageRepositoryResult;
} // namespace storage

// ============================
// Microservice: gateway
// ============================
namespace gateway {

enum class GatewayCoordinateType : std::uint8_t {
    Cartesian = 0,
    Polar = 1
};

class GatewayCreateCoordinateGroupRequest final {
public:
    std::string label;
    GatewayCoordinateType sourceType{GatewayCoordinateType::Cartesian};

    // Source values (depending on sourceType)
    double x{0.0};
    double y{0.0};
    double r{0.0};
    double theta{0.0};
};

class GatewayModifyCoordinateGroupRequest final {
public:
    std::int32_t id{0}; // selected coordinate group primary key
    std::string newLabel;
    GatewayCoordinateType sourceType{GatewayCoordinateType::Cartesian};

    // New source values (depending on sourceType)
    double x{0.0};
    double y{0.0};
    double r{0.0};
    double theta{0.0};
};

class GatewayCoordinateGroupViewModel final {
public:
    std::int32_t id{0};
    std::chrono::system_clock::time_point createdAt{};
    std::string label;

    // Stored values (both representations)
    double x{0.0};
    double y{0.0};
    double r{0.0};
    double theta{0.0};
};

class GatewayCoordinateGroupController final {
public:
    GatewayCoordinateGroupController(
        conversion::ConversionCoordinateConverterService* converterClient,
        storage::StorageCoordinateGroupRepository* repositoryClient) noexcept;

    // Use Case 1: Create Coordinate Group
    StorageRepositoryResult createCoordinateGroup(const GatewayCreateCoordinateGroupRequest& request);

    // Use Case 2: Modify Coordinate Group
    StorageRepositoryResult modifyCoordinateGroup(const GatewayModifyCoordinateGroupRequest& request);

    // Use Case 3: View All Coordinate Groups
    std::vector<GatewayCoordinateGroupViewModel> viewAllCoordinateGroups() const;

    // Use Case 4: View Coordinate Group(s) by Label
    std::vector<GatewayCoordinateGroupViewModel> viewCoordinateGroupsByLabel(const std::string& label) const;

    // Use Case 5: Delete Coordinate Group
    StorageRepositoryResult deleteCoordinateGroupById(std::int32_t id);

private:
    conversion::ConversionCoordinateConverterService* m_converterClient{nullptr}; // association
    storage::StorageCoordinateGroupRepository* m_repositoryClient{nullptr};       // association

private:
    static GatewayCoordinateGroupViewModel mapToViewModel(const storage::StorageCoordinateGroupEntity& entity);
};

} // namespace gateway

// ============================
// Microservice: conversion
// ============================
namespace conversion {

class ConversionCartesianCoord final {
public:
    double x{0.0};
    double y{0.0};
};

class ConversionPolarCoord final {
public:
    double r{0.0};
    double theta{0.0};
};

class ConversionConversionResult final {
public:
    ConversionCartesianCoord cartesian;
    ConversionPolarCoord polar;
};

class ConversionCoordinateConverterService final {
public:
    ConversionCoordinateConverterService() = default;

    ConversionConversionResult fromCartesian(const ConversionCartesianCoord& cart) const;
    ConversionConversionResult fromPolar(const ConversionPolarCoord& polar) const;

private:
    static ConversionPolarCoord toPolar(const ConversionCartesianCoord& cart);
    static ConversionCartesianCoord toCartesian(const ConversionPolarCoord& polar);
};

} // namespace conversion

// ============================
// Microservice: storage
// ============================
namespace storage {

enum class StorageRepositoryStatus : std::uint8_t {
    Ok = 0,
    NotFound = 1,
    ValidationError = 2,
    DuplicateLabel = 3,
    DbError = 4
};

class StorageRepositoryResult final {
public:
    StorageRepositoryStatus status{StorageRepositoryStatus::Ok};
    std::string message;
    std::optional<std::int32_t> id; // created/updated/deleted entity id if applicable
};

class StorageCoordinateGroupEntity final {
public:
    std::int32_t id{0}; // auto-generated primary key
    std::chrono::system_clock::time_point createdAt{}; // timestamp assigned on creation
    std::string label; // unique user-defined label

    // Both coordinate representations stored
    double x{0.0};
    double y{0.0};
    double r{0.0};
    double theta{0.0};
};

class StorageMySqlConnection final {
public:
    StorageMySqlConnection() = default;

    StorageRepositoryResult connectTcpIp(const std::string& host,
                                         std::uint16_t port,
                                         const std::string& database,
                                         const std::string& user,
                                         const std::string& password);

    bool isConnected() const noexcept;
    void disconnect() noexcept;

private:
    bool m_connected{false};
};

class StorageCoordinateGroupRepository final {
public:
    explicit StorageCoordinateGroupRepository(StorageMySqlConnection* connection) noexcept;

    // CRUD operations required by use cases
    StorageRepositoryResult insert(StorageCoordinateGroupEntity& entity); // assigns id/createdAt
    StorageRepositoryResult update(const StorageCoordinateGroupEntity& entity);
    StorageRepositoryResult removeById(std::int32_t id);

    std::vector<StorageCoordinateGroupEntity> findAll() const;
    std::vector<StorageCoordinateGroupEntity> findByLabel(const std::string& label) const;
    std::optional<StorageCoordinateGroupEntity> findById(std::int32_t id) const;

private:
    StorageMySqlConnection* m_connection{nullptr}; // association
};

} // namespace storage