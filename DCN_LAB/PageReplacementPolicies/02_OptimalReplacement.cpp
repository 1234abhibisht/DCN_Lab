// in optimal replacement we replace the page that could not be gonna use in near future

// we are given a vector that contains the pages, capacity of ram and we have to replace pages with FIFO, optimal and Optimal page replacement policies

#include <bits/stdc++.h>
using namespace std;
// Helper for Optimal: finds the loaded page used farthest in the future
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

    // Fallback if all pages appear at nextIdx (not possible with distinct frames, kept for safety)
    return (victim == -1) ? *frames.begin() : victim;
}

// 3. Optimal Page Replacement (OPT)
// Time: O(N^2 * F), Space: O(F)
int optimalPageReplacement(const vector<int>& pages, int capacity) {
    unordered_set<int> frames;
    int pageFaults = 0;

    for (int i = 0; i < (int)pages.size(); i++) {
        int page = pages[i];

        // Page Hit
        if (frames.find(page) != frames.end()) {
            continue;
        }

        // Page Fault
        pageFaults++;

        // If RAM is full, evict the page needed farthest in the future
        if ((int)frames.size() == capacity) {
            int victim = findFarthestPage(frames, pages, i + 1);
            frames.erase(victim);
        }

        frames.insert(page);
    }

    return pageFaults;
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
