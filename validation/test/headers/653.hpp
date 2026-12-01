#pragma once

#include <string>
#include <vector>

namespace ConversionMicroservice {

class CartesianCoordinate {
public:
    CartesianCoordinate(double x_val = 0.0, double y_val = 0.0);
    double getX() const;
    double getY() const;
    void setX(double x_val);
    void setY(double y_val);
private:
    double x;
    double y;
};

class PolarCoordinate {
public:
    PolarCoordinate(double r_val = 0.0, double theta_val = 0.0);
    double getR() const;
    double getTheta() const;
    void setR(double r_val);
    void setTheta(double theta_val);
private:
    double r;
    double theta;
};

class CoordinateConverter {
public:
    CartesianCoordinate convertToCartesian(const PolarCoordinate& polar) const;
    PolarCoordinate convertToPolar(const CartesianCoordinate& cart) const;
};

}  // namespace ConversionMicroservice

namespace StorageMicroservice {

class CoordinateGroup {
public:
    CoordinateGroup();
    int getId() const;
    void setId(int id_val);
    std::string getTimestamp() const;
    void setTimestamp(const std::string& ts);
    std::string getLabel() const;
    void setLabel(const std::string& lbl);
    ConversionMicroservice::PolarCoordinate getPolar() const;
    void setPolar(const ConversionMicroservice::PolarCoordinate& p);
    ConversionMicroservice::CartesianCoordinate getCartesian() const;
    void setCartesian(const ConversionMicroservice::CartesianCoordinate& c);
private:
    int id;
    std::string timestamp;
    std::string label;
    ConversionMicroservice::PolarCoordinate polar;
    ConversionMicroservice::CartesianCoordinate cartesian;
};

class DatabaseConnection {
public:
    DatabaseConnection();
    ~DatabaseConnection();
    bool connect(const std::string& host, const std::string& user, const std::string& pass, const std::string& db);
    bool disconnect();
};

class CoordinateRepository {
public:
    CoordinateRepository();
    void create(CoordinateGroup& group);
    void update(const CoordinateGroup& group);
    void deleteGroup(int id);
    std::vector<CoordinateGroup> getAll();
    std::vector<CoordinateGroup> getByLabel(const std::string& label);
private:
    DatabaseConnection connection;
};

}  // namespace StorageMicroservice

namespace UIMicroservice {

class ConversionClient {
public:
    ConversionMicroservice::CartesianCoordinate convertToCartesian(const ConversionMicroservice::PolarCoordinate& polar);
    ConversionMicroservice::PolarCoordinate convertToPolar(const ConversionMicroservice::CartesianCoordinate& cart);
};

class StorageClient {
public:
    void create(StorageMicroservice::CoordinateGroup& group);
    void update(const StorageMicroservice::CoordinateGroup& group);
    void deleteGroup(int id);
    std::vector<StorageMicroservice::CoordinateGroup> getAll();
    std::vector<StorageMicroservice::CoordinateGroup> getByLabel(const std::string& label);
};

class MainUserInterface {
private:
    ConversionClient conversionClient;
    StorageClient storageClient;
public:
    MainUserInterface();
    void run();
    void onCreateButtonPressed();
    void onModifyButtonPressed();
    void onViewAllButtonPressed();
    void onViewByLabelButtonPressed();
    void onDeleteButtonPressed();
};

}  // namespace UIMicroservice