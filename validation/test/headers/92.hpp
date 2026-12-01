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

    ConversionPolarCoord cartesianToPolar(const ConversionCartesianCoord& cart) const;
    ConversionCartesianCoord polarToCartesian(const ConversionPolarCoord& polar) const;
};

} // namespace conversion_service

namespace storage_service {

// Persistence Model
class StorageCoordinateGroupEntity final {
private:
    int m_id{0};                       // auto-generated unique identifier
    std::string m_label;               // user-defined label
    std::int64_t m_timestampEpochMs{0}; // automatically assigned timestamp
    double m_x{0.0};
    double m_y{0.0};
    double m_r{0.0};
    double m_theta{0.0};               // radians

public:
    StorageCoordinateGroupEntity() = default;

    int getId() const;
    void setId(int id);

    const std::string& getLabel() const;
    void setLabel(const std::string& label);

    std::int64_t getTimestampEpochMs() const;
    void setTimestampEpochMs(std::int64_t ts);

    double getX() const;
    void setX(double x);

    double getY() const;
    void setY(double y);

    double getR() const;
    void setR(double r);

    double getTheta() const;
    void setTheta(double theta);
};

// Database Access
class StorageMySqlConnection final {
private:
    std::string m_host;
    int m_port{3306};
    std::string m_database;
    std::string m_user;
    std::string m_password;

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
    StorageMySqlConnection* m_connection{nullptr}; // association (uses)

public:
    explicit StorageCoordinateGroupRepository(StorageMySqlConnection* connection);

    int insert(StorageCoordinateGroupEntity& entity); // returns generated id
    bool update(const StorageCoordinateGroupEntity& entity);
    bool removeById(int id);

    bool findByLabel(const std::string& label, StorageCoordinateGroupEntity& outEntity) const;
    std::vector<StorageCoordinateGroupEntity> findAll() const;
};

} // namespace storage_service

namespace ui_service {

// Forward declarations for cross-namespace dependencies
namespace conversion_service {
    class ConversionCoordinateConverter;
    struct ConversionCartesianCoord;
    struct ConversionPolarCoord;
}
namespace storage_service {
    class StorageCoordinateGroupRepository;
    class StorageCoordinateGroupEntity;
}

// UI DTO / ViewModel
class UiCoordinateGroupModel final {
private:
    int m_id{0};
    std::string m_label;
    std::int64_t m_timestampEpochMs{0};

    double m_x{0.0};
    double m_y{0.0};
    double m_r{0.0};
    double m_theta{0.0};

public:
    UiCoordinateGroupModel() = default;

    int getId() const;
    void setId(int id);

    const std::string& getLabel() const;
    void setLabel(const std::string& label);

    std::int64_t getTimestampEpochMs() const;
    void setTimestampEpochMs(std::int64_t ts);

    double getX() const;
    void setX(double x);

    double getY() const;
    void setY(double y);

    double getR() const;
    void setR(double r);

    double getTheta() const;
    void setTheta(double theta);
};

// Mapping between UI model and storage entity
class UiStorageEntityMapper final {
public:
    UiStorageEntityMapper() = default;

    storage_service::StorageCoordinateGroupEntity toEntity(const UiCoordinateGroupModel& model) const;
    UiCoordinateGroupModel toModel(const storage_service::StorageCoordinateGroupEntity& entity) const;
};

// Application Service / Controller (direct method calls between layers)
class UiCoordinateGroupController final {
private:
    conversion_service::ConversionCoordinateConverter* m_converter{nullptr}; // association (uses)
    storage_service::StorageCoordinateGroupRepository* m_repository{nullptr}; // association (uses)
    UiStorageEntityMapper m_mapper; // composition

public:
    UiCoordinateGroupController(conversion_service::ConversionCoordinateConverter* converter,
                                storage_service::StorageCoordinateGroupRepository* repository);

    // Create: input either Cartesian or Polar; controller ensures conversion and persistence
    UiCoordinateGroupModel createFromCartesian(const std::string& label, double x, double y);
    UiCoordinateGroupModel createFromPolar(const std::string& label, double r, double theta);

    // Retrieve
    bool getByLabel(const std::string& label, UiCoordinateGroupModel& outModel) const;
    std::vector<UiCoordinateGroupModel> getAll() const;

    // Modify (update label and/or coordinates; caller provides full model)
    bool update(const UiCoordinateGroupModel& model);

    // Delete
    bool remove(int id);
};

// Swing-like UI boundary (conceptual; represents Java Swing frontend responsibilities)
class UiSwingMainWindow final {
private:
    UiCoordinateGroupController* m_controller{nullptr}; // association (uses)

public:
    explicit UiSwingMainWindow(UiCoordinateGroupController* controller);

    void show();

    // UI event handlers
    void onCreateFromCartesian(const std::string& label, double x, double y);
    void onCreateFromPolar(const std::string& label, double r, double theta);

    void onSearchByLabel(const std::string& label);
    void onViewAll();

    void onUpdate(const UiCoordinateGroupModel& model);
    void onDelete(int id);
};

} // namespace ui_service