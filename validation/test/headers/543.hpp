#ifndef DCC_ARCHITECTURE_H
#define DCC_ARCHITECTURE_H

#include <string>
#include <vector>
#include <chrono>

namespace Business {

class CoordinateGroup {
private:
    int id;
    std::string label;
    std::chrono::time_point<std::chrono::system_clock> timestamp;
    double x;
    double y;
    double r;
    double theta;

public:
    CoordinateGroup();
    CoordinateGroup(double x, double y, const std::string& label);
    CoordinateGroup(double r, double theta, const std::string& label);

    int getId() const;
    const std::string& getLabel() const;
    std::chrono::time_point<std::chrono::system_clock> getTimestamp() const;
    double getX() const;
    double getY() const;
    double getR() const;
    double getTheta() const;

    void setLabel(const std::string& label);
    void setCartesian(double x, double y);
    void setPolar(double r, double theta);

    void setId(int id);
    void setTimestamp(std::chrono::time_point<std::chrono::system_clock> ts);
};

class CoordinateConverter {
public:
    static void convertToPolar(double x, double y, double& r, double& theta);
    static void convertToCartesian(double r, double theta, double& x, double& y);
};

} // namespace Business

namespace Data {

class CoordinateRepository {
public:
    void save(Business::CoordinateGroup& group);
    void update(const Business::CoordinateGroup& group);
    void deleteById(int id);
    std::vector<Business::CoordinateGroup> getAll();
    std::vector<Business::CoordinateGroup> getByLabel(const std::string& label);
    Business::CoordinateGroup getById(int id);
};

} // namespace Data

namespace Business {

class CoordinateManager {
private:
    Data::CoordinateRepository repository;

public:
    CoordinateManager();

    CoordinateGroup createGroupFromCartesian(double x, double y, const std::string& label);
    CoordinateGroup createGroupFromPolar(double r, double theta, const std::string& label);
    void updateGroup(const CoordinateGroup& group);
    void deleteGroup(int id);
    std::vector<CoordinateGroup> getAllGroups();
    std::vector<CoordinateGroup> getGroupsByLabel(const std::string& label);
    CoordinateGroup getGroupById(int id);
};

} // namespace Business

namespace Presentation {

class DCCUI {
private:
    Business::CoordinateManager manager;

public:
    DCCUI();
    void run();
    void createNewGroup();
    void retrieveAllGroups();
    void retrieveGroupsByLabel(const std::string& label);
    void modifyGroup(int id);
    void deleteGroup(int id);
};

} // namespace Presentation

#endif // DCC_ARCHITECTURE_H