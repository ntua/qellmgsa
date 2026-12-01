#include <string>
#include <vector>
#include <ctime>
#include <iostream>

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
        std::vector<Coordinate> cartesianCoordinates;
        std::vector<PolarCoordinate> polarCoordinates;
    public:
        CoordinateGroup(int id, const std::string& label) : id(id), label(label), timestamp(std::time(nullptr)) {}
        int getId() const { return id; }
        std::string getLabel() const { return label; }
        std::time_t getTimestamp() const { return timestamp; }
        void addCartesianCoordinate(const Coordinate& coord) { cartesianCoordinates.push_back(coord); }
        void addPolarCoordinate(const PolarCoordinate& coord) { polarCoordinates.push_back(coord); }
        // Other methods for modifying and retrieving coordinates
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
        virtual void displaySingleCoordinateGroup(const Model::CoordinateGroup& group) = 0;
    };
}

namespace Controller {
    class CoordinateController {
    private:
        View::UserInterface* ui;
        std::vector<Model::CoordinateGroup> coordinateGroups;
    public:
        CoordinateController(View::UserInterface* ui) : ui(ui) {}
        void createCoordinateGroup();
        void modifyCoordinateGroup();
        void viewAllCoordinateGroups();
        void viewCoordinateGroupByLabel();
        void deleteCoordinateGroup();
    };
}

// your code here