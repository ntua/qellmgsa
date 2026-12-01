#ifndef DCC_APPLICATION_H
#define DCC_APPLICATION_H

#include <string>
#include <vector>
#include <ctime>
#include <memory>

namespace Server {
    class ServerCoordinateGroup;
    class ServerDatabaseManager;
    class ServerCoordinateConverter;
}

namespace Client {
    class ClientCoordinateGroupView;
    class ClientMainWindow;
    class ClientCoordinateGroupController;
    class ClientCoordinateConverterProxy;
}

namespace Server {

    class ServerCoordinateGroup {
    private:
        int id;
        std::string label;
        double x;
        double y;
        double r;
        double theta;
        std::time_t timestamp;

    public:
        ServerCoordinateGroup(int id, const std::string& label, double x, double y, double r, double theta, std::time_t timestamp);
        int getId() const;
        std::string getLabel() const;
        double getX() const;
        double getY() const;
        double getR() const;
        double getTheta() const;
        std::time_t getTimestamp() const;
        void setLabel(const std::string& label);
        void setCartesian(double x, double y);
        void setPolar(double r, double theta);
    };

    class ServerCoordinateConverter {
    public:
        static void convertCartesianToPolar(double x, double y, double& r, double& theta);
        static void convertPolarToCartesian(double r, double theta, double& x, double& y);
    };

    class ServerDatabaseManager {
    public:
        bool connect();
        bool disconnect();
        int createCoordinateGroup(const std::string& label, double x, double y, double r, double theta);
        std::vector<ServerCoordinateGroup> retrieveCoordinateGroupsByLabel(const std::string& label);
        std::vector<ServerCoordinateGroup> retrieveAllCoordinateGroups();
        bool updateCoordinateGroup(int id, const std::string& label, double x, double y, double r, double theta);
        bool deleteCoordinateGroup(int id);
    };

}

namespace Client {

    class ClientCoordinateGroupView {
    private:
        ClientMainWindow* mainWindow;
        ClientCoordinateGroupController* controller;

    public:
        ClientCoordinateGroupView(ClientMainWindow* window, ClientCoordinateGroupController* controller);
        void displayCoordinateGroups(const std::vector<Server::ServerCoordinateGroup>& groups);
        void displayMessage(const std::string& message);
        std::string getInputLabel();
        std::pair<double, double> getInputCartesian();
        std::pair<double, double> getInputPolar();
        int getSelectedGroupId();
    };

    class ClientMainWindow {
    private:
        ClientCoordinateGroupController* controller;

    public:
        ClientMainWindow(ClientCoordinateGroupController* controller);
        void initializeUI();
        void show();
    };

    class ClientCoordinateGroupController {
    private:
        ClientCoordinateGroupView* view;
        ClientCoordinateConverterProxy* converterProxy;
        Server::ServerDatabaseManager* databaseManager;

    public:
        ClientCoordinateGroupController(ClientCoordinateGroupView* view, ClientCoordinateConverterProxy* proxy, Server::ServerDatabaseManager* dbManager);
        void createCoordinateGroup(const std::string& label, double x, double y);
        void createCoordinateGroupPolar(const std::string& label, double r, double theta);
        void retrieveCoordinateGroupsByLabel(const std::string& label);
        void retrieveAllCoordinateGroups();
        void updateCoordinateGroup(int id, const std::string& label, double x, double y);
        void updateCoordinateGroupPolar(int id, const std::string& label, double r, double theta);
        void deleteCoordinateGroup(int id);
    };

    class ClientCoordinateConverterProxy {
    public:
        void convertCartesianToPolar(double x, double y, double& r, double& theta);
        void convertPolarToCartesian(double r, double theta, double& x, double& y);
    };

}

#endif // DCC_APPLICATION_H