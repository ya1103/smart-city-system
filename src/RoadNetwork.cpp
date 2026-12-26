#include "RoadNetwork.hpp"
#include <stdexcept>
#include <iostream>

void RoadNetwork::addLocation(int newLocation)
{
    adjList.try_emplace(newLocation);
}

void RoadNetwork::addRoad(int from, int to, double weight)
{
    adjList[from].emplace_back(std::pair{to, weight});
    addLocation(to);
}

bool RoadNetwork::removeRoad(int from, int to)
{
    //find the origin node "from"
    auto it = adjList.find(from);

    //if not found then return false indicating failed process
    if(it == adjList.end())
    {
        return false;
    }

    auto& listOfAdjacents = it->second;

    //Search for the destination node "to"
    //if found delete and return true
    for(auto roadIt = listOfAdjacents.begin(); roadIt != listOfAdjacents.end(); roadIt++)
    {
        if(roadIt->first == to)
        {
            listOfAdjacents.erase(roadIt);
            return true;
        }
    }

    //if not found then return false indicating failed process
    return false;
    
}

bool RoadNetwork::updateRoadWeight(int from, int to, double newWeight)
{
    //find the origin node "from"
    auto it = adjList.find(from);

    //if not found then return false indicating failed process
    if(it == adjList.end())
    {
        return false;
    }

    auto& listOfAdjacents = it->second;

    //Search for the destination node "to"
    //if found update and return true
    for(auto roadIt = listOfAdjacents.begin(); roadIt != listOfAdjacents.end(); roadIt++)
    {
        if(roadIt->first == to)
        {
            roadIt->second = newWeight;
            return true;
        }
    }

    //if not found then return false indicating failed process
    return false;
}
