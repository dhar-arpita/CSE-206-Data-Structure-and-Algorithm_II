#include<bits/stdc++.h>
using namespace std;
const long long MOD = 1'000'000'007;
vector<string> names;


bool isPrime(int num) {
    if (num <= 1)
        return false;
    if (num <= 3)
        return true;
    if (num % 2 == 0 || num % 3 == 0)
        return false;
    
    for (int i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0)
            return false;
    }
    return true;
}

int nextPrime(int num) {
    if (num <= 1)
        return 2;
    int prime = num;
    bool found = false;

    while (!found) {
        prime++;
        if (isPrime(prime))
            found = true;
    }
    return prime;
}


long long h1(const string& s) {
    long long hash = 0;
    for (auto& c : s) {
        hash = (((hash << 6) + (hash << 16) - hash) + c) % MOD;
    }
    return hash;
}

long long h2(const string& s) {
    long long hash = 5381;
    for (auto& c : s) {
        hash = (((hash << 5) + hash) + c) % MOD;
    }
    return hash;
}


long long h3(const string& s) {
    const long long p = 31;
    long long q = 1;
    long long hash = 0;
    for (auto& c : s) {
        hash = (hash + (c - 'a' + 1) * q) % MOD;
        q = (q * p) % MOD;
    }
    return hash;
}


class Element{
    public:
   string key;
   int value;

   Element(const string& key , int value){
    this->key = key;
    this->value = value;
   }
};


class Hash{

    public:
   int tablesize;
   int size;
   int collisions;
   int probeCount;
   const int c1 = 7;
   const int c2 = 8;
   Element** slot;
   bool* flag;

   
   Hash(int tablesize){
      this->tablesize = tablesize ;
      this->size = 0;
      this->collisions = 0;
      this->probeCount = 0;

       slot = new Element*[tablesize];
       for(int i = 0 ; i < tablesize ; i++){
        slot[i] = nullptr;
       }

       flag = new bool[tablesize];

       for(int i = 0; i < tablesize ; i++){
           flag[i] == false;
       }


   }


  


   int InHash(const string& key,int i){
    int h = h1(key) % tablesize;
    h = (h + c1*i*auxHash(key)) % tablesize;
    h = (h + c2*i*i) % tablesize;
    return h;
   }

   int auxHash(const string& s){
    int ah = 1 + h3(s)%(tablesize -1);
    return ah;
   }

   int FreeSlot(const string& key){
    int j = 0;
  
    int k = auxHash(key);

    while(j < tablesize){
          int i = InHash(key , j);
        if(slot[i] == nullptr){
            return i;
        }

        collisions++;
        j++;
    }

    
     return -1;
   }

   void insert(const string& key , int value){
    int i = FreeSlot(key);
    if(i != -1){
    slot[i] = new Element(key , value);
    flag[i] = false;
    size++;
    }
   }

    bool erase(const string& key){
    int i = searchNode(key);
    if(i != -1){
        delete slot[i];
        slot[i] = nullptr;
        flag[i] = true;
        size--;
        return true;
    }else{
        return false;
    }
   }

   int searchNode(const string& key){
    int i =0;
    int v = auxHash(key);

    while(i < tablesize){
         int u = InHash(key,i);
          probeCount++;
       if(slot[u] != nullptr){
            if(slot[u]->key == key)
                  return u;
        }
       
       else{
            if(!flag[u]){
                break; //never inserted
            }
        }
       
        i++;

    }

    return -1;

   }

   int search(const string& key){
     int i = searchNode(key);
     if(i != -1){
        return slot[i]->value;
     }else{
        return -1;
     }
   }

   

};

void test(int n , int m){
    Hash ht(n),ht1(n);
    srand(5);
    for(int i = 1 ;i <= m ; i++){
        string s;
        for(int j = 0 ; j < 7 ; j++){
            s.push_back('a' + rand() %  26);

        }
       if(ht.search(s) == -1){
           ht.insert(s,i);
           ht1.insert(s,i);
           names.push_back(s);
           
       }
    }

    ht.probeCount = 0;
    ht1.probeCount = 0;
    int q = m / 10;
    for(int i = 0 ; i < q ; i++){
        int j = rand() % q;
        ht.search(names[j]);
        ht1.search(names[j]);

    }
    
   cout<<"For hash table 1"<<endl;
    cout << "N = " << ht.tablesize << endl;
    cout << "#Entry = " << ht.size << endl;
    cout << "#Collisions = " << ht.collisions << endl;
    cout << "#Proves = " << ht.probeCount << endl;
    cout << "Avg Probes = " << ((double) ht.probeCount / q) << endl;
    cout << endl;

      cout<<"for hash table 2"<<endl;
     cout << "N = " << ht1.tablesize << endl;
    cout << "#Entry = " << ht1.size << endl;
    cout << "#Collisions = " << ht1.collisions << endl;
    cout << "#Proves = " << ht1.probeCount << endl;
    cout << "Avg Probes = " << ((double) ht1.probeCount / q) << endl;
    cout << endl;


}



int main(){
     int num[] = {5000,10000,20000};
  

    for(auto n : num){
          int nextPrimeNum = nextPrime(n);
           test(n,10000);


    }
}