#include <iostream>
using namespace std;


template <typename T>

double average(T array[], int size)
{
  // calculate and return the average
    double changer=size;
    double total=0;
    for(int i=0; i<size; i++)
    {
        total+=array[i];
    }
    
    return total/changer;
}

template<typename M>

void show(M array[], int size)
{
    for(int i=0; i<size; i++)
    {
        cout<<array[i]<<" ";
    }
    cout<<endl;
}
 
void show(string array[], int size)
{
    for(int i=0; i<size; i++)
    {
        cout<<array[i]<<endl;
    }
    cout<<endl;
}

int main()
{
    double maverage;
  int idata[10];
  double ddata[10];
  string sdata[10];

    for(int i=0; i<10; i++)
    {
        int temp=0;
        
        cout<<"Enter integer: ";
        cin>>temp;
        
         idata[i]=temp;
    }
    cout<<endl<<endl;
    
    for(int i=0; i<10; i++)
    {
        double temp=0.0;
        
        cout<<"Enter a double: ";
        cin>>temp;
        
         ddata[i]=temp;
    }
    cout<<endl<<endl;
    for(int i=0; i<10; i++)
    {
        string temp="empty";
        
        cout<<"Enter a string: ";
        cin>>temp;
        
         sdata[i]=temp;
    }
    cout<<endl;
    show(idata, 10);
    maverage=average(idata, 10);
    cout<<"The Integer Average is: "<<maverage<<endl<<endl;
    show(ddata, 10);
    maverage=average(ddata, 10);
    cout<<"The double Average is: "<<maverage<<endl<<endl;
    show(sdata, 10);

  return 0;
}

