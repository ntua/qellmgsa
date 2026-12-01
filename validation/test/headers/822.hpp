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
        virtual ~DatabaseConnection() = default;
        virtual bool connect() = 0;
        virtual bool disconnect() = 0;
    };

    class MySQLConnection : public DatabaseConnection {
    public:
        bool connect() override;
        bool disconnect() override;
    };

    class CoordinateGroupRepository {
    private:
        std::unique_ptr<DatabaseConnection> dbConnection;

    public:
        explicit CoordinateGroupRepository(std::unique_ptr<DatabaseConnection> connection);
        bool store(const CoordinateConversionService::CoordinateGroup& group);
        std::vector<CoordinateConversionService::CoordinateGroup> retrieveByLabel(const std::string& label);
        std::vector<CoordinateConversionService::CoordinateGroup> retrieveAll();
        bool update(const CoordinateConversionService::CoordinateGroup& group);
        bool remove(int id);
    };

}

namespace UserInterfaceService {

    class CoordinateGroupView {
    public:
        virtual ~CoordinateGroupView() = default;
        virtual void display(const CoordinateConversionService::CoordinateGroup& group) = 0;
        virtual void displayAll(const std::vector<CoordinateConversionService::CoordinateGroup>& groups) = 0;
    };

    class SwingCoordinateGroupView : public CoordinateGroupView {
    public:
        void display(const CoordinateConversionService::CoordinateGroup& group) override;
        void displayAll(const std::vector<CoordinateConversionService::CoordinateGroup>& groups) override;
    };

    class CoordinateGroupController {
    private:
        CoordinateGroupView* view;
        DatabaseService::CoordinateGroupRepository* repository;

    public:
        CoordinateGroupController(CoordinateGroupView* view,
                                 DatabaseService::CoordinateGroupRepository* repository);

        void createCoordinateGroup(const std::string& label, double x, double y);
        void createCoordinateGroup(const std::string& label, double r, double theta);
        void retrieveByLabel(const std::string& label);
        void retrieveAll();
        void updateCoordinateGroup(int id, const std::string& newLabel,
                                  double x, double y);
        void updateCoordinateGroup(int id, const std::string& newLabel,
                                  double r, double theta);
        void deleteCoordinateGroup(int id);
    };

}

#endif // DCC_APPLICATION_H