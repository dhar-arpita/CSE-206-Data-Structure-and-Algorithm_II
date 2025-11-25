#include<bits/stdc++.h>
using namespace std;

class graph{
   unordered_map<int,list<int>>adj;

   public:
    void make_graph(int u , int v){
        adj[u].push_back(v);
    }

   void dfs(int n , vector<bool>&visited, stack<int>&s){
        visited[n] = true;

        for(auto i : adj[n]){
            if(!visited[i]){
                dfs(i,visited,s);
            }
        }
    
     s.push(n);

   }


};

int main(){
    int N ,M;
    cin>>N>>M;

    graph g;

    for(int i = 0 ; i < M ; i++){
        int u,v;
        cin>>u>>v;
        g.make_graph(u,v);

    }

   vector<bool>visited(N+1);
   //cout<<"1"<<endl;
   for(int i = 1 ; i <= N ; i++){
    visited[i] = false;
   }


   stack<int>s;
   for(int i = 1 ; i <= N ; i++ ){
    if(!visited[i]){
        g.dfs(i,visited,s);
    }
   }

   //cout<<"2"<<endl;


   while(!s.empty()){
    cout<<s.top()<<" ";
    s.pop();
   }

}