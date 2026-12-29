#ifndef DISJOINT_SET_HPP
#define DISJOINT_SET_HPP

#include <unordered_map>

class DisjointSet{
    private:
        //Data structure which holds a key of node and its parent node as value
        std::unordered_map<int, int> parent; 

    public:
        //Method which returns id of root node, starting from any child node
        int find(int startingNode);

        //Method which merges a node to a node of another group
        //Assigns root of firstNode as a parent to root of secondNode
        //If nodes have matching root id, this will cause cyclic graph, hence process is terminated, returning false
        //Else, successful operation returns true
        bool unite(int firstNode, int secondNode);
};

#endif
