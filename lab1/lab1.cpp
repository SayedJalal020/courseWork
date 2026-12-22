#include <iostream>
using namespace std;

int main()
{
    int numberone=0;
    int numbertwo=0;

    while(numberone==0)
    {
        cout<<"the number should be a whole number\n";
        cout<<"enter a number: ";
        cin>>numberone;
    }
    while(numbertwo==0)
    {
        cout<<"enter the second number: ";
        cin>> numbertwo;
    }

    int maximum = numberone*numbertwo;
    int lowest = 0;

    for(int i=1; i<maximum ; i++)
    {
        if(i%numberone==0 && i%numbertwo==0)
        {
            lowest = i;
            i=maximum;
        }
    }
    if(lowest>0)
    {
    cout<< "LCM: "<<lowest<<endl;
    }
    else
    {
    cout<< "LCM: "<<maximum<<endl;
    }


}
