#ifndef DCC_CLASS_DIAGRAM_H
#define DCC_CLASS_DIAGRAM_H

#include <string>
#include <vector>
#include <memory>

// Forward declarations to resolve cross-namespace dependencies
namespace Model { class CoordinateGroup; }
namespace View { class CoordinateView; }
namespace Controller { class CoordinateController; }

// ==================== MODEL NAMESPACE ====================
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
    void setId(int value);
    std::string getLabel() const;
    void setLabel(const std::string& value);
    double getCartesianX() const;
    void setCartesianX(double value);
    double getCartesianY() const;
    void setCartesianY(double value);
    double getPolarR() const;
    void setPolarR(double value);
    double getPolarTheta() const;
    void setPolarTheta(double value);
    std::string getTimestamp() const;
    void setTimestamp(const std::string& value);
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

    void* connectionHandle; // Placeholder for MySQL connection handle
};

} // namespace Model

// ==================== VIEW NAMESPACE ====================
namespace View {

class CoordinateView {
public:
    CoordinateView();
    ~CoordinateView();

    // UI interaction methods
    void showMainMenu();
    int getMainMenuChoice() const;
    
    // Input methods for coordinate data
    void showCoordinateGroup(const Model::CoordinateGroup& group) const;
    void showCoordinateGroups(const std::vector<Model::CoordinateGroup>& groups) const;
    
    // Input prompts
    int promptForId() const;
    std::string promptForLabel() const;
    double promptForCartesianX() const;
    double promptForCartesianY() const;
    double promptForPolarR() const;
    double promptForPolarTheta() const;
    
    std::string promptForConversionType() const; // "cartesian" or "polar"
    std::string promptForOperationType() const; // "create", "view", "modify", "delete"
    
    void showMessage(const std::string& message) const;
    void showError(const std::string& errorMessage) const;

private:
    // Helper methods
    void displayCoordinateGroupHeader() const;
};

} // namespace View

// ==================== CONTROLLER NAMESPACE ====================
namespace Controller {

class CoordinateController {
public:
    CoordinateController();
    ~CoordinateController();

    void runApplication();

private:
    // Methods for each operation
    void createCoordinateGroup();
    void viewCoordinateGroups();
    void modifyCoordinateGroup();
    void deleteCoordinateGroup();

    // Helper methods
    Model::CoordinateGroup createCartesianGroupFromInput();
    Model::CoordinateGroup createPolarGroupFromInput();

    // Dependencies
    std::unique_ptr<Model::DatabaseManager> databaseManager_;
    std::unique_ptr<View::CoordinateView> view_;
};

} // namespace Controller

#endif // DCC_CLASS_DIAGRAM_H