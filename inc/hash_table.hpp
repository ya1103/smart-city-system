#ifndef HASH_TABLE_HPP
#define HASH_TABLE_HPP

#include <vector>
#include <list>
#include <functional>
#include <cstddef>

template <typename K, typename V>
class HashTable{
    private:
        std::vector<std::list<std::pair<K, V>>> buckets;
        std::size_t itemCount;
    public:
        //Constructor that creates the hash table based on number of slots(buckets) given
        HashTable(std::size_t count = 16) : buckets(count == 0 ? 1 : count), itemCount(0) {}

        //Gets the bucket index by its key
        std::size_t bucketIndex(const K& key) const;

        //Inserts new bucket by its key and value
        //If the bucket exists, it updates the value by overriding it, otherwise it creates a new one
        void insert(const K& key, const V& value);
};



#endif
