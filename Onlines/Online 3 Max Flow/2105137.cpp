#include<bits/stdc++.h>
using namespace std;


bool bfs(int m,int n ,int s,int t,int parent[] , vector<vector<int>>&rGraph)
{
    
    bool visited[m+n+2];
   for(int i = 0 ; i < m+n+2 ; i++){
    visited[i] = false;
   }
    
    queue<int> q;
    q.push(s);
    visited[s] = true;
    parent[s] = -1;
 
 
    while (!q.empty()) {
        int u = q.front();
        q.pop();
 
        for (int v = 0; v <= m+n+1; v++) {
            if (visited[v] == false && rGraph[u][v] > 0) {
                if (v == t) {
                    parent[v] = u;
                    return true;
                }
                q.push(v);
                parent[v] = u;
                visited[v] = true;
            }
        }
    }
 
   
    return false;
}
 

int maxFlow(int m,int n,int s,int t,vector<vector<int>>&graph)
{
    int u, v;

 
    
    vector<vector<int>>rGraph(m+n+2,vector<int>(m+n+2));
                  
    for (u = 0; u < m+n+2; u++)
        for (v = 0; v < m+n+2; v++)
            rGraph[u][v] = graph[u][v];
 
    int parent[m+n+2]; 
 
    int max_flow = 0; 
    while (bfs(m,n,s,t,parent,rGraph)) {
          
          int mno,nno;
        int path_flow = INT_MAX;
        for (v = t; v != s; v = parent[v]) {
            u = parent[v];
            path_flow = min(path_flow, rGraph[u][v]);
            if(parent[u] == s){
                       mno = u;
            }
         
            nno = parent[t] - m;
           
            
        }
         cout<<"MAN "<<mno<<" - WOMAN "<<nno<<endl;
 
        
        for (v = t; v != s; v = parent[v]) {
            u = parent[v];
            rGraph[u][v] -= path_flow;
            rGraph[v][u] += path_flow;
        }
 
      
        max_flow += path_flow;
       
    }
 

    return max_flow;
}

int main(){
    int m,n;
    cin>>m>>n;
   
   vector<vector<int>>g(m+n+2,vector<int>(m+n+2));

   vector<int>height;
   vector<int>age;
   vector<int>id;

   for(int i = 1 ; i <= m ; i++){
        int h,a,d;
        cin>>h>>a>>d;
        height.push_back(h);
        age.push_back(a);
        id.push_back(d);
        g[0][d] = 1;//adding source to all men
   }


   for(int j = 1 ; j <= n ; j++){
        int h,a,d;
        cin>>h>>a>>d;
        cout<<d<<endl;

        for(int i = 1 ; i <= m ;i++){
            if(abs(h - height[i-1]) <= 10 && abs(a - age[i-1]) <= 5){
                    g[i][j] = 1;
            }
        }
        g[ j + m][m+n+1] = 1;
       // cout<<j+m<<endl;
   }




   int ans = maxFlow(m,n,0,m+n+1,g);
   cout<<ans<<endl;
}