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
    class ClientCoordinateGroupController;
    class ClientMainWindow;
    class ClientCoordinateConverterProxy;
}

namespace Server {

    class ServerCoordinateGroup {
    private:
        int id;
        std::string label;
        std::time_t timestamp;
        double cartesianX;
        double cartesianY;
        double polarR;
        double polarTheta;

    public:
        ServerCoordinateGroup(int id, const std::string& label, std::time_t timestamp,
                             double x, double y, double r, double theta);
        int getId() const;
        std::string getLabel() const;
        std::time_t getTimestamp() const;
        double getCartesianX() const;
        double getCartesianY() const;
        double getPolarR() const;
        double getPolarTheta() const;

        void setLabel(const std::string& newLabel);
        void setCartesianCoordinates(double x, double y);
        void setPolarCoordinates(double r, double theta);
    };

    class ServerCoordinateConverter {
    public:
        static void convertCartesianToPolar(double x, double y, double& r, double& theta);
        static void convertPolarToCartesian(double r, double theta, double& x, double& y);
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
        ClientCoordinateGroupController* controller;

    public:
        ClientCoordinateGroupView(ClientCoordinateGroupController* ctrl);
        void displayCoordinateGroup(const Server::ServerCoordinateGroup& group);
        void displayAllCoordinateGroups(const std::vector<Server::ServerCoordinateGroup>& groups);
        void showMessage(const std::string& message);
        void clearDisplay();
    };

    class ClientCoordinateGroupController {
    private:
        ClientMainWindow* mainWindow;
        ClientCoordinateConverterProxy* converterProxy;
        Server::ServerDatabaseManager* dbManager;

    public:
        ClientCoordinateGroupController(ClientMainWindow* window,
                                       ClientCoordinateConverterProxy* proxy,
                                       Server::ServerDatabaseManager* manager);
        void createCoordinateGroup(const std::string& label, double val1, double val2, bool isCartesian);
        void retrieveCoordinateGroupsByLabel(const std::string& label);
        void retrieveAllCoordinateGroups();
        void updateCoordinateGroup(int id, const std::string& newLabel, double val1, double val2, bool isCartesian);
        void deleteCoordinateGroup(int id);
    };

    class ClientMainWindow {
    private:
        ClientCoordinateGroupController* controller;

    public:
        ClientMainWindow(ClientCoordinateGroupController* ctrl);
        void show();
    };

    class ClientCoordinateConverterProxy {
    public:
        void convertCartesianToPolar(double x, double y, double& r, double& theta);
        void convertPolarToCartesian(double r, double theta, double& x, double& y);
    };

}

#endif // DCC_APPLICATION_H