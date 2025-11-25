#include<bits/stdc++.h>
using namespace std;
typedef pair<int,int>ipair;
unordered_map<int,list<ipair>>adj;

int main(){

    int n,m;
    cin>>n>>m;
   
    vector<int>tax;
    for(int i = 0 ; i < n ; i++){
        int t;
        cin>>t;
        tax.push_back(t);

    }
    for(int i = 0 ; i < m ; i++){
        int u ,v;
        cin>>u>>v;
        int cost_1 = tax[u-1];
        int cost_2 = tax[v-1];
     
        adj[u].push_back({v,cost_2});
        adj[v].push_back({u,cost_1});

    }
    vector<int>distance(n+1);
    for(int i = 0 ; i <= n ; i++){
        distance[i] = INT_MAX;
    }
    priority_queue<ipair,vector<ipair>,greater<ipair>>pq;
    int src = 1,des = n;
    distance[src] = 0;
    pq.push({0,src});

    while(!pq.empty()){
        int u = pq.top().second;
        pq.pop();

        for(auto i : adj[u]){
            int v = i.first;
            int cost = i.second;

            if(distance[v] > distance[u] + cost){
                distance[v] = distance[u] + cost;
                pq.push({distance[v],v});
            }

        }
    }

    cout<<distance[n]<<endl;
    
}