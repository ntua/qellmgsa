#ifndef DCC_ARCHITECTURE_H
#define DCC_ARCHITECTURE_H

#include <string>
#include <vector>
#include <memory>

namespace ConversionMicroservice {
    class CoordinateConverter;
}

namespace DatabaseMicroservice {
    class CoordinateGroupRepository;
}

namespace GatewayMicroservice {

    class CartesianCoordinate {
    private:
        double x;
        double y;
    public:
        CartesianCoordinate();
        CartesianCoordinate(double x, double y);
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
        PolarCoordinate();
        PolarCoordinate(double r, double theta);
        double getR() const;
        double getTheta() const;
        void setR(double r);
        void setTheta(double theta);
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
        CoordinateGroup(int id, const std::string& timestamp, const std::string& label, const PolarCoordinate& polar, const CartesianCoordinate& cartesian);
        int getId() const;
        std::string getTimestamp() const;
        std::string getLabel() const;
        PolarCoordinate getPolar() const;
        CartesianCoordinate getCartesian() const;
        void setId(int id);
        void setTimestamp(const std::string& timestamp);
        void setLabel(const std::string& label);
        void setPolar(const PolarCoordinate& polar);
        void setCartesian(const CartesianCoordinate& cartesian);
    };

    class CoordinateGroupController {
    private:
        std::unique_ptr<ConversionMicroservice::CoordinateConverter> converter;
        std::unique_ptr<DatabaseMicroservice::CoordinateGroupRepository> repository;
    public:
        CoordinateGroupController();
        void createCoordinateGroup(const std::string& label, const std::string& sourceType, double val1, double val2);
        void modifyCoordinateGroup(int id, const std::string& newLabel, const std::string& sourceType, double val1, double val2);
        std::vector<CoordinateGroup> viewAllCoordinateGroups();
        std::vector<CoordinateGroup> viewCoordinateGroupsByLabel(const std::string& label);
        void deleteCoordinateGroup(int id);
    };

}

namespace ConversionMicroservice {

    class CoordinateConverter {
    public:
        CoordinateConverter();
        GatewayMicroservice::PolarCoordinate convertToPolar(const GatewayMicroservice::CartesianCoordinate& cartesian);
        GatewayMicroservice::CartesianCoordinate convertToCartesian(const GatewayMicroservice::PolarCoordinate& polar);
    };

}

namespace DatabaseMicroservice {

    class DatabaseConnector {
    public:
        DatabaseConnector();
        bool connect(const std::string& host, int port, const std::string& user, const std::string& password, const std::string& database);
        void disconnect();
    };

    class CoordinateGroupRepository {
    private:
        DatabaseConnector connector;
    public:
        CoordinateGroupRepository();
        void save(const GatewayMicroservice::CoordinateGroup& group);
        std::vector<GatewayMicroservice::CoordinateGroup> findAll();
        std::vector<GatewayMicroservice::CoordinateGroup> findByLabel(const std::string& label);
        void update(const GatewayMicroservice::CoordinateGroup& group);
        void remove(int id);
    };

}

#endif // DCC_ARCHITECTURE_H