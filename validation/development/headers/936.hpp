#include <string>
#include <vector>
#include <memory>

namespace Client {
    // Forward declarations for Server classes used in interfaces
    class ServerCoordinateGroup;
    class ServerDatabaseManager;

    // DTO for coordinate group (data transfer object between client and server)
    class ClientCoordinateGroupDTO {
    public:
        int id;
        std::string label;
        double cartesianX;
        double cartesianY;
        double polarR;
        double polarTheta;
        std::string timestamp;

        ClientCoordinateGroupDTO();
        ~ClientCoordinateGroupDTO();
    };

    // UI controller for coordinate group operations
    class ClientUIController {
    public:
        void createCoordinateGroup(bool isCartesianInput, double val1, double val2, const std::string& label);
        void retrieveByLabel(const std::string& label);
        void retrieveAll();
        void modifyCoordinateGroup(int id, const std::string& newLabel, bool isCartesianInput, double val1, double val2);
        void deleteCoordinateGroup(int id);

        ClientUIController();
        ~ClientUIController();

    private:
        std::vector<ClientCoordinateGroupDTO> displayList;
        ClientCoordinateConverter* converter; // owned
    };

    // Coordinate conversion logic on client side (for UI preview)
    class ClientCoordinateConverter {
    public:
        void cartesianToPolar(double x, double y, double& r, double& theta);
        void polarToCartesian(double r, double theta, double& x, double& y);

        ClientCoordinateConverter();
        ~ClientCoordinateConverter();
    };

    // GUI component using Swing-like abstraction (Java Swing not implemented in C++)
    class ClientCoordinateGroupForm {
    public:
        void showCreateForm();
        void showEditForm(ClientCoordinateGroupDTO& dto);
        void showViewAllForm(const std::vector<ClientCoordinateGroupDTO>& dtos);
        void showSearchResults(const std::vector<ClientCoordinateGroupDTO>& dtos);

        ClientCoordinateGroupForm();
        ~ClientCoordinateGroupForm();

    private:
        ClientUIController* controller; // non-owning pointer
    };
}

namespace Server {
    // Forward declarations for Client classes used in callbacks (if needed)
    class ClientCoordinateGroupDTO;

    // Core domain model for coordinate group
    class ServerCoordinateGroup {
    public:
        int id;
        std::string label;
        double cartesianX;
        double cartesianY;
        double polarR;
        double polarTheta;
        std::string timestamp;

        ServerCoordinateGroup();
        ~ServerCoordinateGroup();

        void convertCartesianToPolar();
        void convertPolarToCartesian();
    };

    // Database access layer
    class ServerDatabaseManager {
    public:
        bool insertCoordinateGroup(const ServerCoordinateGroup& group);
        std::vector<ServerCoordinateGroup> selectByLabel(const std::string& label);
        std::vector<ServerCoordinateGroup> selectAll();
        bool updateCoordinateGroup(const ServerCoordinateGroup& group);
        bool deleteCoordinateGroup(int id);

        ServerDatabaseManager();
        ~ServerDatabaseManager();

    private:
        bool connect();
        void disconnect();
    };

    // Business logic controller for coordinate group operations
    class ServerCoordinateGroupService {
    public:
        int createCoordinateGroup(const std::string& label, bool isCartesianInput, double val1, double val2);
        std::vector<ServerCoordinateGroup> retrieveByLabel(const std::string& label);
        std::vector<ServerCoordinateGroup> retrieveAll();
        bool modifyCoordinateGroup(int id, const std::string& newLabel, bool isCartesianInput, double val1, double val2);
        bool deleteCoordinateGroup(int id);

        ServerCoordinateGroupService();
        ~ServerCoordinateGroupService();

    private:
        ServerDatabaseManager* dbManager; // owned
        ServerCoordinateConverter* converter; // owned
    };

    // Coordinate conversion logic on server side (for domain consistency)
    class ServerCoordinateConverter {
    public:
        void cartesianToPolar(double x, double y, double& r, double& theta);
        void polarToCartesian(double r, double theta, double& x, double& y);

        ServerCoordinateConverter();
        ~ServerCoordinateConverter();
    };

    // Entry point for client-server communication (e.g., RPC handler)
    class ServerRequestHandler {
    public:
        std::vector<Client::ClientCoordinateGroupDTO> handleCreate(bool isCartesianInput, double val1, double val2, const std::string& label);
        std::vector<Client::ClientCoordinateGroupDTO> handleRetrieveByLabel(const std::string& label);
        std::vector<Client::ClientCoordinateGroupDTO> handleRetrieveAll();
        std::vector<Client::ClientCoordinateGroupDTO> handleModify(int id, const std::string& newLabel, bool isCartesianInput, double val1, double val2);
        bool handleDelete(int id);

        ServerRequestHandler();
        ~ServerRequestHandler();

    private:
        ServerCoordinateGroupService* service; // owned
    };
}