#include <iostream>
#include <vector>

int main()
{
	std::vector<double> v = {1.0, 2.0, 3.0};
	double s = 0;
	for (double x : v) s += x;
	std::cout << "cpp " << s << std::endl;
	return 0;
}
