#pragma once

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace gateway {

// Forward declarations (cross-namespace)
namespace coord { class CoordCoordinateGroupDto; class CoordCreateGroupRequestDto; class CoordModifyGroupRequestDto; }
namespace service { class ServiceCoordinateGroupFacade; }

/**
 * API Gateway / edge microservice: exposes application operations to the GUI client.
 * (In the original SRS the GUI is Java/Swing; here we model the gateway boundary in C++.)
 */
class GatewayDccApiController final {
public:
    explicit GatewayDccApiController(std::shared_ptr<service::ServiceCoordinateGroupFacade> facade) noexcept;
    ~GatewayDccApiController() = default;

    // Use Case 1: Create Coordinate Group
    coord::CoordCoordinateGroupDto createCoordinateGroup(const coord::CoordCreateGroupRequestDto& request);

    // Use Case 2: Modify Coordinate Group
    coord::CoordCoordinateGroupDto modifyCoordinateGroup(std::int64_t id, const coord::CoordModifyGroupRequestDto& request);

    // Use Case 3: View All Coordinate Groups
    std::vector<coord::CoordCoordinateGroupDto> viewAllCoordinateGroups() const;

    // Use Case 4: View Coordinate Groups by Label
    std::vector<coord::CoordCoordinateGroupDto> viewCoordinateGroupsByLabel(const std::string& label) const;

    // Use Case 5: Delete Coordinate Group
    void deleteCoordinateGroup(std::int64_t id);

private:
    std::shared_ptr<service::ServiceCoordinateGroupFacade> facade_;
};

} // namespace gateway

namespace coord {

/**
 * Coordinate microservice: owns coordinate domain model and conversion logic.
 */

enum class CoordCoordinateType : std::uint8_t {
    Cartesian = 0,
    Polar = 1
};

class CoordCartesianCoordinate final {
public:
    CoordCartesianCoordinate() noexcept;
    CoordCartesianCoordinate(double x, double y) noexcept;
    ~CoordCartesianCoordinate() = default;

    double x() const noexcept;
    double y() const noexcept;

    void setX(double x) noexcept;
    void setY(double y) noexcept;

private:
    double x_{0.0};
    double y_{0.0};
};

class CoordPolarCoordinate final {
public:
    CoordPolarCoordinate() noexcept;
    CoordPolarCoordinate(double r, double theta) noexcept;
    ~CoordPolarCoordinate() = default;

    double r() const noexcept;
    double theta() const noexcept;

    void setR(double r) noexcept;
    void setTheta(double theta) noexcept;

private:
    double r_{0.0};
    double theta_{0.0};
};

class CoordCoordinateConverter final {
public:
    CoordCoordinateConverter() = default;
    ~CoordCoordinateConverter() = default;

    CoordPolarCoordinate toPolar(const CoordCartesianCoordinate& cart) const noexcept;
    CoordCartesianCoordinate toCartesian(const CoordPolarCoordinate& polar) const noexcept;
};

class CoordCoordinateGroupEntity final {
public:
    CoordCoordinateGroupEntity() noexcept;
    CoordCoordinateGroupEntity(std::int64_t id,
                              std::int64_t createdAtEpochMillis,
                              std::string label,
                              CoordCartesianCoordinate cartesian,
                              CoordPolarCoordinate polar) noexcept;
    ~CoordCoordinateGroupEntity() = default;

    std::int64_t id() const noexcept;
    std::int64_t createdAtEpochMillis() const noexcept;
    const std::string& label() const noexcept;
    const CoordCartesianCoordinate& cartesian() const noexcept;
    const CoordPolarCoordinate& polar() const noexcept;

    void setId(std::int64_t id) noexcept;
    void setCreatedAtEpochMillis(std::int64_t ts) noexcept;
    void setLabel(std::string label);
    void setCartesian(const CoordCartesianCoordinate& cart) noexcept;
    void setPolar(const CoordPolarCoordinate& polar) noexcept;

private:
    std::int64_t id_{0};
    std::int64_t createdAtEpochMillis_{0};
    std::string label_;
    CoordCartesianCoordinate cartesian_;
    CoordPolarCoordinate polar_;
};

class CoordCreateGroupRequestDto final {
public:
    CoordCreateGroupRequestDto() = default;
    ~CoordCreateGroupRequestDto() = default;

    CoordCoordinateType sourceType{CoordCoordinateType::Cartesian};
    std::string label;

    // Source values (depending on sourceType)
    std::optional<double> x;
    std::optional<double> y;
    std::optional<double> r;
    std::optional<double> theta;
};

class CoordModifyGroupRequestDto final {
public:
    CoordModifyGroupRequestDto() = default;
    ~CoordModifyGroupRequestDto() = default;

    CoordCoordinateType sourceType{CoordCoordinateType::Cartesian};
    std::string newLabel;

    // Source values (depending on sourceType)
    std::optional<double> x;
    std::optional<double> y;
    std::optional<double> r;
    std::optional<double> theta;
};

class CoordCoordinateGroupDto final {
public:
    CoordCoordinateGroupDto() = default;
    ~CoordCoordinateGroupDto() = default;

    std::int64_t id{0};
    std::int64_t createdAtEpochMillis{0};
    std::string label;

    double x{0.0};
    double y{0.0};
    double r{0.0};
    double theta{0.0};
};

class CoordCoordinateGroupMapper final {
public:
    CoordCoordinateGroupMapper() = default;
    ~CoordCoordinateGroupMapper() = default;

    CoordCoordinateGroupDto toDto(const CoordCoordinateGroupEntity& entity) const;
    CoordCoordinateGroupEntity fromCreateRequest(std::int64_t id,
                                                std::int64_t createdAtEpochMillis,
                                                const CoordCreateGroupRequestDto& request,
                                                const CoordCoordinateConverter& converter) const;
    void applyModifyRequest(CoordCoordinateGroupEntity& entity,
                            const CoordModifyGroupRequestDto& request,
                            const CoordCoordinateConverter& converter) const;
};

class CoordInputValidator final {
public:
    CoordInputValidator() = default;
    ~CoordInputValidator() = default;

    bool validateCreate(const CoordCreateGroupRequestDto& request, std::string& error) const;
    bool validateModify(const CoordModifyGroupRequestDto& request, std::string& error) const;
};

} // namespace coord

namespace persistence {

// Forward declarations (cross-namespace)
namespace coord { class CoordCoordinateGroupEntity; }

/**
 * Persistence microservice: owns database access (MySQL over TCP/IP) and repository abstractions.
 */

class PersistenceDbConfig final {
public:
    PersistenceDbConfig() = default;
    ~PersistenceDbConfig() = default;

    std::string host;
    std::uint16_t port{3306};
    std::string database;
    std::string username;
    std::string password;
};

class PersistenceMySqlConnection final {
public:
    explicit PersistenceMySqlConnection(PersistenceDbConfig config);
    ~PersistenceMySqlConnection();

    bool connect();
    void disconnect();
    bool isConnected() const noexcept;

private:
    PersistenceDbConfig config_;
    bool connected_{false};
};

class PersistenceCoordinateGroupRepository final {
public:
    explicit PersistenceCoordinateGroupRepository(std::shared_ptr<PersistenceMySqlConnection> connection) noexcept;
    ~PersistenceCoordinateGroupRepository() = default;

    // CRUD
    std::int64_t insert(const coord::CoordCoordinateGroupEntity& entity);
    bool update(const coord::CoordCoordinateGroupEntity& entity);
    bool removeById(std::int64_t id);

    // Queries
    std::vector<coord::CoordCoordinateGroupEntity> findAll() const;
    std::vector<coord::CoordCoordinateGroupEntity> findByLabel(const std::string& label) const;
    std::optional<coord::CoordCoordinateGroupEntity> findById(std::int64_t id) const;

private:
    std::shared_ptr<PersistenceMySqlConnection> connection_;
};

class PersistenceIdGenerator final {
public:
    PersistenceIdGenerator() = default;
    ~PersistenceIdGenerator() = default;

    // In practice, MySQL auto-increment would generate IDs; this models the concept.
    std::int64_t nextId() noexcept;

private:
    std::int64_t last_{0};
};

class PersistenceClock final {
public:
    PersistenceClock() = default;
    ~PersistenceClock() = default;

    std::int64_t nowEpochMillis() const noexcept;
};

} // namespace persistence

namespace service {

// Forward declarations (cross-namespace)
namespace coord {
class CoordCoordinateConverter;
class CoordCoordinateGroupDto;
class CoordCoordinateGroupEntity;
class CoordCoordinateGroupMapper;
class CoordCreateGroupRequestDto;
class CoordInputValidator;
class CoordModifyGroupRequestDto;
}
namespace persistence {
class PersistenceClock;
class PersistenceCoordinateGroupRepository;
class PersistenceIdGenerator;
}

/**
 * Application/service microservice: orchestrates use cases, validation, conversion, and persistence.
 */

class ServiceError final {
public:
    ServiceError() = default;
    explicit ServiceError(std::string message);
    ~ServiceError() = default;

    const std::string& message() const noexcept;

private:
    std::string message_;
};

class ServiceCoordinateGroupFacade final {
public:
    ServiceCoordinateGroupFacade(std::shared_ptr<persistence::PersistenceCoordinateGroupRepository> repository,
                                std::shared_ptr<persistence::PersistenceIdGenerator> idGenerator,
                                std::shared_ptr<persistence::PersistenceClock> clock,
                                std::shared_ptr<coord::CoordCoordinateConverter> converter,
                                std::shared_ptr<coord::CoordCoordinateGroupMapper> mapper,
                                std::shared_ptr<coord::CoordInputValidator> validator) noexcept;
    ~ServiceCoordinateGroupFacade() = default;

    coord::CoordCoordinateGroupDto createGroup(const coord::CoordCreateGroupRequestDto& request);
    coord::CoordCoordinateGroupDto modifyGroup(std::int64_t id, const coord::CoordModifyGroupRequestDto& request);
    std::vector<coord::CoordCoordinateGroupDto> viewAll() const;
    std::vector<coord::CoordCoordinateGroupDto> viewByLabel(const std::string& label) const;
    void deleteGroup(std::int64_t id);

private:
    std::shared_ptr<persistence::PersistenceCoordinateGroupRepository> repository_;
    std::shared_ptr<persistence::PersistenceIdGenerator> idGenerator_;
    std::shared_ptr<persistence::PersistenceClock> clock_;
    std::shared_ptr<coord::CoordCoordinateConverter> converter_;
    std::shared_ptr<coord::CoordCoordinateGroupMapper> mapper_;
    std::shared_ptr<coord::CoordInputValidator> validator_;
};

} // namespace service