#include <string>
#include <vector>
#include <ctime>

namespace Model {
    class Coordinate {
    public:
        double x, y;
        Coordinate(double x = 0, double y = 0) : x(x), y(y) {}
    };

    class PolarCoordinate {
    public:
        double r, theta;
        PolarCoordinate(double r = 0, double theta = 0) : r(r), theta(theta) {}
    };

    class CoordinateGroup {
    private:
        int id;
        std::string label;
        std::time_t timestamp;
        Coordinate cartesianCoordinates;
        PolarCoordinate polarCoordinates;
    public:
        CoordinateGroup(int id, const std::string& label, const Coordinate& cartesian, const PolarCoordinate& polar) 
            : id(id), label(label), cartesianCoordinates(cartesian), polarCoordinates(polar), timestamp(std::time(nullptr)) {}
        
        int getId() const { return id; }
        std::string getLabel() const { return label; }
        std::time_t getTimestamp() const { return timestamp; }
        Coordinate getCartesianCoordinates() const { return cartesianCoordinates; }
        PolarCoordinate getPolarCoordinates() const { return polarCoordinates; }
    };
}

namespace View {
    class UserInterface {
    public:
        virtual void displayMessage(const std::string& message) = 0;
        virtual int getUserInput() = 0;
        virtual std::string getLabelInput() = 0;
        virtual Model::Coordinate getCartesianInput() = 0;
        virtual Model::PolarCoordinate getPolarInput() = 0;
        virtual void displayCoordinateGroups(const std::vector<Model::CoordinateGroup>& groups) = 0;
    };
}

namespace Controller {
    class ApplicationController {
    private:
        View::UserInterface* ui;
        std::vector<Model::CoordinateGroup> coordinateGroups;
        
        void addCoordinateGroup(const Model::Coordinate& cartesian, const Model::PolarCoordinate& polar, const std::string& label);
        void modifyCoordinateGroup(int id, const Model::Coordinate& cartesian, const Model::PolarCoordinate& polar, const std::string& label);
        void deleteCoordinateGroup(int id);
        void viewAllCoordinateGroups();
        void viewCoordinateGroupByLabel(const std::string& label);
        
    public:
        ApplicationController(View::UserInterface* ui) : ui(ui) {}
        
        void createCoordinateGroup();
        void modifyCoordinateGroup();
        void deleteCoordinateGroup();
        void viewAllGroups();
        void viewGroupByLabel();
    };
}