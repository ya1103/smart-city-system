#include "disjoint_set.hpp"

DisjointSet::DisjointSet(const std::vector<int> &nodes)
{
    for(auto& eachElement: nodes)
    {
        parent[eachElement] = eachElement;
    }
}

int DisjointSet::find(int startingNode)
{
    int current = startingNode;
    
    //Loop until parent is equal to current, hence root is found
    while(parent[current] != current)
    {
        current = parent[current];
    }
    return current;
}

bool DisjointSet::unite(int firstNode, int secondNode)
{
    //Save roots from both nodes

    int rootA = find(firstNode);
    int rootB = find(secondNode);

    //Check equality
    if(rootA == rootB)
    {
        //If true, then both nodes already belong to the same group
        //So return false, indicating failed process
        return false;    
    }
    //Otherwise perform the joining operation
    //Assigns root of firstNode as a parent to root of secondNode
    parent[rootB] = rootA;
    return true;
}
