#include <string>
#include <vector>
#include <memory>

// Forward declarations for cross-namespace dependencies
namespace Server {
    class CoordinateGroupEntity;
}

namespace Client {
    // Client-side classes
    class MainFrame;
    class CoordinateInputPanel;
    class CoordinateDisplayPanel;
    class CoordinateGroupView;
}

namespace Server {
    // Server-side classes
    class CoordinateConverter;
    class CoordinateGroupEntity;
    class CoordinateGroupDAO;
    class DatabaseManager;
    class CoordinationService;
}

// Client namespace
namespace Client {

class MainFrame {
public:
    void show();
    void hide();
    void openCoordinateInputPanel();
    void openCoordinateDisplayPanel();
    void refreshView();
private:
    CoordinateInputPanel* inputPanel;
    CoordinateDisplayPanel* displayPanel;
};

class CoordinateInputPanel {
public:
    void setInputType(bool isCartesian);
    bool getInputType() const;
    void setCartesianInput(double x, double y);
    void setPolarInput(double r, double theta);
    std::string getLabel() const;
    void setLabel(const std::string& label);
    void submit();
private:
    bool inputTypeCartesian;
    double x, y;
    double r, theta;
    std::string label;
};

class CoordinateDisplayPanel {
public:
    void displayAllGroups(const std::vector<Server::CoordinateGroupEntity>& groups);
    void displaySelectedGroup(const Server::CoordinateGroupEntity& group);
    void clearDisplay();
    void setSelectedGroupId(int id);
    int getSelectedGroupId() const;
private:
    std::vector<Server::CoordinateGroupEntity> displayedGroups;
    int selectedGroupId;
};

class CoordinateGroupView {
public:
    void setCartesian(double x, double y);
    void setPolar(double r, double theta);
    std::string getLabel() const;
    void setLabel(const std::string& label);
    int getId() const;
    long getTimestamp() const;
private:
    double x, y;
    double r, theta;
    std::string label;
    int id;
    long timestamp;
};

} // namespace Client

// Server namespace
namespace Server {

class CoordinateConverter {
public:
    void cartesianToPolar(double x, double y, double& r, double& theta);
    void polarToCartesian(double r, double theta, double& x, double& y);
};

class CoordinateGroupEntity {
public:
    int getId() const;
    void setId(int id);
    std::string getLabel() const;
    void setLabel(const std::string& label);
    long getTimestamp() const;
    void setCartesian(double x, double y);
    void setPolar(double r, double theta);
    double getCartesianX() const;
    double getCartesianY() const;
    double getPolarR() const;
    double getPolarTheta() const;
private:
    int id;
    std::string label;
    long timestamp;
    double cartesianX, cartesianY;
    double polarR, polarTheta;
};

class CoordinateGroupDAO {
public:
    void insert(const CoordinateGroupEntity& group);
    std::vector<CoordinateGroupEntity> selectAll();
    std::vector<CoordinateGroupEntity> selectByLabel(const std::string& label);
    void update(const CoordinateGroupEntity& group);
    void deleteById(int id);
private:
    DatabaseManager* dbManager;
};

class DatabaseManager {
public:
    bool connect();
    void disconnect();
    bool executeQuery(const std::string& query);
    bool fetchAllResults(std::vector<std::string>& results);
private:
    bool isConnected;
};

class CoordinationService {
public:
    void createGroup(const std::string& label, double x, double y);
    void createGroup(const std::string& label, double r, double theta);
    std::vector<CoordinateGroupEntity> getAllGroups();
    std::vector<CoordinateGroupEntity> getGroupsByLabel(const std::string& label);
    void updateGroup(int id, const std::string& label, double x, double y);
    void updateGroup(int id, const std::string& label, double r, double theta);
    void deleteGroup(int id);
private:
    CoordinateConverter* converter;
    CoordinateGroupDAO* dao;
};

} // namespace Server