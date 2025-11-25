#include<bits/stdc++.h>
using namespace std;
const long long MOD = 1'000'000'007;
vector<string> names;
class Hash; 

void  showtable(Hash &h);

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




class node{
   public:
    string key;
    int value;
    node* next;

  
    node(const string&s , int v){
        this->key = s ;
        this->value = v;
        next = NULL;
    }

};


class Hash{
    public:
     node** Hashtable;
     int tableSize;
     int initialsize;
     int insertions;  //how many insertions
     int deletions; 
     int size;
     int collisions; //how many collisions
     int probes;
     int maxchainlen;//maxiumum allowed chain length
     int currchainlen;//maximum chain length of my table


 
     Hash(int N,int C){
        Hashtable = new node*[N];
        this->tableSize = N;
        this->initialsize = N;
        this->maxchainlen = C;
        this->insertions = 0;
        this->size = 0;
        this->deletions = 0;
        this->collisions = 0;
        this->probes = 0;
        this->currchainlen = 0;


        for(int i = 0 ; i < N ; i++){
            Hashtable[i] = NULL;
        }
     }


     int insertAtHash(const string& key){
        int i = h1(key) % tableSize;
        return i ;

     }

    

    void insert(string key, int val){

        

          if(searchNode(key) != NULL){
            //already existed
              return;
          }

          int hash = insertAtHash(key);

          if(Hashtable[hash] !=nullptr){
              ++collisions;

            node* Node = Hashtable[hash];
            int cnt = 0;
             while(Node->next != nullptr){
                 Node = Node->next;
                 cnt++;
             }

             if(currchainlen < cnt +1){
                currchainlen = cnt +1;
             }

             node* newnode = new node(key,val);
             Node->next = newnode;
          }

          else{
            Hashtable[hash] = new node(key,val);
          }
      
      insertions++;
      size++; 

      if(insertions % 100 == 0 && currchainlen >= maxchainlen){
           cout<<"trigger a rehash"<<endl;
            showtable(*this);
            rehashingFORinsert();
            showtable(*this);
            
        } 

     }

     node* searchNode(const string& key, bool isforProbe = false){
        int i = insertAtHash(key);
        node*  curr = Hashtable[i];
        int count = 1;
        while(curr != nullptr){
            if(curr->key == key){
                break;
            }
            curr = curr->next;
            count++;
        }


        if(isforProbe){
            probes += count;
        }

        return curr;
     }

     int search(const string& key) {
        node* node = searchNode(key, true);
        if (node != NULL) {
            return node->value;
        }
        else {
            return -1;
        }
    }

     void rehashingFORinsert(){
          node** oldtable = Hashtable;
          int oldSize = tableSize;
          tableSize = nextPrime(tableSize*2);
          int oldCollisions = collisions;
          currchainlen = 0;
          collisions = 0;
          probes = 0;
          size = 0 ;

          Hashtable = new node*[tableSize];
          for(long long int i = 0 ; i < tableSize ; i++){
            Hashtable[i] = nullptr;
          }

         for( int i = 0 ; i < oldSize ; i++){
            node* node = oldtable[i];
            while(node != nullptr){
                  insert(node->key , node->value);
                  node = node->next;
            }
     }

     for(int i = 0 ; i < oldSize; i++ ){
        node* tempnode = oldtable[i];
        while(tempnode != nullptr){
              node* ToBedelete = tempnode;
              tempnode = tempnode->next;
              delete ToBedelete;
             
        }
     }

     delete[] oldtable;


 }


 node* deleteNode(const string& key) {
        int i = insertAtHash(key);
        node* curr = Hashtable[i];
        node* prev = NULL;
        while (curr != NULL) {
            if (curr->key == key) {
                if (prev == NULL) {
                    Hashtable[i] = curr->next;
                }
                else {
                    prev->next = curr->next;
                }
                break;
            }
            prev = curr;
            curr = curr->next;
        }
        return curr;
    }


    bool erase(const string& key) {
        node* obsoleteNode = deleteNode(key);
        if (obsoleteNode != NULL) {
            
            delete obsoleteNode;
            size--;
            deletions++;
            if(deletions % 100 == 0 && currchainlen < maxchainlen*0.8 && (tableSize / 2) > initialsize){
                  showtable(*this);
                  rehashingFORdelete();
                  showtable(*this);
            }
            return true;



        }
        else {
            return false;
        }
    }



void rehashingFORdelete(){
         node** oldtable = Hashtable;
         int oldSize = tableSize;
         tableSize = nextPrime(tableSize/2);
         int oldCollisions = collisions;
         currchainlen = 0;
         probes = 0;
         collisions = 0;
         size = 0;

          Hashtable = new node*[tableSize];
          for(long long int i = 0 ; i < tableSize ; i++){
            Hashtable[i] = nullptr;
          }

         for( int i = 0 ; i < oldSize ; i++){
            node* node = oldtable[i];
            while(node != nullptr){
                  insert(node->key , node->value);
                  node =node->next;
            }
     }

     for(int i = 0 ; i < oldSize; i++ ){
        node* tempnode = oldtable[i];
        while(tempnode != nullptr){
              node* ToBedelete = tempnode;
              tempnode = tempnode->next;
              delete ToBedelete;
             
        }
     }

     delete[] oldtable;


 }


 




};

void  showtable(Hash &h){
    h.probes = 0;
    int m = names.size();
    int q = m / 10 + 1;


    for(int j = 0 ; j < q ; j++){
        int i = rand() % m;
        h.search(names[i]);
    }

     cout<<" Load Factor = "<<((double) h.size / h.tableSize)<<endl;
    cout << "Avg Probes = " << (double) h.probes / q << endl;
     cout<<"Maximum chain of the table "<<h.currchainlen<<endl;
     h.probes = 0;

}







void test(int N , int m){
    cout<<"enter max allowed chain : ";
    int n;
    cin>>n;
    Hash ht(N,n), ht1(N,n);
    srand(5);
    for (int cnt = 1; cnt <= m; ) {
        string s;
        for (int i = 0; i < 7; ++i) {
            s.push_back('a' + rand() % 26);
        }
        if(ht.search(s) == -1){
            ht.insert(s, cnt);
            ht1.insert(s, cnt);
            names.push_back(s);
            ++cnt;
        }
    }


    int q = m/10;
    ht.probes = 0;
    ht1.probes = 0;

     for(int i = 0 ; i <= q ; i++){
        ht.erase(names[i]);
        ht1.erase(names[i]);
    }
    
   
    for (int cnt = 1; cnt <= q; cnt++) {
        int i = rand() % m;
        ht.search(names[i]);
        ht1.search(names[i]);
        }


   
    cout<<"for hash table 1"<<endl;
    cout << "N = " << N << endl;
    cout << "#Entry = " << ht.size << endl;
    cout << "#Collisions = " << ht.collisions << endl;
    cout << "#Proves = " << ht.probes << endl;
    cout << "Avg Probes = " << ((double) ht.probes / q) << endl;
    cout << endl<<endl;

      cout<<"for hash table 2"<<endl;
    cout << "N = " << N << endl;
    cout << "#Entry = " << ht1.size << endl;
    cout << "#Collisions = " << ht1.collisions << endl;
    cout << "#Proves = " << ht1.probes << endl;
    cout << "Avg Probes = " << ((double) ht1.probes / q) << endl;
    cout << endl<<endl;
}
int main() {
    int num[] = {5000,10000,20000};
  

    for(auto n : num){
          int nextPrimeNum = nextPrime(n);
           test(n,10000);


    }
   


   
    return 0;
}

