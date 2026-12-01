#pragma once

#include <string>
#include <vector>
#include <optional>
#include <cstdint>

namespace Data {
    struct DataCoordinateGroupRecord;
    class DataMySqlConnection;
    class DataCoordinateGroupRepository;
}

namespace Business {
    struct BusinessCartesianCoord;
    struct BusinessPolarCoord;
    struct BusinessCoordinateGroup;
    class BusinessCoordinateConverter;
    class BusinessCoordinateGroupService;
}

namespace Presentation {
    class PresentationSwingMainWindow;
    class PresentationCoordinateGroupController;
    class PresentationCoordinateGroupViewModel;
}

// =========================
// Data Tier (Persistence)
// =========================
namespace Data {

    struct DataCoordinateGroupRecord final {
        int id{0};                       // auto-generated identifier
        std::string label;               // user-defined label
        std::int64_t timestampUtc{0};    // assigned timestamp (epoch seconds or millis)

        double x{0.0};
        double y{0.0};

        double r{0.0};
        double theta{0.0};              // radians or degrees (as agreed by business layer)
    };

    class DataMySqlConnection final {
    private:
        std::string host_;
        int port_{3306};
        std::string database_;
        std::string user_;
        std::string password_;

    public:
        DataMySqlConnection(const std::string& host,
                            int port,
                            const std::string& database,
                            const std::string& user,
                            const std::string& password);

        void open();
        void close();
        bool isOpen() const;

        const std::string& host() const;
        int port() const;
        const std::string& database() const;
        const std::string& user() const;
    };

    class DataCoordinateGroupRepository final {
    private:
        DataMySqlConnection* connection_{nullptr}; // not owning

    public:
        explicit DataCoordinateGroupRepository(DataMySqlConnection* connection);

        int insert(const DataCoordinateGroupRecord& record); // returns generated id
        bool update(const DataCoordinateGroupRecord& record);
        bool removeById(int id);

        std::optional<DataCoordinateGroupRecord> findById(int id) const;
        std::optional<DataCoordinateGroupRecord> findByLabel(const std::string& label) const;
        std::vector<DataCoordinateGroupRecord> findAll() const;
    };

} // namespace Data

// =========================
// Business Tier (Domain/Logic)
// =========================
namespace Business {

    struct BusinessCartesianCoord final {
        double x{0.0};
        double y{0.0};
    };

    struct BusinessPolarCoord final {
        double r{0.0};
        double theta{0.0};
    };

    struct BusinessCoordinateGroup final {
        int id{0};
        std::string label;
        std::int64_t timestampUtc{0};

        BusinessCartesianCoord cartesian;
        BusinessPolarCoord polar;
    };

    class BusinessCoordinateConverter final {
    public:
        BusinessCoordinateConverter() = default;

        BusinessPolarCoord toPolar(const BusinessCartesianCoord& cart) const;
        BusinessCartesianCoord toCartesian(const BusinessPolarCoord& polar) const;
    };

    class BusinessCoordinateGroupService final {
    private:
        Data::DataCoordinateGroupRepository* repository_{nullptr}; // not owning
        BusinessCoordinateConverter converter_{};

        static Data::DataCoordinateGroupRecord toRecord(const BusinessCoordinateGroup& group);
        static BusinessCoordinateGroup fromRecord(const Data::DataCoordinateGroupRecord& record);

    public:
        explicit BusinessCoordinateGroupService(Data::DataCoordinateGroupRepository* repository);

        // Creation: provide either cartesian or polar; service converts and stores both.
        BusinessCoordinateGroup createFromCartesian(const std::string& label,
                                                   const BusinessCartesianCoord& cart);
        BusinessCoordinateGroup createFromPolar(const std::string& label,
                                               const BusinessPolarCoord& polar);

        // Retrieval
        std::optional<BusinessCoordinateGroup> getById(int id) const;
        std::optional<BusinessCoordinateGroup> getByLabel(const std::string& label) const;
        std::vector<BusinessCoordinateGroup> getAll() const;

        // Modification
        bool updateGroup(const BusinessCoordinateGroup& updated);

        // Deletion
        bool deleteById(int id);
    };

} // namespace Business

// =========================
// Presentation Tier (UI/Controller)
// =========================
namespace Presentation {

    class PresentationCoordinateGroupViewModel final {
    private:
        int id_{0};
        std::string label_;
        std::string timestampText_;

        double x_{0.0};
        double y_{0.0};
        double r_{0.0};
        double theta_{0.0};

    public:
        PresentationCoordinateGroupViewModel() = default;

        int id() const;
        void setId(int id);

        const std::string& label() const;
        void setLabel(const std::string& label);

        const std::string& timestampText() const;
        void setTimestampText(const std::string& text);

        double x() const;
        void setX(double x);

        double y() const;
        void setY(double y);

        double r() const;
        void setR(double r);

        double theta() const;
        void setTheta(double theta);
    };

    class PresentationCoordinateGroupController final {
    private:
        Business::BusinessCoordinateGroupService* service_{nullptr}; // not owning

        static PresentationCoordinateGroupViewModel toViewModel(const Business::BusinessCoordinateGroup& group);
        static Business::BusinessCoordinateGroup fromViewModel(const PresentationCoordinateGroupViewModel& vm);

    public:
        explicit PresentationCoordinateGroupController(Business::BusinessCoordinateGroupService* service);

        // Create (user inputs one coordinate type; controller calls appropriate service method)
        PresentationCoordinateGroupViewModel createUsingCartesian(const std::string& label, double x, double y);
        PresentationCoordinateGroupViewModel createUsingPolar(const std::string& label, double r, double theta);

        // Retrieve
        std::optional<PresentationCoordinateGroupViewModel> findByLabel(const std::string& label) const;
        std::vector<PresentationCoordinateGroupViewModel> viewAll() const;

        // Modify
        bool saveEdits(const PresentationCoordinateGroupViewModel& edited);

        // Delete
        bool deleteById(int id);
    };

    class PresentationSwingMainWindow final {
    private:
        PresentationCoordinateGroupController* controller_{nullptr}; // not owning

    public:
        explicit PresentationSwingMainWindow(PresentationCoordinateGroupController* controller);

        void show();
        void refreshList();
        void showError(const std::string& message);
        void showInfo(const std::string& message);
    };

} // namespace Presentation