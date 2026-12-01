#ifndef DCC_CLASS_DIAGRAM_H
#define DCC_CLASS_DIAGRAM_H

#include <string>
#include <vector>
#include <ctime>

// Forward declarations to resolve cross-namespace dependencies
namespace Data {
    class CoordinateGroupEntity;
}
namespace Business {
    class CoordinateGroupService;
}
namespace Presentation {
    class DccFrame;
}

// Data Layer Namespace
namespace Data {

    // Represents a single coordinate (Cartesian or Polar)
    class Coordinate {
    public:
        enum Type { CARTESIAN, POLAR };
        
        Coordinate();
        Coordinate(double x, double y);
        Coordinate(double r, double theta, Type type);
        
        // Getters and setters
        double getX() const;
        void setX(double x);
        
        double getY() const;
        void setY(double y);
        
        double getR() const;
        void setR(double r);
        
        double getTheta() const;
        void setTheta(double theta);
        
        Type getType() const;
        void setType(Type type);
        
        // Conversion methods
        void toCartesian();
        void toPolar();
        
    private:
        double x_;
        double y_;
        double r_;
        double theta_;
        Type type_;
    };

    // Represents a coordinate group with its metadata
    class CoordinateGroupEntity {
    public:
        CoordinateGroupEntity();
        
        // Getters and setters
        int getId() const;
        void setId(int id);
        
        const std::string& getLabel() const;
        void setLabel(const std::string& label);
        
        time_t getTimestamp() const;
        void setTimestamp(time_t timestamp);
        
        const Coordinate& getCartesianCoordinate() const;
        void setCartesianCoordinate(const Coordinate& cartesian);
        
        const Coordinate& getPolarCoordinate() const;
        void setPolarCoordinate(const Coordinate& polar);
        
    private:
        int id_;
        std::string label_;
        time_t timestamp_;
        Coordinate cartesianCoordinate_;
        Coordinate polarCoordinate_;
    };

    // Data Access Object interface for coordinate groups
    class CoordinateGroupDAO {
    public:
        virtual ~CoordinateGroupDAO();
        
        // CRUD operations
        virtual bool insert(const CoordinateGroupEntity& group) = 0;
        virtual bool update(const CoordinateGroupEntity& group) = 0;
        virtual bool remove(int id) = 0;
        
        virtual CoordinateGroupEntity* findById(int id) = 0;
        virtual std::vector<CoordinateGroupEntity*> findByLabel(const std::string& label) = 0;
        virtual std::vector<CoordinateGroupEntity*> findAll() = 0;
        
    protected:
        CoordinateGroupDAO();
    };

}

// Business Layer Namespace
namespace Business {

    // Service class for coordinate group operations
    class CoordinateGroupService {
    public:
        CoordinateGroupService();
        ~CoordinateGroupService();
        
        // Dependency injection for DAO
        void setDao(Data::CoordinateGroupDAO* dao);
        
        // Business operations
        bool createCoordinateGroup(const std::string& label, 
                                   const Data::Coordinate& coordinate,
                                   bool isCartesianInput);
        
        bool updateCoordinateGroup(int id, 
                                   const std::string& label,
                                   const Data::Coordinate& coordinate,
                                   bool isCartesianInput);
        
        bool deleteCoordinateGroup(int id);
        
        Data::CoordinateGroupEntity* getCoordinateGroupById(int id);
        std::vector<Data::CoordinateGroupEntity*> getCoordinateGroupsByLabel(const std::string& label);
        std::vector<Data::CoordinateGroupEntity*> getAllCoordinateGroups();
        
    private:
        Data::CoordinateGroupDAO* dao_;
        
        // Helper methods
        void ensureCoordinatesConsistent(Data::Coordinate& cartesian, Data::Coordinate& polar);
    };

}

// Presentation Layer Namespace
namespace Presentation {

    // Main application window/frame
    class DccFrame {
    public:
        DccFrame();
        ~DccFrame();
        
        // UI initialization
        void initializeUI();
        
        // Event handlers
        void onCreateCoordinateGroup(const std::string& label, 
                                     double value1, 
                                     double value2,
                                     bool isCartesianInput);
        
        void onUpdateCoordinateGroup(int id, 
                                     const std::string& label,
                                     double value1,
                                     double value2,
                                     bool isCartesianInput);
        
        void onDeleteCoordinateGroup(int id);
        
        // Display methods
        void showAllCoordinateGroups();
        void searchByLabel(const std::string& label);
        
    private:
        Business::CoordinateGroupService* service_;
    };

}

#endif // DCC_CLASS_DIAGRAM_H