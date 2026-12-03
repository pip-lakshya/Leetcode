class Solution {
private:
    vector<int> topoSort(int totalNodes, vector<vector<int>>& adj, vector<int>& indegree) {
        queue<int> q;
        for (int i = 0; i < totalNodes; i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }
        
        vector<int> order;
        while (!q.empty()) {
            int curr = q.front();
            q.pop();
            order.push_back(curr);
            
            for (int next : adj[curr]) {
                if (--indegree[next] == 0) {
                    q.push(next);
                }
            }
        }
        
        return (order.size() == totalNodes) ? order : vector<int>{};
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // Step 1: Assign unique group IDs to ungrouped items (group[i] == -1)
        int groupId = m;
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = groupId++;
            }
        }
        
        // Step 2: Build both Item Graph and Group Graph
        vector<vector<int>> itemAdj(n);
        vector<int> itemIndegree(n, 0);
        
        vector<vector<int>> groupAdj(groupId);
        vector<int> groupIndegree(groupId, 0);
        
        for (int curr = 0; curr < n; curr++) {
            for (int prev : beforeItems[curr]) {
                itemAdj[prev].push_back(curr);
                itemIndegree[curr]++;
                
                if (group[prev] != group[curr]) {
                    groupAdj[group[prev]].push_back(group[curr]);
                    groupIndegree[group[curr]]++;
                }
            }
        }
        
        // Step 3: Topologically sort both Items and Groups independently
        vector<int> itemOrder = topoSort(n, itemAdj, itemIndegree);
        vector<int> groupOrder = topoSort(groupId, groupAdj, groupIndegree);
        
        if (itemOrder.empty() || groupOrder.empty()) {
            return {};
        }
        
        // Step 4: Bucket sorted items into their respective groups
        vector<vector<int>> itemsInGroup(groupId);
        for (int item : itemOrder) {
            itemsInGroup[group[item]].push_back(item);
        }
        
        // Step 5: Assemble final answer following the sorted group order
        vector<int> result;
        for (int g : groupOrder) {
            for (int item : itemsInGroup[g]) {
                result.push_back(item);
            }
        }
        
        return result;
    }
};