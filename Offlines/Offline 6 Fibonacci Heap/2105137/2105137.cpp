#include<bits/stdc++.h>
using namespace std;

class Node{
    public:
    int key;
    int value;
    int rank;
    bool mark;
    int visited;
    Node* parent;
    Node* child;
    Node* prev;
    Node* next;
};


class heap{
   private:
   Node *max;
   Node* ISNULL;
   int count;
   unordered_map<int,pair<int,Node*>>List;


      Node* CreateNewNode(int key,int value){
     Node *x = new Node;
     x->key = key;
     x->value = value;
     x->rank = 0;
     x->mark = false;
     x->visited = 0;
     x->parent = nullptr;
     x->child = nullptr;
     x->prev = x;
     x->next = x;

     return x;
   }


   void Cut(Node* c , Node* p){
 
   if(c == c->next){
      p->child = nullptr;
   }

   (c->prev)->next = c->next;
   (c->next)->prev = c->prev;
   if(c == p->child){
      p->child = c->next;
   }

   p->rank = p->rank - 1;
   c->next = c;
   c->prev = c;
   (max->prev)->next = c;
   c->next = max;
   c->prev = max->prev;
   max->prev = c;
   c->parent = nullptr;
   c->mark = false;
   
  
}

void  Cascase_cut(Node *p){
     
  
  Node* Parent = p->parent;
  
  if(Parent != nullptr){
   if(p->mark == false){
      p->mark = true;
   }else{
      Cut(p,Parent);
      Cascase_cut(Parent);
   }
  }
  
}
 

void Consolidate()
{

	int maxRank = (log(count)) / (log(2));
	 Node* node[maxRank+1];


	  for (int i = 0; i <= maxRank; i++){
		node[i] = nullptr;
     }
	
   
    Node* root = max;
    Node* curr = root;
   
	do {
		curr = curr->next;
		int rank = root->rank;
		while (node[rank] != nullptr) {
			Node *temp = node[rank];
			if (root->key < temp->key) {
				Node* temp1 = root;
				root = temp;
				temp = temp1;
			}
			if (temp == max)
				max = root;
			Fibonacci_link(temp, root);
			if (root->next == root)
				max = root;
			node[rank] = nullptr;
			rank++;
		}
		node[rank] = root;
		root = root->next;
	} while (root != max);




	max = nullptr;

	for (int j = 0; j <= maxRank; j++) {

		if (node[j] != nullptr) {
			node[j]->prev = node[j];
			node[j]->next = node[j];
			if (max != nullptr) {
				(max->prev)->next = node[j];
				node[j]->next = max;
				node[j]->prev = max->prev;
				max->prev = node[j];
				if (node[j]->key > max->key)
					max = node[j];
			}

			else {
				max = node[j];
			}


		}
	}
}



void Fibonacci_link(Node* a , Node* b){
   (a->prev)->next = a->next;
   (a->next)->prev = a->prev;

   if(a->next == a){
      max = a;
   }

a->prev = a;
a->next = a;
a->parent = b;


if(b->child == nullptr){
   b->child = a;
}



((b->child)->prev)->next = a;
a->prev = (b->child)->prev;
a->next = b->child;
(b->child)->prev = a;

if(a->key > (b->child)->key){
   b->child = a;
}

}

void printhelper(Node *root)
        {
            if (root == nullptr)
                return;
            Node *child = root->child;
            if (child == nullptr && root->parent != nullptr)
                return;
         
            if (child == nullptr)
            {
                cout << "    (" << root->key << ", " << root->value << ")" << endl;
                return;
            }

            cout << "    (" << root->key << ", " << root->value << ") -> ";

            if (root->child != nullptr)
                cout << " (" << root->child->key << ", " << root->child->value << ")";
            

            while (child->next != root->child)
            {
                child = child->next;
                cout << " ";
                cout << "(" << child->key << ", " << child->value << ")";
            }


            cout << endl;
            child = root->child;


            do
            {
                printhelper(child);
                child = child->next;
            } while (child != root->child);
            
     }




  public:
  heap(){
    ISNULL = new Node;
    ISNULL->parent = NULL;
    ISNULL->prev = NULL;
    ISNULL->next = NULL;
    max = ISNULL;
    count = 0;
  
  }

  Node* find(int val,int n_key){
      auto it = List.find(val);

    if (it != List.end()) {
     
      int o_key = it->second.first;
      Node *node = it->second.second;
      if(o_key > n_key){
         cout<<"the key is greater then the new one"<<endl;
         return nullptr;
      }
     return node;

    } else{
      cout<<"node not found"<<endl;
      return nullptr;
    }
      

 }

  bool heapEmpty(){
    if(max == ISNULL){
        return true;
    }
    return false;
  }

  Node* getMax(){
    if(max == ISNULL){
        return nullptr;
    }
    else{
        return max;
    }
  }

  void insertion(int key,int value){
     Node* newnode = CreateNewNode(key,value);
     if(max == ISNULL){
        max = newnode;
     }

     else{
        (max->prev)->next = newnode;
         newnode->prev = max->prev;
         newnode->next = max;
         max->prev = newnode;

         if(newnode->key > max->key){
            max = newnode;
         } 
     }
     List.insert(make_pair(value,make_pair(key,newnode)));

     count++;
     
   }

    Node* extraction(){
     Node* z = max;
     if(z == ISNULL){
        cout<<"heap is empty"<<endl;
        return nullptr;
     }

    else{
        Node *a = max;
        int value = a->value;
        Extract_max();
        List.erase(value);
        return a;
    }
   }

     void Extract_max(){
    Node* p;
    Node* ptr;
    Node* current;
    p = max;
    ptr = max;
    Node* a = max->child;


    while(a != nullptr){
   
         p = a->next;
         (max->prev)->next = a;
         a->prev =  max->prev;
         a->next = max;
         max->prev = a;
         a->parent = nullptr;
         a = p;
         if(a == max->child){
            break;
         }
    }

    
    max->child = nullptr;
    (max->prev)->next = max->next;
    (max->next)->prev = max->prev;

     if(max->next == max){
      max = ISNULL;
     }
     else{
    
       max = max->next;
       Consolidate();
     }
   count--;
   
   }



int IncreasekeyHelper(Node* n , int val,int n_key){
   if(max == ISNULL){
      cout<<"The heap is empty"<<endl;
      return -1;
   }

   if(n == ISNULL){
      cout<<"node not found"<<endl;
      return -1;
   }


   n->key = n_key;
   Node* Parent = n->parent;

 
   if(n->parent != nullptr && n->key > (n->parent)->key){
         Cut(n,n->parent);
         Cascase_cut(Parent);
         
   }

   if(n->key > max->key){
      max = n;
   }

  auto p = List.find(val);
  p->second.first = n_key;

   return 1;
}

 
heap& join(heap& h) {
    if (h.heapEmpty()) {
        return *this;
    }

    if (heapEmpty()) {
        max = h.max;
        count = h.count;
        return *this;
    }

        Node* ar = max->next;
        Node* al = max->prev;
        Node* bl = h.max->prev;
        Node* br = h.max->next;

       max->next = h.max;
       h.max->prev = max;

       ar->prev = bl;
       bl->next = ar;
 


    
    if (h.max->key > max->key) {
        max = h.max;
    }


    count += h.count;
   
    h = heap();

     for (auto x : h.List) {
        List.insert(make_pair(x.first,make_pair(x.second.first,x.second.second)));
     }

for (auto p : h.List) 
        List.erase(p.first); 

    return *this;
}

       

    void print()
        {

            if (max == nullptr)
                return;
            int i = 1;
            Node *temp = max;
            cout << "tree " << i <<":";
            printhelper(temp);
            while (temp->next != max)
            {
                i++;
                cout << "tree " << i <<":";
                temp = temp->next;
                printhelper(temp);
            }
            cout << endl;
        }



};

class PriorityQueue{
  public:

   heap& make_heap(){
      heap* newHeap = new heap();
      return *newHeap;

   }

   bool isEmpty(heap& heap){
        return heap.heapEmpty();
   }

   void insert(heap &heap,int key,int value){
       heap.insertion(key,value);
   }

   Node* extract_max(heap& h){
      Node* a = h.extraction();
      return a;

   }

   void increase_key(heap &h , int value , int New_key){
     Node* found = h.find(value,New_key);
     if(found == nullptr){
      return;
     }else{
       h.IncreasekeyHelper(found,value,New_key);
       cout<<"node updated"<<endl;
     }
   
   }

    Node* findMax(heap& h){
        Node* max = h.getMax();
        return max;
    }

   heap& meld(heap& h1 , heap& h2){
    h1.join(h2);
    return h1;
   }

  void Delete(heap& h , int val){
    int n_key = 100000000;
    increase_key(h,val,n_key);
    
       Node* a = h.extraction();
  }

   void Print(heap& heap){
    heap.print();
   }
};


void test(){
    PriorityQueue p;

    heap h = p.make_heap();
    heap h1 = p.make_heap();


     //check initially empty or not
    if(p.isEmpty(h)){
      cout<<"yes"<<endl;
    }else{
      cout<<"no"<<endl;
    }
    if(p.isEmpty(h1)){
      cout<<"yes"<<endl;
    }else{
      cout<<"no"<<endl;
    }


    //insertion in heap

    p.insert(h, 5, 5);
    p.insert(h, 2, 2);
    p.insert(h, 8, 8);
    p.insert(h,6,6);
    p.insert(h,9,9);
    p.insert(h,10,10);
    p.insert(h,11,11);
    p.insert(h,12,12);
   cout<<"heap h: "<<endl;  
    p.Print(h);

    p.insert(h1,20,20);
    p.insert(h1,21,21);
    p.insert(h1,25,25);
    p.insert(h1,38,38);
    p.insert(h1,55,55);
    cout<<"heap h1: "<<endl;
    p.Print(h1);

    //getting max from heaps 
    Node* maxi = p.findMax(h);
    if(maxi != nullptr)
       cout<<"max of heap 1 : "<<maxi->key<<endl;
       else{
         cout<<"heap is empty"<<endl;
       }

    Node* maxii = p.findMax(h1);
    if(maxii != nullptr)
       cout<<"max of heap 2 : "<<maxii->key<<endl;
       else{
         cout<<"heap is empty"<<endl;
       }


       //extracting max
   Node* a = p.extract_max(h);
   if(a!= nullptr){
    cout<<"heap h: "<<endl;
    p.Print(h);
    cout<<"deleted key of heap 1 : "<<a->key<<endl;
   }

   Node* q = p.extract_max(h);
   if(q!= nullptr){
   cout<<"heap h: "<<endl;
    p.Print(h);
    cout<<"deleted key of heap 1 : "<<q->key<<endl;
   }

   cout<<endl;

   Node* b = p.extract_max(h1);
   if(b!= nullptr){
      
   cout<<"heap h1: "<<endl;
    p.Print(h1);
    cout<<"deleted  key of heap 2 : "<<b->key<<endl;
   }


   //increasing key
      p.increase_key(h,11,190);
      cout<<"heap h: "<<endl;
      p.Print(h);

      p.increase_key(h,8,190);
      cout<<"heap h: "<<endl;
      p.Print(h);

      p.increase_key(h1,21,12);
      cout<<"heap h1: "<<endl;
      p.Print(h1);


   //deleting key

    p.Delete(h,8);
    cout<<"heap h: "<<endl;
    p.Print(h);

   p.Delete(h1,29); 
   cout<<"heap h1: "<<endl;
   p.Print(h1);

   //meld
   p.meld(h,h1);
   cout<<"after melding two heap in h"<<endl;
   cout<<"heap h: "<<endl;
   p.Print(h);

//check for if empty or not
   if(p.isEmpty(h)){
      cout<<"yes"<<endl;
    }else{
      cout<<"no"<<endl;
    }
    if(p.isEmpty(h1)){
      cout<<"yes"<<endl;
    }else{
      cout<<"no"<<endl;
    }


   cout<<endl<<"passed"<<endl;
  
   
   

}




int main() {

   test();
}