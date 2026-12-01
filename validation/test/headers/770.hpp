#ifndef DCC_ARCHITECTURE_H
#define DCC_ARCHITECTURE_H

#include <string>
#include <vector>
#include <memory>
#include <ctime>

namespace Server {
    class ServerCoordinateGroup;
    class ServerDatabaseManager;
    class ServerCoordinateConverter;
    class ServerRequestHandler;
}

namespace Client {
    class ClientGUI;
    class ClientCoordinateManager;
    class ClientNetworkManager;
    class ClientCoordinateConverter;
    class ClientCoordinateGroup;
}

namespace Server {

    class ServerCoordinateGroup {
    private:
        int id;
        std::time_t timestamp;
        std::string label;
        double polarR;
        double polarTheta;
        double cartesianX;
        double cartesianY;

    public:
        ServerCoordinateGroup(int id, const std::string& label, double r, double theta,
                             double x, double y, std::time_t timestamp);
        int getId() const;
        std::time_t getTimestamp() const;
        std::string getLabel() const;
        void getPolarCoordinates(double& r, double& theta) const;
        void getCartesianCoordinates(double& x, double& y) const;
        void setLabel(const std::string& newLabel);
        void setPolarCoordinates(double r, double theta);
        void setCartesianCoordinates(double x, double y);
    };

    class ServerCoordinateConverter {
    public:
        static void polarToCartesian(double r, double theta, double& x, double& y);
        static void cartesianToPolar(double x, double y, double& r, double& theta);
    };

    class ServerDatabaseManager {
    public:
        bool connect();
        bool disconnect();
        bool insertCoordinateGroup(const ServerCoordinateGroup& group);
        bool updateCoordinateGroup(const ServerCoordinateGroup& group);
        bool deleteCoordinateGroup(int id);
        std::vector<ServerCoordinateGroup> getAllCoordinateGroups();
        std::vector<ServerCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
    };

    class ServerRequestHandler {
    private:
        ServerDatabaseManager dbManager;
        ServerCoordinateConverter converter;

    public:
        bool handleCreateRequest(const std::string& label, const std::string& type,
                                double val1, double val2);
        bool handleModifyRequest(int id, const std::string& newLabel,
                                const std::string& type, double val1, double val2);
        bool handleDeleteRequest(int id);
        std::vector<ServerCoordinateGroup> handleViewAllRequest();
        std::vector<ServerCoordinateGroup> handleViewByLabelRequest(const std::string& label);
    };
}

namespace Client {

    class ClientCoordinateGroup {
    private:
        int id;
        std::string label;
        std::string sourceType;
        double sourceVal1;
        double sourceVal2;
        double convertedVal1;
        double convertedVal2;

    public:
        ClientCoordinateGroup(int id, const std::string& label, const std::string& type,
                             double val1, double val2, double convVal1, double convVal2);
        int getId() const;
        std::string getLabel() const;
        std::string getSourceType() const;
        void getSourceCoordinates(double& val1, double& val2) const;
        void getConvertedCoordinates(double& val1, double& val2) const;
    };

    class ClientCoordinateConverter {
    public:
        static void convertCoordinates(const std::string& sourceType,
                                      double val1, double val2,
                                      double& convVal1, double& convVal2);
    };

    class ClientCoordinateManager {
    private:
        ClientNetworkManager* networkManager;

    public:
        void setNetworkManager(ClientNetworkManager* manager);
        bool createCoordinateGroup(const std::string& label, const std::string& type,
                                  double val1, double val2);
        bool modifyCoordinateGroup(int id, const std::string& newLabel,
                                  const std::string& type, double val1, double val2);
        bool deleteCoordinateGroup(int id);
        std::vector<ClientCoordinateGroup> viewAllCoordinateGroups();
        std::vector<ClientCoordinateGroup> viewCoordinateGroupsByLabel(const std::string& label);
    };

    class ClientNetworkManager {
    public:
        bool connectToServer();
        bool disconnectFromServer();
        bool sendCreateRequest(const std::string& label, const std::string& type,
                              double val1, double val2);
        bool sendModifyRequest(int id, const std::string& newLabel,
                              const std::string& type, double val1, double val2);
        bool sendDeleteRequest(int id);
        std::vector<ClientCoordinateGroup> sendViewAllRequest();
        std::vector<ClientCoordinateGroup> sendViewByLabelRequest(const std::string& label);
    };

    class ClientGUI {
    private:
        ClientCoordinateManager* coordinateManager;

    public:
        void setCoordinateManager(ClientCoordinateManager* manager);
        void displayCreateForm();
        void displayModifyForm(int id);
        void displayViewAll();
        void displayViewByLabel(const std::string& label);
        void displayDeleteConfirmation(int id);
        void showError(const std::string& message);
        void showSuccess(const std::string& message);
    };
}

#endif // DCC_ARCHITECTURE_H