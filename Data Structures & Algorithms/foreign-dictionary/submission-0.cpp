#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    vector<int> topoSort(int V, vector<vector<int>>& adj) {
        vector<int> indeg(V, 0);

        for (int i = 0; i < V; i++) {
            for (int it : adj[i]) {
                indeg[it]++;
            }
        }

        queue<int> q;
        for (int i = 0; i < V; i++) {
            if (indeg[i] == 0) {
                q.push(i);
            }
        }

        vector<int> topo;

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            topo.push_back(node);

            for (int it : adj[node]) {
                indeg[it]--;
                if (indeg[it] == 0) {
                    q.push(it);
                }
            }
        }

        return topo;
    }

public:
    string foreignDictionary(vector<string>& words) {
        unordered_set<char> chars;

        // Collect all unique characters
        for (auto &w : words) {
            for (char c : w) {
                chars.insert(c);
            }
        }

        vector<vector<int>> adj(26);

        // Build graph
        for (int i = 0; i < words.size() - 1; i++) {
            string a = words[i];
            string b = words[i + 1];

            int len = min(a.size(), b.size());
            bool found = false;

            for (int j = 0; j < len; j++) {
                if (a[j] != b[j]) {
                    adj[a[j] - 'a'].push_back(b[j] - 'a');
                    found = true;
                    break;
                }
            }

            // Invalid prefix case
            if (!found && a.size() > b.size()) {
                return "";
            }
        }

        vector<int> topo = topoSort(26, adj);

        string ans;
        for (int x : topo) {
            char c = x + 'a';
            if (chars.count(c)) {
                ans.push_back(c);
            }
        }

        // Cycle detected
        if (ans.size() != chars.size()) {
            return "";
        }

        return ans;
    }
};