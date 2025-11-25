#include<bits/stdc++.h>
using namespace std;
typedef pair<int,pair<int,int>>ipair;
unordered_map<int, list<pair<int,int>>>adj;


int main(){
    int n , m , c;
    cin>>n>>m>>c;

  int FuelCost[n+1];

  for(int i = 1 ; i <= n ; i++){
      cin>>FuelCost[i];
  }
 

  

  for(int i = 0 ; i < m ; i++){
     int u,v,d;
     cin>>u>>v>>d;
   adj[u].push_back({v,d});
   adj[v].push_back({u,d});


  }
  
  int S,D;
  cin>>S>>D;
  
  vector<vector<int>>dp(n+1,vector<int>(c+1));

    for(int i = 0 ; i <= n ; i++){
    for(int j = 0; j <= c ; j++){
        dp[i][j] = INT_MAX;
    }
  }

  
  priority_queue<ipair,vector<ipair>,greater<ipair>>queue;
  queue.push({0,{S,0}});
  


while(!queue.empty()){

    ipair Top = queue.top();
    queue.pop();
    int cost = Top.first;
    int city = Top.second.first;
    int fuelLevel = Top.second.second;
    
    

    if(city == D){
        cout<<cost<<endl;
         return 0;
    }


    for(int i = fuelLevel + 1 ; i <= c ; i++){
         int node_cost = FuelCost[city]*(i - fuelLevel) + cost;

         if(node_cost < dp[city][i]){
             
              dp[city][i] = node_cost;
              queue.push({node_cost,{city,i}});

         }
    }




   for(auto v : adj[city]){
        int node = v.first;
        int length = v.second;

        if(fuelLevel >= length && cost < dp[node][fuelLevel - length]){
             dp[node][fuelLevel - length] = cost;
             queue.push({cost,{node,fuelLevel-length}});
        }

    }


}

cout<<"Imposssible"<<endl;

  

}