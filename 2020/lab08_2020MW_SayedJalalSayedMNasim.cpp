#include <iostream>
using namespace std;

struct Location
{
  string name;
  string url;
};

struct VisitNode
{
  Location loc;
  VisitNode * next;
};



class Stack
{
    
    private:
        //head node
        VisitNode* head;

    
    VisitNode* create()
    {
        VisitNode* newnode;
        try
        {
            newnode = new VisitNode;
        }
        catch (bad_alloc)
        {
            newnode = nullptr;
        }
        return newnode;
    }

    
    void deallocate()
    {
        VisitNode* current = head;
        while (current != nullptr)
        {
            VisitNode* temp = current;
            current = current->next;
            delete temp;
        }
    }

public:
    
    Stack()
    {
        head=nullptr;
    }

    ~Stack()
    {
        deallocate();
        head = nullptr;
    }

    
    bool push(string name, string url)
    {
        VisitNode* newnode = create();
        if (newnode == nullptr)
        {
            return false;
        }
        newnode->loc.name = name;
        newnode->loc.url = url;
        newnode->next = head;
        head = newnode;
        return true;
    }

    
    string pop()
    {
        if (head == nullptr)
        {
            return "";
        }

        string deleteName = head->loc.name;
        VisitNode* temp = head;
        head = head->next;
        delete temp;
        return deleteName;
    }

   
    friend void show(Stack& S)
    {
        VisitNode* current = S.head;
        while (current != nullptr)
        {
            cout << current->loc.name << " ";
            current = current->next;
        }
        cout << endl;
    }
};



int main()
{
  Stack browser;

  // simulate a browser history
  browser.push("Google", "//google.com");
  browser.push("Amazon", "//amazon.com");
  browser.push("LinkedIn", "//LinkedIn.com");
  browser.push("Reddit", "//reddit.com");

  show(browser);   // this should show the entire history

  // simulate clicking Back button
  string top = browser.pop();
  if (top != "")
    cout << endl << "Clicked back from " << top << endl;
  show(browser);

  // simulate clicking Back button
  top = browser.pop();
  if (top != "")
    cout << endl << "Clicked back from " << top << endl;
  show(browser);

  // simulate clicking Back button
  top = browser.pop();
  if (top != "")
    cout << endl << "Clicked back from " << top << endl;
  show(browser);

  return 0;
}

