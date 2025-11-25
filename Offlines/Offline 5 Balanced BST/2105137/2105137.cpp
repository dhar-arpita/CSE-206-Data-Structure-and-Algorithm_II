#include"main.cpp"




int main()
{
    ifstream input("in.txt");
    ofstream output("out.txt");
    
     Map m;

    if(!input.is_open())
    {
        cout<<"there is a error opening input file "<<endl;
    }

     if(!output.is_open())
    {
        cout<<"there is a error opening output file "<<endl;
    }

    string inputline;

    
    
  string line;
    int key;
  while(getline(input, line))
    {
      
       istringstream inputLine(line);
       string a;
       inputLine >> a;
      
        if(a == "I")
        {

              
            inputLine>>key;
            string value;
            inputLine>>value;
            m.insert(key,value);
            m.printTree(output);
            cout<<endl;
            output<<"\n";
        }

        else if(a == "E")
        {
       
            inputLine>>key;
            int ans = m.deleteNode(key);
            if(ans == -1){
              output<<key<<" Not found";
            }
            else{
              m.printTree(output);
            }
            
            output<<"\n";

        }

        else if(a == "Clr")
        {
           bool x =  m.clear();
           if(x == false){
            output<<"Unsuccesful";
           }
           else{
            output<<"Successful";
           }
            output<<"\n";
        }

        else if(a == "Em")
        {
         bool y = m.empty();
         if(y == true){
          output<<"yes";
         }
         else{
          output<<"no";
         }
          output<<"\n";

        }

        else if(a == "F"){
            
           inputLine>>key;
           int x = m.find(key);
           if(x == -1){
            output<<key<<" not found";
           }
           else{
            output<<key<<" found";
           }

           output<<"\n";
        }

        else if (a == "S"){
          int size = m.size();
          output<<size<<endl;
           
        }

        else if (a == "Itr"){
          m.iteration(output);
          output<<"\n";
        }


   }
    

    input.close();
    output.close();
}