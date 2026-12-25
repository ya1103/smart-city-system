#ifndef HASH_TABLE_HPP
#define HASH_TABLE_HPP

#include <vector>
#include <list>
#include <functional>
#include <cstddef>
#include <memory>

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

        //Returns shared pointer to value binded to the key passed as parameter
        //If no key matched, it returns nullptr, user is responsible to handle nullability
        V* find(const K& key);

        //Searches for the key and deletes it with its value
        //Returns true for successfull operation
        //Returns false if key is invalid
        bool erase(const K& key);


        //Returns number of key-value pairs stored
        std::size_t size() const;

        //Hashing function to hash a key of type int
        std::size_t hashKey(int key) const;

        //Hashing function to hash a key of type string
        std::size_t HashTable<K, V>::hashKey(const std::string& key) const;
};



#endif
