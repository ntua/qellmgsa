#include <string>
#include <vector>
#include <ctime>
#include <memory>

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
        std::unique_ptr<Coordinate> cartesianCoordinates;
        std::unique_ptr<PolarCoordinate> polarCoordinates;
    public:
        CoordinateGroup(int id, const std::string& label, double x = 0, double y = 0)
            : id(id), label(label), timestamp(std::time(nullptr)), cartesianCoordinates(new Coordinate(x, y)) {}
        
        void setPolarCoordinates(double r, double theta) {
            polarCoordinates.reset(new PolarCoordinate(r, theta));
        }

        int getId() const { return id; }
        std::string getLabel() const { return label; }
        Coordinate& getCartesianCoordinates() const { return *cartesianCoordinates; }
        PolarCoordinate& getPolarCoordinates() const { return *polarCoordinates; }
    };
}

namespace View {
    class UserInterface {
    public:
        virtual void displayMessage(const std::string& message) = 0;
        virtual int getUserInput() = 0;
        virtual void displayCoordinateGroup(const Model::CoordinateGroup& group) = 0;
        virtual void displayAllCoordinateGroups(const std::vector<Model::CoordinateGroup>& groups) = 0;
    };
}

namespace Controller {
    class CoordinateController {
    private:
        std::unique_ptr<View::UserInterface> ui;
        // Assuming a simple in-memory storage for demonstration purposes
        std::vector<Model::CoordinateGroup> coordinateGroups;
        int nextId = 0;

        void addCoordinateGroup(const std::string& label, double x, double y) {
            coordinateGroups.emplace_back(nextId++, label, x, y);
        }

        void updateCoordinateGroup(int id, const std::string& label, double x, double y) {
            for (auto& group : coordinateGroups) {
                if (group.getId() == id) {
                    group = Model::CoordinateGroup(id, label, x, y);
                    break;
                }
            }
        }

        void deleteCoordinateGroup(int id) {
            coordinateGroups.erase(std::remove_if(coordinateGroups.begin(), coordinateGroups.end(), [id](const Model::CoordinateGroup& group){ return group.getId() == id; }), coordinateGroups.end());
        }

    public:
        CoordinateController(View::UserInterface* ui) : ui(ui) {}

        void createCoordinateGroup(const std::string& label, double x, double y) {
            addCoordinateGroup(label, x, y);
            ui->displayMessage("Coordinate group created successfully.");
        }

        void modifyCoordinateGroup(int id, const std::string& label, double x, double y) {
            updateCoordinateGroup(id, label, x, y);
            ui->displayMessage("Coordinate group updated successfully.");
        }

        void viewAllCoordinateGroups() {
            ui->displayAllCoordinateGroups(coordinateGroups);
        }

        void viewCoordinateGroupById(int id) {
            for (const auto& group : coordinateGroups) {
                if (group.getId() == id) {
                    ui->displayCoordinateGroup(group);
                    return;
                }
            }
            ui->displayMessage("No coordinate group found with the given ID.");
        }

        void deleteCoordinateGroupById(int id) {
            deleteCoordinateGroup(id);
            ui->displayMessage("Coordinate group deleted successfully.");
        }
    };
}