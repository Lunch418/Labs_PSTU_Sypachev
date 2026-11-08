#include <iostream>
#include <locale.h>
using namespace std;

// внутренний цикл всегда 10 раз -> O(n)
void printStars(int n)
{
	int count = 0;
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < 10; j++)
		{
			count++;
		}
	}
	cout << count;
}

int main()
{
	setlocale(LC_ALL, "Russian");

	int n;
	cout << "Введите n: ";
	cin >> n;

	printStars(n);
	cout << endl;

	return 0;
}
