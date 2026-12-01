#ifndef DCC_H
#define DCC_H

#include <vector>
#include <string>
#include <chrono>

namespace Business {
    class CoordinateGroup;
}

namespace Data {
    class DatabaseConnector {
    public:
        DatabaseConnector();
        ~DatabaseConnector();
        bool connect(const std::string& connectionString);
        void disconnect();
    };

    class CoordinateRepository {
    private:
        DatabaseConnector connector;
    public:
        CoordinateRepository();
        void store(Business::CoordinateGroup& group);
        std::vector<Business::CoordinateGroup> retrieveAll();
        Business::CoordinateGroup retrieveByLabel(const std::string& label);
        void updateCoordinateGroup(const Business::CoordinateGroup& group);
        void deleteCoordinateGroup(int id);
    };
}

namespace Business {
    class CoordinateGroup {
    private:
        int id;
        std::string label;
        std::chrono::system_clock::time_point timestamp;
        double x;
        double y;
        double r;
        double theta;
    public:
        CoordinateGroup(double x, double y, double r, double theta, const std::string& label);
        int getId() const;
        const std::string& getLabel() const;
        std::chrono::system_clock::time_point getTimestamp() const;
        double getX() const;
        double getY() const;
        double getR() const;
        double getTheta() const;
        void setLabel(const std::string& label);
        void setCartesian(double x, double y);
        void setPolar(double r, double theta);
    };

    class CoordinateConverter {
    public:
        static void convertToPolar(double x, double y, double& r, double& theta);
        static void convertToCartesian(double r, double theta, double& x, double& y);
    };

    class CoordinateService {
    private:
        Data::CoordinateRepository* repository;
    public:
        CoordinateService();
        void createFromCartesian(double x, double y, const std::string& label);
        void createFromPolar(double r, double theta, const std::string& label);
        std::vector<CoordinateGroup> getAll();
        CoordinateGroup getByLabel(const std::string& label);
        void updateGroup(const CoordinateGroup& group);
        void deleteGroup(int id);
    };
}

namespace Presentation {
    class CoordinateUI {
    private:
        Business::CoordinateService* service;
    public:
        CoordinateUI();
        void run();
        void displayMainMenu();
        void handleCreate();
        void handleRetrieveAll();
        void handleRetrieveByLabel();
        void handleUpdate();
        void handleDelete();
    };
}

#endif