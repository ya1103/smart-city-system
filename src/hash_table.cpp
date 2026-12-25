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
    auto indexedKey = bucketIndex(key);
    //Loop over the indexed bucket and look for all chained buckets with same index
    for(auto& eachElement: buckets[indexedKey])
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
    buckets[bucketIndex(key)].emplace(key, value);

    //Increment itemCounts and return safely
    itemCount++;
    return;
}

template <typename K, typename V>
V* HashTable<K, V>::find(const K &key)
{
    auto indexedKey = bucketIndex(key);
    for(auto& eachElement: buckets[indexedKey])
    {
        if(key == eachElement.first)
        {
            //This means we found the desired value, so return a pointer to it
            return &eachElement.second;
        }
    }

    //if not found then return the nullptr
    return nullptr;

}

template <typename K, typename V>
bool HashTable<K, V>::erase(const K &key)
{
    auto indexedKey = bucketIndex(key);
    //Loop over the indexed bucket and look for all chained buckets with same index
    for(auto it = buckets[indexedKey].begin(); it != buckets[indexedKey].end(); it++)
    {
        if(it->first == key)
        {
            //If key matches remove the pair safely and return
            buckets[bucketIndex].erase(it);
            itemCount--;
            return true;
        }
    }
    
    //If key not found return false
    return false;
}

template <typename K, typename V>
std::size_t HashTable<K, V>::size() const
{
    return itemCount;
}

template <typename K, typename V>
std::size_t HashTable<K, V>::hashKey(int key) const
{
    //For int types we will return the key itself as hashed for simplicitly
    //Then return it as size_t
    return static_cast<std::size_t>(key);
}

template<typename K, typename V>
std::size_t HashTable<K, V>::hashKey(const std::string& key) const
{
    //For string types we will use
    std::size_t hash = 0;
    for(const auto& eachChar: key){
        hash = (hash * 31) + eachChar;
    }  
    return hash;
}