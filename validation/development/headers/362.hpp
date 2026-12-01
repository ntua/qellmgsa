#ifndef DCC_APPLICATION_CLASSES_HPP
#define DCC_APPLICATION_CLASSES_HPP

#include <string>
#include <vector>
#include <memory> // Required for std::unique_ptr

// Forward declarations for cross-namespace dependencies
// Data namespace classes
namespace Data {
    class DataCoordinateGroup;
    class DataRepository;
}

// Business namespace classes
namespace Business {
    class BusinessCartesianCoordinate;
    class BusinessPolarCoordinate;
    class BusinessCoordinateGroup;
    class BusinessService;
}

// Presentation namespace classes
namespace Presentation {
    class PresentationCoordinateGroupDTO;
    class PresentationController;
}

// --- Data Tier ---
namespace Data {

    /**
     * @brief Represents a coordinate group as stored in the MySQL database.
     *        This class directly maps to the database table structure.
     */
    class DataCoordinateGroup {
    public:
        int id;                 ///< Unique auto-generated identifier (integer)
        std::string label;      ///< User-defined string label for identification
        std::string timestamp;  ///< Automatically assigned timestamp (e.g., ISO 8601 string)
        double cartesianX;      ///< Cartesian X coordinate value
        double cartesianY;      ///< Cartesian Y coordinate value
        double polarR;          ///< Polar R coordinate value (radius)
        double polarTheta;      ///< Polar Theta coordinate value (angle)

        // Constructors
        DataCoordinateGroup();
        DataCoordinateGroup(int id, const std::string& label, const std::string& timestamp,
                            double cartesianX, double cartesianY, double polarR, double polarTheta);
    };

    /**
     * @brief Manages persistent storage operations for DataCoordinateGroup objects
     *        with a MySQL database. This class abstracts database interactions.
     */
    class DataRepository {
    public:
        // Methods for CRUD (Create, Retrieve, Update, Delete) operations
        int save(const DataCoordinateGroup& group);
        std::unique_ptr<DataCoordinateGroup> retrieveById(int id);
        std::vector<std::unique_ptr<DataCoordinateGroup>> retrieveByLabel(const std::string& label);
        std::vector<std::unique_ptr<DataCoordinateGroup>> retrieveAll();
        bool update(const DataCoordinateGroup& group);
        bool remove(int id);
    };

} // namespace Data

// --- Business Tier ---
namespace Business {

    /**
     * @brief Represents a Cartesian coordinate (x, y) within the business logic.
     */
    class BusinessCartesianCoordinate {
    public:
        double x; ///< X-coordinate value
        double y; ///< Y-coordinate value

        BusinessCartesianCoordinate(double x_val = 0.0, double y_val = 0.0);

        /**
         * @brief Converts this Cartesian coordinate to a Polar coordinate.
         * @return A BusinessPolarCoordinate object representing the converted value.
         */
        BusinessPolarCoordinate toPolar() const;
    };

    /**
     * @brief Represents a Polar coordinate (r, theta) within the business logic.
     */
    class BusinessPolarCoordinate {
    public:
        double r;       ///< Radius (distance from origin)
        double theta;   ///< Angle (e.g., in radians)

        BusinessPolarCoordinate(double r_val = 0.0, double theta_val = 0.0);

        /**
         * @brief Converts this Polar coordinate to a Cartesian coordinate.
         * @return A BusinessCartesianCoordinate object representing the converted value.
         */
        BusinessCartesianCoordinate toCartesian() const;
    };

    /**
     * @brief Represents a complete coordinate group with both Cartesian and Polar forms,
     *        along with its metadata, for the business logic.
     *        Handles internal conversions when one coordinate type is set.
     */
    class BusinessCoordinateGroup {
    public:
        int id;                             ///< Unique identifier (0 if not yet persisted)
        std::string label;                  ///< User-defined label
        std::string timestamp;              ///< Creation/last update timestamp
        BusinessCartesianCoordinate cartesian; ///< Cartesian representation of the coordinates
        BusinessPolarCoordinate polar;         ///< Polar representation of the coordinates

        BusinessCoordinateGroup();
        BusinessCoordinateGroup(int id, const std::string& label, const std::string& timestamp,
                                double x, double y, double r, double theta);

        /**
         * @brief Sets the Cartesian coordinates and automatically converts them to polar.
         * @param x The X-coordinate value.
         * @param y The Y-coordinate value.
         */
        void setCartesian(double x, double y);

        /**
         * @brief Sets the Polar coordinates and automatically converts them to cartesian.
         * @param r The radius value.
         * @param theta The angle value.
         */
        void setPolar(double r, double theta);
    };

    /**
     * @brief Provides the core business logic for managing coordinate groups.
     *        This class orchestrates data access and coordinate conversions.
     */
    class BusinessService {
    public:
        // Constructor takes ownership of a DataRepository instance
        BusinessService(std::unique_ptr<Data::DataRepository> dataRepo);
        ~BusinessService(); // Destructor to manage unique_ptr

        /**
         * @brief Creates a new coordinate group, performs necessary conversions, and stores it.
         * @param label The user-defined label for the group.
         * @param x Cartesian X coordinate (used if isCartesianInput is true).
         * @param y Cartesian Y coordinate (used if isCartesianInput is true).
         * @param r Polar R coordinate (used if isCartesianInput is false).
         * @param theta Polar Theta coordinate (used if isCartesianInput is false).
         * @param isCartesianInput True if (x,y) are the primary input, false if (r,theta) are.
         * @return The ID of the newly created group, or 0 on failure.
         */
        int createGroup(const std::string& label, double x, double y, double r, double theta, bool isCartesianInput);

        /**
         * @brief Retrieves a coordinate group by its unique integer ID.
         * @param id The unique identifier of the group.
         * @return A unique_ptr to BusinessCoordinateGroup, or nullptr if not found.
         */
        std::unique_ptr<BusinessCoordinateGroup> getGroupById(int id);

        /**
         * @brief Retrieves coordinate groups by their user-defined string label.
         * @param label The label to search for.
         * @return A vector of unique_ptr to BusinessCoordinateGroup objects matching the label.
         */
        std::vector<std::unique_ptr<BusinessCoordinateGroup>> getGroupByLabel(const std::string& label);

        /**
         * @brief Retrieves all stored coordinate groups.
         * @return A vector of unique_ptr to all BusinessCoordinateGroup objects.
         */
        std::vector<std::unique_ptr<BusinessCoordinateGroup>> getAllGroups();

        /**
         * @brief Modifies an existing coordinate group with updated details.
         * @param group The BusinessCoordinateGroup object containing the updated data.
         * @return True if the modification was successful, false otherwise.
         */
        bool modifyGroup(BusinessCoordinateGroup& group);

        /**
         * @brief Deletes a coordinate group from storage by its ID.
         * @param id The unique identifier of the group to delete.
         * @return True if the deletion was successful, false otherwise.
         */
        bool deleteGroup(int id);

    private:
        std::unique_ptr<Data::DataRepository> m_dataRepository; ///< Dependency on the Data tier repository
    };

} // namespace Business

// --- Presentation Tier ---
namespace Presentation {

    /**
     * @brief Data Transfer Object (DTO) for presenting coordinate group information
     *        to the user interface. All fields are strings for display flexibility.
     */
    class PresentationCoordinateGroupDTO {
    public:
        std::string id;         ///< Unique identifier (string representation)
        std::string label;      ///< User-defined label
        std::string timestamp;  ///< Creation/last update timestamp (formatted string)
        std::string x;          ///< Cartesian X coordinate (string representation)
        std::string y;          ///< Cartesian Y coordinate (string representation)
        std::string r;          ///< Polar R coordinate (string representation)
        std::string theta;      ///< Polar Theta coordinate (string representation)

        PresentationCoordinateGroupDTO();
        PresentationCoordinateGroupDTO(const std::string& id, const std::string& label, const std::string& timestamp,
                                       const std::string& x, const std::string& y,
                                       const std::string& r, const std::string& theta);
    };

    /**
     * @brief Acts as the interface between the Java Swing frontend and the C++ Business tier.
     *        Handles data marshalling between DTOs and Business objects, and vice-versa.
     */
    class PresentationController {
    public:
        // Constructor takes ownership of a BusinessService instance
        PresentationController(std::unique_ptr<Business::BusinessService> businessService);
        ~PresentationController(); // Destructor to manage unique_ptr

        /**
         * @brief Creates a new coordinate group based on user input strings.
         * @param label The user-defined label.
         * @param x_str Cartesian X (string).
         * @param y_str Cartesian Y (string).
         * @param r_str Polar R (string).
         * @param theta_str Polar Theta (string).
         * @param isCartesianInput True if (x,y) are the primary input, false if (r,theta) are.
         * @return A string representing the ID of the new group, or an empty string on failure.
         */
        std::string createCoordinateGroup(const std::string& label,
                                          const std::string& x_str, const std::string& y_str,
                                          const std::string& r_str, const std::string& theta_str,
                                          bool isCartesianInput);

        /**
         * @brief Retrieves coordinate groups by their label for display in the UI.
         * @param label The label to search for.
         * @return A vector of DTOs representing the matching groups.
         */
        std::vector<PresentationCoordinateGroupDTO> retrieveCoordinateGroupByLabel(const std::string& label);

        /**
         * @brief Retrieves and displays all saved coordinate groups for the UI.
         * @return A vector of DTOs representing all groups.
         */
        std::vector<PresentationCoordinateGroupDTO> retrieveAllCoordinateGroups();

        /**
         * @brief Modifies an existing coordinate group based on updated DTO details.
         * @param dto The DTO containing the updated group details.
         * @return True if modification was successful, false otherwise.
         */
        bool updateCoordinateGroup(const PresentationCoordinateGroupDTO& dto);

        /**
         * @brief Deletes a coordinate group by its string ID.
         * @param id_str The ID of the group to delete (string).
         * @return True if deletion was successful, false otherwise.
         */
        bool deleteCoordinateGroup(const std::string& id_str);

    private:
        std::unique_ptr<Business::BusinessService> m_businessService; ///< Dependency on the Business tier service

        // Helper methods for converting between DTOs and Business objects
        std::unique_ptr<Business::BusinessCoordinateGroup> convertToBusinessGroup(const PresentationCoordinateGroupDTO& dto);
        PresentationCoordinateGroupDTO convertToDTO(const Business::BusinessCoordinateGroup& group);
    };

} // namespace Presentation

#endif // DCC_APPLICATION_CLASSES_HPP