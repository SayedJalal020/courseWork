#include <iostream>

using namespace std;


double calc(int d)
{
    if(d!=1)
    {
        return 2 * calc(d-1)+1;
    }
    return 1;
}

int main()
{
    int d;
    cout<<"how many disk are there: ";
    cin>>d;
    double total=1;
    total = calc(d);
    cout<<"\nNumber of moves needed for "<<d<<" disks : "<<total<<endl; 

}
