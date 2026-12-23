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
        HashTable(std::size_t count = 16) : buckets(count == 0 ? 1 : count), itemCount(0) {}

        std::size_t bucketIndex(const K& key) const;
};



#endif
