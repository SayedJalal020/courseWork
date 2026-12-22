#include <iostream>
using namespace std;

class Encoder
{
public:
    virtual string convert(string input) =0;
};

class WeakEncoder: public Encoder
{
    string convert(string temp)
    {
        for(int i=0; i<temp.length(); i++)
        {
            if(temp[i] == 'a' || temp[i] == 'e' || temp[i] == 'i' || temp[i] == 'o'|| temp[i] == 'u' )
            {
                if(temp[i]=='a')
                {
                    temp[i]='@';
                }
                if(temp[i]=='e')
                {
                    temp[i]='#';
                }
                if(temp[i]=='i')
                {
                    temp[i]='!';
                }
                if(temp[i]=='o')
                {
                    temp[i]='*';
                }
                if(temp[i]=='u')
                {
                    temp[i]='?';
                }
            }
        }
        return temp;
    }
        
};
    
    
class StrongEncoder: public Encoder
    {
        string convert(string temp)
        {
            for(int i=0; i<temp.length(); i++)
            {
                if(temp[i] == 'a' || temp[i] == 'e' || temp[i] == 'i' || temp[i] == 'o'|| temp[i] == 'u' )
                {
                    if(temp[i]=='a')
                    {
                        temp[i]='@';
                    }
                    if(temp[i]=='e')
                    {
                        temp[i]='#';
                    }
                    if(temp[i]=='i')
                    {
                        temp[i]='!';
                    }
                    if(temp[i]=='o')
                    {
                        temp[i]='*';
                    }
                    if(temp[i]=='u')
                    {
                        temp[i]='?';
                    }
                    
                    if(temp[i]=='b'||temp[i]=='c')
                    {
                        temp[i]='2';
                    }
                    if(temp[i]=='d'||temp[i]=='f')
                    {
                        temp[i]='3';
                    }
                    if(temp[i]=='g'||temp[i]=='h'||temp[i]=='i')
                    {
                        temp[i]='4';
                    }
                    if(temp[i]=='j'||temp[i]=='k'||temp[i]=='l')
                    {
                        temp[i]='5';
                    }
                    if(temp[i]=='m'||temp[i]=='n'||temp[i]=='o')
                    {
                        temp[i]='6';
                    }
                    if(temp[i]=='p'||temp[i]=='q'||temp[i]=='r'||temp[i]=='s')
                    {
                        temp[i]='7';
                    }
                    if(temp[i]=='s')
                    {
                        temp[i]='7';
                    }
                    
                    if(temp[i]=='t'||temp[i]=='u'||temp[i]=='v')
                    {
                        temp[i]='8';
                    }
                    if(temp[i]=='w'||temp[i]=='x'||temp[i]=='y'||temp[i]=='z')
                    {
                        temp[i]='9';
                    }
                    
                }
            }
            
            return temp;
            
        }

};
    
int main()
{
    Encoder *e = new WeakEncoder;
    cout<< e->convert("arsenious")<<endl;
    delete e;
    
    e = new StrongEncoder;
    cout<< e->convert("arsenious")<<endl;
    delete e;
    
    return 0;
    
}

