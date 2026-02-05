#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;
main()
{
	int x;
	double ans;
	cout<<"Enter Value=";
	cin>>x;
	ans=sqrt(x);
	cout<<"Square root="<<setprecision(2)<<ans<<endl;
}