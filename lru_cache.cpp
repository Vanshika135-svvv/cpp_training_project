#include <iostream>
#include <list>
#include <unordered_map>
#include <utility> 

using namespace std;

class LRUCache {
private:
    int capacity;
    list<pair<int, int>> cacheList;
    unordered_map<int, list<pair<int, int>>::iterator> cacheMap;

public:
    LRUCache(int capacity) {
        this->capacity = capacity;
    }

    int get(int key) {
        unordered_map<int, list<pair<int, int>>::iterator>::iterator it;
        it = cacheMap.find(key);
        
        if (it == cacheMap.end()) {
            return -1; 
        }

        cacheList.splice(cacheList.begin(), cacheList, it->second);
        
        return it->second->second; 
    }

    void put(int key, int value) {
        unordered_map<int, list<pair<int, int>>::iterator>::iterator it;
        it = cacheMap.find(key);

        if (it != cacheMap.end()) {
            it->second->second = value; 
            cacheList.splice(cacheList.begin(), cacheList, it->second); 
            return;
        }

        if (cacheMap.size() == capacity) {
            pair<int, int> last = cacheList.back();
            cacheMap.erase(last.first); 
            cacheList.pop_back();       
        }

        cacheList.push_front(make_pair(key, value));
        cacheMap[key] = cacheList.begin();
    }
};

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