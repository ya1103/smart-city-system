#ifndef LOCATION_HPP
#define LOCATION_HPP


#include <string>
#include <utility>

class Location {
private:
    int id;
    std::string name;
    std::pair<double, double> coordinates;
    std::string type;

public:
    Location(int id, std::string name,
             std::pair<double, double> coordinates,
             std::string type)
        : id(id),
          name(std::move(name)),
          coordinates(coordinates),
          type(std::move(type)) {}

    int getId() const {
        return id;
    }

    const std::string& getName() const {
        return name;
    }

    const std::pair<double, double>& getCoordinates() const {
        return coordinates;
    }

    const std::string& getType() const {
        return type;
    }
};

#endif
