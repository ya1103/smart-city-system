#include "RoadNetwork.hpp"
#include <stdexcept>
#include <iostream>
#include <unordered_set>
#include <queue>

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

std::vector<int> RoadNetwork::reachableLocationsBFS(int start) const
{
    //Set which tracks visisted nodes to avoid infinite loop checks on nodes
    std::unordered_set<int> visitedNodes;

    //data structure which handles order of execution
    std::queue<int> queueNodes;

    //Array which holds the reachable locations from start node
    //This will be returned, initially empty
    std::vector<int> traversalOrder{};

    //Check if start is valid
    if(adjList.find(start) == adjList.end())
    {
        //If invalid return the empty vector
        return traversalOrder;
    }

    //Push the starting node to the queue
    queueNodes.push(start);

    //Add the first element to the visited nodes
    visitedNodes.insert(start);

    //Loop until the queue is empty
    while(!queueNodes.empty())
    {
        //Save the element which will be discovered and remove it from the queue
        int toBeDiscovered = queueNodes.front();
        queueNodes.pop();

        //Push the element to traversalOrder
        traversalOrder.push_back(toBeDiscovered);

        //Get the element to be discovered from the adjList
        auto adjListIterator = adjList.find(toBeDiscovered);

        //Iterator should not be invalid based on class methods implementation
        //Extra safety check
        if(adjListIterator != adjList.end())
        {
            //Get the vector holding all children nodes, which is a pair of routeId and weight
            //Loop over each child
            for(const auto& eachChild : adjListIterator->second)
            {
                //Try to insert the child node to the set
                //If operation was successful this means it was not discovered before
                //Hence add it to the queue
                if((visitedNodes.insert(eachChild.first)).second)
                {
                    queueNodes.push(eachChild.first);
                }
            }
        } else{
            continue;
        }

    }
    return traversalOrder;
}

std::vector<int> RoadNetwork::reachableLocationsDFS(int start) const
{
    //Array which holds the reachable locations from start node
    //This will be returned, initially empty
    std::vector<int> traversalOrder;

    //Set which tracks visisted nodes to avoid infinite loop checks on nodes
    std::unordered_set<int> visitedNodes;

    //Check if starting node is valid
    if(adjList.find(start) == adjList.end())
    {
        //If invalid return the empty vector
        return traversalOrder;
    }

    //Add starting node to set
    visitedNodes.insert(start);

    //Recursive function call
    visitDFS(start, visitedNodes, traversalOrder);

    return traversalOrder;
}


void RoadNetwork::visitDFS(int startingNode, std::unordered_set<int> &visitedNodes, std::vector<int> &order) const
{
    //Get the element to be discovered from the adjList
    auto adjListIterator = adjList.find(startingNode);

    //Iterator should not be invalid based on class methods implementation
    //Extra safety check
    if(adjListIterator != adjList.end())
    {
        //Add the node to the order array
        order.push_back(startingNode);

        //Get the vector holding all children nodes, which is a pair of routeId and weight
        //Loop over each child
        for(const auto& eachChild : adjListIterator->second)
        {
            //Try to insert the child node to the set
            //If operation was successful this means it was not discovered before
            //Hence recall the recursive function
            if((visitedNodes.insert(eachChild.first)).second)
            {
                visitDFS(eachChild.first, visitedNodes, order);
            }
        }
    }

}
