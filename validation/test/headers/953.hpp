#include <string>
#include <vector>
#include <memory>
#include <chrono>

// Forward declarations for cross-namespace dependencies
namespace Server {
    class CoordinateGroup;
}

namespace Client {

// GUI-related classes
class MainWindow;
class CoordinateInputForm;
class CoordinateGroupListView;

// DTO for coordinate data transfer between client and server
class CoordinateGroupDTO {
public:
    int id;
    std::string label;
    double cartesianX;
    double cartesianY;
    double polarR;
    double polarTheta; // in radians
    std::string timestamp;

    CoordinateGroupDTO();
    virtual ~CoordinateGroupDTO();
};

// Base class for UI components
class UIControl {
public:
    virtual void initialize() = 0;
    virtual ~UIControl();
};

// Main window class
class MainWindow : public UIControl {
private:
    CoordinateInputForm* inputForm;
    CoordinateGroupListView* listView;
    
public:
    MainWindow();
    ~MainWindow();

    void initialize() override;
    void showCoordinateGroupList(const std::vector<Server::CoordinateGroup>& groups);
    void showSingleCoordinateGroup(const Server::CoordinateGroup& group);
    void clearListView();
};

// Input form for coordinate data
class CoordinateInputForm : public UIControl {
private:
    std::string selectedType; // "Cartesian" or "Polar"
    double cartesianX;
    double cartesianY;
    double polarR;
    double polarTheta;
    std::string label;

public:
    CoordinateInputForm();
    ~CoordinateInputForm();

    void initialize() override;
    
    // Setters
    void setCartesian(double x, double y);
    void setPolar(double r, double theta);
    void setLabel(const std::string& lbl);

    // Getters
    std::string getSelectedType() const;
    double getCartesianX() const;
    double getCartesianY() const;
    double getPolarR() const;
    double getPolarTheta() const;
    std::string getLabel() const;

    // Validation
    bool validateInput();
};

// List view for coordinate groups
class CoordinateGroupListView : public UIControl {
private:
    std::vector<Server::CoordinateGroup> groups;
    
public:
    CoordinateGroupListView();
    ~CoordinateGroupListView();

    void initialize() override;
    void setGroups(const std::vector<Server::CoordinateGroup>& groups);
    const Server::CoordinateGroup& getSelectedGroup() const;
    void clear();
};

// Client-side service proxy for server communication
class CoordinateConverterServiceProxy {
public:
    CoordinateConverterServiceProxy();
    ~CoordinateConverterServiceProxy();

    // CRUD operations
    bool createCoordinateGroup(const CoordinateGroupDTO& dto);
    bool updateCoordinateGroup(int id, const CoordinateGroupDTO& dto);
    std::vector<Server::CoordinateGroup> getAllCoordinateGroups();
    std::vector<Server::CoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
    bool deleteCoordinateGroup(int id);

private:
    // Connection details would be here in real implementation
};

} // namespace Client

namespace Server {

// Core domain class representing a coordinate group
class CoordinateGroup {
public:
    int id;
    std::string timestamp; // ISO 8601 format
    std::string label;
    double cartesianX;
    double cartesianY;
    double polarR;
    double polarTheta; // in radians

    CoordinateGroup();
    CoordinateGroup(int id, const std::string& timestamp, const std::string& label,
                    double cartesianX, double cartesianY, double polarR, double polarTheta);
    ~CoordinateGroup();

    // Conversion methods
    static void cartesianToPolar(double x, double y, double& r, double& theta);
    static void polarToCartesian(double r, double theta, double& x, double& y);
    static CoordinateGroup createFromCartesian(const std::string& label, double x, double y);
    static CoordinateGroup createFromPolar(const std::string& label, double r, double theta);
};

// Repository interface for data access
class CoordinateGroupRepository {
public:
    virtual ~CoordinateGroupRepository();

    virtual bool insert(const CoordinateGroup& group) = 0;
    virtual bool update(int id, const CoordinateGroup& group) = 0;
    virtual std::vector<CoordinateGroup> findAll() = 0;
    virtual std::vector<CoordinateGroup> findByLabel(const std::string& label) = 0;
    virtual bool remove(int id) = 0;
};

// MySQL-specific repository implementation
class MySQLCoordinateGroupRepository : public CoordinateGroupRepository {
public:
    MySQLCoordinateGroupRepository();
    ~MySQLCoordinateGroupRepository();

    bool insert(const CoordinateGroup& group) override;
    bool update(int id, const CoordinateGroup& group) override;
    std::vector<CoordinateGroup> findAll() override;
    std::vector<CoordinateGroup> findByLabel(const std::string& label) override;
    bool remove(int id) override;

private:
    // Database connection handle would be here in real implementation
};

// Service layer for business logic
class CoordinateConverterService {
private:
    std::unique_ptr<CoordinateGroupRepository> repository;

public:
    CoordinateConverterService();
    ~CoordinateConverterService();

    // CRUD operations
    bool createCoordinateGroup(const Client::CoordinateGroupDTO& dto);
    bool updateCoordinateGroup(int id, const Client::CoordinateGroupDTO& dto);
    std::vector<CoordinateGroup> getAllCoordinateGroups();
    std::vector<CoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
    bool deleteCoordinateGroup(int id);

private:
    static CoordinateGroup convertDTOToEntity(const Client::CoordinateGroupDTO& dto);
    static Client::CoordinateGroupDTO convertEntityToDTO(const CoordinateGroup& entity);
};

// Server-side controller for handling requests
class CoordinateConverterController {
private:
    std::unique_ptr<CoordinateConverterService> service;

public:
    CoordinateConverterController();
    ~CoordinateConverterController();

    // Request handlers
    bool handleCreateRequest(const Client::CoordinateGroupDTO& dto);
    bool handleUpdateRequest(int id, const Client::CoordinateGroupDTO& dto);
    std::vector<CoordinateGroup> handleGetAllRequest();
    std::vector<CoordinateGroup> handleFindByLabelRequest(const std::string& label);
    bool handleDeleteRequest(int id);
};

} // namespace Server