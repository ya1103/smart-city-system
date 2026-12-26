#include "RoadNetwork.hpp"

void RoadNetwork::addLocation(int newLocation)
{
    adjList.try_emplace(newLocation);
}

void RoadNetwork::addRoad(int from, int to, double weight)
{
    adjList[from].emplace_back(std::pair{to, weight});
    addLocation(to);
}