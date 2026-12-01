#ifndef DCC_APPLICATION_H
#define DCC_APPLICATION_H

#include <string>
#include <vector>
#include <ctime>

// Forward declarations for cross-namespace dependencies
namespace Server {
    class ServerCoordinateGroup;
    class ServerCoordinateService;
}

namespace Client {

    class CartesianCoordinate {
    public:
        double x;
        double y;

        CartesianCoordinate();
        CartesianCoordinate(double x, double y);
        double getX() const;
        double getY() const;
        void setX(double x);
        void setY(double y);
    };

    class PolarCoordinate {
    public:
        double r;
        double theta;

        PolarCoordinate();
        PolarCoordinate(double r, double theta);
        double getR() const;
        double getTheta() const;
        void setR(double r);
        void setTheta(double theta);
    };

    class ClientCoordinateConverter {
    public:
        static PolarCoordinate cartesianToPolar(const CartesianCoordinate& cartesian);
        static CartesianCoordinate polarToCartesian(const PolarCoordinate& polar);
    };

    class ClientCoordinateGroup {
    private:
        int id;
        std::string label;
        CartesianCoordinate cartesian;
        PolarCoordinate polar;
        std::string timestamp;

    public:
        ClientCoordinateGroup();
        ClientCoordinateGroup(const std::string& label, const CartesianCoordinate& cartesian, const PolarCoordinate& polar);

        int getId() const;
        void setId(int id);
        std::string getLabel() const;
        void setLabel(const std::string& label);
        CartesianCoordinate getCartesian() const;
        void setCartesian(const CartesianCoordinate& cartesian);
        PolarCoordinate getPolar() const;
        void setPolar(const PolarCoordinate& polar);
        std::string getTimestamp() const;
        void setTimestamp(const std::string& timestamp);
    };

    class ClientRequestHandler {
    private:
        Server::ServerCoordinateService* serverService;

    public:
        ClientRequestHandler(Server::ServerCoordinateService* service);

        bool requestCreateGroup(const std::string& label, const CartesianCoordinate& cartesian, const PolarCoordinate& polar);
        ClientCoordinateGroup requestGetGroupByLabel(const std::string& label);
        std::vector<ClientCoordinateGroup> requestGetAllGroups();
        bool requestUpdateGroup(int id, const std::string& label, const CartesianCoordinate& cartesian, const PolarCoordinate& polar);
        bool requestDeleteGroup(int id);
    };

    class CoordinateFormPanel {
    private:
        ClientCoordinateConverter converter;

    public:
        CoordinateFormPanel();

        ClientCoordinateGroup buildGroupFromCartesianInput(const std::string& label, double x, double y);
        ClientCoordinateGroup buildGroupFromPolarInput(const std::string& label, double r, double theta);
        void displayGroup(const ClientCoordinateGroup& group);
    };

    class CoordinateListPanel {
    public:
        CoordinateListPanel();

        void displayGroups(const std::vector<ClientCoordinateGroup>& groups);
        int getSelectedGroupId() const;
    };

    class ClientMainWindow {
    private:
        CoordinateFormPanel* formPanel;
        CoordinateListPanel* listPanel;
        ClientRequestHandler* requestHandler;

    public:
        ClientMainWindow(ClientRequestHandler* handler);
        ~ClientMainWindow();

        void initialize();
        void onCreateGroup(const std::string& label, double x, double y, bool isCartesianInput);
        void onRetrieveByLabel(const std::string& label);
        void onRetrieveAll();
        void onModifyGroup(int id, const std::string& label, double x, double y, bool isCartesianInput);
        void onDeleteGroup(int id);
        void showMessage(const std::string& message);
    };

} // namespace Client

namespace Server {

    class ServerCartesianCoordinate {
    public:
        double x;
        double y;

        ServerCartesianCoordinate();
        ServerCartesianCoordinate(double x, double y);
        double getX() const;
        double getY() const;
        void setX(double x);
        void setY(double y);
    };

    class ServerPolarCoordinate {
    public:
        double r;
        double theta;

        ServerPolarCoordinate();
        ServerPolarCoordinate(double r, double theta);
        double getR() const;
        double getTheta() const;
        void setR(double r);
        void setTheta(double theta);
    };

    class ServerCoordinateGroup {
    private:
        int id;
        std::string label;
        ServerCartesianCoordinate cartesian;
        ServerPolarCoordinate polar;
        std::string timestamp;

    public:
        ServerCoordinateGroup();
        ServerCoordinateGroup(int id, const std::string& label,
                              const ServerCartesianCoordinate& cartesian,
                              const ServerPolarCoordinate& polar,
                              const std::string& timestamp);

        int getId() const;
        void setId(int id);
        std::string getLabel() const;
        void setLabel(const std::string& label);
        ServerCartesianCoordinate getCartesian() const;
        void setCartesian(const ServerCartesianCoordinate& cartesian);
        ServerPolarCoordinate getPolar() const;
        void setPolar(const ServerPolarCoordinate& polar);
        std::string getTimestamp() const;
        void setTimestamp(const std::string& timestamp);
    };

    class DatabaseConnection {
    private:
        std::string host;
        int port;
        std::string databaseName;
        std::string username;
        std::string password;
        bool connected;

    public:
        DatabaseConnection(const std::string& host, int port,
                           const std::string& dbName,
                           const std::string& user,
                           const std::string& pass);
        ~DatabaseConnection();

        bool connect();
        void disconnect();
        bool isConnected() const;
    };

    class CoordinateGroupRepository {
    private:
        DatabaseConnection* dbConnection;

    public:
        CoordinateGroupRepository(DatabaseConnection* connection);
        ~CoordinateGroupRepository();

        bool insert(const ServerCoordinateGroup& group);
        ServerCoordinateGroup findByLabel(const std::string& label);
        std::vector<ServerCoordinateGroup> findAll();
        bool update(const ServerCoordinateGroup& group);
        bool deleteById(int id);
        ServerCoordinateGroup findById(int id);
    };

    class ServerCoordinateConverter {
    public:
        static ServerPolarCoordinate cartesianToPolar(const ServerCartesianCoordinate& cartesian);
        static ServerCartesianCoordinate polarToCartesian(const ServerPolarCoordinate& polar);
    };

    class ServerCoordinateService {
    private:
        CoordinateGroupRepository* repository;
        ServerCoordinateConverter converter;

    public:
        ServerCoordinateService(CoordinateGroupRepository* repo);
        ~ServerCoordinateService();

        bool createGroup(const std::string& label, double cartX, double cartY, double polR, double polTheta);
        ServerCoordinateGroup getGroupByLabel(const std::string& label);
        std::vector<ServerCoordinateGroup> getAllGroups();
        bool updateGroup(int id, const std::string& label, double cartX, double cartY, double polR, double polTheta);
        bool deleteGroup(int id);
    };

} // namespace Server

#endif // DCC_APPLICATION_H