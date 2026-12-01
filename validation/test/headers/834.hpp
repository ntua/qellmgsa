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
        std::time_t timestamp;
        std::string label;
        std::unique_ptr<CartesianCoordinate> cartesian;
        std::unique_ptr<PolarCoordinate> polar;
    public:
        CoordinateGroup(int id, const std::string& label,
                       std::unique_ptr<CartesianCoordinate> cartesian,
                       std::unique_ptr<PolarCoordinate> polar);
        int getId() const;
        std::time_t getTimestamp() const;
        std::string getLabel() const;
        const CartesianCoordinate* getCartesian() const;
        const PolarCoordinate* getPolar() const;
        void updateCartesian(double x, double y);
        void updatePolar(double r, double theta);
        void setLabel(const std::string& newLabel);
    };

    class CoordinateGroupBuilder {
    public:
        static CoordinateGroup createFromCartesian(int id, const std::string& label, double x, double y);
        static CoordinateGroup createFromPolar(int id, const std::string& label, double r, double theta);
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
        std::unique_ptr<DatabaseConnection> connection;
    public:
        explicit CoordinateGroupRepository(std::unique_ptr<DatabaseConnection> conn);
        bool save(const CoordinateConversionService::CoordinateGroup& group);
        bool update(const CoordinateConversionService::CoordinateGroup& group);
        bool remove(int id);
        std::vector<CoordinateConversionService::CoordinateGroup> findAll();
        std::vector<CoordinateConversionService::CoordinateGroup> findByLabel(const std::string& label);
        CoordinateConversionService::CoordinateGroup findById(int id);
    };
}

namespace ApiService {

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

    class CoordinateGroupMapper {
    public:
        static CoordinateGroupDTO toDTO(const CoordinateConversionService::CoordinateGroup& group);
        static CoordinateConversionService::CoordinateGroup fromDTO(const CoordinateGroupDTO& dto);
    };

    class CoordinateGroupController {
    private:
        DatabaseService::CoordinateGroupRepository& repository;
    public:
        explicit CoordinateGroupController(DatabaseService::CoordinateGroupRepository& repo);
        CoordinateGroupDTO createCoordinateGroup(const std::string& label,
                                               const std::string& type,
                                               double val1, double val2);
        CoordinateGroupDTO updateCoordinateGroup(int id, const std::string& label,
                                               const std::string& type,
                                               double val1, double val2);
        bool deleteCoordinateGroup(int id);
        std::vector<CoordinateGroupDTO> getAllCoordinateGroups();
        std::vector<CoordinateGroupDTO> getCoordinateGroupsByLabel(const std::string& label);
        CoordinateGroupDTO getCoordinateGroupById(int id);
    };
}

namespace ClientService {

    class ClientCoordinateConverter {
    public:
        static std::string convertToString(const CoordinateConversionService::Coordinate& coord);
    };

    class ClientDataValidator {
    public:
        static bool validateCoordinateInput(const std::string& type, double val1, double val2);
        static bool validateLabel(const std::string& label);
    };

    class ClientGUIInterface {
    public:
        virtual ~ClientGUIInterface() = default;
        virtual void displayCoordinateGroups(const std::vector<ApiService::CoordinateGroupDTO>& groups) = 0;
        virtual void displayError(const std::string& message) = 0;
        virtual void displaySuccess(const std::string& message) = 0;
    };

    class ClientController {
    private:
        ApiService::CoordinateGroupController& apiController;
        ClientGUIInterface& guiInterface;
    public:
        ClientController(ApiService::CoordinateGroupController& controller,
                        ClientGUIInterface& gui);
        void handleCreateRequest(const std::string& label, const std::string& type,
                               double val1, double val2);
        void handleUpdateRequest(int id, const std::string& label, const std::string& type,
                               double val1, double val2);
        void handleDeleteRequest(int id);
        void handleViewAllRequest();
        void handleViewByLabelRequest(const std::string& label);
        void handleViewByIdRequest(int id);
    };
}

#endif // DCC_APPLICATION_H