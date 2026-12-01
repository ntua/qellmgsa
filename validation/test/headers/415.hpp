#ifndef DCC_CLASS_DIAGRAM_HPP
#define DCC_CLASS_DIAGRAM_HPP

#include <string>
#include <vector>
// No other standard library includes are strictly necessary for declarations.

// Forward declarations for classes within their respective namespaces
// to handle potential circular dependencies or dependencies on later-defined classes.
namespace Client {
    class ClientCartesianCoordinate;
    class ClientPolarCoordinate;
    class ClientCoordinateGroup;
    class ClientNetworkManager;
    class ClientController;
    class ClientGUI;
}

namespace Server {
    class ServerCartesianCoordinate;
    class ServerPolarCoordinate;
    class ServerCoordinateGroup;
    class ServerCoordinateConverter;
    class ServerDatabaseManager;
    class ServerApplicationService;
    class ServerNetworkHandler;
}

// Client Namespace Classes
namespace Client {

    /**
     * @brief Represents Cartesian coordinates (x, y) on the client side.
     */
    class ClientCartesianCoordinate {
    public:
        ClientCartesianCoordinate(double x = 0.0, double y = 0.0);
        double getX() const;
        void setX(double x);
        double getY() const;
        void setY(double y);
    private:
        double m_x;
        double m_y;
    };

    /**
     * @brief Represents Polar coordinates (r, theta) on the client side.
     */
    class ClientPolarCoordinate {
    public:
        ClientPolarCoordinate(double r = 0.0, double theta = 0.0);
        double getR() const;
        void setR(double r);
        double getTheta() const;
        void setTheta(double theta);
    private:
        double m_r;
        double m_theta;
    };

    /**
     * @brief Represents a Coordinate Group on the client side,
     *        containing both Cartesian and Polar representations,
     *        along with a label, ID, and timestamp.
     */
    class ClientCoordinateGroup {
    public:
        ClientCoordinateGroup(int id = 0, const std::string& label = "",
                              const std::string& timestamp = "",
                              const ClientCartesianCoordinate& cartesian = ClientCartesianCoordinate(),
                              const ClientPolarCoordinate& polar = ClientPolarCoordinate());
        int getId() const;
        void setId(int id);
        const std::string& getLabel() const;
        void setLabel(const std::string& label);
        const std::string& getTimestamp() const;
        void setTimestamp(const std::string& timestamp);
        const ClientCartesianCoordinate& getCartesian() const;
        void setCartesian(const ClientCartesianCoordinate& cartesian);
        const ClientPolarCoordinate& getPolar() const;
        void setPolar(const ClientPolarCoordinate& polar);
    private:
        int m_id;
        std::string m_label;
        std::string m_timestamp;
        ClientCartesianCoordinate m_cartesian;
        ClientPolarCoordinate m_polar;
    };

    /**
     * @brief Manages network communication from the client to the server.
     *        Handles sending requests and receiving responses, typically
     *        in a serialized string format.
     */
    class ClientNetworkManager {
    public:
        ClientNetworkManager(const std::string& serverAddress, int serverPort);
        /**
         * @brief Sends a serialized request to the server and returns the serialized response.
         * @param requestData The request data in a serialized format (e.g., JSON).
         * @return The server's response in a serialized format.
         */
        std::string sendRequest(const std::string& requestData);
    private:
        std::string m_serverAddress;
        int m_serverPort;
    };

    /**
     * @brief Acts as the client-side application logic, mediating between the GUI
     *        and the network manager. It orchestrates client-side operations
     *        and handles data serialization/deserialization for network transfer.
     */
    class ClientController {
    public:
        ClientController(ClientNetworkManager& networkManager);
        
        /**
         * @brief Initiates the creation of a new coordinate group with Cartesian input.
         * @param label A unique label for the group.
         * @param coords The Cartesian coordinates.
         * @return True if creation was successful, false otherwise.
         */
        bool createCoordinateGroup(const std::string& label, const ClientCartesianCoordinate& coords);
        
        /**
         * @brief Initiates the creation of a new coordinate group with Polar input.
         * @param label A unique label for the group.
         * @param coords The Polar coordinates.
         * @return True if creation was successful, false otherwise.
         */
        bool createCoordinateGroup(const std::string& label, const ClientPolarCoordinate& coords);
        
        /**
         * @brief Initiates the modification of an existing coordinate group with Cartesian input.
         * @param id The ID of the group to modify.
         * @param newLabel The new label for the group.
         * @param newCoords The new Cartesian coordinates.
         * @return True if modification was successful, false otherwise.
         */
        bool modifyCoordinateGroup(int id, const std::string& newLabel, const ClientCartesianCoordinate& newCoords);
        
        /**
         * @brief Initiates the modification of an existing coordinate group with Polar input.
         * @param id The ID of the group to modify.
         * @param newLabel The new label for the group.
         * @param newCoords The new Polar coordinates.
         * @return True if modification was successful, false otherwise.
         */
        bool modifyCoordinateGroup(int id, const std::string& newLabel, const ClientPolarCoordinate& newCoords);
        
        /**
         * @brief Initiates the deletion of a coordinate group.
         * @param id The ID of the group to delete.
         * @return True if deletion was successful, false otherwise.
         */
        bool deleteCoordinateGroup(int id);
        
        /**
         * @brief Retrieves all coordinate groups from the server.
         * @return A vector of ClientCoordinateGroup objects.
         */
        std::vector<ClientCoordinateGroup> viewAllCoordinateGroups();
        
        /**
         * @brief Retrieves coordinate groups from the server filtered by label.
         * @param label The label to filter by.
         * @return A vector of ClientCoordinateGroup objects matching the label.
         */
        std::vector<ClientCoordinateGroup> viewCoordinateGroupsByLabel(const std::string& label);

    private:
        ClientNetworkManager& m_networkManager;
        // Helper methods for serialization/deserialization of requests/responses
        std::string serializeRequest(const std::string& action, const std::string& label, const ClientCartesianCoordinate& coords);
        std::string serializeRequest(const std::string& action, const std::string& label, const ClientPolarCoordinate& coords);
        std::string serializeRequest(const std::string& action, int id);
        std::string serializeRequest(const std::string& action, const std::string& label);
        std::vector<ClientCoordinateGroup> deserializeCoordinateGroups(const std::string& responseData);
        ClientCoordinateGroup deserializeCoordinateGroup(const std::string& responseData);
    };

    /**
     * @brief Represents the Graphical User Interface (GUI) on the client side.
     *        It handles user input and displays information, interacting with
     *        the ClientController for application logic.
     */
    class ClientGUI {
    public:
        ClientGUI(ClientController& controller);
        void init(); // Initializes GUI components (buttons, fields, etc.)
        void displayCoordinateGroups(const std::vector<ClientCoordinateGroup>& groups);
        void showErrorMessage(const std::string& message);
        
        // Event handlers for UI actions (conceptual)
        void onAddButtonClicked();
        void onUpdateButtonClicked();
        void onDeleteButtonClicked();
        void onViewAllButtonClicked();
        void onViewByLabelButtonClicked();

        // Methods to retrieve input from GUI fields (conceptual)
        std::string getLabelInput() const;
        ClientCartesianCoordinate getCartesianInput() const;
        ClientPolarCoordinate getPolarInput() const;
        std::string getSelectedCoordinateType() const; // e.g., "Cartesian" or "Polar"
        int getSelectedGroupId() const; // For modify/delete operations
    private:
        ClientController& m_controller;
        // Conceptual UI components (e.g., input fields, display areas)
        // std::string m_labelInputField;
        // std::string m_xInputField;
        // std::string m_yInputField;
        // std::vector<ClientCoordinateGroup> m_displayedGroups;
    };

} // namespace Client

// Server Namespace Classes
namespace Server {

    /**
     * @brief Represents Cartesian coordinates (x, y) on the server side.
     */
    class ServerCartesianCoordinate {
    public:
        ServerCartesianCoordinate(double x = 0.0, double y = 0.0);
        double getX() const;
        void setX(double x);
        double getY() const;
        void setY(double y);
    private:
        double m_x;
        double m_y;
    };

    /**
     * @brief Represents Polar coordinates (r, theta) on the server side.
     */
    class ServerPolarCoordinate {
    public:
        ServerPolarCoordinate(double r = 0.0, double theta = 0.0);
        double getR() const;
        void setR(double r);
        double getTheta() const;
        void setTheta(double theta);
    private:
        double m_r;
        double m_theta;
    };

    /**
     * @brief Represents a Coordinate Group on the server side,
     *        matching the database schema, containing both Cartesian
     *        and Polar representations, along with a label, ID, and timestamp.
     */
    class ServerCoordinateGroup {
    public:
        ServerCoordinateGroup(int id = 0, const std::string& label = "",
                              const std::string& timestamp = "",
                              const ServerCartesianCoordinate& cartesian = ServerCartesianCoordinate(),
                              const ServerPolarCoordinate& polar = ServerPolarCoordinate());
        int getId() const;
        void setId(int id);
        const std::string& getLabel() const;
        void setLabel(const std::string& label);
        const std::string& getTimestamp() const;
        void setTimestamp(const std::string& timestamp);
        const ServerCartesianCoordinate& getCartesian() const;
        void setCartesian(const ServerCartesianCoordinate& cartesian);
        const ServerPolarCoordinate& getPolar() const;
        void setPolar(const ServerPolarCoordinate& polar);
    private:
        int m_id;
        std::string m_label;
        std::string m_timestamp;
        ServerCartesianCoordinate m_cartesian;
        ServerPolarCoordinate m_polar;
    };

    /**
     * @brief Provides functionality to convert between Cartesian and Polar coordinate formats.
     */
    class ServerCoordinateConverter {
    public:
        ServerPolarCoordinate convertCartesianToPolar(const ServerCartesianCoordinate& cartesian);
        ServerCartesianCoordinate convertPolarToCartesian(const ServerPolarCoordinate& polar);
    };

    /**
     * @brief Manages all interactions with the MySQL database for Coordinate Groups.
     */
    class ServerDatabaseManager {
    public:
        ServerDatabaseManager(const std::string& dbHost, const std::string& dbUser,
                              const std::string& dbPassword, const std::string& dbName);
        bool connect();
        void disconnect();
        /**
         * @brief Inserts a new coordinate group into the database.
         * @param group The ServerCoordinateGroup object to insert.
         * @return The auto-generated ID of the newly inserted group, or -1 on failure.
         */
        int insertCoordinateGroup(const ServerCoordinateGroup& group);
        /**
         * @brief Updates an existing coordinate group in the database.
         * @param group The ServerCoordinateGroup object with updated data.
         * @return True if update was successful, false otherwise.
         */
        bool updateCoordinateGroup(const ServerCoordinateGroup& group);
        /**
         * @brief Deletes a coordinate group from the database by its ID.
         * @param id The ID of the group to delete.
         * @return True if deletion was successful, false otherwise.
         */
        bool deleteCoordinateGroup(int id);
        /**
         * @brief Retrieves all coordinate groups from the database.
         * @return A vector of all ServerCoordinateGroup objects.
         */
        std::vector<ServerCoordinateGroup> getAllCoordinateGroups();
        /**
         * @brief Retrieves coordinate groups from the database filtered by label.
         * @param label The label to filter by.
         * @return A vector of ServerCoordinateGroup objects matching the label.
         */
        std::vector<ServerCoordinateGroup> getCoordinateGroupsByLabel(const std::string& label);
    private:
        std::string m_dbHost;
        std::string m_dbUser;
        std::string m_dbPassword;
        std::string m_dbName;
        // Conceptual database connection handle (e.g., a pointer to a DB API object)
        // void* m_dbConnection;
    };

    /**
     * @brief Implements the core business logic of the Dummy Coordinate Converter application
     *        on the server side. It orchestrates operations using the converter and database manager.
     */
    class ServerApplicationService {
    public:
        ServerApplicationService(ServerCoordinateConverter& converter, ServerDatabaseManager& dbManager);
        
        /**
         * @brief Creates a new coordinate group, converting coordinates if necessary, and stores it.
         * @param label A unique label.
         * @param coords The Cartesian coordinates.
         * @return The newly created ServerCoordinateGroup, or an empty/invalid one on failure.
         */
        ServerCoordinateGroup createGroup(const std::string& label, const ServerCartesianCoordinate& coords);
        
        /**
         * @brief Creates a new coordinate group, converting coordinates if necessary, and stores it.
         * @param label A unique label.
         * @param coords The Polar coordinates.
         * @return The newly created ServerCoordinateGroup, or an empty/invalid one on failure.
         */
        ServerCoordinateGroup createGroup(const std::string& label, const ServerPolarCoordinate& coords);
        
        /**
         * @brief Modifies an existing coordinate group, converting coordinates if necessary, and updates it.
         * @param id The ID of the group to modify.
         * @param newLabel The new label.
         * @param newCoords The new Cartesian coordinates.
         * @return The modified ServerCoordinateGroup, or an empty/invalid one on failure.
         */
        ServerCoordinateGroup modifyGroup(int id, const std::string& newLabel, const ServerCartesianCoordinate& newCoords);
        
        /**
         * @brief Modifies an existing coordinate group, converting coordinates if necessary, and updates it.
         * @param id The ID of the group to modify.
         * @param newLabel The new label.
         * @param newCoords The new Polar coordinates.
         * @return The modified ServerCoordinateGroup, or an empty/invalid one on failure.
         */
        ServerCoordinateGroup modifyGroup(int id, const std::string& newLabel, const ServerPolarCoordinate& newCoords);
        
        /**
         * @brief Deletes a coordinate group by its ID.
         * @param id The ID of the group to delete.
         * @return True if deletion was successful, false otherwise.
         */
        bool deleteGroup(int id);
        
        /**
         * @brief Retrieves all coordinate groups.
         * @return A vector of all ServerCoordinateGroup objects.
         */
        std::vector<ServerCoordinateGroup> retrieveAllGroups();
        
        /**
         * @brief Retrieves coordinate groups filtered by label.
         * @param label The label to filter by.
         * @return A vector of ServerCoordinateGroup objects matching the label.
         */
        std::vector<ServerCoordinateGroup> retrieveGroupsByLabel(const std::string& label);
    private:
        ServerCoordinateConverter& m_converter;
        ServerDatabaseManager& m_dbManager;
    };

    /**
     * @brief Manages network communication on the server side, listening for
     *        client requests, parsing them, and sending responses.
     */
    class ServerNetworkHandler {
    public:
        ServerNetworkHandler(ServerApplicationService& service, int port);
        void startListening();
        void stopListening();
        /**
         * @brief Processes an incoming serialized client request and generates a serialized response.
         * @param requestData The client's request in a serialized format.
         * @return The server's response in a serialized format.
         */
        std::string handleClientRequest(const std::string& requestData);
    private:
        ServerApplicationService& m_service;
        int m_port;
        // Conceptual network listening socket/thread management
        // bool m_listening;
        // Helper methods for request parsing and response serialization
        // e.g., std::string parseRequestType(const std::string& requestData);
        // e.g., ServerCartesianCoordinate deserializeCartesian(const std::string& requestData);
        // e.g., std::string serializeCoordinateGroup(const ServerCoordinateGroup& group);
    };

} // namespace Server

#endif // DCC_CLASS_DIAGRAM_HPP