#include "hash_table.hpp"

template <typename K, typename V>
inline std::size_t HashTable<K, V>::bucketIndex(const K &key) const
{
    //Hash the key provided
    const std::size_t hashedKey = std::hash<K>{}(key);

    //Return the bucket index based on key provided
    //This will help for quick access
    return hashedKey % buckets.size();
}

template <typename K, typename V>
void HashTable<K, V>::insert(const K &key, const V &value)
{
    //Loop over the indexed bucket and look for all chained buckets with same index
    for(std::pair<K, V>& eachElement: buckets[bucketIndex(key)])
    {
        //Check if key matches the input one, if yes then override the value by the passed value
        if(key == eachElement.first)
        {
            //Update and return safely
            eachElement.second = value;
            return;
        }
    }
    
    //If no key matched, then append it to the list at its index
    buckets[bucketIndex(key)].emplace({key, value});

    //Increment itemCounts and return safely
    itemCount++;
    return;
}
