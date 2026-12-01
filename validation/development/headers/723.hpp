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
        virtual bool updateCoordinateGroup(const DataCoordinateGroup& group) = 0;
        virtual bool deleteCoordinateGroup(int id) = 0;
        virtual std::vector<DataCoordinateGroup> getCoordinateGroupByLabel(const std::string& label) = 0;
        virtual std::vector<DataCoordinateGroup> getAllCoordinateGroups() = 0;
    };

    class DataMySQLDatabaseManager : public DataDatabaseManager {
    public:
        DataMySQLDatabaseManager(const std::string& connectionString);
        bool connect() override;
        bool disconnect() override;
        bool insertCoordinateGroup(const DataCoordinateGroup& group) override;
        bool updateCoordinateGroup(const DataCoordinateGroup& group) override;
        bool deleteCoordinateGroup(int id) override;
        std::vector<DataCoordinateGroup> getCoordinateGroupByLabel(const std::string& label) override;
        std::vector<DataCoordinateGroup> getAllCoordinateGroups() override;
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
        int id;
        std::string label;
        std::time_t timestamp;
        double cartesianX;
        double cartesianY;
        double polarR;
        double polarTheta;

        BusinessCoordinateGroup();
        BusinessCoordinateGroup(int id, const std::string& label, std::time_t timestamp,
                               double x, double y, double r, double theta);
        void updateFromCartesian(double x, double y);
        void updateFromPolar(double r, double theta);
    };

    class BusinessCoordinateManager {
    private:
        std::unique_ptr<Data::DataDatabaseManager> databaseManager;
    public:
        BusinessCoordinateManager(std::unique_ptr<Data::DataDatabaseManager> dbManager);
        bool createCoordinateGroup(BusinessCoordinateGroup& group, const std::string& label,
                                  double x, double y, bool isCartesian);
        bool createCoordinateGroup(BusinessCoordinateGroup& group, const std::string& label,
                                  double r, double theta, bool isPolar);
        bool updateCoordinateGroup(const BusinessCoordinateGroup& group);
        bool deleteCoordinateGroup(int id);
        std::vector<BusinessCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
        std::vector<BusinessCoordinateGroup> getAllCoordinateGroups();
    };

}

namespace Presentation {

    class PresentationCoordinateGroupView {
    public:
        int id;
        std::string label;
        std::string timestamp;
        std::string cartesian;
        std::string polar;

        PresentationCoordinateGroupView();
        PresentationCoordinateGroupView(int id, const std::string& label, const std::string& timestamp,
                                      const std::string& cartesian, const std::string& polar);
    };

    class PresentationMainWindow {
    public:
        void show();
        void refreshCoordinateList();
    };

    class PresentationCoordinateDialog {
    public:
        bool showCreateDialog(std::string& label, double& value1, double& value2, bool& isCartesian);
        bool showEditDialog(Business::BusinessCoordinateGroup& group);
    };

    class PresentationController {
    private:
        Business::BusinessCoordinateManager coordinateManager;
    public:
        PresentationController(std::unique_ptr<Data::DataDatabaseManager> dbManager);
        bool createCoordinateGroup(const std::string& label, double value1, double value2, bool isCartesian);
        bool updateCoordinateGroup(const Business::BusinessCoordinateGroup& group);
        bool deleteCoordinateGroup(int id);
        std::vector<PresentationCoordinateGroupView> getCoordinateGroupsByLabel(const std::string& label);
        std::vector<PresentationCoordinateGroupView> getAllCoordinateGroups();
    };

}

#endif // DCC_APPLICATION_H