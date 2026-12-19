#include <iostream>
#include <unordered_map>
using namespace std;

struct LFUCacheNode {
    int key;
    int value;
    int freq;
    LFUCacheNode* back;
    LFUCacheNode* next;
    LFUCacheNode() : key(-1), value(-1), back(nullptr), next(nullptr) {}
    LFUCacheNode(int k, int v)
        : key(k), value(v), back(nullptr), next(nullptr) {}
};

//O(1) avg get and put
//separate DLL for each frequency
class LFUCachE{
private:

void add2head(LFUCacheNode* node, LFUCacheNode* head){  //LRU for each freq is at tail->back
    if(head == nullptr){        //First element in that freq
        head = new LFUCacheNode();
        LFUCacheNode* tail = new LFUCacheNode();
        tail->back = head;
        head->next = tail;
    }
    
    //check if the freq DLL became empty
    LFUCacheNode* nxt = node->next;
    node->back->next = nxt;
    nxt->back = node->back;
    if(nxt->next == nullptr && nxt->back->back == nullptr){
        //no elements in this freq
        minfreq++;
    }

    head->next->back = node;
    node->next = head->next;
    head->next = node;
    node->back = head;
}

public:

unordered_map<int, LFUCacheNode*> keyMap;       //key, value
unordered_map<int, LFUCacheNode*> freqMap;      //freq, all nodes with that freq
int minfreq;
int cap;
int size;
LFUCachE(int capacity): cap(capacity), size(0), minfreq(0) {}

int get(int key){
    int ans = -1;
    if(keyMap.count(key)){
        LFUCacheNode* node = keyMap[key];
        ans = node->value;
        //now i need to increase the frequency by one
        //ie move this node to the head of DLL with freq+1
        node->freq++;

        // //check if the freq DLL became empty
        // LFUCacheNode* nxt = node->next;
        // node->back->next = nxt;
        // nxt->back = node->back;
        // if(nxt->next == nullptr && nxt->back->back == nullptr){
        //     //no elements in this freq
        //     minfreq++;
        // }
        
        add2head(node, freqMap[node->freq]);
    }
    return ans;
}

void put(int key, int value){
    if(keyMap.count(key)){
        LFUCacheNode* node = keyMap[key];
        node->value = value;
        node->freq++;
        add2head(node, freqMap[node->freq]);
    }

    else{
        if(cap == size){
            LFUCacheNode* minnode = freqMap[minfreq];
            minnode->back->next = minnode->next;
            minnode->next->back = minnode->back;
            LFUCacheNode* temp = minnode->next;
            if(temp->next == nullptr && temp->back->back == nullptr){
                minfreq++;
            }
            keyMap[minnode->key] = 0;
            delete minnode;
        }

        LFUCacheNode* node = new LFUCacheNode(key, value);
        add2head(node, freqMap[1]);
        minfreq = 1;
    }
}

};

//O(N) get and put, used two DLL
class LFUCache {
private:
    // node not nullptr
    void add2front(LFUCacheNode* node,
                   LFUCacheNode* head) { // inserts after head after removing
                                         // from old position
        if (node->back && node->next) {
            node->back->next = node->next;
            node->next->back = node->back;
        }
        node->next = head->next;
        node->next->back = node;
        node->back = head;
        head->next = node;
    }

    void add2last(LFUCacheNode* node, LFUCacheNode* tail) {
        LFUCacheNode* h = tail->back;
        add2front(node, h);
    }

    int remLastNode(LFUCacheNode* tail) {
        LFUCacheNode* LRU = tail->back;
        if (LRU->back) {
            LRU->back->next = tail;
            tail->back = LRU->back;
        }
        int key = LRU->key;
        delete LRU;
        return key;
    }

    void removeNode(LFUCacheNode* node) {
        node->back->next = node->next;
        node->next->back = node->back;
        delete node;
    }
    void updatefreq(int key) { // O(n)
        freq[key]++;
        LFUCacheNode* LFUnode = LFUlocation[key];
        LFUCacheNode* curr = LFUnode->back;
        while (curr != LFUhead && freq[curr->key] <= freq[key]) {
            curr = curr->back;
        }
        // curr is now right before where LFUnode should be
        LFUnode->back->next = LFUnode->next;
        LFUnode->next->back = LFUnode->back;

        LFUnode->next = curr->next;
        LFUnode->back = curr;
        curr->next->back = LFUnode;
        curr->next = LFUnode;
    }

public:
    int cap;
    int size;
    unordered_map<int, LFUCacheNode*> location; // stores key, location(Node*)
    unordered_map<int, LFUCacheNode*> LFUlocation;
    unordered_map<int, int> freq; // stores key, frequency
    LFUCacheNode* head; // Dummy variables, actual tail is tail->back and head
                        // is head->next
    LFUCacheNode* tail; // The head of the DLL is MRU, tail is LRU
    LFUCacheNode* LFUhead;
    LFUCacheNode* LFUtail; // Head is the MFU

    LFUCache(int capacity) : cap(capacity), size(0) {
        head = new LFUCacheNode();
        tail = new LFUCacheNode();
        LFUhead = new LFUCacheNode();
        LFUtail = new LFUCacheNode();
        tail->back = head;
        head->next = tail;
        LFUtail->back = LFUhead;
        LFUhead->next = LFUtail;
    }

    int get(int key) { // Makes the key MRU, frequency++ if in cache
        int ans = -1;
        if (location.count(key)) { // key exists
            LFUCacheNode* node = location[key];
            // LFUCacheNode* LFUnode = LFUlocation[key];
            ans = node->value;
            add2front(node, head); // MRU
            updatefreq(key);
        }
        return ans;
    }

    void put(int key, int value) { // makes key MRU, freq++, add to hash

        // cout<<"Starting"<<endl;
        // cout<<"key, value "<<key<< " "<<value<<endl;
        //                 cout<<"size, cap "<<size<<" "<<cap<<endl;
        //             //cout<<"Start"<<endl;
        //             LFUCacheNode* carr = head;
        //             while(carr){
        //                 cout<<carr->key<<endl;
        //                 carr= carr->next;
        //             }
        //             //cout<<endl<<endl;
        //             // curr = LFUhead;
        //             // while(curr){
        //             //     cout<<curr->key<<endl;
        //             //     curr = curr->next;
        //             // }
        //              cout<<"END"<<endl<<endl;

        if (location.count(key)) { // already in cache
            LFUCacheNode* node = location[key];
            LFUCacheNode* LFUnode = LFUlocation[key];
            node->value = value;
            // LFUnode->value = value;
            add2front(node, head);
            updatefreq(key);
        } else {
            if (cap == size) { // Remove LFU or LRU from both
                int min_freq = freq[LFUtail->back->key];

                LFUCacheNode* curr = tail->back;
                while (curr != head && freq[curr->key] != min_freq) {       //O(n)
                    curr = curr->back;
                }

                int k = curr->key; // least recent key with the lowest frequency

                removeNode(location[k]);
                removeNode(LFUlocation[k]);
                location.erase(k);
                LFUlocation.erase(k);
                freq.erase(k);
                size--;
            }
            // add to cache; size++, new node in LFUCache goes at
            // tail{LFUtail->back} because the frequency is 1 which is always <=
            // any other frequency
            LFUCacheNode* node = new LFUCacheNode(key, value);
            LFUCacheNode* LFUnode = new LFUCacheNode(key, value);
            // add node to front of LRU DLL, to the back of LFU DLL
            freq[key] = 1;
            add2front(node, head);
            location[key] = node;
            add2last(LFUnode, LFUtail);
            LFUlocation[key] = LFUnode;
            size++;
        }

        // cout<<"key, value "<<key<< " "<<value<<endl;
        //                 cout<<"size, cap "<<size<<" "<<cap<<endl;
        //             cout<<"Start"<<endl;
        //             LFUCacheNode* curr = head;
        //             while(curr){
        //                 cout<<curr->key<<endl;
        //                 curr= curr->next;
        //             }
        //             //cout<<endl<<endl;
        //             // curr = LFUhead;
        //             // while(curr){
        //             //     cout<<curr->key<<endl;
        //             //     curr = curr->next;
        //             // }
        //              cout<<"END"<<endl<<endl;
    }
};



