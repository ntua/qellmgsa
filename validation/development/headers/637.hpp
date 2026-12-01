#pragma once

#include <string>
#include <vector>
#include <ctime>

// Forward declarations for cross-namespace dependencies
namespace GroupManagementMicroservice {
    class CartesianCoordinate;
    class PolarCoordinate;
    class CoordinateGroup;
    class GroupManager;
}

namespace ConversionMicroservice {
    class CoordinateConverter;
}

namespace StorageMicroservice {
    class CoordinateRepository;
}

namespace UIMicroservice {
    class UIController;
    class MainWindow;
}

namespace ConversionMicroservice {
    class CoordinateConverter {
    public:
        GroupManagementMicroservice::PolarCoordinate convertToPolar(const GroupManagementMicroservice::CartesianCoordinate& cart);
        GroupManagementMicroservice::CartesianCoordinate convertToCartesian(const GroupManagementMicroservice::PolarCoordinate& pol);
    };
}

namespace StorageMicroservice {
    class MySQLConnection {
    public:
        MySQLConnection(const std::string& host, const std::string& user, const std::string& password, const std::string& database);
    };

    class CoordinateRepository {
    private:
        MySQLConnection connection_;
    public:
        CoordinateRepository(const std::string& host, const std::string& user, const std::string& password, const std::string& database);
        void storeGroup(GroupManagementMicroservice::CoordinateGroup& group);
        GroupManagementMicroservice::CoordinateGroup retrieveGroupByLabel(const std::string& label);
        GroupManagementMicroservice::CoordinateGroup retrieveGroupById(int id);
        std::vector<GroupManagementMicroservice::CoordinateGroup> retrieveAllGroups();
        void updateGroup(const GroupManagementMicroservice::CoordinateGroup& group);
        void deleteGroup(int id);
    };
}

namespace GroupManagementMicroservice {
    class CartesianCoordinate {
    public:
        CartesianCoordinate();
        CartesianCoordinate(double x_val, double y_val);
        double getX() const;
        double getY() const;
        void setX(double x_val);
        void setY(double y_val);

    private:
        double x;
        double y;
    };

    class PolarCoordinate {
    public:
        PolarCoordinate();
        PolarCoordinate(double r_val, double theta_val);
        double getR() const;
        double getTheta() const;
        void setR(double r_val);
        void setTheta(double theta_val);

    private:
        double r;
        double theta;
    };

    class CoordinateGroup {
    public:
        CoordinateGroup();
        int getId() const;
        std::string getLabel() const;
        std::time_t getTimestamp() const;
        CartesianCoordinate getCartesian() const;
        PolarCoordinate getPolar() const;
        void setId(int id_val);
        void setLabel(const std::string& label_val);
        void setTimestamp(std::time_t timestamp_val);
        void setCartesian(const CartesianCoordinate& cart);
        void setPolar(const PolarCoordinate& pol);

    private:
        int id;
        std::string label;
        std::time_t timestamp;
        CartesianCoordinate cartesian;
        PolarCoordinate polar;
    };

    class GroupManager {
    private:
        ConversionMicroservice::CoordinateConverter converter_;
        StorageMicroservice::CoordinateRepository repository_;

    public:
        GroupManager(const std::string& db_host, const std::string& db_user, const std::string& db_pass, const std::string& db_name);
        CoordinateGroup createGroup(const std::string& label, const CartesianCoordinate& cart);
        CoordinateGroup createGroup(const std::string& label, const PolarCoordinate& pol);
        void updateGroup(const CoordinateGroup& group);
        void deleteGroup(int id);
        CoordinateGroup getGroupByLabel(const std::string& label);
        std::vector<CoordinateGroup> getAllGroups();
    };
}

namespace UIMicroservice {
    class InputPanel {
    public:
        InputPanel();
    };

    class ListPanel {
    public:
        ListPanel();
        void displayGroups(const std::vector<GroupManagementMicroservice::CoordinateGroup>& groups);
    };

    class EditPanel {
    public:
        EditPanel();
    };

    class MainWindow {
    private:
        InputPanel input_panel_;
        ListPanel list_panel_;
        EditPanel edit_panel_;

    public:
        MainWindow(UIController& controller);
        void show();
    };

    class UIController {
    private:
        GroupManagementMicroservice::GroupManager manager_;
        MainWindow window_;

    public:
        UIController(const std::string& db_host, const std::string& db_user, const std::string& db_pass, const std::string& db_name);
        void runApplication();
        void handleCreate();
        void handleRetrieveAll();
        void handleRetrieveByLabel();
        void handleModify();
        void handleDelete();
    };
}