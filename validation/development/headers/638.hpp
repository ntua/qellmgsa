#include <string>
#include <vector>

// Forward declarations for cross-namespace dependencies
namespace CoordinationMicroservice {
    class CoordinateGroup;
}

namespace DatabaseMicroservice {
    class CoordinateGroupDAO;
}

namespace DatabaseMicroservice {
    class DBConnection {
    private:
        std::string host;
        std::string user;
        std::string password;
        std::string dbName;
    public:
        DBConnection(std::string h, std::string u, std::string p, std::string d);
        ~DBConnection();
        void connect();
        void disconnect();
    };

    class CoordinateGroupDAO {
    private:
        DBConnection* connection;
    public:
        CoordinateGroupDAO(DBConnection* conn);
        void store(const CoordinationMicroservice::CoordinateGroup& group);
        CoordinationMicroservice::CoordinateGroup retrieveById(int id);
        std::vector<CoordinationMicroservice::CoordinateGroup> retrieveByLabel(const std::string& label);
        std::vector<CoordinationMicroservice::CoordinateGroup> retrieveAll();
        void update(const CoordinationMicroservice::CoordinateGroup& group);
        void deleteGroup(int id);
    };
}

namespace CoordinationMicroservice {
    class CartesianCoordinate {
    private:
        double x;
        double y;
    public:
        CartesianCoordinate(double x, double y);
        double getX() const;
        double getY() const;
    };

    class PolarCoordinate {
    private:
        double r;
        double theta;
    public:
        PolarCoordinate(double r, double theta);
        double getR() const;
        double getTheta() const;
    };

    class CoordinateGroup {
    private:
        int id;
        std::string label;
        std::string timestamp;
        CartesianCoordinate cartesian;
        PolarCoordinate polar;
    public:
        CoordinateGroup(std::string label, std::string timestamp, CartesianCoordinate c, PolarCoordinate p);
        int getId() const;
        void setId(int newId);
        std::string getLabel() const;
        std::string getTimestamp() const;
        CartesianCoordinate getCartesian() const;
        PolarCoordinate getPolar() const;
        void setLabel(std::string l);
        void setCartesian(CartesianCoordinate c);
        void setPolar(PolarCoordinate p);
    };

    class CoordinateConverter {
    public:
        PolarCoordinate convertToPolar(const CartesianCoordinate& c);
        CartesianCoordinate convertToCartesian(const PolarCoordinate& p);
    };

    class CoordinateGroupManager {
    private:
        CoordinateConverter converter;
        DatabaseMicroservice::CoordinateGroupDAO* dao;
    public:
        CoordinateGroupManager(DatabaseMicroservice::CoordinateGroupDAO* d);
        CoordinateGroup createFromCartesian(std::string label, double x, double y);
        CoordinateGroup createFromPolar(std::string label, double r, double theta);
        std::vector<CoordinateGroup> getAllGroups();
        std::vector<CoordinateGroup> getGroupsByLabel(std::string label);
        CoordinateGroup getGroupById(int id);
        void updateGroup(const CoordinateGroup& group);
        void deleteGroup(int id);
    };
}

namespace UIMicroservice {
    class UserInterface {
    private:
        CoordinationMicroservice::CoordinateGroupManager* manager;
    public:
        UserInterface(CoordinationMicroservice::CoordinateGroupManager* m);
        void run();
        void createCoordinateGroup();
        void retrieveCoordinateGroups();
        void modifyCoordinateGroup();
        void deleteCoordinateGroup();
        void displayGroup(const CoordinationMicroservice::CoordinateGroup& group);
    };
}