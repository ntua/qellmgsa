#pragma once

#include <string>
#include <vector>
#include <optional>
#include <cstdint>

namespace Data {
class DataCoordinateGroupRecord;
class DataDbConnection;
class DataCoordinateGroupRepository;
} // namespace Data

namespace Business {
class BusinessCoordinateGroup;
class BusinessCoordinateConverter;
class BusinessCoordinateGroupService;
class BusinessValidationService;
} // namespace Business

namespace Presentation {
class PresentationCoordinateGroupViewModel;
class PresentationSwingMainWindow;
class PresentationCoordinateGroupController;
} // namespace Presentation

// =======================
// Data Tier (MySQL access)
// =======================
namespace Data {

class DataCoordinateGroupRecord final {
public:
    int id{0}; // auto-generated identifier
    std::string label;
    std::int64_t timestampEpochSeconds{0}; // automatically assigned timestamp

    double x{0.0};
    double y{0.0};
    double r{0.0};
    double theta{0.0}; // radians (convention decided by business layer)

public:
    DataCoordinateGroupRecord() = default;
    DataCoordinateGroupRecord(int id,
                              std::string label,
                              std::int64_t timestampEpochSeconds,
                              double x, double y,
                              double r, double theta);
};

class DataDbConnection final {
private:
    std::string host_;
    int port_{3306};
    std::string database_;
    std::string user_;
    std::string password_;
    bool connected_{false};

public:
    DataDbConnection(std::string host,
                     int port,
                     std::string database,
                     std::string user,
                     std::string password);

    void connect();
    void disconnect();
    bool isConnected() const;

    const std::string& host() const;
    int port() const;
    const std::string& database() const;
};

class DataCoordinateGroupRepository final {
private:
    DataDbConnection& db_;

public:
    explicit DataCoordinateGroupRepository(DataDbConnection& db);

    int insert(const DataCoordinateGroupRecord& record);
    void update(const DataCoordinateGroupRecord& record);
    void removeById(int id);

    std::optional<DataCoordinateGroupRecord> findById(int id) const;
    std::optional<DataCoordinateGroupRecord> findByLabel(const std::string& label) const;
    std::vector<DataCoordinateGroupRecord> findAll() const;
};

} // namespace Data

// =======================
// Business Tier (logic)
// =======================
namespace Business {

class BusinessCoordinateGroup final {
private:
    int id_{0};
    std::string label_;
    std::int64_t timestampEpochSeconds_{0};

    double x_{0.0};
    double y_{0.0};
    double r_{0.0};
    double theta_{0.0};

public:
    BusinessCoordinateGroup() = default;
    BusinessCoordinateGroup(int id,
                            std::string label,
                            std::int64_t timestampEpochSeconds,
                            double x, double y,
                            double r, double theta);

    int id() const;
    void setId(int id);

    const std::string& label() const;
    void setLabel(const std::string& label);

    std::int64_t timestampEpochSeconds() const;
    void setTimestampEpochSeconds(std::int64_t ts);

    double x() const;
    double y() const;
    double r() const;
    double theta() const;

    void setCartesian(double x, double y);
    void setPolar(double r, double theta);
};

class BusinessCoordinateConverter final {
public:
    BusinessCoordinateConverter() = default;

    void cartesianToPolar(double x, double y, double& outR, double& outTheta) const;
    void polarToCartesian(double r, double theta, double& outX, double& outY) const;
};

class BusinessValidationService final {
public:
    BusinessValidationService() = default;

    void validateLabel(const std::string& label) const;
    void validateCartesian(double x, double y) const;
    void validatePolar(double r, double theta) const;
};

class BusinessCoordinateGroupService final {
private:
    Data::DataCoordinateGroupRepository& repo_;
    BusinessCoordinateConverter converter_;
    BusinessValidationService validator_;

public:
    explicit BusinessCoordinateGroupService(Data::DataCoordinateGroupRepository& repo);

    // Create: provide either Cartesian or Polar; service ensures both are stored.
    BusinessCoordinateGroup createFromCartesian(const std::string& label, double x, double y);
    BusinessCoordinateGroup createFromPolar(const std::string& label, double r, double theta);

    // Retrieve
    std::optional<BusinessCoordinateGroup> getByLabel(const std::string& label) const;
    std::vector<BusinessCoordinateGroup> getAll() const;

    // Modify
    BusinessCoordinateGroup updateFromCartesian(int id, const std::string& label, double x, double y);
    BusinessCoordinateGroup updateFromPolar(int id, const std::string& label, double r, double theta);

    // Delete
    void deleteById(int id);

private:
    static BusinessCoordinateGroup mapToDomain(const Data::DataCoordinateGroupRecord& rec);
    static Data::DataCoordinateGroupRecord mapToRecord(const BusinessCoordinateGroup& grp);
};

} // namespace Business

// =======================
// Presentation Tier (Swing UI integration)
// =======================
namespace Presentation {

class PresentationCoordinateGroupViewModel final {
public:
    int id{0};
    std::string label;
    std::string timestampText;

    double x{0.0};
    double y{0.0};
    double r{0.0};
    double theta{0.0};

public:
    PresentationCoordinateGroupViewModel() = default;
};

class PresentationCoordinateGroupController final {
private:
    Business::BusinessCoordinateGroupService& service_;

public:
    explicit PresentationCoordinateGroupController(Business::BusinessCoordinateGroupService& service);

    // Create
    PresentationCoordinateGroupViewModel createFromCartesian(const std::string& label, double x, double y);
    PresentationCoordinateGroupViewModel createFromPolar(const std::string& label, double r, double theta);

    // Retrieve
    std::optional<PresentationCoordinateGroupViewModel> findByLabel(const std::string& label) const;
    std::vector<PresentationCoordinateGroupViewModel> viewAll() const;

    // Modify
    PresentationCoordinateGroupViewModel updateFromCartesian(int id, const std::string& label, double x, double y);
    PresentationCoordinateGroupViewModel updateFromPolar(int id, const std::string& label, double r, double theta);

    // Delete
    void deleteById(int id);

private:
    static PresentationCoordinateGroupViewModel toViewModel(const Business::BusinessCoordinateGroup& grp);
};

class PresentationSwingMainWindow final {
private:
    PresentationCoordinateGroupController& controller_;

public:
    explicit PresentationSwingMainWindow(PresentationCoordinateGroupController& controller);

    void show();

    // UI event handlers (invoked by Swing layer)
    void onCreateUsingCartesian(const std::string& label, double x, double y);
    void onCreateUsingPolar(const std::string& label, double r, double theta);

    void onSearchByLabel(const std::string& label);
    void onViewAll();

    void onUpdateUsingCartesian(int id, const std::string& label, double x, double y);
    void onUpdateUsingPolar(int id, const std::string& label, double r, double theta);

    void onDelete(int id);
};

} // namespace Presentation