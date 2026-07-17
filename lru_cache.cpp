#include <iostream>
#include <list>
#include <unordered_map>
#include <utility> // For std::pair

using namespace std;

class LRUCache {
private:
    int capacity;
    
    // The list acts as our queue storing {key, value} pairs
    list<pair<int, int>> cacheList;

    // The hash map stores the key and an iterator pointing to the list node
    unordered_map<int, list<pair<int, int>>::iterator> cacheMap;

public:
    // Constructor
    LRUCache(int capacity) {
        this->capacity = capacity;
    }

    // Get method
    int get(int key) {
        auto it = cacheMap.find(key);
        
        if (it == cacheMap.end()) {
            return -1; // Key not found
        }

        // Move the accessed item to the front (most recently used) in O(1) time
        cacheList.splice(cacheList.begin(), cacheList, it->second);
        
        return it->second->second; 
    }

    // Put method
    void put(int key, int value) {
        auto it = cacheMap.find(key);

        // Case A: Key already exists
        if (it != cacheMap.end()) {
            it->second->second = value; // Update value
            cacheList.splice(cacheList.begin(), cacheList, it->second); // Move to front
            return;
        }

        // Case B: Key does not exist, check capacity
        if (cacheMap.size() == capacity) {
            auto last = cacheList.back();
            cacheMap.erase(last.first); // Remove from map
            cacheList.pop_back();       // Remove from list
        }

        // Insert new item at the front
        cacheList.emplace_front(key, value);
        cacheMap[key] = cacheList.begin();
    }
};

// Driver Code
int main() {
    cout << "Initializing LRU Cache with capacity 2..." << endl;
    LRUCache lru(2);

    cout << "Putting (1, 10)" << endl;
    lru.put(1, 10); 

    cout << "Putting (2, 20)" << endl;
    lru.put(2, 20); 

    cout << "Getting key 1: " << lru.get(1) << " (Expected: 10)" << endl; 

    cout << "Putting (3, 30) - This should evict key 2!" << endl;
    lru.put(3, 30); 

    cout << "Getting key 2: " << lru.get(2) << " (Expected: -1)" << endl;

    cout << "Putting (4, 40) - This should evict key 1!" << endl;
    lru.put(4, 40); 

    cout << "Getting key 1: " << lru.get(1) << " (Expected: -1)" << endl;
    cout << "Getting key 3: " << lru.get(3) << " (Expected: 30)" << endl;
    cout << "Getting key 4: " << lru.get(4) << " (Expected: 40)" << endl;

    return 0;
}