#include <iostream>
using namespace std;

class RingBuffer
{
    private:
        int size;
        string *names;
        int front;
        int back;
        
        bool is_empty()
        {
            bool temp= false;
            if(front==back)
            {
                temp=true;
            }
            return temp;
        }


        bool is_full()
        {
            bool temp = false;
            if(((back + 1) % size) == front)
            {
                temp=true;
            }
            return temp;
        }

    public:

        RingBuffer(int size)
        {
            size=size;
            front=0;
            back=0;
            
            names = new string[size];
            
            for (int i = 0; i < size; i++)
            {
                names[i] = "";
            }
        }

        ~RingBuffer()
        {
            delete[] names;
        }

        bool enqueue(string name)
        {
            if (is_full())
            {
                return false;
            }
            names[back] = name;
            back = (back + 1) % size;
            return true;
        }


        string dequeue()
        {
            if (is_empty())
            {
                return "";
            }
            string name = names[front];
            front = (front + 1) % size;
            return name;
        }

        friend void show(RingBuffer &rb);
};


void show(RingBuffer &rb) 
{
    int i = rb.front;
    while (i != rb.back) 
    {
        cout << rb.names[i] << endl;
        i = (i + 1) % rb.size;
    }
}


int main()
{
  RingBuffer buffer(4);
  char action;
  string name = "";
  bool added;

  do
  {
    cout << "e - Enqueue" << endl;
    cout << "d - Dequeue" << endl;
    cout << "q - Quit" << endl;
    cout << "Action: ";
    cin >> action;

    if (action == 'e')
    {
      cout << "Name: ";
      cin >> name;
      if (buffer.enqueue(name))
      {
        cout << "Added " << name << endl;
      }
      else
      {
        cout << name << " was not added. Queue full" << endl;
      }
    } 
    else if (action == 'd')
    {
      name = buffer.dequeue();
      if (name == "")
      {
        cout << "Queue is empty" << endl;
      }
      else
      {
        cout << "Dequeued " << name << endl;
      }
    }
    show(buffer);
    cout << "-------------" << endl;

  } while (action != 'q');
  return 0;
}

