#include<bits/stdc++.h>
using namespace std;


bool bfs(int m,int n ,int src,int sink,vector<int>&parent , vector<vector<int>>&residual){
    vector<int>visited(m+n+2 , false);
    queue<int>pq;
    pq.push(src);
    visited[src] = true;

    while(!pq.empty()){
        int j = pq.front();
        pq.pop();

        for(int k = 0 ; k <= m+n+1 ; k++){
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

int maxFlow(int m,int n, int src,int sink , vector<vector<int>>&graph){
    
    
    vector<vector<int>>residual(m+n+2 , vector<int>(m+n+1));

     for(int i = 0 ;i <= m+n+1 ; i++){
        for(int j = 0 ; j <= m+n+1 ; j++){
            residual[i][j] = graph[i][j];
        }
     }



     int max_capacity = 0;
     vector<int>parent(m+n+2);

     while(1){
        bool path_found = bfs(m,n,src,sink,parent,residual);
      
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

     
     

     return max_capacity;

}


int main(){
    int m,n;
    cin>>m>>n;
   
   vector<vector<int>>g(m+n+2,vector<int>(m+n+2));

   vector<int>height;
   vector<int>age;
   vector<int>divorce;

   for(int i = 1 ; i <= m ; i++){
        int h,a,d;
        cin>>h>>a>>d;
        height.push_back(h);
        age.push_back(a);
        divorce.push_back(d);
        g[0][i] = 1;//adding source to all men
   }


   for(int j = m+1 ; j <= m+n ; j++){
        int h,a,d;
        cin>>h>>a>>d;

        for(int i = 1 ; i <= m ;i++){
            if(abs(h - height[i-1]) <= 10 && abs(a - age[i-1]) <= 5 && d == divorce[i-1]){
                    g[i][j] = 1;
            }
        }
        g[j][m+n+1] = 1;
   }


   int ans = maxFlow(m,n,0,m+n+1,g);
   cout<<ans<<endl;
}