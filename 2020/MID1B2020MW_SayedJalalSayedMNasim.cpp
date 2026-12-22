#include <iostream>
using namespace std;



template<class t>

bool find(t a[], t b)
{
    for(int i=0; i<6; i++)
    {
       if(a[i]==b)
           return true;
    }
    
    return false;
}


template<class c>

int count(c a[], c b)
{
    int counter=0;
    
    for(int i=0; i<6; i++)
    {
        if(a[i]==b)
        {
            counter++;
        }
    }
    
    return counter;
}



int main()
{
    int fib[6]={1,1,2,3,5,8};
    string matter[6]={"fire","water","earth","water","air","stone"};
    
    //shows found
    if(!find<int>(fib,3))
        cout<<"Not ";
    cout<<"Found "<<endl;
    
    //shows not found
    cout<<(find<string>(matter, "iron")? "" : "Not ") << "Found"<<endl;
    
    cout<< count<int>(fib,8)<<endl;
    cout<< count<string>(matter, "water")<<endl;
    
    /*
    cout<<locate<int>(fib,1) <<endl;
    cout<<locate<string>(matter, "gold")<<endl;
    */
    return 0;
}

