#ifndef DCC_APPLICATION_H
#define DCC_APPLICATION_H

#include <string>
#include <vector>
#include <memory>
#include <ctime>

namespace Server {
    class ServerCoordinateGroup;
    class ServerDatabaseManager;
    class ServerCoordinateConverter;
}

namespace Client {
    class ClientCoordinateGroupView;
    class ClientCoordinateGroupController;
    class ClientMainWindow;
    class ClientCoordinateConverterProxy;
}

namespace Server {

    class ServerCoordinate {
    public:
        virtual ~ServerCoordinate() = default;
    };

    class ServerCartesianCoordinate : public ServerCoordinate {
    private:
        double x;
        double y;
    public:
        ServerCartesianCoordinate(double x, double y);
        double getX() const;
        double getY() const;
        void setX(double x);
        void setY(double y);
    };

    class ServerPolarCoordinate : public ServerCoordinate {
    private:
        double r;
        double theta;
    public:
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
        std::time_t timestamp;
        std::unique_ptr<ServerCartesianCoordinate> cartesian;
        std::unique_ptr<ServerPolarCoordinate> polar;
    public:
        ServerCoordinateGroup(int id, const std::string& label, std::time_t timestamp,
                             std::unique_ptr<ServerCartesianCoordinate> cartesian,
                             std::unique_ptr<ServerPolarCoordinate> polar);
        int getId() const;
        std::string getLabel() const;
        std::time_t getTimestamp() const;
        ServerCartesianCoordinate* getCartesian() const;
        ServerPolarCoordinate* getPolar() const;
        void setLabel(const std::string& label);
        void setCartesian(std::unique_ptr<ServerCartesianCoordinate> cartesian);
        void setPolar(std::unique_ptr<ServerPolarCoordinate> polar);
    };

    class ServerCoordinateConverter {
    public:
        static std::unique_ptr<ServerCartesianCoordinate> polarToCartesian(double r, double theta);
        static std::unique_ptr<ServerPolarCoordinate> cartesianToPolar(double x, double y);
    };

    class ServerDatabaseManager {
    public:
        bool storeCoordinateGroup(const ServerCoordinateGroup& group);
        std::vector<ServerCoordinateGroup> retrieveCoordinateGroupsByLabel(const std::string& label);
        std::vector<ServerCoordinateGroup> retrieveAllCoordinateGroups();
        bool updateCoordinateGroup(const ServerCoordinateGroup& group);
        bool deleteCoordinateGroup(int id);
    };

}

namespace Client {

    class ClientCoordinateGroupView {
    private:
        ClientMainWindow* mainWindow;
    public:
        explicit ClientCoordinateGroupView(ClientMainWindow* window);
        void displayCoordinateGroup(const Server::ServerCoordinateGroup& group);
        void displayAllCoordinateGroups(const std::vector<Server::ServerCoordinateGroup>& groups);
        void showMessage(const std::string& message);
        std::string getInputLabel();
        std::pair<double, double> getInputCartesian();
        std::pair<double, double> getInputPolar();
        int getSelectedGroupId();
    };

    class ClientCoordinateGroupController {
    private:
        ClientCoordinateGroupView* view;
        ClientCoordinateConverterProxy* converterProxy;
        Server::ServerDatabaseManager* dbManager;
    public:
        ClientCoordinateGroupController(ClientCoordinateGroupView* view,
                                       ClientCoordinateConverterProxy* converterProxy,
                                       Server::ServerDatabaseManager* dbManager);
        void createCoordinateGroup();
        void retrieveCoordinateGroupsByLabel();
        void retrieveAllCoordinateGroups();
        void modifyCoordinateGroup();
        void deleteCoordinateGroup();
    };

    class ClientMainWindow {
    public:
        void show();
    };

    class ClientCoordinateConverterProxy {
    public:
        std::unique_ptr<Server::ServerCartesianCoordinate> convertPolarToCartesian(double r, double theta);
        std::unique_ptr<Server::ServerPolarCoordinate> convertCartesianToPolar(double x, double y);
    };

}

#endif // DCC_APPLICATION_H