#pragma once

#include <string>
#include <vector>
#include <cstdint>

namespace gateway
{
    // Forward declarations (cross-namespace)
    class GatewayCoordinateController;

    namespace conversion { class ConversionCoordinateConverterClient; }
    namespace storage { class StorageCoordinateGroupRepositoryClient; }

    class GatewayCoordinateController
    {
    private:
        conversion::ConversionCoordinateConverterClient* m_converterClient;
        storage::StorageCoordinateGroupRepositoryClient* m_repositoryClient;

    public:
        explicit GatewayCoordinateController(
            conversion::ConversionCoordinateConverterClient* converterClient,
            storage::StorageCoordinateGroupRepositoryClient* repositoryClient);

        // Create: accept either Cartesian or Polar; conversion handled via conversion service
        int CreateGroupFromCartesian(const std::string& label, double x, double y);
        int CreateGroupFromPolar(const std::string& label, double r, double theta);

        // Retrieve
        std::vector<int> GetAllGroupIds();
        std::vector<int> FindGroupIdsByLabel(const std::string& label);
        std::string GetGroupDetailsAsText(int id);

        // Modify
        bool UpdateGroupLabel(int id, const std::string& newLabel);
        bool UpdateGroupCartesian(int id, double x, double y);
        bool UpdateGroupPolar(int id, double r, double theta);

        // Delete
        bool DeleteGroup(int id);
    };
}

namespace conversion
{
    // Forward declarations (cross-namespace)
    namespace storage { class StorageCoordinateGroupDTO; }

    class ConversionCartesianCoord
    {
    public:
        double x;
        double y;

        ConversionCartesianCoord();
        ConversionCartesianCoord(double xVal, double yVal);
    };

    class ConversionPolarCoord
    {
    public:
        double r;
        double theta;

        ConversionPolarCoord();
        ConversionPolarCoord(double rVal, double thetaVal);
    };

    class ConversionCoordinateGroupView
    {
    private:
        ConversionCartesianCoord m_cartesian;
        ConversionPolarCoord m_polar;

    public:
        ConversionCoordinateGroupView();
        ConversionCoordinateGroupView(const ConversionCartesianCoord& cart, const ConversionPolarCoord& pol);

        const ConversionCartesianCoord& GetCartesian() const;
        const ConversionPolarCoord& GetPolar() const;

        void SetCartesian(const ConversionCartesianCoord& cart);
        void SetPolar(const ConversionPolarCoord& pol);
    };

    class ConversionCoordinateConverterService
    {
    public:
        ConversionCoordinateConverterService();

        ConversionPolarCoord CartesianToPolar(const ConversionCartesianCoord& cart) const;
        ConversionCartesianCoord PolarToCartesian(const ConversionPolarCoord& pol) const;

        ConversionCoordinateGroupView EnsureBothFromCartesian(const ConversionCartesianCoord& cart) const;
        ConversionCoordinateGroupView EnsureBothFromPolar(const ConversionPolarCoord& pol) const;
    };

    // Client used by gateway to call conversion microservice (direct method calls)
    class ConversionCoordinateConverterClient
    {
    private:
        ConversionCoordinateConverterService* m_service;

    public:
        explicit ConversionCoordinateConverterClient(ConversionCoordinateConverterService* service);

        ConversionPolarCoord ConvertCartesianToPolar(double x, double y) const;
        ConversionCartesianCoord ConvertPolarToCartesian(double r, double theta) const;

        ConversionCoordinateGroupView BuildGroupFromCartesian(double x, double y) const;
        ConversionCoordinateGroupView BuildGroupFromPolar(double r, double theta) const;
    };
}

namespace storage
{
    class StorageCoordinateGroupDTO
    {
    private:
        int m_id;
        std::string m_label;
        std::int64_t m_timestampEpochSeconds;

        double m_x;
        double m_y;
        double m_r;
        double m_theta;

    public:
        StorageCoordinateGroupDTO();

        int GetId() const;
        void SetId(int id);

        const std::string& GetLabel() const;
        void SetLabel(const std::string& label);

        std::int64_t GetTimestampEpochSeconds() const;
        void SetTimestampEpochSeconds(std::int64_t ts);

        double GetX() const;
        double GetY() const;
        double GetR() const;
        double GetTheta() const;

        void SetCartesian(double x, double y);
        void SetPolar(double r, double theta);
    };

    class StorageCoordinateGroupRepository
    {
    public:
        virtual ~StorageCoordinateGroupRepository() = default;

        virtual int Insert(StorageCoordinateGroupDTO& group) = 0; // returns generated id
        virtual bool Update(const StorageCoordinateGroupDTO& group) = 0;
        virtual bool DeleteById(int id) = 0;

        virtual bool GetById(int id, StorageCoordinateGroupDTO& outGroup) = 0;
        virtual std::vector<StorageCoordinateGroupDTO> GetAll() = 0;
        virtual std::vector<StorageCoordinateGroupDTO> FindByLabel(const std::string& label) = 0;
    };

    class StorageMySqlConnectionConfig
    {
    private:
        std::string m_host;
        int m_port;
        std::string m_database;
        std::string m_user;
        std::string m_password;

    public:
        StorageMySqlConnectionConfig();

        const std::string& GetHost() const;
        int GetPort() const;
        const std::string& GetDatabase() const;
        const std::string& GetUser() const;
        const std::string& GetPassword() const;

        void SetHost(const std::string& host);
        void SetPort(int port);
        void SetDatabase(const std::string& db);
        void SetUser(const std::string& user);
        void SetPassword(const std::string& password);
    };

    class StorageMySqlCoordinateGroupRepository final : public StorageCoordinateGroupRepository
    {
    private:
        StorageMySqlConnectionConfig m_config;

    public:
        explicit StorageMySqlCoordinateGroupRepository(const StorageMySqlConnectionConfig& config);

        int Insert(StorageCoordinateGroupDTO& group) override;
        bool Update(const StorageCoordinateGroupDTO& group) override;
        bool DeleteById(int id) override;

        bool GetById(int id, StorageCoordinateGroupDTO& outGroup) override;
        std::vector<StorageCoordinateGroupDTO> GetAll() override;
        std::vector<StorageCoordinateGroupDTO> FindByLabel(const std::string& label) override;
    };

    class StorageCoordinateGroupRepositoryClient
    {
    private:
        StorageCoordinateGroupRepository* m_repo;

    public:
        explicit StorageCoordinateGroupRepositoryClient(StorageCoordinateGroupRepository* repo);

        int Create(StorageCoordinateGroupDTO& group);
        bool Update(const StorageCoordinateGroupDTO& group);
        bool Remove(int id);

        bool Get(int id, StorageCoordinateGroupDTO& outGroup);
        std::vector<StorageCoordinateGroupDTO> GetAll();
        std::vector<StorageCoordinateGroupDTO> SearchByLabel(const std::string& label);
    };
}