
#include <iostream>
#include <cmath>

using namespace std;


double get_double(string prompt);
double sroot(double number);
double calc_hypotenuse(double side1, double side2);
double calc_area(double side1, double side2);
double calc_perimeter(double side1, double side2);

// your function prototypes go here

int main()
{
     double side1, side2;
     double perimeter, area;

     side1 = get_double("Enter the length of one side");
     side2 = get_double("Enter the length of the adjacent side");

     perimeter = calc_perimeter(side1, side2);
     area = calc_area(side1, side2);

     cout << "A right triangle with sides " << side1 << " and " << side2
       << " has a perimiter of " << perimeter << " and an area of " <<
       area << ". The length of the third side is " <<
       calc_hypotenuse(side1, side2) << endl;
       
  return 0;
}





double get_double(string prompt)
{
       double temp=-1;
       do
       {
       cout<<prompt<<endl;
       cin>>temp;
       }while(temp<0);

       return temp;
 };

double sroot(double number)
{
    return pow(number,0.5);

};


double calc_hypotenuse(double side1,double  side2)
{
 double hypotenuse;
hypotenuse=sroot(pow(side1,2.0)+pow(side2,2.0));
return hypotenuse;

};


double calc_area(double side1,double side2)
 {
     double area;
     area=0.5*side1*side2;
     return area;
 };


double calc_perimeter(double side1,double side2)
 {
    double save=0.0;
    
    double perimeter=0.0;
    save=calc_hypotenuse(side1, side2);
    perimeter= perimeter+side1+side2+save;
    
    return perimeter;
 };

