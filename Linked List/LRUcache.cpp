#include<iostream>
#include<vector>
#include<unordered_map>
using namespace std;

//using vector<pair<int, int>> would work but 'put' will take O(n), 
//this can be solved using doubly linked lists but then 'get' will take O(n). 
//so we can use a map along with DLL to store keys and their locations(node*),
//now both operations will be O(1) 

struct CacheNode {
    int key;
    int value;
    CacheNode* next;
    CacheNode* back;

    CacheNode() {
        key = -1;
        value = -1;
        next = nullptr;
        back = nullptr;
    }

    CacheNode(int k, int v) : key(k), value(v) {
        next = nullptr;
        back = nullptr;
    }
};

class LRUCache {
private:
    // function to make node the new head
    void makehead(CacheNode* node) {
        if (node != head) {
            node->back->next = node->next;
            if (node->next != nullptr) {
                node->next->back = node->back;
            } else
                tail = node->back;

            node->next = head;
            head->back = node;
            node->back = nullptr;
            head = node;
        }
    }
    void removeTail() {
        int tailkey = tail->key;
        CacheNode* temp = tail->back;
        if(temp != nullptr) temp->next = nullptr;
        else head = nullptr;
        delete tail;
        tail = temp;
        hash.erase(tailkey);
        stored--;
    }

public:
    int cap;
    int stored;
    CacheNode *head, *tail; // head is the most recently used node, tail is LRU
    unordered_map<int, CacheNode*> hash; // key, node*

    LRUCache(int capacity) : cap(capacity), stored(0) {
        head = nullptr;
        tail = nullptr;
        // head->next = tail;
        // tail->back = head;
    }

    int get(int key) {
        int ans = -1;
        if (hash.count(key)) {
            CacheNode* node = hash[key];
            ans = node->value;
            // make node the new head
            makehead(node);
        }
        return ans;
    }

    void put(int key, int value) {
        if (hash.count(key)) { // if key already in the cache
            CacheNode* node = hash[key];
            node->value = value;
            makehead(node);
        } else {
            if (stored == cap) { // cache full, remove LRU
                removeTail();
            }
            CacheNode* NewNode = new CacheNode(
                key, value); // add new node to the head(most recent)
            NewNode->next = head;
            if(stored>0)head->back = NewNode;
            head = NewNode;
            hash[key] = NewNode;
            stored++;
        }
        if(stored == 1){
            tail = head;
        }
    }
};