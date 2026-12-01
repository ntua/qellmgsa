#include <string>
#include <vector>

// Forward declarations for cross-namespace dependencies
namespace Data {
    class DatabaseConnection;
    class CoordinateRepository;
}

namespace Business {
    class PolarCoordinate;
    class CartesianCoordinate;
    class CoordinateGroup;
    class CoordinateConverter;
    class CoordinateService;
}

namespace Presentation {
    class CoordinateGUI;
}

namespace Data {
    class DatabaseConnection {
    private:
        std::string host;
        std::string user;
        std::string password;
        std::string databaseName;
        bool isConnected;

    public:
        DatabaseConnection();
        ~DatabaseConnection();
        bool connect(const std::string& h, const std::string& u, const std::string& p, const std::string& db);
        bool disconnect();
    };

    class CoordinateRepository {
    private:
        DatabaseConnection* connection;

    public:
        CoordinateRepository(DatabaseConnection* conn);
        ~CoordinateRepository();
        void create(Business::CoordinateGroup& group);
        void update(const Business::CoordinateGroup& group);
        void remove(int id);
        std::vector<Business::CoordinateGroup> findAll();
        std::vector<Business::CoordinateGroup> findByLabel(const std::string& label);
    };
}

namespace Business {
    class PolarCoordinate {
    public:
        double r;
        double theta;

        PolarCoordinate();
        PolarCoordinate(double radius, double angle);
    };

    class CartesianCoordinate {
    public:
        double x;
        double y;

        CartesianCoordinate();
        CartesianCoordinate(double horiz, double vert);
    };

    class CoordinateGroup {
    private:
        int id;
        std::string timestamp;
        std::string label;
        PolarCoordinate polar;
        CartesianCoordinate cartesian;

    public:
        CoordinateGroup();
        int getId() const;
        std::string getTimestamp() const;
        std::string getLabel() const;
        PolarCoordinate getPolar() const;
        CartesianCoordinate getCartesian() const;
        void setId(int newId);
        void setTimestamp(const std::string& newTimestamp);
        void setLabel(const std::string& newLabel);
        void setPolar(const PolarCoordinate& newPolar);
        void setCartesian(const CartesianCoordinate& newCartesian);
    };

    class CoordinateConverter {
    public:
        CoordinateConverter();
        static CartesianCoordinate toCartesian(const PolarCoordinate& polar);
        static PolarCoordinate toPolar(const CartesianCoordinate& cartesian);
    };

    class CoordinateService {
    private:
        Data::CoordinateRepository* repository;

    public:
        CoordinateService(Data::CoordinateRepository* repo);
        ~CoordinateService();
        void createCoordinateGroup(const std::string& label, bool isCartesian, double val1, double val2);
        void modifyCoordinateGroup(int id, const std::string& newLabel, bool isCartesian, double val1, double val2);
        void deleteCoordinateGroup(int id);
        std::vector<CoordinateGroup> getAllCoordinateGroups();
        std::vector<CoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
    };
}

namespace Presentation {
    class CoordinateGUI {
    private:
        Business::CoordinateService* service;
        std::vector<Business::CoordinateGroup> displayedGroups;

    public:
        CoordinateGUI(Business::CoordinateService* serv);
        ~CoordinateGUI();
        void run();
        void onCreateButton();
        void onModifyButton();
        void onViewAllButton();
        void onViewByLabelButton();
        void onDeleteButton();
    };
}