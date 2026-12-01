#ifndef DCC_ARCHITECTURE_H
#define DCC_ARCHITECTURE_H

#include <string>
#include <vector>
#include <memory>
#include <cstdint>

// Forward declarations for cross-namespace dependencies
namespace DccFrontend {
    class CoordinateGroupView;
}

namespace DccCoordination {
    class CartesianCoordinate;
    class PolarCoordinate;
    class CoordinateGroup;
}

namespace DccPersistence {
    class DatabaseConnection;
    class CoordinateGroupRepository;
}

namespace DccCoordination {

// CartesianCoordinate: represents (x, y)
class CartesianCoordinate {
public:
    double x;
    double y;

    CartesianCoordinate(double xVal, double yVal);
    std::string toString() const;
};

// PolarCoordinate: represents (r, theta) where theta is in radians
class PolarCoordinate {
public:
    double r;
    double theta;

    PolarCoordinate(double rVal, double thetaVal);
    std::string toString() const;
};

// CoordinateGroup: encapsulates a pair of Cartesian and Polar coordinates, label, timestamp
class CoordinateGroup {
public:
    int64_t id;
    std::string label;
    std::time_t timestamp;
    CartesianCoordinate cartesian;
    PolarCoordinate polar;

    CoordinateGroup(int64_t idVal,
                    const std::string& labelVal,
                    std::time_t timestampVal,
                    const CartesianCoordinate& cart,
                    const PolarCoordinate& pol);
    CoordinateGroup(const std::string& labelVal,
                    const CartesianCoordinate& cart,
                    const PolarCoordinate& pol);
    CoordinateGroup(const std::string& labelVal,
                    const PolarCoordinate& pol);

    void updateCartesian(const CartesianCoordinate& cart);
    void updatePolar(const PolarCoordinate& pol);
    std::string toString() const;
};

// CoordinateConverter: handles conversion between Cartesian and Polar
class CoordinateConverter {
public:
    static PolarCoordinate cartesianToPolar(const CartesianCoordinate& cart);
    static CartesianCoordinate polarToCartesian(const PolarCoordinate& pol);
};

} // namespace DccCoordination

namespace DccPersistence {

// DatabaseConnection: manages MySQL connection
class DatabaseConnection {
public:
    static std::unique_ptr<DatabaseConnection> create();
    bool connect(const std::string& host,
                 const std::string& user,
                 const std::string& password,
                 const std::string& database);
    bool execute(const std::string& query);
    // For simplicity, return raw result placeholder
    class ResultSet; // forward declaration only
};

// CoordinateGroupRepository: handles CRUD operations for CoordinateGroup entities
class CoordinateGroupRepository {
public:
    explicit CoordinateGroupRepository(DatabaseConnection& conn);
    
    int64_t insert(const DccCoordination::CoordinateGroup& group);
    std::vector<DccCoordination::CoordinateGroup> findByLabel(const std::string& label) const;
    std::vector<DccCoordination::CoordinateGroup> findAll() const;
    bool update(const DccCoordination::CoordinateGroup& group);
    bool remove(int64_t id);

private:
    DatabaseConnection& connection_;
};

} // namespace DccPersistence

namespace DccFrontend {

// CoordinateGroupView: Swing-like UI component (simulated in C++ for architecture)
class CoordinateGroupView {
public:
    // Input methods
    virtual void showCartesianInputForm() = 0;
    virtual void showPolarInputForm() = 0;

    // Display methods
    virtual void displayCoordinateGroups(const std::vector<DccCoordination::CoordinateGroup>& groups) = 0;
    virtual void displaySingleGroup(const DccCoordination::CoordinateGroup& group) = 0;

    // Interaction methods
    virtual std::string promptForLabel() = 0;
    virtual int64_t promptForGroupIdToEditOrDelete() = 0;

    // Notification
    virtual void showErrorMessage(const std::string& message) = 0;
    virtual void showSuccessMessage(const std::string& message) = 0;

    // Navigation
    virtual void showMainMenu() = 0;
    virtual ~CoordinateGroupView() = default;
};

// ClientCoordinateConverter: UI-facing converter that uses Coordination layer
class ClientCoordinateConverter {
public:
    DccCoordination::CartesianCoordinate getCartesianFromUI();
    DccCoordination::PolarCoordinate getPolarFromUI();

private:
    std::shared_ptr<CoordinateGroupView> view_;
};

} // namespace DccFrontend

#endif // DCC_ARCHITECTURE_H