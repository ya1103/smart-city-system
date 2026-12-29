#include "RoadNetwork.hpp"
#include <stdexcept>
#include <iostream>
#include <unordered_set>
#include <queue>
#include <limits>
#include <algorithm>
#include <cmath>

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

DijkstraResult RoadNetwork::dijkstra(int start) const
{

    //Priority queue to discover next the least cost node
    std::priority_queue<std::pair<double, int> , std::vector<std::pair<double, int> >, std::greater<std::pair<double, int> > > minQueue;
    
    //Data structure which will hold all routes from starting point with the least cost
    std::unordered_map<int, double> routeCost;

    //Data structure which holds each lowest cost node with its predecessor
    std::unordered_map<int, int> predecessors;

    //Declare the returning result
    DijkstraResult result;

    //Check if start is valid
    if(adjList.find(start) == adjList.end())
    {
        return result;
    }

    //initialze all nodes to infinite
    for(const auto& eachNode: adjList )
    {
       routeCost.insert({eachNode.first, std::numeric_limits<double>::infinity()});    
    }

    //set the starting node cost to zero
    routeCost[start] = 0;


    //Add first node to the queue
    minQueue.push({0.0, start});


    //Loop until the queue is empty
    while(!minQueue.empty())
    {
        //Save the highest priority element
        auto qElement = minQueue.top();

        //pop the element from the queue before execution
        minQueue.pop();

        //Check if qElement is outdated, if so it should be skipped to avoid useless overhead
        if (qElement.first > routeCost.at(qElement.second))
        {
            continue;
        }

        //Find the element in the adjList by second as it's the id
        auto it = adjList.find(qElement.second);

        //Loop over adjacent elements to current node
        for(auto& eachNode: it->second)
        {
            //Check cost to them, if lower than routeCost map then update it
            //Search route cost by key of node by first
            if(qElement.first + eachNode.second < routeCost[eachNode.first])
            {
                routeCost[eachNode.first] = qElement.first + eachNode.second;

                //Add the visited node to the priority queue
                minQueue.push({routeCost[eachNode.first], eachNode.first});

                //Add the visited node with its predecessor
                predecessors[eachNode.first] = qElement.second;
            }

        }
    }
    result.distances = routeCost;
    result.predecessors = predecessors;
    return result;
}

BellmanFordResult RoadNetwork::bellman(int start) const
{
    //Data structure which will hold all routes from starting point with the least cost
    std::unordered_map<int, double> routeCost;

    //Data structure which holds each lowest cost node with its predecessor
    std::unordered_map<int, int> predecessors;

    //Declare the returning result
    BellmanFordResult result;

    //Check if start is valid
    if(adjList.find(start) == adjList.end())
    {
        return result;
    }

    //initialze all nodes to infinite
    for(const auto& eachNode: adjList )
    {
       routeCost.insert({eachNode.first, std::numeric_limits<double>::infinity()});    
    }

    //set the starting node cost to zero
    routeCost[start] = 0;

    //fetch number of vertices in our road network map
    std::size_t numberOfVertices = adjList.size();

    // Relax all edges up to V - 1 times
    for(std::size_t counter = 1; counter < numberOfVertices; counter++)
    {
        //Loop over all nodes and update routeCost table
        for(auto& eachNodeInList: adjList)
        {
            //Skip current node if it is still infinite, as it will never update the route cost table
            if (!std::isfinite(routeCost.at(eachNodeInList.first)))
            {
                continue;
            }
            
            //Loop over adjacent elements to current node
            for(auto& eachNodeInAdj: eachNodeInList.second)
            {
                //Check cost to them, if lower than routeCost map then update it
                //Search route cost by key of node by first
                if(routeCost[eachNodeInList.first] + eachNodeInAdj.second < routeCost[eachNodeInAdj.first])
                {
                    //If true then update the cost of and predecessor of the adj node in the route cost table
                    routeCost[eachNodeInAdj.first] = routeCost[eachNodeInList.first] + eachNodeInAdj.second;

                    //Add the visited node with its predecessor
                    predecessors[eachNodeInAdj.first] = eachNodeInList.first;
                }
            }
        }
    }

    //Assign result before checks and returning
    result.distances = routeCost;
    result.predecessors = predecessors;
    result.hasNegativeCycle = false; //Assumed to be false until we check it

    for (const auto& node : adjList) // Check for a reachable negative cycle
    {
        int from = node.first;

        if (!std::isfinite(routeCost.at(from)))
        {
            continue;
        }

        for (const auto& road : node.second)
        {
            int to = road.first;
            double weight = road.second;

            if (routeCost.at(from) + weight < routeCost.at(to))
            {
                result.hasNegativeCycle = true;
                return result;
            }
        }
    }

    return result;
}

std::vector<int> RoadNetwork::reconstructPath(int start, int destination, const DijkstraResult &result) const
{
    //Array which holds path from destination to start
    //Should be reversed before returning
    std::vector<int> path;
    
    //Check if start and destination are valid
    if(result.distances.find(start) == result.distances.end() || result.distances.find(destination) == result.distances.end())
    {
        //Return empty if start or desitnation are invalid
        return path;
    }

    //Check if destination cost is infinite
    if (!std::isfinite(result.distances.at(destination)))
    {
        return {};
    }

    //Start from destination and go backwards
    int current = destination;

    //Loop until current equals to start node
    while(current != start)
    {
        //push current to the path
        path.push_back(current);

        //Check if the predecessor is valid
        auto it = result.predecessors.find(current);

        if (it == result.predecessors.end())
        {
            //return if not valid
            return {};
        }
        //else reassign current
        current = it->second;
    }

    //push start(current) to the path
    path.push_back(current);

    std::reverse(path.begin(), path.end());

    return path;
}

std::vector<Edge> RoadNetwork::kruskalMST(std::vector<Edge> edges, const std::vector<int> &nodes)
{
    //First step we sort the edges based on weight as it's a prequisite for kruskal 
    std::sort(edges.begin(), edges.end(), [](const auto& e1, const auto& e2)
                                            {
                                                return e1.weight < e2.weight;
                                            } );

    //Disjoint set which tracks and maintains non-cyclic MST graph
    DisjointSet dsu(nodes); //pass nodes so it initializes each node


    //Array of edges which holds the MST result, to be returned
    std::vector<Edge> mst;

    for(auto& eachEdge: edges)
    {
        if(dsu.unite(eachEdge.from, eachEdge.to))
        {
            mst.push_back(eachEdge);
        }
    }

    return mst;
}
