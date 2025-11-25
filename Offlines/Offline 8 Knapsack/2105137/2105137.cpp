#include <bits/stdc++.h>
using namespace std;

void generateTestCases(int item, int capacity, vector<int> &weight, vector<int> &value, double epsilon)
{
   
    for (int i = 0; i < item; ++i)
    {
        
        value[i] = rand() % 1000 + 1; 
        weight[i] = value[i] * (1 + epsilon); 
    }
}




void knapsack(int item, int capacity, vector<int> &weight, vector<int> &value, bool first, double theta, vector<int> originalValues)
{
    int totalvalue = 0 ;

      for(int i = 0 ; i < item ; i++){
        totalvalue += value[i];
      }

     //initialize dp table

    vector<vector<long double>> dp(item + 1, vector<long double>(totalvalue + 1, INT_MAX));

    for (int i = 0; i <= item; i++)
        dp[i][0] = 0;

    for (int i = 1; i <= item; ++i)
    {
        for (int j = 1; j <= totalvalue; j++)
        {
            dp[i][j] = dp[i - 1][j];
                  if (j >= value[i - 1] && dp[i - 1][j - value[i - 1]] != INT_MAX && dp[i][j] != 0)
                  {
                      dp[i][j] = min(dp[i - 1][j], weight[i - 1] + dp[i - 1][j - value[i - 1]]);

                  }
        }
    }

    

    int ans = 0;
    for (int i = 0; i <= totalvalue; i++)
    {
        if (dp[item][i] <= capacity)
            ans = max(ans, i);
    }

    if(first){
        cout << "Original Instance: " << endl;
        cout << "Answer: " << ans << endl;
        cout << "Used Weight: " << dp[item][ans] << endl;
        vector<int> index;
        int v = ans;
        for (int i = item; i > 0 && v > 0; i--)
        {
            if (dp[i][v] != dp[i - 1][v])
            {
                
                index.push_back(i);
                 v -= value[i-1];
            }
        }
        cout << "Indices : ";
        for (int i = 0; i < index.size(); i++)
        {
            cout << index[i] << " ";
        }
        cout << endl;

        cout << endl;
        return;
    }
    cout << "Answer of reduced instance : " << ans << endl;
    cout <<setprecision(16)<< "Answer of reduced instance multiplied by theta: " << (ans * theta) << endl;
    cout << "Used weight : " << dp[item][ans] << endl;

   

    vector<int> index;
    int v = ans;
    for (int i = item; i > 0 && v > 0; i--)
    {
        if (dp[i][v] != dp[i - 1][v])
        {
           
            index.push_back(i);
            v -= value[i-1];
        }
    }
    cout << "Indices : ";
    for (int i = 0; i < index.size(); i++)
    {
        cout << index[i] << " ";
    }
    cout << endl;

    
    int valueSum = 0;
        for(int i = 0; i < index.size(); i++){
            valueSum += originalValues[index[i] - 1];
          
        }

        cout << "Answer of Original instance(Rounded Up): " << valueSum << endl;
        cout << "Used Weight: " << dp[item][ans] << endl;
        cout <<setprecision(16)<< "Ratio: " << (ans * theta) / valueSum << endl;
        cout << endl;

}

void fpts(double epsilon,int Max, int item, int capacity, vector<int> &weight, vector<int> &value)
{
    double theta = (epsilon*Max) /(2.0 * item);
    cout<<"Rounded Instance with Eps : "<<epsilon<<endl;
    cout<<setprecision(16)<<"Theta : "<<theta<<endl;
    vector<int>rounded(item);

    for(int i = 0 ; i < item ; i++){
        rounded[i] = round((value[i])/(theta) + 0.5);
    }

    knapsack(item, capacity, weight, rounded, false, theta, value);
}

int main()
{
    freopen("in.txt", "r", stdin);
    freopen("out.txt", "w", stdout);
   

    int item,capacity;
    cin>>item>>capacity;

    vector<int> weight(item);
    vector<int> value(item);

    for (int i = 0; i < item; i++)
        cin >> value[i] >> weight[i];


    
    bool first = true;
    vector<int> dummyVal;

    knapsack(item, capacity, weight, value, first, 0, dummyVal);

    int Max = 0;
    for (int i = 0; i < item; i++)
    {
        Max = max(value[i], Max);
    }
 

    double epsilon[] = {0.5, 0.2, 0.1, 0.05};
    for (int i = 0; i < 4; i++)
    {
        fpts(epsilon[i],Max, item, capacity, weight, value);
        
    }


    double ei = 0.05;
    generateTestCases(item, capacity, weight, value, ei);
    knapsack(item, capacity, weight, value, first, 0, dummyVal);
    fpts(ei,Max, item, capacity, weight, value);

 



}