#ifndef DCC_CLASS_DIAGRAM_H
#define DCC_CLASS_DIAGRAM_H

#include <string>
#include <vector>
#include <ctime>

namespace business {
    class CartesianCoordinate;
    class PolarCoordinate;
    class CoordinateGroup;
}

namespace conversion {
    class CoordinateConverter {
    public:
        business::PolarCoordinate convertToPolar(const business::CartesianCoordinate& cart) const;
        business::CartesianCoordinate convertToCartesian(const business::PolarCoordinate& pol) const;
    };
}

namespace storage {
    class DatabaseConnection {
    private:
        std::string host;
        std::string user;
        std::string password;
        std::string database;
    public:
        DatabaseConnection(const std::string& h, const std::string& u, const std::string& p, const std::string& d);
        bool connect();
        void disconnect();
    };

    class CoordinateRepository {
    private:
        DatabaseConnection connection;
    public:
        CoordinateRepository(const DatabaseConnection& conn);
        void store(business::CoordinateGroup& group);
        business::CoordinateGroup retrieveById(int id);
        std::vector<business::CoordinateGroup> retrieveByLabel(const std::string& label);
        std::vector<business::CoordinateGroup> retrieveAll();
        void update(const business::CoordinateGroup& group);
        void deleteGroup(int id);
    };
}

namespace business {
    class CartesianCoordinate {
    private:
        double x;
        double y;
    public:
        CartesianCoordinate(double x = 0.0, double y = 0.0);
        double getX() const;
        double getY() const;
        void setX(double x);
        void setY(double y);
    };

    class PolarCoordinate {
    private:
        double r;
        double theta;
    public:
        PolarCoordinate(double r = 0.0, double theta = 0.0);
        double getR() const;
        double getTheta() const;
        void setR(double r);
        void setTheta(double theta);
    };

    class CoordinateGroup {
    private:
        int id;
        std::string label;
        std::time_t timestamp;
        CartesianCoordinate cartesian;
        PolarCoordinate polar;
    public:
        CoordinateGroup();
        int getId() const;
        void setId(int id);
        std::string getLabel() const;
        void setLabel(const std::string& l);
        std::time_t getTimestamp() const;
        void setTimestamp(std::time_t t);
        const CartesianCoordinate& getCartesian() const;
        void setCartesian(const CartesianCoordinate& c);
        const PolarCoordinate& getPolar() const;
        void setPolar(const PolarCoordinate& p);
    };

    class CoordinateManager {
    private:
        conversion::CoordinateConverter converter;
        storage::CoordinateRepository repository;
    public:
        CoordinateManager(const storage::CoordinateRepository& repo);
        void createCoordinateGroup(const std::string& label, const CartesianCoordinate& cart);
        void createCoordinateGroup(const std::string& label, const PolarCoordinate& pol);
        std::vector<CoordinateGroup> retrieveAllCoordinateGroups();
        std::vector<CoordinateGroup> retrieveCoordinateGroupsByLabel(const std::string& label);
        void modifyCoordinateGroup(int id, const std::string& newLabel, const CartesianCoordinate& newCart, const PolarCoordinate& newPol);
        void deleteCoordinateGroup(int id);
    };
}

namespace frontend {
    class UIController {
    private:
        business::CoordinateManager manager;
    public:
        UIController(const business::CoordinateManager& m);
        void runApplication();
        void handleCreateCoordinateGroup();
        void handleRetrieveCoordinateGroups();
        void handleModifyCoordinateGroup();
        void handleDeleteCoordinateGroup();
        void displayCoordinateGroups(const std::vector<business::CoordinateGroup>& groups);
    };
}

#endif