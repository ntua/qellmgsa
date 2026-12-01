#include <string>
#include <vector>
#include <memory>
#include <chrono>

namespace Client {
    // Forward declarations
    class ServerConnection;
    class CoordinateGroup;

    // GUI components
    class GUIMainWindow {
    public:
        void show();
        void hide();
        void displayCoordinateGroups(const std::vector<CoordinateGroup>& groups);
        void displayErrorMessage(const std::string& message);
    };

    class GUICoordinateForm {
    public:
        void setCartesianFields(double x, double y);
        void setPolarFields(double r, double theta);
        std::string getLabel() const;
        void setLabel(const std::string& label);
        bool isCartesianSelected() const;
        double getX() const;
        double getY() const;
        double getR() const;
        double getTheta() const;
    };

    class GUICoordinateList {
    public:
        void setItems(const std::vector<CoordinateGroup>& groups);
        int getSelectedIndex() const;
    };

    class ClientController {
    public:
        void onCreateCoordinateGroup();
        void onModifyCoordinateGroup();
        void onViewAllCoordinateGroups();
        void onViewCoordinateGroupByLabel(const std::string& label);
        void onDeleteCoordinateGroup();

    private:
        std::unique_ptr<ServerConnection> serverConnection_;
        GUIMainWindow* mainWindow_;
        GUICoordinateForm* coordinateForm_;
        GUICoordinateList* coordinateList_;
    };

    class ServerConnection {
    public:
        virtual ~ServerConnection() = default;
        virtual bool connect() = 0;
        virtual void disconnect() = 0;
        virtual bool isConnected() const = 0;

        // Remote method proxies
        virtual int createCoordinateGroup(const CoordinateGroup& group) = 0;
        virtual bool updateCoordinateGroup(int id, const CoordinateGroup& group) = 0;
        virtual std::vector<CoordinateGroup> getAllCoordinateGroups() = 0;
        virtual std::vector<CoordinateGroup> getCoordinateGroupsByLabel(const std::string& label) = 0;
        virtual bool deleteCoordinateGroup(int id) = 0;
    };

    class HTTPServerConnection : public ServerConnection {
    public:
        bool connect() override;
        void disconnect() override;
        bool isConnected() const override;

        int createCoordinateGroup(const CoordinateGroup& group) override;
        bool updateCoordinateGroup(int id, const CoordinateGroup& group) override;
        std::vector<CoordinateGroup> getAllCoordinateGroups() override;
        std::vector<CoordinateGroup> getCoordinateGroupsByLabel(const std::string& label) override;
        bool deleteCoordinateGroup(int id) override;

    private:
        bool connected_;
    };
}

namespace Server {
    // Forward declarations
    class CoordinateGroup;
    class DatabaseManager;

    class CoordinateConverter {
    public:
        static void cartesianToPolar(double x, double y, double& r, double& theta);
        static void polarToCartesian(double r, double theta, double& x, double& y);
    };

    class CoordinateGroup {
    public:
        int getId() const;
        void setId(int id);
        std::chrono::system_clock::time_point getTimestamp() const;
        void setTimestamp(const std::chrono::system_clock::time_point& timestamp);
        std::string getLabel() const;
        void setLabel(const std::string& label);
        double getX() const;
        void setX(double x);
        double getY() const;
        void setY(double y);
        double getR() const;
        void setR(double r);
        double getTheta() const;
        void setTheta(double theta);

    private:
        int id_;
        std::chrono::system_clock::time_point timestamp_;
        std::string label_;
        double x_, y_;     // Cartesian
        double r_, theta_; // Polar
    };

    class CoordinateGroupRepository {
    public:
        virtual ~CoordinateGroupRepository() = default;
        virtual int insert(const CoordinateGroup& group) = 0;
        virtual bool update(int id, const CoordinateGroup& group) = 0;
        virtual std::vector<CoordinateGroup> selectAll() = 0;
        virtual std::vector<CoordinateGroup> selectByLabel(const std::string& label) = 0;
        virtual bool remove(int id) = 0;
    };

    class MySQLCoordinateGroupRepository : public CoordinateGroupRepository {
    public:
        int insert(const CoordinateGroup& group) override;
        bool update(int id, const CoordinateGroup& group) override;
        std::vector<CoordinateGroup> selectAll() override;
        std::vector<CoordinateGroup> selectByLabel(const std::string& label) override;
        bool remove(int id) override;

    private:
        DatabaseManager* dbManager_;
    };

    class DatabaseManager {
    public:
        virtual ~DatabaseManager() = default;
        virtual bool connect(const std::string& host, int port, const std::string& user,
                             const std::string& password, const std::string& database) = 0;
        virtual void disconnect() = 0;
        virtual bool isConnected() const = 0;

        // Generic query methods
        virtual int execute(const std::string& query) = 0;
        virtual std::vector<std::vector<std::string>> query(const std::string& query) = 0;
    };

    class MySQLDatabaseManager : public DatabaseManager {
    public:
        bool connect(const std::string& host, int port, const std::string& user,
                     const std::string& password, const std::string& database) override;
        void disconnect() override;
        bool isConnected() const override;

        int execute(const std::string& query) override;
        std::vector<std::vector<std::string>> query(const std::string& query) override;

    private:
        bool connected_;
    };

    class ServerController {
    public:
        void handleCreateCoordinateGroup(const CoordinateGroup& group);
        void handleModifyCoordinateGroup(int id, const CoordinateGroup& group);
        std::vector<CoordinateGroup> handleViewAllCoordinateGroups();
        std::vector<CoordinateGroup> handleViewCoordinateGroupByLabel(const std::string& label);
        void handleDeleteCoordinateGroup(int id);

    private:
        std::unique_ptr<CoordinateGroupRepository> repository_;
    };

    class RequestHandler {
    public:
        virtual ~RequestHandler() = default;
        virtual void handleCreate(const std::string& jsonPayload) = 0;
        virtual void handleUpdate(int id, const std::string& jsonPayload) = 0;
        virtual void handleViewAll() = 0;
        virtual void handleFindByLabel(const std::string& label) = 0;
        virtual void handleDelete(int id) = 0;

    private:
        ServerController controller_;
    };

    class HTTPRequestHandler : public RequestHandler {
    public:
        void handleCreate(const std::string& jsonPayload) override;
        void handleUpdate(int id, const std::string& jsonPayload) override;
        void handleViewAll() override;
        void handleFindByLabel(const std::string& label) override;
        void handleDelete(int id) override;

    private:
        ServerController controller_;
    };
}