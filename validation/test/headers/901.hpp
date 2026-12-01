#ifndef DCC_CLASS_DIAGRAM_H
#define DCC_CLASS_DIAGRAM_H

#include <string>
#include <vector>
#include <memory>

// Forward declarations to resolve cross-namespace dependencies
namespace Data {
    class CoordinateGroupEntity;
}
namespace Business {
    class CoordinateGroupService;
}
namespace Presentation {
    class DccController;
}

// ===================== DATA LAYER =====================
namespace Data {

    // Entity representing a coordinate group stored in the database
    class CoordinateGroupEntity {
    public:
        int id;
        std::string label;
        double cartesianX;
        double cartesianY;
        double polarR;
        double polarTheta;
        std::string timestamp;

        CoordinateGroupEntity();
        ~CoordinateGroupEntity();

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

    // Repository interface for database operations
    class CoordinateGroupRepository {
    public:
        virtual ~CoordinateGroupRepository() = default;

        // CRUD operations
        virtual void insert(const CoordinateGroupEntity& entity) = 0;
        virtual void update(const CoordinateGroupEntity& entity) = 0;
        virtual void remove(int id) = 0;
        virtual CoordinateGroupEntity* findById(int id) = 0;
        virtual std::vector<CoordinateGroupEntity*> findAll() = 0;
        virtual std::vector<CoordinateGroupEntity*> findByLabel(const std::string& label) = 0;
    };

}

// ===================== BUSINESS LAYER =====================
namespace Business {

    // Value object representing a coordinate group (business-level abstraction)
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
        void convertToCartesian();
        void convertToPolar();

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

    // Service class for coordinate group operations
    class CoordinateGroupService {
    public:
        CoordinateGroupService();
        ~CoordinateGroupService();

        // Dependency injection
        void setRepository(Data::CoordinateGroupRepository* repository);

        // Business operations
        CoordinateGroup create(const std::string& label, double x, double y);
        CoordinateGroup create(const std::string& label, double r, double theta);

        void save(CoordinateGroup& group);
        void update(CoordinateGroup& group);
        void remove(int id);

        CoordinateGroup* findById(int id);
        std::vector<CoordinateGroup> findAll();
        std::vector<CoordinateGroup> findByLabel(const std::string& label);

    private:
        Data::CoordinateGroupRepository* repository;
    };

}

// ===================== PRESENTATION LAYER =====================
namespace Presentation {

    // Controller class to handle user interactions
    class DccController {
    public:
        DccController();
        ~DccController();

        // Dependency injection
        void setService(Business::CoordinateGroupService* service);

        // UI event handlers (method signatures only)
        void onCreateCartesian(const std::string& label, double x, double y);
        void onCreatePolar(const std::string& label, double r, double theta);
        void onSave(int id, const std::string& label, double x, double y);
        void onUpdateCartesian(int id, const std::string& label, double x, double y);
        void onUpdatePolar(int id, const std::string& label, double r, double theta);
        void onDelete(int id);

        Business::CoordinateGroup* getCoordinateGroupById(int id);
        std::vector<Business::CoordinateGroup> getAllCoordinateGroups();
        std::vector<Business::CoordinateGroup> searchByLabel(const std::string& label);

    private:
        Business::CoordinateGroupService* service;
    };

    // UI view class (placeholder for Swing components)
    class DccView {
    public:
        DccView();
        ~DccView();

        // Methods to interact with UI components
        void showCoordinateGroups(const std::vector<Business::CoordinateGroup>& groups);
        Business::CoordinateGroup getSelectedCoordinateGroup();
        void showErrorMessage(const std::string& message);
        void showSuccessMessage(const std::string& message);

        // Input getters
        std::string getLabelInput();
        double getCartesianXInput();
        double getCartesianYInput();
        double getPolarRInput();
        double getPolarThetaInput();

        // Output setters
        void setCartesianInputs(double x, double y);
        void setPolarInputs(double r, double theta);

    private:
        // Placeholder for actual Swing components
    };

}

#endif // DCC_CLASS_DIAGRAM_H