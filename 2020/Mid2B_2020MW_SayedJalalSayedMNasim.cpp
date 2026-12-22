// Sayed Jalal Sayed M Nasim
// MIDTERM 2

#include <iostream>

using namespace std;

struct Node
{
    string data;
    int count;
    Node * next;
};

class RefList
{
    private:
        Node * head, * tail;
        bool userefcount;
    public:
        RefList()
        {
            head = tail = NULL;
            userefcount = false;
        }

        // TODO - 4 PTS - In the destructor, write the code to deallocate the entire list
        // You don't have to make a separate deallocate function if you choose not to
        ~RefList()
        {
            while(head!=nullptr)
            {
                Node *temp=head;
                head=head->next;
                delete(temp);
            }
            tail = nullptr;
            head=nullptr;
        }

        // TODO (Optional) - YOU CAN CREATE AS MANY ADDITIONAL SUPPORTING FUNCTIONS OR PROPERTIES
        //                   AS YOU SEE FIT. YOU DECIDE IF PRIVATE/PUBLIC, OR WHAT TYPES OF PROPERTIES.

        // always adds new node to the tail end of the list (at the NULL end).
        // If reference counting is enabled then unmatched nodes are added to the tail as before, but
        //   matching nodes simply increment the counts of the representative node
        // Don't worry about adding matching nodes when reference counting is disabled
        //
        // TODO - 5 PTS
        void add(string value)
        {
            // Before reference counting is enabled, make sure that nodes are created
            // with a count property of 1
            if (userefcount)
            {
                
               
                
            }
            else
            {
                Node * node = new Node;
                node->data = value;
                node->count=1;
                node->next=nullptr;
                
                if(head == nullptr)
                {
                    head = node;
                    tail = node;
                }
                else
                {
                  
                    tail->next=node;
                    tail=node;
                    
                }
                
            }
        }
    // Counts and returns a count of the number of actual nodes in the list
       // TODO - 5 PTS
       int count_nodes()
       {
           int count=0;
           Node * temp = head;
           while(temp!=nullptr)
           {
               temp=temp->next;
               count++;
           }
           
           return count;
       }

       // Counts and returns a count of the number of nodes in the list with a specified value
       // This function is aware of reference counting and either counts actual nodes or
       // simply returns the count value of a matching node
       // TODO - 5 PTS
       int get_value_count(string value)
       {
           int count = 0;

           
           
           if (userefcount)
           {
               Node *temp= head;
               while(temp!=nullptr)
               {
                   if(temp->data==value)
                   {
                       return temp->count;
                   }
                   temp=temp->next;
               }
            
           }
           else
           {
               Node *temp= head;
               while(temp!=nullptr)
               {
                   if(temp->data==value)
                   {
                       temp->count=count++;
                   }
                   temp=temp->next;
               }
           }

           return count;
       }

       // this function works as long as all nodes with same data are already grouped together
       // TODO - 10 PTS
       void userefcounting()
       {
           userefcount = true;     // Reference counting is now enabled

           // complete the function body so that the list only contains unique data nodes
           // with appropriate reference counts
        
               if (head == nullptr)
               {
                   
               }
         
               int C=0;
               Node *curr = head;
               Node *aux;

               while (curr->next != nullptr) 
               {
                 if (curr->data == curr->next->data) {
                     aux = curr->next->next;
                     head->count=C+1;
                     delete curr->next;
                     curr->next = aux;
                 }
                 else {
                     curr = curr->next;
                 }
              }
            
           

      }

       // this function should work with or without reference counting
       // check the userefcount property to know how to display nodes
       // TODO - 6 PTS
       friend void show(RefList & rl)
       {
           Node * temp = rl.head;
           while(temp!=nullptr)
           {
               cout <<temp->data <<endl;
               temp=temp->next;
           }
       }
};

int main()
{
    // Other inputs to try - uncomment during testing
    // string input = "AAAAA";
    // string input = "AQQ$$$ZZZZ";
    //
    string input = "AAAAACCDDDEEBBB";

    RefList rl;
    for (int i = 0; i < input.length(); i++)
    {
        string value(1, input[i]);      // this converts a character into a string
        rl.add(value);                  // add the char-string as a new node into the list
    }

    cout << "Number of nodes: " << rl.count_nodes() << endl;
    show(rl);

    cout << endl << "Count of A nodes (before reference counting)" << endl;
    cout << "Number of A nodes: " << rl.get_value_count("A") << endl;
    show(rl);

    // Turn on reference counting
    rl.userefcounting();
    cout << endl << "Now using reference counting" << endl << endl;

    cout << "Number of nodes: " << rl.count_nodes() << endl;
    show(rl);

    // Uncomment this block when testing
    
    cout << endl << "Adding another A - Count of nodes unchanged, but A count increases" << endl;
    rl.add("A");
    cout << "Number of nodes: " << rl.count_nodes() << endl;
    show(rl);
    
    cout << endl << "Adding X - New node should be created and added" << endl;
    rl.add("X");
    cout << "Number of nodes: " << rl.count_nodes() << endl;
    show(rl);

    cout << endl << "Adding another X - Count of nodes unchanged, but X count increases" << endl;
    rl.add("X");
    cout << "Number of nodes: " << rl.count_nodes() << endl;
    show(rl);

    cout << endl << "Count of node values" << endl;
    rl.add("X");
    cout << "Number of node values: " << rl.get_value_count("X") << endl;
    show(rl);
 
    

    return 0;
}
   

