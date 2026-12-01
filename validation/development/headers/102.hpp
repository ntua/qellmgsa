#pragma once

#include <string>
#include <vector>
#include <cstdint>

namespace gateway
{
    // Forward declarations (cross-namespace)
    class GatewayConversionClient;
    class GatewayStorageClient;

    // DTOs local to this microservice
    struct GatewayCartesianDTO
    {
        double x{0.0};
        double y{0.0};
    };

    struct GatewayPolarDTO
    {
        double r{0.0};
        double theta{0.0};
    };

    struct GatewayCoordinateGroupDTO
    {
        int id{0};
        std::string label;
        std::int64_t timestampEpochMs{0};
        GatewayCartesianDTO cartesian;
        GatewayPolarDTO polar;
    };

    struct GatewayCreateRequestDTO
    {
        std::string label;
        bool hasCartesian{false};
        bool hasPolar{false};
        GatewayCartesianDTO cartesian;
        GatewayPolarDTO polar;
    };

    struct GatewayUpdateRequestDTO
    {
        int id{0};
        std::string label;
        bool updateCartesian{false};
        bool updatePolar{false};
        GatewayCartesianDTO cartesian;
        GatewayPolarDTO polar;
    };

    class GatewayController
    {
    public:
        GatewayController(GatewayConversionClient* conversionClient,
                          GatewayStorageClient* storageClient);

        GatewayCoordinateGroupDTO createGroup(const GatewayCreateRequestDTO& request);
        GatewayCoordinateGroupDTO getGroupByLabel(const std::string& label);
        std::vector<GatewayCoordinateGroupDTO> getAllGroups();
        GatewayCoordinateGroupDTO updateGroup(const GatewayUpdateRequestDTO& request);
        void deleteGroup(int id);

    private:
        GatewayConversionClient* m_conversionClient;
        GatewayStorageClient* m_storageClient;
    };

    class GatewayConversionClient
    {
    public:
        virtual ~GatewayConversionClient() = default;

        virtual GatewayPolarDTO toPolar(const GatewayCartesianDTO& cartesian) = 0;
        virtual GatewayCartesianDTO toCartesian(const GatewayPolarDTO& polar) = 0;
    };

    class GatewayStorageClient
    {
    public:
        virtual ~GatewayStorageClient() = default;

        virtual GatewayCoordinateGroupDTO create(const GatewayCoordinateGroupDTO& group) = 0;
        virtual GatewayCoordinateGroupDTO findByLabel(const std::string& label) = 0;
        virtual std::vector<GatewayCoordinateGroupDTO> findAll() = 0;
        virtual GatewayCoordinateGroupDTO update(const GatewayCoordinateGroupDTO& group) = 0;
        virtual void removeById(int id) = 0;
    };

    class GatewayConversionClientDirect : public GatewayConversionClient
    {
    public:
        // Direct method-call dependency to conversion microservice API
        GatewayConversionClientDirect(conversion::ConversionServiceApi* api);

        GatewayPolarDTO toPolar(const GatewayCartesianDTO& cartesian) override;
        GatewayCartesianDTO toCartesian(const GatewayPolarDTO& polar) override;

    private:
        conversion::ConversionServiceApi* m_api;
    };

    class GatewayStorageClientDirect : public GatewayStorageClient
    {
    public:
        // Direct method-call dependency to storage microservice API
        GatewayStorageClientDirect(storage::StorageServiceApi* api);

        GatewayCoordinateGroupDTO create(const GatewayCoordinateGroupDTO& group) override;
        GatewayCoordinateGroupDTO findByLabel(const std::string& label) override;
        std::vector<GatewayCoordinateGroupDTO> findAll() override;
        GatewayCoordinateGroupDTO update(const GatewayCoordinateGroupDTO& group) override;
        void removeById(int id) override;

    private:
        storage::StorageServiceApi* m_api;
    };

    // Cross-namespace forward declarations required by direct clients
    namespace conversion { class ConversionServiceApi; }
    namespace storage { class StorageServiceApi; }
}

namespace conversion
{
    // DTOs local to this microservice
    struct ConversionCartesianDTO
    {
        double x{0.0};
        double y{0.0};
    };

    struct ConversionPolarDTO
    {
        double r{0.0};
        double theta{0.0};
    };

    class ConversionMath
    {
    public:
        ConversionPolarDTO cartesianToPolar(const ConversionCartesianDTO& cartesian) const;
        ConversionCartesianDTO polarToCartesian(const ConversionPolarDTO& polar) const;
    };

    class ConversionService
    {
    public:
        explicit ConversionService(const ConversionMath* math);

        ConversionPolarDTO toPolar(const ConversionCartesianDTO& cartesian) const;
        ConversionCartesianDTO toCartesian(const ConversionPolarDTO& polar) const;

    private:
        const ConversionMath* m_math;
    };

    // Public API exposed for direct method calls by other microservices
    class ConversionServiceApi
    {
    public:
        explicit ConversionServiceApi(const ConversionService* service);

        ConversionPolarDTO toPolar(const ConversionCartesianDTO& cartesian) const;
        ConversionCartesianDTO toCartesian(const ConversionPolarDTO& polar) const;

    private:
        const ConversionService* m_service;
    };
}

namespace storage
{
    // Forward declarations (within namespace)
    class StorageMySqlConnection;
    class StorageCoordinateGroupRepository;

    // DTOs local to this microservice
    struct StorageCartesianDTO
    {
        double x{0.0};
        double y{0.0};
    };

    struct StoragePolarDTO
    {
        double r{0.0};
        double theta{0.0};
    };

    struct StorageCoordinateGroupRecordDTO
    {
        int id{0};
        std::string label;
        std::int64_t timestampEpochMs{0};
        StorageCartesianDTO cartesian;
        StoragePolarDTO polar;
    };

    class StorageMySqlConnection
    {
    public:
        StorageMySqlConnection(const std::string& host,
                               int port,
                               const std::string& database,
                               const std::string& user,
                               const std::string& password);

        void open();
        void close();
        bool isOpen() const;

        // Minimal query/command interface for repository usage
        void executeNonQuery(const std::string& sql);
        std::vector<std::vector<std::string>> executeQuery(const std::string& sql);

    private:
        std::string m_host;
        int m_port{0};
        std::string m_database;
        std::string m_user;
        std::string m_password;
        bool m_open{false};
    };

    class StorageCoordinateGroupRepository
    {
    public:
        explicit StorageCoordinateGroupRepository(StorageMySqlConnection* connection);

        StorageCoordinateGroupRecordDTO insert(const StorageCoordinateGroupRecordDTO& record);
        StorageCoordinateGroupRecordDTO selectByLabel(const std::string& label);
        std::vector<StorageCoordinateGroupRecordDTO> selectAll();
        StorageCoordinateGroupRecordDTO update(const StorageCoordinateGroupRecordDTO& record);
        void deleteById(int id);

    private:
        StorageMySqlConnection* m_connection;
    };

    class StorageTimestampProvider
    {
    public:
        std::int64_t nowEpochMs() const;
    };

    class StorageService
    {
    public:
        StorageService(StorageCoordinateGroupRepository* repository,
                       const StorageTimestampProvider* timestampProvider);

        StorageCoordinateGroupRecordDTO create(const StorageCoordinateGroupRecordDTO& recordWithoutIdTimestamp);
        StorageCoordinateGroupRecordDTO findByLabel(const std::string& label);
        std::vector<StorageCoordinateGroupRecordDTO> findAll();
        StorageCoordinateGroupRecordDTO modify(const StorageCoordinateGroupRecordDTO& record);
        void remove(int id);

    private:
        StorageCoordinateGroupRepository* m_repository;
        const StorageTimestampProvider* m_timestampProvider;
    };

    // Public API exposed for direct method calls by other microservices
    class StorageServiceApi
    {
    public:
        explicit StorageServiceApi(StorageService* service);

        StorageCoordinateGroupRecordDTO create(const StorageCoordinateGroupRecordDTO& recordWithoutIdTimestamp);
        StorageCoordinateGroupRecordDTO findByLabel(const std::string& label);
        std::vector<StorageCoordinateGroupRecordDTO> findAll();
        StorageCoordinateGroupRecordDTO update(const StorageCoordinateGroupRecordDTO& record);
        void removeById(int id);

    private:
        StorageService* m_service;
    };
}