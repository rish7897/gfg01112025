#include<iostream>
#include<vector>
#include<queue>
using namespace std;

// Using Kahn's Algorithm topological sorting

vector<int> findOrder(int n, vector<vector<int>> &prerequisites) {
    // code here
    // Initialize graph and in-degree array
    vector<int>temp;
    vector<vector<int>>order(n, temp);
    vector<int> inDegree(n, 0);
    
    // Build the graph
    for(int i = 0; i < prerequisites.size(); i++){
        int src = prerequisites[i][1];
        int dest = prerequisites[i][0];
        order[src].push_back(dest);
        inDegree[dest]++;
    }
    
    // Initialize the queue with 
    // courses having in-degree 0
    queue<int> q;
    for(int i = 0; i < n; i++){
        if(inDegree[i] == 0){
            q.push(i);
        }
    }
    vector<int>ans;
    
    // Process nodes with BFS
    while(!q.empty()){
        for(int i = 0; i < order[q.front()].size(); i++){
            // Reduce in-degree for neighbors
            inDegree[order[q.front()][i]]--;
            if(inDegree[order[q.front()][i]] == 0){
                q.push(order[q.front()][i]);
            }
        }
        ans.push_back(q.front());
        q.pop();
    }
    
    // Check if the topological sort 
    // is possible (i.e., no cycle)
    if(order.size() == n){
        return ans;
    }
    return {};
}