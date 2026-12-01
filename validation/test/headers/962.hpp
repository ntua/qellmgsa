#ifndef DCC_CLASS_DIAGRAM_H
#define DCC_CLASS_DIAGRAM_H

#include <string>
#include <vector>
#include <memory>

// Forward declarations to resolve cross-namespace dependencies
namespace Model { class CoordinateGroup; }
namespace View { class CoordinateView; }
namespace Controller { class CoordinateController; }

// ===================== NAMESPACE: Model =====================
namespace Model {

class CoordinateGroup {
public:
    int id;
    std::string label;
    double cartesianX;
    double cartesianY;
    double polarR;
    double polarTheta;
    std::string timestamp;

    CoordinateGroup();
    ~CoordinateGroup();

    // Conversion methods
    void convertCartesianToPolar();
    void convertPolarToCartesian();

    // Getters and setters
    int getId() const;
    void setId(int id);
    std::string getLabel() const;
    void setLabel(const std::string& label);
    double getCartesianX() const;
    void setCartesianX(double x);
    double getCartesianY() const;
    void setCartesianY(double y);
    double getPolarR() const;
    void setPolarR(double r);
    double getPolarTheta() const;
    void setPolarTheta(double theta);
    std::string getTimestamp() const;
    void setTimestamp(const std::string& timestamp);
};

class DatabaseManager {
public:
    static DatabaseManager* getInstance();

    bool connect();
    void disconnect();

    // CRUD operations
    int insertCoordinateGroup(const CoordinateGroup& group);
    std::vector<CoordinateGroup> selectByLabel(const std::string& label) const;
    std::vector<CoordinateGroup> selectAll() const;
    bool updateCoordinateGroup(const CoordinateGroup& group);
    bool deleteCoordinateGroup(int id);

private:
    DatabaseManager();
    ~DatabaseManager();
    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;

    class Impl;
    std::unique_ptr<Impl> pimpl;
};

} // namespace Model

// ===================== NAMESPACE: View =====================
namespace View {

class CoordinateView {
public:
    CoordinateView();
    ~CoordinateView();

    // UI interaction methods
    void showMainMenu();
    int getMainMenuChoice() const;

    // Input methods
    std::string promptForLabel() const;
    double promptForCartesianX() const;
    double promptForCartesianY() const;
    double promptForPolarR() const;
    double promptForPolarTheta() const;

    // Output methods
    void displayCoordinateGroup(const Model::CoordinateGroup& group) const;
    void displayCoordinateGroups(const std::vector<Model::CoordinateGroup>& groups) const;
    void displayMessage(const std::string& message) const;

    // Selection methods
    int promptForGroupId() const;
};

} // namespace View

// ===================== NAMESPACE: Controller =====================
namespace Controller {

class CoordinateController {
public:
    CoordinateController();
    ~CoordinateController();

    void run();

private:
    // Dependencies
    std::unique_ptr<Model::DatabaseManager> databaseManager;
    std::unique_ptr<View::CoordinateView> view;

    // Helper methods
    void handleCreateGroup();
    void handleRetrieveGroups();
    void handleModifyGroup();
    void handleDeleteGroup();

    // Internal helpers
    Model::CoordinateGroup createCartesianGroupFromInput();
    Model::CoordinateGroup createPolarGroupFromInput();
};

} // namespace Controller

#endif // DCC_CLASS_DIAGRAM_H