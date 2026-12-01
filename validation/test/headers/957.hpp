#include <string>
#include <vector>
#include <memory>
#include <chrono>

// Forward declarations to resolve cross-namespace dependencies
namespace Server {
    class CoordinateGroup;
    class DatabaseManager;
}

namespace Client {
    // GUI-related classes
    class MainFrame;
    class CoordinatePanel;
    class CoordinateGroupListPanel;

    // DTOs (Data Transfer Objects) for client-server communication
    class CoordinateGroupDTO;
}

namespace Client {

// DTO: Data transfer object for coordinate groups (mirrors server-side data)
class CoordinateGroupDTO {
public:
    int id;
    std::string timestamp;
    std::string label;
    double polarR;
    double polarTheta;
    double cartesianX;
    double cartesianY;

    CoordinateGroupDTO();
    ~CoordinateGroupDTO();
};

// GUI components
class MainFrame {
public:
    MainFrame();
    ~MainFrame();

    void Show();
    void RefreshCoordinateGroupList(const std::vector<CoordinateGroupDTO>& groups);
    CoordinateGroupDTO GetSelectedCoordinateGroup() const;
    void ShowErrorMessage(const std::string& message);
    void ShowInfoMessage(const std::string& message);

private:
    CoordinatePanel* coordinatePanel;
    CoordinateGroupListPanel* groupListPanel;
};

class CoordinatePanel {
public:
    CoordinatePanel();
    ~CoordinatePanel();

    void SetCartesian(double x, double y);
    void SetPolar(double r, double theta);
    std::string GetLabel() const;
    void SetLabel(const std::string& label);
    bool IsCartesianSelected() const;

    // UI event triggers
    void OnAddButtonClicked();
    void OnUpdateButtonClicked();

private:
    std::string label;
    double cartesianX;
    double cartesianY;
    double polarR;
    double polarTheta;
    bool isCartesianType;
};

class CoordinateGroupListPanel {
public:
    CoordinateGroupListPanel();
    ~CoordinateGroupListPanel();

    void SetGroups(const std::vector<CoordinateGroupDTO>& groups);
    CoordinateGroupDTO GetSelectedGroup() const;
    std::string GetSearchLabel() const;

    // UI event triggers
    void OnViewAllButtonClicked();
    void OnFindByLabelButtonClicked();
    void OnDeleteButtonClicked();

private:
    std::vector<CoordinateGroupDTO> groups;
    int selectedIndex;
    std::string searchLabel;
};

} // namespace Client

namespace Server {

// Core domain model
class CoordinateGroup {
public:
    int id;
    std::string timestamp;
    std::string label;
    double polarR;
    double polarTheta;
    double cartesianX;
    double cartesianY;

    CoordinateGroup();
    CoordinateGroup(int id, const std::string& timestamp,
                    const std::string& label, double r, double theta,
                    double x, double y);
    ~CoordinateGroup();

    // Conversion utilities
    void ConvertToCartesian();
    void ConvertToPolar();

private:
    static const double PI;
};

// Repository interface
class CoordinateGroupRepository {
public:
    virtual ~CoordinateGroupRepository() = default;
    virtual void Add(const CoordinateGroup& group) = 0;
    virtual void Update(const CoordinateGroup& group) = 0;
    virtual void Delete(int id) = 0;
    virtual std::vector<CoordinateGroup> GetAll() const = 0;
    virtual std::vector<CoordinateGroup> GetByLabel(const std::string& label) const = 0;
    virtual CoordinateGroup GetById(int id) const = 0;
};

// Concrete database implementation
class DatabaseManager : public CoordinateGroupRepository {
public:
    DatabaseManager();
    ~DatabaseManager();

    void Add(const CoordinateGroup& group) override;
    void Update(const CoordinateGroup& group) override;
    void Delete(int id) override;
    std::vector<CoordinateGroup> GetAll() const override;
    std::vector<CoordinateGroup> GetByLabel(const std::string& label) const override;
    CoordinateGroup GetById(int id) const override;

private:
    bool Connect();
    void Disconnect();

    // Internal helpers
    CoordinateGroup ParseRow(const std::vector<std::string>& fields) const;
};

// Service layer
class CoordinateConverterService {
public:
    CoordinateConverterService();
    ~CoordinateConverterService();

    int CreateGroup(const std::string& label, double x, double y, bool isCartesianInput);
    void UpdateGroup(int id, const std::string& label, double x, double y, bool isCartesianInput);
    void DeleteGroup(int id);
    std::vector<Client::CoordinateGroupDTO> GetAllGroups();
    std::vector<Client::CoordinateGroupDTO> GetGroupsByLabel(const std::string& label);

private:
    CoordinateGroupRepository* repository;
};

} // namespace Server