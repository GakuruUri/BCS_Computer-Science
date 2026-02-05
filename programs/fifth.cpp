#include<iostream> //Headerfile
#include<iomanip>
#include<cmath>
using namespace std;
main()
{
int x; //declaration
double ans;
cout<<"Enter value=";
cin>>x;
ans=sqrt(x);
cout<<"Square root="<<setprecision(4)<<ans<<endl;
}