#include<iostream> //Headerfile
#include<iomanip>
#include<cmath>
#define pie 3.142
using namespace std;
main()
{
double rec_area, circle_area,not_covered;
rec_area=74;
circle_area=pie*2.5*2.5;
not_covered=rec_area-circle_area;
cout<<"rectangle area="<<setprecision(4)<<rec_area<<endl;
cout<<"circle area="<<setprecision(4)<<circle_area<<endl;
cout<<"Area not covered by carpet="<<setprecision(4)<<not_covered<<endl;
}