#include <iostream>
#include <cmath>
using namespace std;


class Point
{
  private:
    double x, y;
  public:
    void set_coords(double _x, double _y) { x = _x; y = _y; }
    //Added to public
    double get_x(){return x;}
    double get_y(){return y;}
};

class Map
{
  private:
    Point tl, br;
  public:
    Map(Point _tl, Point _br)
    {
        tl=_tl;
        br=_br;
    }
    double calc_area()
    {
        double x_dif = abs(br.get_x() - tl.get_x());
        double y_dif = abs( br.get_y() - tl.get_y());
        return x_dif*y_dif;
        
    }
};

// class definitions here

int main()
{
  Point p1, p2;

  p1.set_coords(3, 3);
  p2.set_coords(6, 7);

  // instantiate a map object
    Map dots(p1,p2);
  // display total area bounded by p1 and p2
    cout<<"The total area bounded by p1 and p2 = "<<dots.calc_area()<<endl<<endl;
  return 0;
}

