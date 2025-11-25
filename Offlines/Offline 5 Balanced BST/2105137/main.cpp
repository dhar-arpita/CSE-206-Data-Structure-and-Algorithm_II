
#include <bits/stdc++.h>
#include"color.h"
using namespace std;

struct Node {
  int key;
  string value;
  Node *parent;
  Node *left;
  Node *right;
  int color;
};



class Map {
   private:
  Node* root;
  Node* ISNULL;
  int count;

    void deleteTree(Node* node) 
{ 
    if (node == NULL) return; 

    
    deleteTree(node->left); 
    deleteTree(node->right); 

    delete node;
}
Node* Findtree(Node* node, int key) {
    if (node == ISNULL || key == node->key) {
      return node;
    }

    if (key < node->key) {
      return Findtree(node->left, key);
    }
    return Findtree(node->right, key);
  }

  

void print(Node* root,ofstream& out)
    {
        if(root==NULL)
        {
            return;
        }
        else
        {
            if(root->color == 1)
            {
                cout<<dye::red(root->key)<<"_"<<dye::red(root->value);
            }
            else
            {
                cout<<dye::white(root->key)<<"_"<<dye::white(root->value);
            }
            out<<root->key<<"_"<<root->value;
            if(root->left!= ISNULL && root->right!= ISNULL)
            {
                out<<"(";
                cout<<"(";
                print(root->left,out);
                out<<",";
                cout<<",";
                print(root->right,out);
                out<<")";
                cout<<")";
            }
            else if(root->left!= ISNULL)
            {
                out<<"(";
                cout<<"(";
                print(root->left,out);
                out<<",";
                cout<<",";
                out<<")";
                cout<<")";
            }
            else if(root->right!= ISNULL)
            {
                out<<"(";
                cout<<"(";
                out<<",";
                cout<<",";
                print(root->right,out);
                out<<")";
                cout<<")";
            }
        }

    }


  void inOrder(Node* root,ofstream &out) {

    if(root == ISNULL){
      return;
    }
    
      inOrder(root->left,out);
      if(root->color == 1)
            {
                cout<<dye::red(root->key)<<"=>"<<dye::red(root->value)<<endl;
            }
            else
            {
                cout<<dye::white(root->key)<<"=>"<<dye::white(root->value)<<endl;
            }
       out<<root->key<<"=>"<<root->value<<endl;     
      inOrder(root->right,out);
    }
  
  void deletion(Node* x) {
    Node* s;
    while (x != root && x->color == 0) {
      if (x == x->parent->left) {
        s = x->parent->right;
        if (s->color == 1) {
          s->color = 0;
          x->parent->color = 1;
          leftRotate(x->parent);
          s = x->parent->right;
        }

        if (s->left->color == 0 && s->right->color == 0) {
          s->color = 1;
          x = x->parent;
        } else {
          if (s->right->color == 0) {
            s->left->color = 0;
            s->color = 1;
            rightRotate(s);
            s = x->parent->right;
          }

          s->color = x->parent->color;
          x->parent->color = 0;
          s->right->color = 0;
          leftRotate(x->parent);
          x = root;
        }
      } else {
        s = x->parent->left;
        if (s->color == 1) {
          s->color = 0;
          x->parent->color = 1;
          rightRotate(x->parent);
          s = x->parent->left;
        }

        if (s->left->color == 0 && s->right->color == 0) {
          s->color = 1;
          x = x->parent;
        } else {
          if (s->left->color == 0) {
            s->right->color = 0;
            s->color = 1;
            leftRotate(s);
            s = x->parent->left;
          }

          s->color = x->parent->color;
          x->parent->color = 0;
          s->left->color = 0;
          rightRotate(x->parent);
          x = root;
        }
      }
    }
    x->color = 0;
  }

  void Exchange(Node* u, Node* v) {
    if (u->parent == nullptr) {
      root = v;
    } else if (u == u->parent->left) {
      u->parent->left = v;
    } else {
      u->parent->right = v;
    }
    v->parent = u->parent;
  }


 Node* minimum(Node* node) {
    while (node->left != ISNULL) {
      node = node->left;
    }
    return node;
  }



  int deleteNodeHelper(Node* node, int key) {
    Node* z = ISNULL;
    Node* x;
    Node* y;
    while (node != ISNULL) {
      if (node->key == key) {
        z = node;
      }

      if (node->key <= key) {
        node = node->right;
      } else {
        node = node->left;
      }
    }

    if (z == ISNULL) {
      return -1;
    }

    y = z;
    int y_original_color = y->color;
    if (z->left == ISNULL) {
      x = z->right;
      Exchange(z, z->right);
    } else if (z->right == ISNULL) {
      x = z->left;
      Exchange(z, z->left);
    } else {
      y = minimum(z->right);
      y_original_color = y->color;
      x = y->right;
      if (y->parent == z) {
        x->parent = y;
      } else {
        Exchange(y, y->right); 
        y->right = z->right;
        y->right->parent = y;
      }

      Exchange(z, y);
      y->left = z->left;
      y->left->parent = y;
      y->color = z->color;
    }
    delete z;
    count--;
    if (y_original_color == 0) {
      deletion(x);
    }
    return 1;
  }


  void insertion(Node* k) {
    Node* u;
    while (k->parent->color == 1) {
      if (k->parent == k->parent->parent->right) {
        u = k->parent->parent->left;
        if (u->color == 1) {
          u->color = 0;
          k->parent->color = 0;
          k->parent->parent->color = 1;
          k = k->parent->parent;
        } else {
          if (k == k->parent->left) {
            k = k->parent;
            rightRotate(k);
          }
          k->parent->color = 0;
          k->parent->parent->color = 1;
          leftRotate(k->parent->parent);
        }
      } else {
        u = k->parent->parent->right;

        if (u->color == 1) {
          u->color = 0;
          k->parent->color = 0;
          k->parent->parent->color = 1;
          k = k->parent->parent;
        } else {
          if (k == k->parent->right) {
            k = k->parent;
            leftRotate(k);
          }
          k->parent->color = 0;
          k->parent->parent->color = 1;
          rightRotate(k->parent->parent);
        }
      }
      if (k == root) {
        break;
      }
    }
    root->color = 0;
  }

  
   public:
Map() {
    ISNULL = new Node;
    ISNULL->color = 0;
    ISNULL->left = nullptr;
    ISNULL->right = nullptr;
    root = ISNULL;
    count = 0;
  }

 

  void iteration(ofstream &out) {
    inOrder(this->root,out);
  }



  int size(){
    return count;
  }

  int find(int k) {
     Node* node = Findtree(this->root,k);
     if(node == ISNULL){
       return -1;
     }

     return 1;
   
  }

  
   bool clear(){
    if(this->root == ISNULL){
      return false;
    }
     deleteTree(this->root);
     this->root = ISNULL;
     this->count = 0;
     return true;
    
     
   }

      bool empty(){
    if(this->root == ISNULL){
       return true;
    }
     return false;
   }

 

  void leftRotate(Node* x) {
    Node* y = x->right;
    x->right = y->left;
    if (y->left != ISNULL) {
      y->left->parent = x;
    }
    y->parent = x->parent;
    if (x->parent == nullptr) {
      this->root = y;
    } else if (x == x->parent->left) {
      x->parent->left = y;
    } else {
      x->parent->right = y;
    }
    y->left = x;
    x->parent = y;
  }

  void rightRotate(Node* x) {
    Node* y = x->left;
    x->left = y->right;
    if (y->right != ISNULL) {
      y->right->parent = x;
    }
    y->parent = x->parent;
    if (x->parent == nullptr) {
      this->root = y;
    } else if (x == x->parent->right) {
      x->parent->right = y;
    } else {
      x->parent->left = y;
    }
    y->right = x;
    x->parent = y;
  }

  
  void insert(int key,string value) {
    Node* node = new Node;
    node->parent = nullptr;
    node->key = key;
    node->value = value;
    node->left = ISNULL;
    node->right = ISNULL;
    node->color = 1;

    Node *Cnode = ISNULL;
     Cnode = Findtree(this->root,key);
     if(Cnode != ISNULL && Cnode->key == key){
        Cnode->value = value;
        return;
     }

    Node* y = nullptr;
    Node* x = this->root;

    while (x != ISNULL) {
      y = x;
      if (node->key < x->key) {
        x = x->left;
      } else {
        x = x->right;
      }
    }

    node->parent = y;
    if (y == nullptr) {
      root = node;
    } else if (node->key < y->key) {
      y->left = node;
    } else {
      y->right = node;
    }
       
     count++;  
    if (node->parent == nullptr) {
      node->color = 0;
      return;
    }

    if (node->parent->parent == nullptr) {
      return;
    }

    insertion(node);
  }


  int deleteNode(int data) {
   return deleteNodeHelper(this->root, data);
  }

      void printTree(ofstream &out){
    print(this->root,out);
    
  }

};

