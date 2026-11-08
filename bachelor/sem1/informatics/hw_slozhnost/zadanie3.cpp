#include <iostream>
#include <locale.h>
using namespace std;

// n вызовов -> O(n)
void countdown(int n)
{
	if (n <= 0)
		return;
	cout << n << " ";
	countdown(n - 1);
}

int main()
{
	setlocale(LC_ALL, "Russian");

	int n;
	cout << "Введите n: ";
	cin >> n;

	countdown(n);
	cout << endl;

	return 0;
}
