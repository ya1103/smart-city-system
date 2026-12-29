#ifndef ROADNETWORK_HPP
#define ROADNETWORK_HPP

#include <unordered_map>
#include <vector>
#include "disjoint_set.hpp"

class RoadNetwork{
    private:
        //Graph data structure which represents adjacent list of each road with its weight
        //Ex. we access road A, so it holds a route to B with weight 2.5 {B, 2.5}, then a rout to C with weight 3.2 {C, 3.2}
        //And so on, until all adjacent routes of A ends up
        std::unordered_map<int, std::vector<std::pair<int, double> > > adjList;

        //Method which trys to add destination to our map, if already exists it will keep it untouched
        //It should be called when adding new road
        void addLocation(int newLocation);

        //Recursive function which implements the DFS for reachableLocationsDFS
        void visitDFS(int startingNode, 
                        std::unordered_set<int>& visitedNodes, 
                        std::vector<int>& order) const;

    public:
        //Method which adds a route with its weight from a starting point to ending point
        void addRoad(int from, int to, double weight);

        //Method which removes a route, while preserving the locations itself
        //Returns true if route found and removed successfully
        //Returns false if route not found
        bool removeRoad(int from, int to);

        //Method which updates route's weight, while preserving the locations itself
        //Returns true if route found and updated successfully
        //Returns false if route not found
        bool updateRoadWeight(int from, int to, double newWeight);

        //Method which searches all routes from a starting point using BFS
        //Returns vector of each reachable location
        std::vector<int> reachableLocationsBFS(int start) const;

        
        //Method which searches all routes from a starting point using BFS
        //Returns vector of each reachable location
        std::vector<int> reachableLocationsDFS(int start) const;


        //Method that returns least cost to all routes from starting point
        DijkstraResult dijkstra(int start) const;

        //Method that returns least cost to all routes even with negative weights
        //Handles negative cycles too
        BellmanFordResult bellman(int start) const;

        //Method which constructs the result from dijkstra, to form the path from start to destination
        std::vector<int> reconstructPath(int start,
                                            int destination,
                                            const DijkstraResult& result
                                        ) const;

        //Method which constructs MST for edges and nodes passed to it
        //Return array of each Edge
        std::vector<Edge> kruskalMST(std::vector<Edge> edges,
                                    const std::vector<int>& nodes
                                    );
};

//Struct which holds result from dijkstra search method
struct DijkstraResult{
    //Data structure which will hold all routes from starting point with the least cost
    std::unordered_map<int, double> distances;
    //Data structure which holds each lowest cost node with its predecessor
    std::unordered_map<int, int> predecessors;
};

//Struct which holds result from bellman search method
//Inherits from Dijkstra as it has the same structure, added to that a flag to indicate negative cycles
struct BellmanFordResult final: DijkstraResult{
    //This flag is set when bellman method detects a negative cycle
    bool hasNegativeCycle;
};

//Struct which defines shape of an Edge
struct Edge {
    int from;
    int to;
    double weight;
};

#endif
