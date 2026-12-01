#pragma once

#include <string>
#include <vector>
#include <optional>
#include <cstdint>

namespace Data {
class DataCoordinateGroupRecord;
class DataCoordinateGroupRepository;
class DataMySqlConnection;
class DataCoordinateGroupMapper;
}

namespace Business {
class BusinessCoordinateGroup;
class BusinessCoordinateConverter;
class BusinessCoordinateGroupService;
class BusinessValidationService;
}

namespace Presentation {
class PresentationMainFrame;
class PresentationCoordinateGroupFormPanel;
class PresentationCoordinateGroupListPanel;
class PresentationCoordinateGroupController;
class PresentationMessageDialog;
}

// =========================
// Data Tier
// =========================
namespace Data {

class DataCoordinateGroupRecord final {
public:
    int id{0};
    std::string label;
    std::int64_t createdAtEpochSeconds{0};

    double x{0.0};
    double y{0.0};
    double r{0.0};
    double theta{0.0};
};

class DataMySqlConnection final {
public:
    DataMySqlConnection() = default;
    ~DataMySqlConnection() = default;

    void configure(const std::string& host,
                   int port,
                   const std::string& database,
                   const std::string& user,
                   const std::string& password);

    void open();
    void close();
    bool isOpen() const;

private:
    std::string m_host;
    int m_port{3306};
    std::string m_database;
    std::string m_user;
    std::string m_password;
    bool m_open{false};
};

class DataCoordinateGroupMapper final {
public:
    DataCoordinateGroupMapper() = default;
    ~DataCoordinateGroupMapper() = default;

    Business::BusinessCoordinateGroup toDomain(const DataCoordinateGroupRecord& record) const;
    DataCoordinateGroupRecord toRecord(const Business::BusinessCoordinateGroup& group) const;
};

class DataCoordinateGroupRepository final {
public:
    explicit DataCoordinateGroupRepository(DataMySqlConnection& connection,
                                          const DataCoordinateGroupMapper& mapper);
    ~DataCoordinateGroupRepository() = default;

    int insert(const Business::BusinessCoordinateGroup& group);
    bool update(const Business::BusinessCoordinateGroup& group);
    bool removeById(int id);

    std::optional<Business::BusinessCoordinateGroup> findById(int id) const;
    std::vector<Business::BusinessCoordinateGroup> findByLabel(const std::string& label) const;
    std::vector<Business::BusinessCoordinateGroup> findAll() const;

private:
    DataMySqlConnection& m_connection;
    const DataCoordinateGroupMapper& m_mapper;
};

} // namespace Data

// =========================
// Business Tier
// =========================
namespace Business {

class BusinessCoordinateGroup final {
public:
    int id{0};
    std::string label;
    std::int64_t createdAtEpochSeconds{0};

    double x{0.0};
    double y{0.0};
    double r{0.0};
    double theta{0.0};

    bool hasIdentity() const;
};

class BusinessCoordinateConverter final {
public:
    BusinessCoordinateConverter() = default;
    ~BusinessCoordinateConverter() = default;

    void fillPolarFromCartesian(BusinessCoordinateGroup& group) const;
    void fillCartesianFromPolar(BusinessCoordinateGroup& group) const;
};

class BusinessValidationService final {
public:
    BusinessValidationService() = default;
    ~BusinessValidationService() = default;

    bool isValidLabel(const std::string& label) const;
    bool isValidCartesian(double x, double y) const;
    bool isValidPolar(double r, double theta) const;
};

class BusinessCoordinateGroupService final {
public:
    BusinessCoordinateGroupService(Data::DataCoordinateGroupRepository& repository,
                                   const BusinessCoordinateConverter& converter,
                                   const BusinessValidationService& validator);
    ~BusinessCoordinateGroupService() = default;

    BusinessCoordinateGroup createFromCartesian(const std::string& label, double x, double y);
    BusinessCoordinateGroup createFromPolar(const std::string& label, double r, double theta);

    int storeNew(BusinessCoordinateGroup& group);
    bool modifyAndSave(BusinessCoordinateGroup& group);

    std::optional<BusinessCoordinateGroup> getById(int id) const;
    std::vector<BusinessCoordinateGroup> searchByLabel(const std::string& label) const;
    std::vector<BusinessCoordinateGroup> getAll() const;

    bool deleteById(int id);

private:
    Data::DataCoordinateGroupRepository& m_repository;
    const BusinessCoordinateConverter& m_converter;
    const BusinessValidationService& m_validator;
};

} // namespace Business

// =========================
// Presentation Tier
// =========================
namespace Presentation {

class PresentationMessageDialog final {
public:
    PresentationMessageDialog() = default;
    ~PresentationMessageDialog() = default;

    void showInfo(const std::string& title, const std::string& message) const;
    void showError(const std::string& title, const std::string& message) const;
    bool confirm(const std::string& title, const std::string& question) const;
};

class PresentationCoordinateGroupFormPanel final {
public:
    PresentationCoordinateGroupFormPanel() = default;
    ~PresentationCoordinateGroupFormPanel() = default;

    void setLabel(const std::string& label);
    std::string getLabel() const;

    void setCartesian(double x, double y);
    void getCartesian(double& xOut, double& yOut) const;

    void setPolar(double r, double theta);
    void getPolar(double& rOut, double& thetaOut) const;

    void setReadOnly(bool readOnly);

private:
    std::string m_label;
    double m_x{0.0};
    double m_y{0.0};
    double m_r{0.0};
    double m_theta{0.0};
    bool m_readOnly{false};
};

class PresentationCoordinateGroupListPanel final {
public:
    PresentationCoordinateGroupListPanel() = default;
    ~PresentationCoordinateGroupListPanel() = default;

    void setItems(const std::vector<Business::BusinessCoordinateGroup>& items);
    std::optional<int> getSelectedId() const;

    void clearSelection();

private:
    std::vector<Business::BusinessCoordinateGroup> m_items;
    std::optional<int> m_selectedId;
};

class PresentationCoordinateGroupController final {
public:
    PresentationCoordinateGroupController(Business::BusinessCoordinateGroupService& service,
                                          PresentationCoordinateGroupFormPanel& form,
                                          PresentationCoordinateGroupListPanel& list,
                                          const PresentationMessageDialog& dialogs);
    ~PresentationCoordinateGroupController() = default;

    void onCreateFromCartesianRequested();
    void onCreateFromPolarRequested();

    void onStoreRequested();
    void onRefreshAllRequested();
    void onSearchByLabelRequested(const std::string& label);

    void onSelectItemRequested(int id);
    void onModifyAndSaveRequested();
    void onDeleteRequested();

private:
    Business::BusinessCoordinateGroupService& m_service;
    PresentationCoordinateGroupFormPanel& m_form;
    PresentationCoordinateGroupListPanel& m_list;
    const PresentationMessageDialog& m_dialogs;

    std::optional<Business::BusinessCoordinateGroup> m_current;
};

class PresentationMainFrame final {
public:
    PresentationMainFrame(PresentationCoordinateGroupController& controller,
                          PresentationCoordinateGroupFormPanel& form,
                          PresentationCoordinateGroupListPanel& list);
    ~PresentationMainFrame() = default;

    void show();
    void close();

private:
    PresentationCoordinateGroupController& m_controller;
    PresentationCoordinateGroupFormPanel& m_form;
    PresentationCoordinateGroupListPanel& m_list;
    bool m_visible{false};
};

} // namespace Presentation