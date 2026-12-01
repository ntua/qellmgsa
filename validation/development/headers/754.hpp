#ifndef DCC_APPLICATION_H
#define DCC_APPLICATION_H

#include <string>
#include <vector>
#include <ctime>
#include <memory>

namespace Server {
    class ServerDatabaseManager;
    class ServerCoordinateGroup;
    class ServerCoordinateConverter;
    class ServerRequestHandler;
}

namespace Client {
    class ClientUI;
    class ClientController;
    class ClientCoordinateGroup;
    class ClientCoordinateConverter;
    class ClientDatabaseProxy;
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

    class ServerRequestHandler {
    private:
        ServerDatabaseManager databaseManager;
    public:
        bool handleCreateRequest(const std::string& label, double x, double y);
        bool handleCreateRequest(const std::string& label, double r, double theta);
        std::vector<ServerCoordinateGroup> handleRetrieveRequest(const std::string& label);
        std::vector<ServerCoordinateGroup> handleRetrieveAllRequest();
        bool handleUpdateRequest(int id, const std::string& newLabel,
                                double x, double y, double r, double theta);
        bool handleDeleteRequest(int id);
    };

}

namespace Client {

    class ClientCoordinateGroup {
    private:
        int id;
        std::string label;
        std::time_t timestamp;
        double cartesianX;
        double cartesianY;
        double polarR;
        double polarTheta;

    public:
        ClientCoordinateGroup(int id, const std::string& label, std::time_t timestamp,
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

    class ClientCoordinateConverter {
    public:
        static void convertCartesianToPolar(double x, double y, double& r, double& theta);
        static void convertPolarToCartesian(double r, double theta, double& x, double& y);
    };

    class ClientDatabaseProxy {
    public:
        bool createCoordinateGroup(const std::string& label, double x, double y);
        bool createCoordinateGroup(const std::string& label, double r, double theta);
        std::vector<ClientCoordinateGroup> retrieveCoordinateGroupsByLabel(const std::string& label);
        std::vector<ClientCoordinateGroup> retrieveAllCoordinateGroups();
        bool updateCoordinateGroup(int id, const std::string& newLabel,
                                  double x, double y, double r, double theta);
        bool deleteCoordinateGroup(int id);
    };

    class ClientController {
    private:
        ClientDatabaseProxy databaseProxy;
    public:
        bool createCoordinateGroupFromCartesian(const std::string& label, double x, double y);
        bool createCoordinateGroupFromPolar(const std::string& label, double r, double theta);
        std::vector<ClientCoordinateGroup> searchCoordinateGroupsByLabel(const std::string& label);
        std::vector<ClientCoordinateGroup> getAllCoordinateGroups();
        bool modifyCoordinateGroup(int id, const std::string& newLabel,
                                  double x, double y, double r, double theta);
        bool removeCoordinateGroup(int id);
    };

    class ClientUI {
    private:
        ClientController controller;
    public:
        void displayMainMenu();
        void handleCreateCoordinateGroup();
        void handleSearchCoordinateGroups();
        void handleViewAllCoordinateGroups();
        void handleModifyCoordinateGroup();
        void handleDeleteCoordinateGroup();
    };

}

#endif // DCC_APPLICATION_H