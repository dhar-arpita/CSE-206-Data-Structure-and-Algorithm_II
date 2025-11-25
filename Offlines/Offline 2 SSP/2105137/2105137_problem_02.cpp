#include<bits/stdc++.h>
using namespace std;
vector<pair<pair<int,int>,int>>adj;
bool isNegativeCycle;
vector<int>dis;


void belmanFordAlgo(int n, int s){

     dis.resize(n+1);

    for(int i = 0 ; i <= n ;i++){
        dis[i] =INT_MAX;
    }
  isNegativeCycle = false;
  
   dis[s] = 0;

  for(int i = 1 ; i <= n ; i++){
        for(int j = 0 ; j < adj.size() ; j++){
            int u = adj[j].first.first;
            int v = adj[j].first.second;

            int cost = adj[j].second;

            if(dis[u] != INT_MAX && dis[v] > dis[u] + cost){

                if(i == n){
                    isNegativeCycle = true;
                }
                   else{ 
                    dis[v] = dis[u] + cost;
                   }
                }
                 
        }
    }

    
    }


int main(){

     int n,m;
    cin>>n>>m;

   
  
    for(int i = 0 ; i < m ; i++){
        int u,v,w;
        cin>>u>>v>>w;

       adj.push_back({{u,v},w});

    }

      int A , B;
      cin>>A>>B;


      int L,H;
      cin>>L>>H;

      int S,D;
      cin>>S>>D;
     

      belmanFordAlgo(n,S);

      int cost;

      if(isNegativeCycle == false){
            cost = dis[D];
      }
      


      for(int i = L ; i <= H ; i++){

        
         adj.push_back({{A,B},i});
         belmanFordAlgo(n,S);

          if(isNegativeCycle){
              adj.pop_back();
            
          }
          else if(dis[D] != INT_MAX && dis[D] < cost){
              cout<<i<<" "<<dis[D]<<endl;
              return 0;
          }

          else{
            adj.pop_back();
          }

           

      }

      cout<<"Impossible"<<endl;
      }
      


    


    

 