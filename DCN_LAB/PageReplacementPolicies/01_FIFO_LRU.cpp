// we are given a vector that contains the pages, capacity of ram and we have to replace pages with FIFO, LRU and Optimal page replacement policies

#include <bits/stdc++.h>
using namespace std;
int FIFO(vector<int> &pages, int capacity) {
    unordered_set<int> memory;   // acting as main memory
    queue<int> qu;
    int pagefaults = 0; // pagefault is the interrupt raised by cpu whenever a running program tries to access the page that belongs to its virtual memory

    // first check if page is already present in main memory, then no need to do anything
    for(auto it : pages) {
        if(memory.find(it) != memory.end()) {
            continue;
        }
        pagefaults++;  

        // implement FIFO
        if(memory.size() == capacity) {  // if memory is full
            memory.erase(qu.front());
            qu.pop();
        }
        qu.push(it);
        memory.insert(it);
    }
    return pagefaults;
} 
// Time Complexity = O(n)
// Space Complexity = O(n){unordered_set} + O(n){queue} = O(n)

int LRU(vector<int> &pages, int capacity) {
    unordered_set<int> memory;
    unordered_map<int, int> mpp;  // to store pages along with access time and remove Least Recently used page
    int pagefaults = 0;

    for(auto it : pages) {
        if(memory.find(it) != memory.end()) {
            mpp[it]++;  // even if page is present in memory, it will still be counted as recently accessed
            continue;
        }
        pagefaults++;
        if(memory.size() == capacity) {
            int lru;  // for least recently accessed, sort the map keys according to their values
                           // and the key having least value will be counted as least recently accessed, because recently accessed ones will have higher values
            int min = INT_MAX;
            for(auto it2 : memory) {
                if(mpp[it2] < min) {
                    min = mpp[it2];
                    lru = it2;
                }
            }
            memory.erase(lru);
            mpp.erase(lru);
        }
        memory.insert(it);
        mpp[it]++;
    }
    return pagefaults;
}
// Time Complexity = O(n){to iterate in vector 'pages'} * O(size of mpp){to iterate in map 'mpp' to find least recently accessed page every time we insert new page after capacity is full}
//                 = O(n ^ 2)

// Space Complexity = O(n){for unordered_set} + O(n){for unordered_map} = O(n)

int main() {
    vector<int> pages = {7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2};
    int capacity = 4;
    int totalRequest = pages.size();

    int fifo_pagefaults = FIFO(pages, capacity);
    int fifo_hits = totalRequest - fifo_pagefaults;
    cout << "FIFO Page faults = " << fifo_pagefaults << " FIFO hits = " << fifo_hits << "\n";

    int lru_pagefaults = LRU(pages, capacity);
    int lru_hits = totalRequest - lru_pagefaults;
    cout << "LRU Page faults = " << lru_pagefaults << " LRU hits = " << lru_hits;
    return 0;
}