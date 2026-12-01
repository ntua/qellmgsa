#pragma once

#include <string>
#include <vector>
#include <cstdint>

namespace conversion
{
    // Value objects
    struct ConversionCartesianCoord
    {
        double x{0.0};
        double y{0.0};
    };

    struct ConversionPolarCoord
    {
        double r{0.0};
        double theta{0.0}; // radians
    };

    // Conversion service
    class ConversionCoordinateConverter
    {
    public:
        ConversionCoordinateConverter() = default;
        ~ConversionCoordinateConverter() = default;

        ConversionPolarCoord toPolar(const ConversionCartesianCoord& cart) const;
        ConversionCartesianCoord toCartesian(const ConversionPolarCoord& polar) const;
    };
}

namespace storage
{
    // Persistence model
    class StorageCoordinateGroupRecord
    {
    private:
        int id_{0};                       // auto-generated unique identifier
        std::string label_;               // user-defined label
        std::int64_t timestampEpochMs_{0}; // automatically assigned timestamp (epoch ms)

        double x_{0.0};
        double y_{0.0};
        double r_{0.0};
        double theta_{0.0}; // radians

    public:
        StorageCoordinateGroupRecord() = default;
        StorageCoordinateGroupRecord(int id,
                                     const std::string& label,
                                     std::int64_t timestampEpochMs,
                                     double x, double y,
                                     double r, double theta);
        ~StorageCoordinateGroupRecord() = default;

        int getId() const;
        void setId(int id);

        const std::string& getLabel() const;
        void setLabel(const std::string& label);

        std::int64_t getTimestampEpochMs() const;
        void setTimestampEpochMs(std::int64_t timestampEpochMs);

        double getX() const;
        void setX(double x);

        double getY() const;
        void setY(double y);

        double getR() const;
        void setR(double r);

        double getTheta() const;
        void setTheta(double theta);
    };

    // Database gateway (MySQL)
    class StorageMySqlConnection
    {
    private:
        std::string host_;
        int port_{3306};
        std::string database_;
        std::string user_;
        std::string password_;

    public:
        StorageMySqlConnection() = default;
        StorageMySqlConnection(const std::string& host,
                               int port,
                               const std::string& database,
                               const std::string& user,
                               const std::string& password);
        ~StorageMySqlConnection() = default;

        void open();
        void close();
        bool isOpen() const;

        const std::string& getHost() const;
        int getPort() const;
        const std::string& getDatabase() const;
        const std::string& getUser() const;
    };

    // Repository for coordinate groups
    class StorageCoordinateGroupRepository
    {
    private:
        StorageMySqlConnection* connection_{nullptr}; // association (uses)

    public:
        explicit StorageCoordinateGroupRepository(StorageMySqlConnection* connection);
        ~StorageCoordinateGroupRepository() = default;

        int insert(StorageCoordinateGroupRecord& record); // returns generated id
        bool update(const StorageCoordinateGroupRecord& record);
        bool removeById(int id);

        bool findByLabel(const std::string& label, std::vector<StorageCoordinateGroupRecord>& outRecords) const;
        bool findAll(std::vector<StorageCoordinateGroupRecord>& outRecords) const;
        bool findById(int id, StorageCoordinateGroupRecord& outRecord) const;

        StorageMySqlConnection* getConnection() const;
        void setConnection(StorageMySqlConnection* connection);
    };
}

namespace coordination
{
    // Forward declarations for cross-namespace dependencies
    class CoordinationCoordinateGroupService;

    // DTOs for service boundary
    struct CoordinationCartesianDTO
    {
        double x{0.0};
        double y{0.0};
    };

    struct CoordinationPolarDTO
    {
        double r{0.0};
        double theta{0.0}; // radians
    };

    struct CoordinationCoordinateGroupDTO
    {
        int id{0};
        std::string label;
        std::int64_t timestampEpochMs{0};

        CoordinationCartesianDTO cartesian;
        CoordinationPolarDTO polar;
    };

    // Application service orchestrating conversion + storage
    class CoordinationCoordinateGroupService
    {
    private:
        conversion::ConversionCoordinateConverter* converter_{nullptr}; // association (uses)
        storage::StorageCoordinateGroupRepository* repository_{nullptr}; // association (uses)

    public:
        CoordinationCoordinateGroupService(conversion::ConversionCoordinateConverter* converter,
                                           storage::StorageCoordinateGroupRepository* repository);
        ~CoordinationCoordinateGroupService() = default;

        // Create: input either cartesian or polar; service converts and stores both
        CoordinationCoordinateGroupDTO createFromCartesian(const std::string& label,
                                                          const CoordinationCartesianDTO& cartesian);
        CoordinationCoordinateGroupDTO createFromPolar(const std::string& label,
                                                      const CoordinationPolarDTO& polar);

        // Retrieve
        std::vector<CoordinationCoordinateGroupDTO> getAll() const;
        std::vector<CoordinationCoordinateGroupDTO> getByLabel(const std::string& label) const;
        bool getById(int id, CoordinationCoordinateGroupDTO& outGroup) const;

        // Modify
        bool updateLabel(int id, const std::string& newLabel);
        bool updateFromCartesian(int id, const CoordinationCartesianDTO& cartesian);
        bool updateFromPolar(int id, const CoordinationPolarDTO& polar);

        // Delete
        bool deleteById(int id);

        conversion::ConversionCoordinateConverter* getConverter() const;
        storage::StorageCoordinateGroupRepository* getRepository() const;
    };

    // Mapping between storage records and coordination DTOs
    class CoordinationRecordMapper
    {
    public:
        CoordinationRecordMapper() = default;
        ~CoordinationRecordMapper() = default;

        CoordinationCoordinateGroupDTO toDto(const storage::StorageCoordinateGroupRecord& record) const;
        storage::StorageCoordinateGroupRecord toRecord(const CoordinationCoordinateGroupDTO& dto) const;
    };
}

namespace ui
{
    // Forward declarations for cross-namespace dependencies
    class UiSwingController;

    // UI models (what the Swing UI would bind to)
    struct UiCoordinateInputModel
    {
        bool isCartesian{true}; // true => (x,y) provided; false => (r,theta) provided
        double a{0.0};          // x or r
        double b{0.0};          // y or theta
        std::string label;
    };

    struct UiCoordinateGroupViewModel
    {
        int id{0};
        std::string label;
        std::string timestampText;

        double x{0.0};
        double y{0.0};
        double r{0.0};
        double theta{0.0};
    };

    // Controller (direct method calls to coordination service)
    class UiSwingController
    {
    private:
        coordination::CoordinationCoordinateGroupService* service_{nullptr}; // association (uses)

    public:
        explicit UiSwingController(coordination::CoordinationCoordinateGroupService* service);
        ~UiSwingController() = default;

        UiCoordinateGroupViewModel createGroup(const UiCoordinateInputModel& input);
        std::vector<UiCoordinateGroupViewModel> listAll() const;
        std::vector<UiCoordinateGroupViewModel> searchByLabel(const std::string& label) const;

        bool updateGroupLabel(int id, const std::string& newLabel);
        bool updateGroupFromCartesian(int id, double x, double y);
        bool updateGroupFromPolar(int id, double r, double theta);

        bool deleteGroup(int id);

        coordination::CoordinationCoordinateGroupService* getService() const;
        void setService(coordination::CoordinationCoordinateGroupService* service);
    };

    // View abstraction (Swing window/panels)
    class UiSwingMainWindow
    {
    private:
        UiSwingController* controller_{nullptr}; // association (uses)

    public:
        explicit UiSwingMainWindow(UiSwingController* controller);
        ~UiSwingMainWindow() = default;

        void show();
        void refreshTable();
        void showError(const std::string& message);
        void showInfo(const std::string& message);

        UiSwingController* getController() const;
        void setController(UiSwingController* controller);
    };

    // Presenter/formatter for timestamps and display strings
    class UiViewModelFormatter
    {
    public:
        UiViewModelFormatter() = default;
        ~UiViewModelFormatter() = default;

        std::string formatTimestampEpochMs(std::int64_t epochMs) const;
        UiCoordinateGroupViewModel toViewModel(const coordination::CoordinationCoordinateGroupDTO& dto) const;
    };
}