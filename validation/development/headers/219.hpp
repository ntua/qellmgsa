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
        std::string timestamp;
        CartesianCoordinate cartesian;
        PolarCoordinate polar;

    public:
        ClientCoordinateGroup();
        ClientCoordinateGroup(const std::string& label, const CartesianCoordinate& cartesian, const PolarCoordinate& polar);

        int getId() const;
        void setId(int id);
        std::string getLabel() const;
        void setLabel(const std::string& label);
        std::string getTimestamp() const;
        void setTimestamp(const std::string& timestamp);
        CartesianCoordinate getCartesian() const;
        void setCartesian(const CartesianCoordinate& cartesian);
        PolarCoordinate getPolar() const;
        void setPolar(const PolarCoordinate& polar);
    };

    class ClientCoordinateGroupForm {
    private:
        CartesianCoordinate cartesianInput;
        PolarCoordinate polarInput;
        std::string labelInput;

    public:
        ClientCoordinateGroupForm();

        void setCartesianInput(double x, double y);
        void setPolarInput(double r, double theta);
        void setLabelInput(const std::string& label);
        CartesianCoordinate getCartesianInput() const;
        PolarCoordinate getPolarInput() const;
        std::string getLabelInput() const;
        void clearForm();
    };

    class ClientCoordinateGroupTableView {
    private:
        std::vector<ClientCoordinateGroup> displayedGroups;

    public:
        ClientCoordinateGroupTableView();

        void setDisplayedGroups(const std::vector<ClientCoordinateGroup>& groups);
        std::vector<ClientCoordinateGroup> getDisplayedGroups() const;
        ClientCoordinateGroup getSelectedGroup() const;
        void refreshView();
    };

    class ClientMainWindow {
    private:
        ClientCoordinateGroupForm* form;
        ClientCoordinateGroupTableView* tableView;

    public:
        ClientMainWindow();
        ~ClientMainWindow();

        void initialize();
        void show();
        void displayMessage(const std::string& message);
        void displayError(const std::string& error);
        ClientCoordinateGroupForm* getForm() const;
        ClientCoordinateGroupTableView* getTableView() const;
    };

    class ClientController {
    private:
        ClientMainWindow* mainWindow;
        Server::ServerCoordinateService* serverService;
        ClientCoordinateConverter* converter;

    public:
        ClientController(ClientMainWindow* mainWindow, Server::ServerCoordinateService* serverService);
        ~ClientController();

        void createCoordinateGroupFromCartesian(double x, double y, const std::string& label);
        void createCoordinateGroupFromPolar(double r, double theta, const std::string& label);
        void retrieveAllCoordinateGroups();
        void retrieveCoordinateGroupByLabel(const std::string& label);
        void modifyCoordinateGroup(int id, const std::string& label, double x, double y, double r, double theta);
        void deleteCoordinateGroup(int id);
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
        std::string timestamp;
        ServerCartesianCoordinate cartesian;
        ServerPolarCoordinate polar;

    public:
        ServerCoordinateGroup();
        ServerCoordinateGroup(int id, const std::string& label, const std::string& timestamp,
                              const ServerCartesianCoordinate& cartesian, const ServerPolarCoordinate& polar);

        int getId() const;
        void setId(int id);
        std::string getLabel() const;
        void setLabel(const std::string& label);
        std::string getTimestamp() const;
        void setTimestamp(const std::string& timestamp);
        ServerCartesianCoordinate getCartesian() const;
        void setCartesian(const ServerCartesianCoordinate& cartesian);
        ServerPolarCoordinate getPolar() const;
        void setPolar(const ServerPolarCoordinate& polar);
    };

    class ServerDatabaseConnection {
    private:
        std::string host;
        std::string port;
        std::string databaseName;
        std::string username;
        std::string password;
        bool connected;

    public:
        ServerDatabaseConnection();
        ServerDatabaseConnection(const std::string& host, const std::string& port,
                                 const std::string& databaseName, const std::string& username,
                                 const std::string& password);
        ~ServerDatabaseConnection();

        bool connect();
        void disconnect();
        bool isConnected() const;
        std::string getHost() const;
        std::string getDatabaseName() const;
    };

    class ServerCoordinateGroupRepository {
    private:
        ServerDatabaseConnection* dbConnection;

    public:
        ServerCoordinateGroupRepository(ServerDatabaseConnection* dbConnection);
        ~ServerCoordinateGroupRepository();

        int insert(const ServerCoordinateGroup& group);
        ServerCoordinateGroup findById(int id) const;
        std::vector<ServerCoordinateGroup> findByLabel(const std::string& label) const;
        std::vector<ServerCoordinateGroup> findAll() const;
        bool update(const ServerCoordinateGroup& group);
        bool deleteById(int id);
    };

    class ServerCoordinateConverter {
    public:
        static ServerPolarCoordinate cartesianToPolar(const ServerCartesianCoordinate& cartesian);
        static ServerCartesianCoordinate polarToCartesian(const ServerPolarCoordinate& polar);
    };

    class ServerCoordinateService {
    private:
        ServerCoordinateGroupRepository* repository;
        ServerCoordinateConverter* converter;

    public:
        ServerCoordinateService(ServerCoordinateGroupRepository* repository);
        ~ServerCoordinateService();

        ServerCoordinateGroup createFromCartesian(double x, double y, const std::string& label);
        ServerCoordinateGroup createFromPolar(double r, double theta, const std::string& label);
        std::vector<ServerCoordinateGroup> getAllCoordinateGroups();
        std::vector<ServerCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
        ServerCoordinateGroup getCoordinateGroupById(int id);
        bool updateCoordinateGroup(int id, const std::string& label, double x, double y, double r, double theta);
        bool deleteCoordinateGroup(int id);
    };

} // namespace Server

#endif // DCC_APPLICATION_H