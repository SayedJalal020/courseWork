#include <iostream>
#include <string>
#include <fstream>


using namespace std;
int main()
{
    int num=0;
    string name;
    int total=0;

    cout<<"Enter your name: ";
    cin>>name;

    cout<<"\nEnter a number: ";
    cin>>num;

    for(int i=0; i<num+1; i++)
    {
        total = total+i;
    }



    ofstream file("log");
    if(!file) {
        cout<<"Cannot open file";
    }

    file << name<<endl;
    file <<total<<endl;


    file.close();


    return 0;
}

