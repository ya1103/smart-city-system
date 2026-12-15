#ifndef VEHICLE_HPP
#define VEHICLE_HPP

class Vehicle {
private:
    int id;
    double capacityKg;
    double speedKph;
    int currentLocationId;
    bool available;

public:
    Vehicle(int id, double capacityKg, double speedKph,
            int currentLocationId, bool available)
        : id(id),
          capacityKg(capacityKg),
          speedKph(speedKph),
          currentLocationId(currentLocationId),
          available(available) {}

    int getId() const {
        return id;
    }

    double getCapacityKg() const {
        return capacityKg;
    }

    double getSpeedKph() const {
        return speedKph;
    }

    int getCurrentLocationId() const {
        return currentLocationId;
    }

    bool isAvailable() const {
        return available;
    }

    void setCurrentLocationId(int locationId) {
        currentLocationId = locationId;
    }

    void setAvailable(bool isAvailable) {
        available = isAvailable;
    }
};

#endif