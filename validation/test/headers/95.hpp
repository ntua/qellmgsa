#pragma once

#include <string>
#include <vector>
#include <cstdint>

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

// Conversion API
class ConversionCoordinateConverter final {
public:
    ConversionCoordinateConverter() = default;

    ConversionPolarCoord toPolar(const ConversionCartesianCoord& cart) const;
    ConversionCartesianCoord toCartesian(const ConversionPolarCoord& polar) const;
};

} // namespace conversion_service

namespace storage_service {

// Persistence Model
class StorageCoordinateGroupRecord final {
private:
    int id_{0};                       // auto-generated unique identifier
    std::string label_;               // user-defined label
    std::int64_t createdAtEpochMs_{0}; // timestamp
    double x_{0.0};
    double y_{0.0};
    double r_{0.0};
    double theta_{0.0};               // radians

public:
    StorageCoordinateGroupRecord() = default;

    // Getters
    int id() const;
    const std::string& label() const;
    std::int64_t createdAtEpochMs() const;

    double x() const;
    double y() const;
    double r() const;
    double theta() const;

    // Setters
    void setId(int id);
    void setLabel(const std::string& label);
    void setCreatedAtEpochMs(std::int64_t epochMs);

    void setX(double x);
    void setY(double y);
    void setR(double r);
    void setTheta(double theta);
};

// Database Access
class StorageMySqlConnection final {
private:
    std::string host_;
    int port_{3306};
    std::string database_;
    std::string user_;
    std::string password_;

public:
    StorageMySqlConnection() = default;

    void configure(const std::string& host,
                   int port,
                   const std::string& database,
                   const std::string& user,
                   const std::string& password);

    void open();
    void close();
    bool isOpen() const;
};

// Repository
class StorageCoordinateGroupRepository final {
private:
    StorageMySqlConnection* connection_{nullptr}; // not owned

public:
    explicit StorageCoordinateGroupRepository(StorageMySqlConnection* connection);

    int insert(StorageCoordinateGroupRecord& record); // returns generated id
    bool update(const StorageCoordinateGroupRecord& record);
    bool removeById(int id);

    bool findByLabel(const std::string& label, StorageCoordinateGroupRecord& outRecord) const;
    bool findById(int id, StorageCoordinateGroupRecord& outRecord) const;
    std::vector<StorageCoordinateGroupRecord> findAll() const;
};

} // namespace storage_service

namespace coordination_service {

// Forward declarations for cross-namespace dependencies
struct ConversionCartesianCoord;
struct ConversionPolarCoord;
class ConversionCoordinateConverter;

class StorageCoordinateGroupRepository;
class StorageCoordinateGroupRecord;

// Domain Model
class CoordinationCoordinateGroup final {
private:
    int id_{0};
    std::string label_;
    std::int64_t createdAtEpochMs_{0};

    double x_{0.0};
    double y_{0.0};
    double r_{0.0};
    double theta_{0.0};

public:
    CoordinationCoordinateGroup() = default;

    // Getters
    int id() const;
    const std::string& label() const;
    std::int64_t createdAtEpochMs() const;

    double x() const;
    double y() const;
    double r() const;
    double theta() const;

    // Setters
    void setId(int id);
    void setLabel(const std::string& label);
    void setCreatedAtEpochMs(std::int64_t epochMs);

    void setCartesian(double x, double y);
    void setPolar(double r, double theta);
};

// DTOs for service boundary
class CoordinationCreateGroupRequest final {
private:
    std::string label_;
    bool hasCartesian_{false};
    bool hasPolar_{false};
    double x_{0.0};
    double y_{0.0};
    double r_{0.0};
    double theta_{0.0};

public:
    CoordinationCreateGroupRequest() = default;

    void setLabel(const std::string& label);
    const std::string& label() const;

    void setCartesian(double x, double y);
    void setPolar(double r, double theta);

    bool hasCartesian() const;
    bool hasPolar() const;

    double x() const;
    double y() const;
    double r() const;
    double theta() const;
};

class CoordinationUpdateGroupRequest final {
private:
    int id_{0};
    std::string label_;
    bool updateLabel_{false};

    bool updateCartesian_{false};
    bool updatePolar_{false};

    double x_{0.0};
    double y_{0.0};
    double r_{0.0};
    double theta_{0.0};

public:
    CoordinationUpdateGroupRequest() = default;

    void setId(int id);
    int id() const;

    void setLabel(const std::string& label);
    const std::string& label() const;
    bool updateLabel() const;

    void setCartesian(double x, double y);
    void setPolar(double r, double theta);

    bool updateCartesian() const;
    bool updatePolar() const;

    double x() const;
    double y() const;
    double r() const;
    double theta() const;
};

class CoordinationCoordinateGroupView final {
private:
    int id_{0};
    std::string label_;
    std::int64_t createdAtEpochMs_{0};
    double x_{0.0};
    double y_{0.0};
    double r_{0.0};
    double theta_{0.0};

public:
    CoordinationCoordinateGroupView() = default;

    void setId(int id);
    void setLabel(const std::string& label);
    void setCreatedAtEpochMs(std::int64_t epochMs);
    void setX(double x);
    void setY(double y);
    void setR(double r);
    void setTheta(double theta);

    int id() const;
    const std::string& label() const;
    std::int64_t createdAtEpochMs() const;
    double x() const;
    double y() const;
    double r() const;
    double theta() const;
};

// Mapping between domain and persistence
class CoordinationRecordMapper final {
public:
    CoordinationRecordMapper() = default;

    StorageCoordinateGroupRecord toRecord(const CoordinationCoordinateGroup& group) const;
    CoordinationCoordinateGroup toDomain(const StorageCoordinateGroupRecord& record) const;
    CoordinationCoordinateGroupView toView(const CoordinationCoordinateGroup& group) const;
};

// Application Service (orchestrates conversion + storage)
class CoordinationCoordinateGroupService final {
private:
    ConversionCoordinateConverter* converter_{nullptr};          // not owned
    StorageCoordinateGroupRepository* repository_{nullptr};      // not owned
    CoordinationRecordMapper mapper_{};

public:
    CoordinationCoordinateGroupService(ConversionCoordinateConverter* converter,
                                      StorageCoordinateGroupRepository* repository);

    CoordinationCoordinateGroupView createGroup(const CoordinationCreateGroupRequest& request);
    bool updateGroup(const CoordinationUpdateGroupRequest& request);
    bool deleteGroup(int id);

    bool getByLabel(const std::string& label, CoordinationCoordinateGroupView& outView) const;
    std::vector<CoordinationCoordinateGroupView> getAll() const;
};

} // namespace coordination_service