#ifndef DCC_APPLICATION_H
#define DCC_APPLICATION_H

#include <string>
#include <vector>
#include <ctime>
#include <memory>

// Forward declarations for cross-namespace dependencies
namespace Server {
    class ServerCoordinateGroup;
    class ServerDatabaseManager;
}

namespace Client {

    class ClientCoordinateConverter {
    public:
        static std::pair<double, double> cartesianToPolar(double x, double y);
        static std::pair<double, double> polarToCartesian(double r, double theta);
    };

    class ClientCoordinateGroup {
    private:
        int id;
        std::string label;
        std::time_t timestamp;
        double x;
        double y;
        double r;
        double theta;

    public:
        ClientCoordinateGroup(int id, const std::string& label, std::time_t timestamp,
                             double x, double y, double r, double theta);

        // Getters
        int getId() const;
        std::string getLabel() const;
        std::time_t getTimestamp() const;
        double getX() const;
        double getY() const;
        double getR() const;
        double getTheta() const;

        // Setters
        void setLabel(const std::string& newLabel);
        void setCartesian(double newX, double newY);
        void setPolar(double newR, double newTheta);
    };

    class ClientUI {
    private:
        std::shared_ptr<Server::ServerDatabaseManager> dbManager;

    public:
        ClientUI(std::shared_ptr<Server::ServerDatabaseManager> dbManager);
        void displayMainMenu();
        void createCoordinateGroup();
        void retrieveCoordinateGroupsByLabel();
        void retrieveAllCoordinateGroups();
        void modifyCoordinateGroup();
        void deleteCoordinateGroup();
    };

    class ClientController {
    private:
        std::shared_ptr<Server::ServerDatabaseManager> dbManager;

    public:
        ClientController(std::shared_ptr<Server::ServerDatabaseManager> dbManager);
        void createCoordinateGroup(const std::string& label, double x, double y);
        void createCoordinateGroup(const std::string& label, double r, double theta);
        std::vector<ClientCoordinateGroup> retrieveByLabel(const std::string& label);
        std::vector<ClientCoordinateGroup> retrieveAll();
        void updateCoordinateGroup(int id, const std::string& newLabel,
                                  std::pair<double, double> cartesian,
                                  std::pair<double, double> polar);
        void deleteCoordinateGroup(int id);
    };

}

namespace Server {

    class ServerCoordinateGroup {
    private:
        int id;
        std::string label;
        std::time_t timestamp;
        double x;
        double y;
        double r;
        double theta;

    public:
        ServerCoordinateGroup(int id, const std::string& label, std::time_t timestamp,
                             double x, double y, double r, double theta);

        // Getters
        int getId() const;
        std::string getLabel() const;
        std::time_t getTimestamp() const;
        double getX() const;
        double getY() const;
        double getR() const;
        double getTheta() const;

        // Setters
        void setLabel(const std::string& newLabel);
        void setCartesian(double newX, double newY);
        void setPolar(double newR, double newTheta);
    };

    class ServerDatabaseManager {
    public:
        virtual ~ServerDatabaseManager() = default;
        virtual int createCoordinateGroup(const std::string& label, double x, double y,
                                         double r, double theta) = 0;
        virtual std::vector<ServerCoordinateGroup> retrieveByLabel(const std::string& label) = 0;
        virtual std::vector<ServerCoordinateGroup> retrieveAll() = 0;
        virtual void updateCoordinateGroup(int id, const std::string& newLabel,
                                          double x, double y, double r, double theta) = 0;
        virtual void deleteCoordinateGroup(int id) = 0;
    };

    class ServerMySQLDatabaseManager : public ServerDatabaseManager {
    public:
        ServerMySQLDatabaseManager(const std::string& connectionString);
        int createCoordinateGroup(const std::string& label, double x, double y,
                                 double r, double theta) override;
        std::vector<ServerCoordinateGroup> retrieveByLabel(const std::string& label) override;
        std::vector<ServerCoordinateGroup> retrieveAll() override;
        void updateCoordinateGroup(int id, const std::string& newLabel,
                                  double x, double y, double r, double theta) override;
        void deleteCoordinateGroup(int id) override;

    private:
        std::string connectionString;
    };

}

#endif // DCC_APPLICATION_H