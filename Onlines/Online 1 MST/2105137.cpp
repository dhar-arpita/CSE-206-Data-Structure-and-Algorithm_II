#include<bits/stdc++.h>
using namespace std;

 vector<pair<pair<int,int>,int>>adj;

 bool comp(pair<pair<int,int>,int>&a , pair<pair<int,int>,int>&b){
   return a.second < b.second;
 }


 int find(int node , vector<int>&parent){
   if(node == parent[node]){
      return node;
   }

   return parent[node] = find(parent[node],parent);
 }


 void Union(int u,int v , vector<int>&parent,vector<int>&rank){
   if(rank[u] < rank[v]){
      parent[u] = v;
   }

   else if(rank[u] > rank[v]){
      parent[v] = u;
   }

   else{
      parent[v] = u;
      rank[u]++;
   }

 }

 int totalCost(int n , vector<int>&parent , vector<int>&rank){
   int total = 0;
    for(int i = 0 ; i < adj.size(); i++){
      int u = adj[i].first.first;
      int v = adj[i].first.second;

      int cost = adj[i].second;


      int pu =  find(u,parent);
      int pv = find(v,parent);

      if(pu != pv){
         Union(pu,pv,parent,rank);
         total += cost;
      }
    }

    return total;
 }





 

int main(){
 int n;
 cin>>n;
 vector<pair<int,int>>houses;
 for(int i = 0 ; i < n;i++){
   int u,v;
   cin>>u>>v;

   houses.push_back({u,v});

   
 }



 for(int i = 0; i < houses.size() -1 ; i++){
      for(int j = i+1 ; j < houses.size() ; j++){
         int cost = abs(houses[i].first - houses[j].first) + abs( houses[i].second - houses[j].second);
         adj.push_back({{i,j},cost});

      }
 }

 vector<int>parent(n+1 , -1);
 vector<int>rank(n+1 , 0);

 for(int i = 0 ; i <= n ;i++){
   parent[i] = i;
   rank[i] = 0;
 }

  sort(adj.begin() , adj.end(),comp);


  int total = totalCost(n,parent,rank);
  cout<<total<<endl;


}
