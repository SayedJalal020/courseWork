#include <iostream>
using namespace std;

struct Location
{
  string name;
  string url;
};

class Stack
{
    private:
        Location nodes[100];
    int count=0;;
    public:
        friend void show(Stack &S);
        bool push(string name, string url)
        {
            if(count>99)
            {
                return false;
            }
            
            for(int i=count; i>0; i--)
            {
                nodes[i]=nodes[i-1];
            }
           
            nodes[0].name=name;
            nodes[0].url=url;
            
            count++;
            
            return true;
        }
    
    string pop()
    {
        string R="";
        if(count ==0)
        {
            return R;
        }
        
        R = nodes[0].name;
        
        for(int i=0; i<count-1; i++)
        {
            nodes[i] = nodes[i+1];
        }
        
        count--;
        
        return R;
    }
    
    
};

void show(Stack &S)
{
    for(int i=0; i<S.count; i++)
    {
        cout<< S.nodes[i].name<<" ";
    }
    cout<<endl;
}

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

