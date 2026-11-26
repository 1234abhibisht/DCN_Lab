// in optimal replacement we replace the page that could not be gonna use in near future

// we are given a vector that contains the pages, capacity of ram and we have to replace pages with FIFO, optimal and Optimal page replacement policies

#include <bits/stdc++.h>
using namespace std;
int findFarthestPage(const unordered_set<int>& frames, const vector<int>& pages, int nextIdx) {
    int victim = -1;
    int farthest = nextIdx;

    for (int f : frames) {
        int j;
        for (j = nextIdx; j < (int)pages.size(); j++) {
            if (pages[j] == f) {
                // Found next occurrence; keep track of the farthest one
                if (j > farthest) {
                    farthest = j;
                    victim = f;
                }
                break;
            }
        }
        // If page 'f' is never referenced again, it is the ideal victim
        if (j == (int)pages.size()) {
            return f;
        }
    }
    return victim;
}
int optimalReplacement(vector<int> &pages, int capacity) {
    unordered_set<int> memory;
    int pagefaults = 0;
    // to track page that will be used farthest in future we will use a function
    for(auto it : pages) {
        if(memory.find(it) != memory.end()) {
            continue;
        }
        pagefaults++;
        if(memory.size() == capacity) {
            int page_to_remove;
            memory.erase(page_to_remove);
        }
        memory.insert(it);
    }
    return pagefaults;
}
int main() {
    vector<int> pages = {7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2};
    int capacity = 4;
    int totalRequest = pages.size();

    int optimal_pagefaults = optimalReplacement(pages, capacity);
    int optimal_hits = totalRequest - optimal_pagefaults;
    cout << "optimal Page faults = " << optimal_pagefaults << " optimal hits = " << optimal_hits;
    return 0;
} 