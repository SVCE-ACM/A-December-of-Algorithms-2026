#include<bits/stdc++.h>
using namespace std;

vector<int> bootOrder(const vector<vector<int>> &adj, vector<int> &indegree)
{
    priority_queue<int, vector<int>, greater<int>> pq;
    vector<int> order;
    for(int i = 0 ; i<adj.size() ; i++)
    {
        if(indegree[i]==0)
            pq.push(i);
    }

    while(!pq.empty())
    {
        int node = pq.top();
        pq.pop();
        order.push_back(node);

        for( int neighbour : adj[node])
        {
            indegree[neighbour]--;
            if(indegree[neighbour]==0)
                pq.push(neighbour);
        }
    }

    if(indegree.size()!=order.size())
        return {-1};
    else
        return order;
}

int main(){

    int n,m,a,b;
    cin>>n>>m;

    vector<vector<int>> adj(n);
    vector<int> indegree(n,0); 
    vector<int> ans;
    for(int i = 0 ; i<m ; i++)
    {
        cin>>a>>b;
        adj[a].push_back(b);
        indegree[b]++;
    } 

    ans = bootOrder(adj, indegree);
    for(const int &x : ans)
        cout<<x<<' ';
}