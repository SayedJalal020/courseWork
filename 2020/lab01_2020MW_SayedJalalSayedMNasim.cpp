#include <iostream>
#include <cmath>
#include <sstream>

using namespace std;

class Point
{
  private:
    double x, y;
  public:
    //constructor
    Point(double A, double B)
    {
        x=A;
        y=B;
    }
    
    
    //operator overloading <
    Point operator<(int temp) const
    {
        return Point(x-temp,y);
    }
     
    //operator overloading
    Point operator>(int temp) const
    {
        return Point(x+temp,y);
    }
    
    //works great
    double operator*(const Point& temp) const
    {
        double xdif= abs(x)-abs(temp.x);
        double ydif=abs(y)-abs(temp.y);
        
        return xdif*ydif;
    }
    
    
    //couting
    friend ostream & operator<<(ostream & lhs, Point temp)
            {
                lhs << "("<<temp.x << ", " << temp.y<< ")" << endl;
                return lhs;
            }
    
};



// class definitions here

int main()
{
  Point p1(5,5), p2(10,10);

  p1 = p1 < 1;        // p1 is now (4,5)
    
  p2 = p2 > 3;        // p2 is now (13,10)

    
  cout << p1 << endl;  // shows (4,5)

  cout << p2 << endl;  // shows (13,10);

  double area = p1 * p2;
  cout << "Area bounded by p1 and p2 is " << area << endl;  // 45

  return 0;
}

