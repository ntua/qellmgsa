#ifndef DCC_APPLICATION_H
#define DCC_APPLICATION_H

#include <string>
#include <vector>
#include <memory>
#include <ctime>

namespace Data {

    class DataCoordinateGroup {
    public:
        int id;
        std::string label;
        std::time_t timestamp;
        double cartesianX;
        double cartesianY;
        double polarR;
        double polarTheta;

        DataCoordinateGroup();
        DataCoordinateGroup(int id, const std::string& label, std::time_t timestamp,
                           double x, double y, double r, double theta);
    };

    class DataDatabaseManager {
    public:
        virtual ~DataDatabaseManager() = default;
        virtual bool connect() = 0;
        virtual bool disconnect() = 0;
        virtual bool insertCoordinateGroup(const DataCoordinateGroup& group) = 0;
        virtual std::vector<DataCoordinateGroup> getAllCoordinateGroups() = 0;
        virtual std::vector<DataCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label) = 0;
        virtual bool updateCoordinateGroup(const DataCoordinateGroup& group) = 0;
        virtual bool deleteCoordinateGroup(int id) = 0;
    };

    class DataMySQLDatabaseManager : public DataDatabaseManager {
    public:
        DataMySQLDatabaseManager(const std::string& host, const std::string& user,
                                const std::string& password, const std::string& database);
        bool connect() override;
        bool disconnect() override;
        bool insertCoordinateGroup(const DataCoordinateGroup& group) override;
        std::vector<DataCoordinateGroup> getAllCoordinateGroups() override;
        std::vector<DataCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label) override;
        bool updateCoordinateGroup(const DataCoordinateGroup& group) override;
        bool deleteCoordinateGroup(int id) override;
    private:
        std::string host;
        std::string user;
        std::string password;
        std::string database;
    };

}

namespace Business {

    class BusinessCoordinateConverter {
    public:
        static void convertCartesianToPolar(double x, double y, double& r, double& theta);
        static void convertPolarToCartesian(double r, double theta, double& x, double& y);
    };

    class BusinessCoordinateGroup {
    public:
        BusinessCoordinateGroup();
        BusinessCoordinateGroup(int id, const std::string& label, std::time_t timestamp,
                               double x, double y, double r, double theta);
        void setCartesian(double x, double y);
        void setPolar(double r, double theta);
        void updateFromCartesian();
        void updateFromPolar();
        int getId() const;
        std::string getLabel() const;
        std::time_t getTimestamp() const;
        double getCartesianX() const;
        double getCartesianY() const;
        double getPolarR() const;
        double getPolarTheta() const;
        void setLabel(const std::string& label);
        void setId(int id);
        void setTimestamp(std::time_t timestamp);

    private:
        int id;
        std::string label;
        std::time_t timestamp;
        double cartesianX;
        double cartesianY;
        double polarR;
        double polarTheta;
    };

    class BusinessCoordinateManager {
    public:
        BusinessCoordinateManager(std::unique_ptr<Data::DataDatabaseManager> dbManager);
        bool createCoordinateGroup(BusinessCoordinateGroup& group);
        std::vector<BusinessCoordinateGroup> getAllCoordinateGroups();
        std::vector<BusinessCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
        bool updateCoordinateGroup(const BusinessCoordinateGroup& group);
        bool deleteCoordinateGroup(int id);

    private:
        std::unique_ptr<Data::DataDatabaseManager> dbManager;
    };

}

namespace Presentation {

    class PresentationCoordinateGroupView {
    public:
        virtual ~PresentationCoordinateGroupView() = default;
        virtual void displayCoordinateGroup(const Business::BusinessCoordinateGroup& group) = 0;
        virtual void displayCoordinateGroups(const std::vector<Business::BusinessCoordinateGroup>& groups) = 0;
        virtual void displayMessage(const std::string& message) = 0;
    };

    class PresentationSwingView : public PresentationCoordinateGroupView {
    public:
        void displayCoordinateGroup(const Business::BusinessCoordinateGroup& group) override;
        void displayCoordinateGroups(const std::vector<Business::BusinessCoordinateGroup>& groups) override;
        void displayMessage(const std::string& message) override;
    };

    class PresentationCoordinateController {
    public:
        PresentationCoordinateController(std::unique_ptr<Business::BusinessCoordinateManager> manager,
                                        std::unique_ptr<PresentationCoordinateGroupView> view);
        void createCoordinateGroupFromCartesian(const std::string& label, double x, double y);
        void createCoordinateGroupFromPolar(const std::string& label, double r, double theta);
        void retrieveAllCoordinateGroups();
        void retrieveCoordinateGroupsByLabel(const std::string& label);
        void updateCoordinateGroup(int id, const std::string& label, double x, double y);
        void updateCoordinateGroup(int id, const std::string& label, double r, double theta);
        void deleteCoordinateGroup(int id);

    private:
        std::unique_ptr<Business::BusinessCoordinateManager> manager;
        std::unique_ptr<PresentationCoordinateGroupView> view;
    };

}

#endif // DCC_APPLICATION_H