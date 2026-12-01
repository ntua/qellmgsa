#ifndef DCC_ARCHITECTURE_H
#define DCC_ARCHITECTURE_H

#include <string>
#include <vector>
#include <ctime>

namespace Data {

    class DatabaseConnection {
    public:
        DatabaseConnection();
        ~DatabaseConnection();
    };

    class CoordinateGroupEntity {
    public:
        CoordinateGroupEntity();
        int getId() const;
        void setId(int newId);
        std::string getLabel() const;
        void setLabel(const std::string& newLabel);
        std::time_t getTimestamp() const;
        void setTimestamp(std::time_t newTimestamp);
        double getCartX() const;
        void setCartX(double val);
        double getCartY() const;
        void setCartY(double val);
        double getPolarR() const;
        void setPolarR(double val);
        double getPolarTheta() const;
        void setPolarTheta(double val);
    private:
        int id;
        std::string label;
        std::time_t timestamp;
        double cartX;
        double cartY;
        double polarR;
        double polarTheta;
    };

    class CoordinateGroupRepository {
    public:
        CoordinateGroupRepository(DatabaseConnection& conn);
        void store(CoordinateGroupEntity& entity);
        std::vector<CoordinateGroupEntity> retrieveAll() const;
        CoordinateGroupEntity retrieveByLabel(const std::string& label) const;
        void update(const CoordinateGroupEntity& entity);
        void remove(int id);
    private:
        DatabaseConnection& connection;
    };

}

namespace Business {

    class CoordinateConverter {
    public:
        CoordinateConverter();
        void cartesianToPolar(double x, double y, double& r, double& theta) const;
        void polarToCartesian(double r, double theta, double& x, double& y) const;
    };

    class CoordinateGroupService {
    public:
        CoordinateGroupService(Data::CoordinateGroupRepository& repo);
        Data::CoordinateGroupEntity createFromCartesian(const std::string& label, double x, double y);
        Data::CoordinateGroupEntity createFromPolar(const std::string& label, double r, double theta);
        void store(Data::CoordinateGroupEntity& entity);
        std::vector<Data::CoordinateGroupEntity> getAll();
        Data::CoordinateGroupEntity getByLabel(const std::string& label);
        void update(const Data::CoordinateGroupEntity& entity);
        void deleteById(int id);
    private:
        Data::CoordinateGroupRepository& repository;
        CoordinateConverter converter;
    };

}

namespace Presentation {

    class MainApplicationWindow {
    public:
        MainApplicationWindow(Business::CoordinateGroupService& serv);
        void show();
        void displayMainMenu();
    private:
        Business::CoordinateGroupService& service;
    };

    class CoordinateCreateDialog {
    public:
        CoordinateCreateDialog(Business::CoordinateGroupService& serv);
        void show();
        void handleCreateFromCartesian();
        void handleCreateFromPolar();
    private:
        Business::CoordinateGroupService& service;
    };

    class CoordinateViewPanel {
    public:
        CoordinateViewPanel(Business::CoordinateGroupService& serv);
        void displayAll();
        void displayByLabel(const std::string& label);
    private:
        Business::CoordinateGroupService& service;
    };

    class CoordinateModifyDialog {
    public:
        CoordinateModifyDialog(Business::CoordinateGroupService& serv);
        void show();
        void handleModify();
    private:
        Business::CoordinateGroupService& service;
    };

    class CoordinateDeleteDialog {
    public:
        CoordinateDeleteDialog(Business::CoordinateGroupService& serv);
        void show();
        void handleDelete();
    private:
        Business::CoordinateGroupService& service;
    };

}

#endif