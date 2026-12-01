#ifndef DCC_APPLICATION_H
#define DCC_APPLICATION_H

#include <string>
#include <vector>
#include <memory>
#include <ctime>

namespace CoordinateConversionService {

    class ConversionUtility {
    public:
        static std::pair<double, double> cartesianToPolar(double x, double y);
        static std::pair<double, double> polarToCartesian(double r, double theta);
    };

    class CoordinateGroup {
    private:
        int id;
        std::string label;
        std::time_t timestamp;
        double cartesianX;
        double cartesianY;
        double polarR;
        double polarTheta;

    public:
        CoordinateGroup(int id, const std::string& label, std::time_t timestamp,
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

    class CoordinateGroupBuilder {
    public:
        static CoordinateGroup createFromCartesian(int id, const std::string& label,
                                                 std::time_t timestamp, double x, double y);
        static CoordinateGroup createFromPolar(int id, const std::string& label,
                                             std::time_t timestamp, double r, double theta);
    };

}

namespace DatabaseService {

    class DatabaseConnection {
    public:
        DatabaseConnection(const std::string& connectionString);
        ~DatabaseConnection();
        bool connect();
        bool disconnect();
    };

    class CoordinateGroupRepository {
    public:
        bool save(const CoordinateConversionService::CoordinateGroup& group);
        bool update(const CoordinateConversionService::CoordinateGroup& group);
        bool remove(int id);
        std::unique_ptr<CoordinateConversionService::CoordinateGroup> findById(int id);
        std::vector<CoordinateConversionService::CoordinateGroup> findByLabel(const std::string& label);
        std::vector<CoordinateConversionService::CoordinateGroup> findAll();
    };

}

namespace UserInterfaceService {

    class CoordinateGroupView {
    public:
        void display(const CoordinateConversionService::CoordinateGroup& group);
        void displayAll(const std::vector<CoordinateConversionService::CoordinateGroup>& groups);
    };

    class CoordinateGroupController {
    private:
        DatabaseService::CoordinateGroupRepository repository;
        CoordinateGroupView view;

    public:
        void createCoordinateGroup(const std::string& label, double x, double y);
        void createCoordinateGroupPolar(const std::string& label, double r, double theta);
        void modifyCoordinateGroup(int id, const std::string& newLabel,
                                  std::pair<double, double> cartesian = {-1, -1},
                                  std::pair<double, double> polar = {-1, -1});
        void deleteCoordinateGroup(int id);
        void retrieveByLabel(const std::string& label);
        void retrieveAll();
    };

    class MainApplicationWindow {
    public:
        void initialize();
        void run();
    };

}

#endif // DCC_APPLICATION_H