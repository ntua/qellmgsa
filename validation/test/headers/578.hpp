#pragma once

#include <string>
#include <vector>

namespace Server {

class CartesianCoordinate {
private:
    double x;
    double y;
public:
    CartesianCoordinate(double x, double y);
    double getX() const;
    double getY() const;
    void setX(double x);
    void setY(double y);
};

class PolarCoordinate {
private:
    double r;
    double theta;
public:
    PolarCoordinate(double r, double theta);
    double getR() const;
    double getTheta() const;
    void setR(double r);
    void setTheta(double theta);
};

class CoordinateGroup {
private:
    int id;
    std::string label;
    std::string timestamp;
    CartesianCoordinate cartesian;
    PolarCoordinate polar;
public:
    CoordinateGroup(const std::string& label, const CartesianCoordinate& cart, const PolarCoordinate& pol);
    int getId() const;
    const std::string& getLabel() const;
    const std::string& getTimestamp() const;
    const CartesianCoordinate& getCartesian() const;
    const PolarCoordinate& getPolar() const;
    void setId(int id);
    void setLabel(const std::string& label);
    void setTimestamp(const std::string& timestamp);
    void setCartesian(const CartesianCoordinate& cart);
    void setPolar(const PolarCoordinate& polar);
};

class ServerCoordinateConverter {
public:
    static PolarCoordinate toPolar(const CartesianCoordinate& cart);
    static CartesianCoordinate toCartesian(const PolarCoordinate& polar);
};

class ServerDatabase {
public:
    ServerDatabase();
    ~ServerDatabase();
    void store(CoordinateGroup& group);
    void update(const CoordinateGroup& group);
    void deleteById(int id);
    CoordinateGroup getById(int id);
    std::vector<CoordinateGroup> getByLabel(const std::string& label);
    std::vector<CoordinateGroup> getAll();
};

class ServerService {
private:
    ServerDatabase database;
public:
    ServerService();
    ~ServerService();
    int createAndStoreWithCartesian(const std::string& label, const CartesianCoordinate& cart);
    int createAndStoreWithPolar(const std::string& label, const PolarCoordinate& polar);
    void updateLabel(int id, const std::string& newLabel);
    void updateCartesian(int id, const CartesianCoordinate& newCart);
    void updatePolar(int id, const PolarCoordinate& newPolar);
    void deleteById(int id);
    CoordinateGroup getById(int id);
    std::vector<CoordinateGroup> getByLabel(const std::string& label);
    std::vector<CoordinateGroup> getAll();
};

} // namespace Server

namespace Client {

class ClientController {
private:
    Server::ServerService* serverService;
public:
    ClientController(Server::ServerService* service);
    ~ClientController();
    int createWithCartesian(const std::string& label, const Server::CartesianCoordinate& cart);
    int createWithPolar(const std::string& label, const Server::PolarCoordinate& polar);
    void updateLabel(int id, const std::string& newLabel);
    void updateCartesian(int id, const Server::CartesianCoordinate& newCart);
    void updatePolar(int id, const Server::PolarCoordinate& newPolar);
    void deleteById(int id);
    Server::CoordinateGroup getById(int id);
    std::vector<Server::CoordinateGroup> getByLabel(const std::string& label);
    std::vector<Server::CoordinateGroup> getAll();
};

class ClientUI {
private:
    ClientController* controller;
public:
    ClientUI(ClientController* ctrl);
    ~ClientUI();
    void displayCreateMenu();
    void displayRetrieveMenu();
    void displayModifyMenu();
    void displayDeleteMenu();
};

} // namespace Client