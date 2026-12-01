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
        void updateCartesian(double x, double y);
        void updatePolar(double r, double theta);
        void updateLabel(const std::string& newLabel);

        int getId() const;
        std::string getLabel() const;
        std::time_t getTimestamp() const;
        double getCartesianX() const;
        double getCartesianY() const;
        double getPolarR() const;
        double getPolarTheta() const;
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
        int generateNextId();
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
        CoordinateConversionService::CoordinateGroupBuilder builder;
        DatabaseService::CoordinateGroupRepository repository;
        std::unique_ptr<CoordinateGroupView> view;

    public:
        CoordinateGroupController(std::unique_ptr<DatabaseService::DatabaseConnection> dbConn,
                                 std::unique_ptr<CoordinateGroupView> view);
        void createCoordinateGroupFromCartesian(const std::string& label, double x, double y);
        void createCoordinateGroupFromPolar(const std::string& label, double r, double theta);
        void retrieveByLabel(const std::string& label);
        void retrieveAll();
        void updateCoordinateGroup(int id, const std::string& newLabel,
                                  std::pair<double, double> cartesian = {-1, -1},
                                  std::pair<double, double> polar = {-1, -1});
        void deleteCoordinateGroup(int id);
    };
}

#endif // DCC_APPLICATION_H