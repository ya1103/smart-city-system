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

