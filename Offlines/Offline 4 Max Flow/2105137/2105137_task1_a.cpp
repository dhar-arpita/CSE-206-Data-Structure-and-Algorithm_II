#include<bits/stdc++.h>
using namespace std;


bool bfs(int n ,int src,int sink,vector<int>&parent , vector<vector<int>>&residual){
    vector<int>visited(n+1 , false);
    queue<int>pq;
    pq.push(src);
    visited[src] = true;
    parent[src] = -1;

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

void maxFlow(int n, int src,int sink , vector<vector<int>>&graph,vector<int>&nodeFlow){
    
    
    vector<vector<int>>residual(n+1 , vector<int>(n+1));

     for(int i = 0 ;i <= n ; i++){
        for(int j = 0 ; j <= n ; j++){
            residual[i][j] = graph[i][j];
        }
     }



     int max_flow = 0;
     vector<int>parent(n+1);

     while(1){
        bool path_found = bfs(n,src,sink,parent,residual);
      
        if(!path_found){
            break;
        }
        
       
        int flow = INT_MAX;
         
         int i = sink;
         while(i != src){
            int j = parent[i];
            flow = min(flow,residual[j][i]);
            i = j;
         }

         for(int k = sink; k != src ; k = parent[k]){
            int j = parent[k];
            residual[j][k] -= flow;
            residual[k][j] += flow;
            nodeFlow[j] += flow;
         }
        

         max_flow += flow;
     }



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
    vector<int>nodeFlow(n+1 , 0);

  maxFlow(n,s,t,g,nodeFlow);


      int max = INT_MIN;
      int maxin;
    for(int i = 0 ; i < nodeFlow.size(); i++){
        if(max < nodeFlow[i] && i != s && i != t){
            maxin = i;
            max = nodeFlow[i];
        }

    }

    cout<<maxin<<" "<<max<<endl;
}