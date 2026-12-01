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
        double x;
        double y;
        double r;
        double theta;

    public:
        CoordinateGroup(int id, const std::string& label, std::time_t timestamp,
                       double x, double y, double r, double theta);

        int getId() const;
        std::string getLabel() const;
        std::time_t getTimestamp() const;
        double getX() const;
        double getY() const;
        double getR() const;
        double getTheta() const;

        void setLabel(const std::string& newLabel);
        void setCartesian(double newX, double newY);
        void setPolar(double newR, double newTheta);
    };

    class CoordinateGroupBuilder {
    public:
        static CoordinateGroup createFromCartesian(int id, const std::string& label,
                                                 double x, double y);
        static CoordinateGroup createFromPolar(int id, const std::string& label,
                                              double r, double theta);
    };
}

namespace DatabaseService {

    class DatabaseConnection {
    public:
        DatabaseConnection(const std::string& connectionString);
        ~DatabaseConnection();
    };

    class CoordinateGroupRepository {
    public:
        void save(const CoordinateConversionService::CoordinateGroup& group);
        std::vector<CoordinateConversionService::CoordinateGroup> findByLabel(const std::string& label);
        std::vector<CoordinateConversionService::CoordinateGroup> findAll();
        void update(const CoordinateConversionService::CoordinateGroup& group);
        void remove(int id);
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
        void retrieveByLabel(const std::string& label);
        void retrieveAll();
        void updateCoordinateGroup(int id, const std::string& newLabel,
                                  double x, double y);
        void updateCoordinateGroupPolar(int id, const std::string& newLabel,
                                       double r, double theta);
        void deleteCoordinateGroup(int id);
    };

    class MainWindow {
    public:
        void show();
    };
}

#endif // DCC_APPLICATION_H