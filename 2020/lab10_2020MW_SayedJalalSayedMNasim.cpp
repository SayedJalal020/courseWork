#include <iostream>
using namespace std;

struct JobNode
{
  string name;
  JobNode * next;
};

class Queue
{
    private:
    JobNode *head;
    
    JobNode * create()
    {
      JobNode * newnode;
      try
      {
        newnode = new JobNode;
      }
      catch (bad_alloc)
      {
        newnode = NULL;
      }
      return newnode;
    }
    
    void deallocate()
    {
        while(head!=nullptr)
        {
            JobNode *temp=head;
            head=head->next;
            delete(temp);
        }
    }
    
public:
    Queue()
    {
        head=nullptr;
    }
    ~Queue()
    {
        deallocate();
        head=nullptr;
    }
    
    bool enqueue(string name)
    {
        JobNode *node=create();
        if(node==nullptr)
        {
            return false;
        }
        node->name=name;
        node->next=nullptr;
        
        if(head==nullptr)
        {
            head=node;
        }
        else
        {
            node->next=head;
            head=node;
        }
        return true;
    }
    
    string dequeue()
    {
        string value = "";
        if(head != nullptr)
        {
        JobNode *curr = head;
        JobNode *prev = nullptr;
        
        while(curr->next != nullptr)
        {
        prev = curr;
        curr = curr->next;
        }

        value = curr->name;
        
        if(prev == nullptr)
        {
        head = nullptr;
        }else
        {
        prev->next = nullptr;
        }

        delete(curr);
        }

        return value;
    }
    
    friend void show(Queue &Q);

};


void show(Queue &Q)
{
    JobNode *curr = Q.head;

    while(curr != NULL)
    {
        cout<<curr->name<<" \n";
        curr = curr->next;
    }
}

int main()
{
  Queue spooler;

  // simulate a printer spooler
  spooler.enqueue("Comm100 Paper.docx");
  spooler.enqueue("Fwd: Direct Deposit");
  spooler.enqueue("document(1).doc");
  spooler.enqueue("lab9.cpp");

  cout << "Pending jobs: " << endl;
  show(spooler);   // this shows all jobs

  // simulate the printer completing the jobs
  string oldest;
  do
  {
    oldest = spooler.dequeue();
    if (oldest != "")
    {
      cout << "Printing..." << endl;
      cout << oldest << " printed" << endl;

      cout << endl << "Pending jobs:" << endl;
      show(spooler);
    }
  } while (oldest != "");

  cout << "No jobs" << endl;

  return 0;
}


