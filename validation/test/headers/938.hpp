#ifndef DCC_CLASS_DIAGRAM_H
#define DCC_CLASS_DIAGRAM_H

#include <string>
#include <vector>
#include <memory>

// Forward declarations for cross-namespace dependencies
namespace Server {
    class CoordinateGroup;
    class DatabaseManager;
}

namespace Client {
    // ==================== CLIENT SIDE CLASSES ====================
    
    class MainFrame;
    class CoordinatePanel;
    class CoordinateGroupView;
    class CoordinateForm;

    // Base class for coordinate representation (abstract)
    class Coordinate {
    public:
        virtual ~Coordinate() = default;
        virtual std::string toString() const = 0;
    };

    // Cartesian coordinate representation
    class CartesianCoordinate : public Coordinate {
    private:
        double x;
        double y;
    public:
        CartesianCoordinate(double xVal, double yVal);
        std::string toString() const override;
        double getX() const;
        double getY() const;
    };

    // Polar coordinate representation
    class PolarCoordinate : public Coordinate {
    private:
        double r;
        double theta; // in radians
    public:
        PolarCoordinate(double rVal, double thetaVal);
        std::string toString() const override;
        double getR() const;
        double getTheta() const;
    };

    // Coordinate converter (client-side logic for conversion)
    class ClientCoordinateConverter {
    public:
        static std::unique_ptr<PolarCoordinate> cartesianToPolar(const CartesianCoordinate& cart);
        static std::unique_ptr<CartesianCoordinate> polarToCartesian(const PolarCoordinate& pol);
    };

    // DTO for coordinate group (data transfer object between client and server)
    class CoordinateGroupDTO {
    private:
        int id;
        std::string label;
        std::string timestamp;
        std::unique_ptr<CartesianCoordinate> cartesian;
        std::unique_ptr<PolarCoordinate> polar;
    public:
        CoordinateGroupDTO();
        int getId() const;
        void setId(int idVal);
        std::string getLabel() const;
        void setLabel(const std::string& labelVal);
        std::string getTimestamp() const;
        void setTimestamp(const std::string& timestampVal);
        CartesianCoordinate* getCartesian();
        PolarCoordinate* getPolar();
        void setCartesian(std::unique_ptr<CartesianCoordinate> cart);
        void setPolar(std::unique_ptr<PolarCoordinate> pol);
    };

    // Request/Response wrapper for communication
    class CommunicationRequest {
    private:
        std::string operation; // "CREATE", "RETRIEVE_BY_LABEL", "RETRIEVE_ALL", "UPDATE", "DELETE"
        std::unique_ptr<CoordinateGroupDTO> data;
        std::string label; // for retrieval by label
    public:
        CommunicationRequest(const std::string& op);
        void setData(std::unique_ptr<CoordinateGroupDTO> dto);
        void setLabel(const std::string& lbl);
        const std::string& getOperation() const;
        CoordinateGroupDTO* getData();
        const std::string& getLabel() const;
    };

    class CommunicationResponse {
    private:
        bool success;
        std::string message;
        std::vector<std::unique_ptr<CoordinateGroupDTO>> results; // for retrieval operations
    public:
        CommunicationResponse(bool isSuccess, const std::string& msg);
        void addResult(std::unique_ptr<CoordinateGroupDTO> dto);
        bool isSuccess() const;
        const std::string& getMessage() const;
        const std::vector<std::unique_ptr<CoordinateGroupDTO>>& getResults() const;
    };

    // Client-side service facade
    class ClientServiceFacade {
    private:
        std::unique_ptr<MainFrame> mainFrame;
    public:
        ClientServiceFacade();
        void initializeUI();
        CommunicationResponse createCoordinateGroup(const CoordinateGroupDTO& dto);
        CommunicationResponse retrieveByLabel(const std::string& label);
        CommunicationResponse retrieveAll();
        CommunicationResponse updateCoordinateGroup(const CoordinateGroupDTO& dto);
        CommunicationResponse deleteCoordinateGroup(int id);
    };

    // UI classes
    class MainFrame {
    private:
        std::unique_ptr<CoordinatePanel> coordinatePanel;
    public:
        MainFrame();
        void show();
    };

    class CoordinatePanel {
    private:
        std::unique_ptr<CoordinateForm> form;
        std::vector<std::unique_ptr<CoordinateGroupView>> views;
    public:
        CoordinatePanel();
        void displayGroup(const CoordinateGroupDTO& dto);
        void displayAllGroups(const std::vector<std::unique_ptr<CoordinateGroupDTO>>& dtos);
    };

    class CoordinateGroupView {
    private:
        std::unique_ptr<CoordinateGroupDTO> dto;
    public:
        CoordinateGroupView(const CoordinateGroupDTO& dto);
        void display();
    };

    class CoordinateForm {
    private:
        std::string label;
        bool isCartesianInput;
        double x, y, r, theta;
    public:
        CoordinateForm();
        void setCartesianInput(double xVal, double yVal);
        void setPolarInput(double rVal, double thetaVal);
        std::string getLabel() const;
        bool isCartesianInputType() const;
        double getX() const;
        double getY() const;
        double getR() const;
        double getTheta() const;
    };

    // ==================== SERVER SIDE CLASSES ====================
    
    class ServerServiceFacade;

    // Coordinate group entity (database representation)
    class ServerCoordinateGroup {
    private:
        int id;
        std::string label;
        std::string timestamp;
        double x;
        double y;
        double r;
        double theta;
    public:
        ServerCoordinateGroup();
        int getId() const;
        void setId(int idVal);
        std::string getLabel() const;
        void setLabel(const std::string& labelVal);
        std::string getTimestamp() const;
        void setTimestamp(const std::string& timestampVal);
        double getX() const;
        double getY() const;
        double getR() const;
        double getTheta() const;
        void setCartesian(double xVal, double yVal);
        void setPolar(double rVal, double thetaVal);
    };

    // Database access layer
    class ServerDatabaseManager {
    private:
        // In real implementation, would hold connection handle
    public:
        ServerDatabaseManager();
        bool insertCoordinateGroup(const ServerCoordinateGroup& group);
        std::vector<ServerCoordinateGroup> selectByLabel(const std::string& label) const;
        std::vector<ServerCoordinateGroup> selectAll() const;
        bool updateCoordinateGroup(const ServerCoordinateGroup& group);
        bool deleteCoordinateGroup(int id);
    };

    // Server-side converter (mirrors client logic)
    class ServerCoordinateConverter {
    public:
        static void cartesianToPolar(double x, double y, double& r, double& theta);
        static void polarToCartesian(double r, double theta, double& x, double& y);
    };

    // Server-side service facade
    class ServerServiceFacade {
    private:
        std::unique_ptr<ServerDatabaseManager> dbManager;
    public:
        ServerServiceFacade();
        bool createCoordinateGroup(const CoordinateGroupDTO& dto);
        std::vector<ServerCoordinateGroup> retrieveByLabel(const std::string& label) const;
        std::vector<ServerCoordinateGroup> retrieveAll() const;
        bool updateCoordinateGroup(const CoordinateGroupDTO& dto);
        bool deleteCoordinateGroup(int id);
    };

}

#endif // DCC_CLASS_DIAGRAM_H