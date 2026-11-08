#include <iostream>
#include <locale.h>
using namespace std;

// два цикла подряд -> O(n + k)
void f(int n, int k)
{
	int a = 1;
	for (int i = 0; i < n; i++)
	{
		a += i;
	}
	for (int i = 0; i < k; i++)
	{
		a += i;
	}
	a++;
	cout << a;
}

int main()
{
	setlocale(LC_ALL, "Russian");

	int n, k;
	cout << "Введите n и k: ";
	cin >> n >> k;

	f(n, k);
	cout << endl;

	return 0;
}
