#include<bits/stdc++.h>
using namespace std;

bool comp(pair<int,int>&a , pair<int,int>&b){
    return a.second < b.second;
}

int main(){
    int n,m;
    cin>>n>>m;

    vector<vector<int>>dp(n+1,vector<int>(n+1));
    for(int i = 0 ; i < n ; i++){
        for(int j = 0 ; j < n ; j++){
            if(i == j){
                dp[i][j] = 0;
            }
            else{
            dp[i][j] = INT_MAX;
            }
        }
    }

    for(int i = 0 ; i < m ; i++){
           int u,v,w;
           cin>>u>>v>>w;
           dp[u-1][v-1] = w;
           dp[v-1][u-1] = w;
    }

    int cost;
    cin>>cost;
  

   //floyed algo  

    for(int i = 0 ; i < n ; i++){
        for(int j = 0 ; j < n ; j++){
            for(int k = 0 ; k < n; k++){
                if( j != k && i != j && i != k){
                    if(dp[j][i] != INT_MAX && dp[i][k] != INT_MAX){
                            int shortest_distance = dp[j][i] + dp[i][k];
                                if(shortest_distance < dp[j][k]){
                                    dp[j][k] = shortest_distance;
                     }
                    }
                }
            }
        }
        
    }

    
  
   
      vector<pair<int,int>>cityCount; 
      int count = 0;

    for(int i = 0 ; i < n ; i ++){
        for(int j = 0 ; j < n ; j++){
            if(dp[i][j] != INT_MAX && dp[i][j] <= cost && i != j){
                     count++;
            }
             
        }
        cityCount.push_back({i+1 , count});
        count = 0;
    }

    
    sort(cityCount.begin(),cityCount.end(),comp);

    for(int i = 0 ; i < cityCount.size() ; i++){
        if(cityCount[i].second == cityCount[0].second){
            cout<<cityCount[i].first<<" ";
        }
        else{
              return 0;
        }
    }




}

/*
4 4
1 2 3
2 3 1
2 4 4
3 4 1
4
1 4

4 6
1 2 8
1 4 1
2 3 1
3 1 4
4 2 2
4 3 9 
4
1 2 3 4

4 6
1 2 8
1 4 1
2 3 1
3 1 4
4 2 2
4 3 9 
3
1 3

5 8
1 2 2
1 3 4
1 5 8
2 3 3
2 4 5
2 5 2
3 4 1
4 5 1 
4
1 4

5 6
1 2 2
1 5 8
2 3 3
2 5 2
3 4 1
4 5 1 
2
1





*/