#include<bits/stdc++.h>
using namespace std;



void dfs(int n ,int src,vector<vector<int>>&residual,vector<bool>&visited){
    visited[src] = true;
    for(int i = 1 ; i <= n ; i++){
        if(!visited[i] && residual[src][i] != 0){
            dfs(n,i,residual,visited);
        }
    }

}


bool bfs(int n ,int src,int sink,vector<int>&parent , vector<vector<int>>&residual){
    vector<int>visited(n+1 , false);
    queue<int>pq;
    pq.push(src);
    visited[src] = true;

    while(!pq.empty()){
        int j = pq.front();
        pq.pop();

        for(int k = 1 ; k <= n ; k++){
             if(!visited[k] && residual[j][k] > 0){
                if(k == sink){
                    parent[k] = j;
                    return true;
                }

                pq.push(k);
                parent[k] = j;
                visited[k] = true;
             }
        }
    }

    return false;


}

int maxFlow(int n, int src,int sink , vector<vector<int>>&graph){
    
    
    vector<vector<int>>residual(n+1 , vector<int>(n+1));

     for(int i = 0 ;i <= n ; i++){
        for(int j = 0 ; j <= n ; j++){
            residual[i][j] = graph[i][j];
        }
     }



     int max_capacity = 0;
     vector<int>parent(n+1);

     while(1){
        bool path_found = bfs(n,src,sink,parent,residual);
      
        if(!path_found){
            break;
        }
        
       
        int capacity = INT_MAX;
         
         int i = sink;
         while(i != src){
            int j = parent[i];
            capacity = min(capacity,residual[j][i]);
            i = j;
         }

         for(int k = sink; k != src ; k = parent[k]){
            int j = parent[k];
            residual[j][k] -= capacity;
            residual[k][j] += capacity;
        
         }
        

         max_capacity += capacity;
     }

     vector<bool>visited(n+1,false);
     dfs(n,src,residual,visited);


     cout<<"[{"<<src;

     for(int i = 1 ; i<= n ; i++){
        if(visited[i] && i != src){
                cout<<","<<i;
            }
        }

      cout<<"},{";  

    for(int i = 1 ; i<= n ; i++){
        if(!visited[i] && i != sink){
                cout<<i<<",";
            }
        }

        cout<<sink<<"}]"<<endl;
     

     return max_capacity;

}




int main(){

    int n,m;
    cin>>n>>m;

    vector<vector<int>>g(n+1,vector<int>(n+1));

    for(int i = 0 ; i <= n ; i++){
        for(int j = 0 ; j <= n ; j++){
            g[i][j] = 0;
        }
    }


    for(int i = 0 ; i < m ; i++){
        int u , v,c;
        cin>>u>>v>>c;
        g[u][v] = c;
    }



    int s,t;
    cin>>s>>t;
  

  int ans = maxFlow(n,s,t,g);
  cout<<ans<<endl;
}