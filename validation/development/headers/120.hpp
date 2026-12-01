#pragma once

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace gateway {
class GatewayCoordinateGroupController;
class GatewayCreateCoordinateGroupRequest;
class GatewayModifyCoordinateGroupRequest;
class GatewayCoordinateGroupViewModel;
} // namespace gateway

namespace conversion {
class ConversionCoordinateType;
class ConversionCartesianCoordinate;
class ConversionPolarCoordinate;
class ConversionCoordinatePair;
class ConversionCoordinateConverter;
class ConversionConversionResult;
} // namespace conversion

namespace storage {
class StorageCoordinateGroupEntity;
class StorageCoordinateGroupRepository;
class StorageMySqlConnectionConfig;
class StorageMySqlConnection;
class StorageCoordinateGroupMapper;
} // namespace storage

// =========================
// Microservice: gateway
// =========================
namespace gateway {

enum class GatewaySourceCoordinateType : std::uint8_t {
    Cartesian = 0,
    Polar = 1
};

class GatewayCreateCoordinateGroupRequest final {
public:
    GatewayCreateCoordinateGroupRequest() = default;
    GatewayCreateCoordinateGroupRequest(const std::string& label,
                                        GatewaySourceCoordinateType sourceType,
                                        double a,
                                        double b);

    const std::string& label() const;
    GatewaySourceCoordinateType sourceType() const;

    // If sourceType == Cartesian: a=x, b=y
    // If sourceType == Polar:     a=r, b=theta
    double a() const;
    double b() const;

private:
    std::string label_{};
    GatewaySourceCoordinateType sourceType_{GatewaySourceCoordinateType::Cartesian};
    double a_{0.0};
    double b_{0.0};
};

class GatewayModifyCoordinateGroupRequest final {
public:
    GatewayModifyCoordinateGroupRequest() = default;
    GatewayModifyCoordinateGroupRequest(std::int32_t id,
                                        const std::string& newLabel,
                                        GatewaySourceCoordinateType sourceType,
                                        double a,
                                        double b);

    std::int32_t id() const;
    const std::string& newLabel() const;
    GatewaySourceCoordinateType sourceType() const;
    double a() const;
    double b() const;

private:
    std::int32_t id_{0};
    std::string newLabel_{};
    GatewaySourceCoordinateType sourceType_{GatewaySourceCoordinateType::Cartesian};
    double a_{0.0};
    double b_{0.0};
};

class GatewayCoordinateGroupViewModel final {
public:
    GatewayCoordinateGroupViewModel() = default;

    std::int32_t id{0};
    std::string timestampIso8601{};
    std::string label{};

    double cartesianX{0.0};
    double cartesianY{0.0};

    double polarR{0.0};
    double polarTheta{0.0};
};

class GatewayCoordinateGroupController final {
public:
    GatewayCoordinateGroupController(std::shared_ptr<conversion::ConversionCoordinateConverter> converter,
                                     std::shared_ptr<storage::StorageCoordinateGroupRepository> repository);

    // Use Case 1: Create Coordinate Group
    GatewayCoordinateGroupViewModel createCoordinateGroup(const GatewayCreateCoordinateGroupRequest& request);

    // Use Case 2: Modify Coordinate Group
    GatewayCoordinateGroupViewModel modifyCoordinateGroup(const GatewayModifyCoordinateGroupRequest& request);

    // Use Case 3: View All Coordinate Groups
    std::vector<GatewayCoordinateGroupViewModel> viewAllCoordinateGroups() const;

    // Use Case 4: View Coordinate Group(s) by Label
    std::vector<GatewayCoordinateGroupViewModel> viewCoordinateGroupsByLabel(const std::string& label) const;

    // Use Case 5: Delete Coordinate Group
    void deleteCoordinateGroupById(std::int32_t id);

private:
    std::shared_ptr<conversion::ConversionCoordinateConverter> converter_;
    std::shared_ptr<storage::StorageCoordinateGroupRepository> repository_;
};

} // namespace gateway

// =========================
// Microservice: conversion
// =========================
namespace conversion {

enum class ConversionCoordinateType : std::uint8_t {
    Cartesian = 0,
    Polar = 1
};

class ConversionCartesianCoordinate final {
public:
    ConversionCartesianCoordinate() = default;
    ConversionCartesianCoordinate(double x, double y);

    double x() const;
    double y() const;

private:
    double x_{0.0};
    double y_{0.0};
};

class ConversionPolarCoordinate final {
public:
    ConversionPolarCoordinate() = default;
    ConversionPolarCoordinate(double r, double theta);

    double r() const;
    double theta() const;

private:
    double r_{0.0};
    double theta_{0.0};
};

class ConversionCoordinatePair final {
public:
    ConversionCoordinatePair() = default;
    ConversionCoordinatePair(const ConversionCartesianCoordinate& cart,
                             const ConversionPolarCoordinate& polar);

    const ConversionCartesianCoordinate& cartesian() const;
    const ConversionPolarCoordinate& polar() const;

private:
    ConversionCartesianCoordinate cart_{};
    ConversionPolarCoordinate polar_{};
};

class ConversionConversionResult final {
public:
    ConversionConversionResult() = default;
    explicit ConversionConversionResult(const ConversionCoordinatePair& pair);

    const ConversionCoordinatePair& pair() const;

private:
    ConversionCoordinatePair pair_{};
};

class ConversionCoordinateConverter final {
public:
    ConversionCoordinateConverter() = default;

    ConversionConversionResult fromCartesian(double x, double y) const;
    ConversionConversionResult fromPolar(double r, double theta) const;

private:
    // No state required for dummy conversion; kept as a service class.
    // Validation could be added (e.g., r >= 0).
    void validateCartesian(double x, double y) const;
    void validatePolar(double r, double theta) const;
};

} // namespace conversion

// =========================
// Microservice: storage
// =========================
namespace storage {

class StorageCoordinateGroupEntity final {
public:
    StorageCoordinateGroupEntity() = default;

    std::int32_t id{0};                 // Auto-generated unique primary key
    std::string timestampIso8601{};     // Automatically assigned date/time of creation
    std::string label{};                // Unique user-defined label

    double cartesianX{0.0};
    double cartesianY{0.0};

    double polarR{0.0};
    double polarTheta{0.0};
};

class StorageMySqlConnectionConfig final {
public:
    StorageMySqlConnectionConfig() = default;
    StorageMySqlConnectionConfig(const std::string& host,
                                 std::uint16_t port,
                                 const std::string& database,
                                 const std::string& user,
                                 const std::string& password);

    const std::string& host() const;
    std::uint16_t port() const;
    const std::string& database() const;
    const std::string& user() const;
    const std::string& password() const;

private:
    std::string host_{};
    std::uint16_t port_{3306};
    std::string database_{};
    std::string user_{};
    std::string password_{};
};

class StorageMySqlConnection final {
public:
    explicit StorageMySqlConnection(const StorageMySqlConnectionConfig& config);

    bool isConnected() const;
    void connect();
    void disconnect();

private:
    StorageMySqlConnectionConfig config_;
    bool connected_{false};
};

class StorageCoordinateGroupMapper final {
public:
    StorageCoordinateGroupMapper() = default;

    gateway::GatewayCoordinateGroupViewModel toViewModel(const StorageCoordinateGroupEntity& entity) const;
    StorageCoordinateGroupEntity fromCreate(const std::string& label,
                                           const conversion::ConversionCoordinatePair& pair,
                                           const std::string& timestampIso8601) const;

    StorageCoordinateGroupEntity fromModify(std::int32_t id,
                                           const std::string& label,
                                           const conversion::ConversionCoordinatePair& pair,
                                           const std::string& originalTimestampIso8601) const;
};

class StorageCoordinateGroupRepository final {
public:
    StorageCoordinateGroupRepository(std::shared_ptr<StorageMySqlConnection> connection,
                                    std::shared_ptr<StorageCoordinateGroupMapper> mapper);

    // Create
    StorageCoordinateGroupEntity insert(const StorageCoordinateGroupEntity& entity);

    // Update
    StorageCoordinateGroupEntity update(const StorageCoordinateGroupEntity& entity);

    // Read
    std::vector<StorageCoordinateGroupEntity> findAll() const;
    std::vector<StorageCoordinateGroupEntity> findByLabel(const std::string& label) const;
    std::optional<StorageCoordinateGroupEntity> findById(std::int32_t id) const;

    // Delete
    void removeById(std::int32_t id);

private:
    std::shared_ptr<StorageMySqlConnection> connection_;
    std::shared_ptr<StorageCoordinateGroupMapper> mapper_;
};

} // namespace storage