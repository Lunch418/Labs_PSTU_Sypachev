#include <iostream>
#include <locale.h>
using namespace std;

// n-е число Фибоначчи: 0, 1, 1, 2, 3, 5, ...
int fib(int n)
{
	if (n <= 1)
		return n;
	return fib(n - 1) + fib(n - 2);
}

int main()
{
	setlocale(LC_ALL, "Russian");

	int n;
	cout << "Введите n: ";
	cin >> n;

	cout << "Числа Фибоначчи: ";
	for (int i = 0; i <= n; i++)
		cout << fib(i) << " ";
	cout << endl;
	cout << "F(" << n << ") = " << fib(n) << endl;

	return 0;
}
