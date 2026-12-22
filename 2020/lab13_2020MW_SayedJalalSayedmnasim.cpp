#include <iostream>
using namespace std;


struct Window
{
    string appname;
    Window* next;
    Window* prev;
};

class WindowManager 
{
    private:
    Window* head;
    Window* dummy;
    Window* current;

    Window* create() 
    {
        Window * newnode;
        try
        {
            newnode = new Window;
        }
        catch (bad_alloc) 
        {
            newnode = NULL;
        }
        return newnode;
    }
    
    void deallocate() 
    {
  
        head = dummy->next;
        while ((head != NULL) && (head != dummy))
        {
            Window* temp = head;
            head = head->next;
            delete temp;
        }
        delete dummy;
    }
    
    public:
    ~WindowManager()
    {
        deallocate();
        head = dummy = current = NULL;
    }
    

    WindowManager()
    {
   
        dummy = create();
        dummy->appname = "";
        dummy->next = NULL;
        dummy->prev = NULL;
        head = dummy;
        current = NULL;
    }
    
    bool start_app(string name)
    {
   
        Window* new_node = create();
        if (new_node == NULL) 
        {
            return false;
        }
        
        new_node->appname = name;

        if (dummy->next == NULL)
        {
            dummy->next = new_node;
            new_node->prev = dummy;
        }
        else 
        {
            new_node->prev = dummy->prev;
            dummy->prev->next = new_node;
        }
        
        new_node->next = dummy;
        dummy->prev = new_node;
        current = new_node;
        return true;
    }
    
    Window* find_app(string name)
    {

        if (dummy->next == NULL)
        {
            return NULL;
        }
            
        Window* itr = dummy->next;
        while ((itr->appname.compare(name) != 0) && (itr != dummy))
        {
            itr = itr->next;
        }

        if (itr == dummy)
        {
            return NULL;
        }
        else
        {
            return itr;
        }
    }

    bool close_app(string name)
    {
        
        Window* app = find_app(name);
        if (app == NULL) 
        {
            return false;
        }
        
        current = app->next;
        app->prev->next = app->next;
        app->next->prev = app->prev;
        delete app;
        if (current == dummy) 
        {
        current = current->next;
        }
        
        if (current == dummy)
        {
            current = NULL;
        }
        
        return true;
    }

    
    string get_current()
    {
        if (current == NULL)
        {
            return "";
        }
        return current->appname;
    }

    string next()
    {
        if (current != NULL)
        {
            current = current->next;
            if (current == dummy)
            {
                current = current->next;
            }
            if (current == dummy)
            {
                current = NULL;
            }
        }
        return get_current();
    }

    
    string previous()
    {
        current = current->prev;

        if (current == dummy)
        {
            current = current->prev;
        }
        if (current == dummy)
        {
            current = NULL;
        }
        return get_current();
    }
};

int main() 
{
    WindowManager winman;
    winman.start_app("Microsoft Word");
    winman.start_app("Firefox");
    winman.start_app("Halo");
    winman.start_app("Calculator");

    int action;
    do 
    {
        cout << "1 - Launch new app" << endl;
        cout << "2 - Close current app" << endl;
        cout << "3 - Find app, then close it" << endl;
        cout << "4 - Go to next app" << endl;
        cout << "5 - Go to previous app" << endl;
        cout << "0 - Shutdown" << endl;
        cin >> action;

        if (action == 1)
        {
            string app_name;
            cout << "Enter app name: ";
            cin >> app_name;
            winman.start_app(app_name);
        }
        else if (action == 2)
        {
            string name = winman.get_current();
            if (name.size() > 0)
            {
                winman.close_app(name);
                
                cout << "current app: " << winman.get_current() << endl;
            }
        }
        else if (action == 3)
        {
            string app_name;
            cout << "Enter app name: ";
            cin >> app_name;
            if (winman.close_app(app_name))
            {
                cout << "current app: " << winman.get_current() << endl;
            }
        }
        else if (action == 4) 
        {
            cout << "current app: " << winman.next() << endl;
        }
        else if (action == 5) 
        {
            cout << "current app: " << winman.previous() << endl;
        }
    }while (action != 0);
    
    cout << "Shutting down..." << endl;

    return 0;
}

