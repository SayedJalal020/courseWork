#include <iostream>
#include <string>

using namespace std;

struct DataNode 
{
    string value;
    DataNode * next;
    DataNode * prev;
};

class Deque
{
    protected:
    DataNode * head;
    DataNode * tail;


    DataNode * create() 
    {
        DataNode * newnode;
        try
        {
            newnode = new DataNode;
            newnode->prev = NULL;
            newnode->next = NULL;
        }
        catch (bad_alloc)
        {
            
        }
        return newnode;
    }

    void deallocate()
    {


        while(head != NULL)
        {
            DataNode * temp = head;
            head = head->next;
            delete temp;
        }

        tail = NULL;
    }


    void add_to_head(string value)
    {
        DataNode * node = create();
        node->value = value; // set value

        // empty deque, set head and tail to node
        if(head == NULL)
        {
            head = node;
            tail = node;
        }
        else
        {
            node->next = head;
            head->prev = node;
            head = node;
        }
    }


    string remove_from_tail()
    {
        if(head == NULL)
        {
            return "";
        }


        DataNode * temp = tail;
        string data = tail->value;
     
        tail = tail->prev;
        if(tail != NULL)
        {
            tail->next = NULL;
        }
        else
        {
            head = NULL;
        }
        
        delete temp;
        return data;
    }


    void add_to_tail(string value)
    {
        DataNode * node = create();
        node->value = value;

        if(head == NULL)
        {
            head = node;
            tail = node;
        }
        else
        {
            node->prev = tail;
            tail->next = node;
            tail = node;
        }
    }


    string remove_from_head()
    {
        if(head == NULL)
        {
            return "";
        }

        string data = head->value;
        DataNode * temp = head;
        head = head->next;
        if(head != NULL)
        {
            head->prev = NULL;
        }
        else
        {
            tail = NULL;
        }
        
        delete temp;
        return data;
    }

    public:

    Deque()
    {
        head = NULL;
        tail = NULL;
    }

    ~Deque()
    {
        deallocate();
    }
    friend void show(Deque & Q);

};


void show(Deque& Q)
{
    cout << "Values: " << endl;
    DataNode * curr = Q.head;


    while(curr != NULL)
    {

        cout << curr->value << endl;
        curr = curr->next;
    }
    cout << endl;
}


class Queue : public Deque
{
    public:
    void enqueue(string value)
    {
        add_to_tail(value);
    }
    
    string dequeue(){
    return remove_from_head();
    }
};


class Stack : public Deque
{
    public:
    void push(string value)
    {
        add_to_head(value);
    }
    
    string pop()
    {
        return remove_from_head();
    }
};

int main()
{
  Queue q;

  q.enqueue("Heaven");
  q.enqueue("Hell");
  q.enqueue("Limbo");
  show(q);
 

  Stack s;

    s.push("Humpty");
    s.push("Dumpty");
    show(s);

  
  return 0;
}

