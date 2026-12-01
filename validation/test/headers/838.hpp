// CoordinateConverterSystem.h
#ifndef COORDINATE_CONVERTER_SYSTEM_H
#define COORDINATE_CONVERTER_SYSTEM_H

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

    class Coordinate {
    public:
        virtual ~Coordinate() = default;
        virtual std::string toString() const = 0;
    };

    class CartesianCoordinate : public Coordinate {
    private:
        double x;
        double y;
    public:
        CartesianCoordinate(double x, double y);
        double getX() const;
        double getY() const;
        std::string toString() const override;
    };

    class PolarCoordinate : public Coordinate {
    private:
        double r;
        double theta;
    public:
        PolarCoordinate(double r, double theta);
        double getR() const;
        double getTheta() const;
        std::string toString() const override;
    };

    class CoordinateGroup {
    private:
        int id;
        time_t timestamp;
        std::string label;
        std::unique_ptr<CartesianCoordinate> cartesian;
        std::unique_ptr<PolarCoordinate> polar;
    public:
        CoordinateGroup(int id, const std::string& label,
                       std::unique_ptr<CartesianCoordinate> cartesian,
                       std::unique_ptr<PolarCoordinate> polar);
        int getId() const;
        time_t getTimestamp() const;
        std::string getLabel() const;
        const CartesianCoordinate* getCartesian() const;
        const PolarCoordinate* getPolar() const;
        void setLabel(const std::string& newLabel);
        void updateCartesian(double x, double y);
        void updatePolar(double r, double theta);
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
        bool create(const CoordinateConversionService::CoordinateGroup& group);
        bool update(const CoordinateConversionService::CoordinateGroup& group);
        bool remove(int id);
        std::vector<CoordinateConversionService::CoordinateGroup> findAll();
        std::vector<CoordinateConversionService::CoordinateGroup> findByLabel(const std::string& label);
    };
}

namespace APIService {

    class CoordinateGroupDTO {
    private:
        int id;
        std::string label;
        std::string cartesian;
        std::string polar;
        std::string timestamp;
    public:
        CoordinateGroupDTO(int id, const std::string& label,
                          const std::string& cartesian, const std::string& polar,
                          const std::string& timestamp);
        int getId() const;
        std::string getLabel() const;
        std::string getCartesian() const;
        std::string getPolar() const;
        std::string getTimestamp() const;
    };

    class CoordinateConverterAPI {
    private:
        DatabaseService::CoordinateGroupRepository& repository;
    public:
        explicit CoordinateConverterAPI(DatabaseService::CoordinateGroupRepository& repo);
        bool createCoordinateGroup(const std::string& label,
                                  const std::string& type,
                                  double val1, double val2);
        bool modifyCoordinateGroup(int id, const std::string& newLabel,
                                  const std::string& type,
                                  double val1, double val2);
        bool deleteCoordinateGroup(int id);
        std::vector<CoordinateGroupDTO> getAllCoordinateGroups();
        std::vector<CoordinateGroupDTO> getCoordinateGroupsByLabel(const std::string& label);
    };
}

namespace GUIService {

    class CoordinateGroupViewModel {
    private:
        int id;
        std::string label;
        std::string cartesian;
        std::string polar;
        std::string timestamp;
    public:
        CoordinateGroupViewModel(int id, const std::string& label,
                                const std::string& cartesian, const std::string& polar,
                                const std::string& timestamp);
        int getId() const;
        std::string getLabel() const;
        std::string getCartesian() const;
        std::string getPolar() const;
        std::string getTimestamp() const;
    };

    class CoordinateConverterController {
    private:
        APIService::CoordinateConverterAPI& api;
    public:
        explicit CoordinateConverterController(APIService::CoordinateConverterAPI& apiService);
        bool handleCreateRequest(const std::string& label,
                                const std::string& type,
                                double val1, double val2);
        bool handleModifyRequest(int id, const std::string& newLabel,
                                const std::string& type,
                                double val1, double val2);
        bool handleDeleteRequest(int id);
        std::vector<CoordinateGroupViewModel> handleViewAllRequest();
        std::vector<CoordinateGroupViewModel> handleViewByLabelRequest(const std::string& label);
    };

    class CoordinateConverterGUI {
    private:
        CoordinateConverterController& controller;
    public:
        explicit CoordinateConverterGUI(CoordinateConverterController& ctrl);
        void showMainWindow();
        void showCreateDialog();
        void showModifyDialog(int id);
        void showDeleteConfirmation(int id);
        void showAllCoordinateGroups();
        void showCoordinateGroupsByLabel(const std::string& label);
    };
}

#endif // COORDINATE_CONVERTER_SYSTEM_H