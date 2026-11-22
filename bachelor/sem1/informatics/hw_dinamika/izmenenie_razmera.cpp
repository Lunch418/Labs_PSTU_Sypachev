#include <iostream>
#include <locale.h>
using namespace std;

void printArr(int *a, int n)
{
	for (int i = 0; i < n; i++)
		cout << a[i] << " ";
	cout << endl;
}

// добавить элемент x в конец
void addElem(int *&a, int &n, int x)
{
	int *b = new int[n + 1];
	for (int i = 0; i < n; i++)
		b[i] = a[i];
	b[n] = x;
	delete[] a;
	a = b;
	n++;
}

// удалить последний элемент
void delElem(int *&a, int &n)
{
	int *b = new int[n - 1];
	for (int i = 0; i < n - 1; i++)
		b[i] = a[i];
	delete[] a;
	a = b;
	n--;
}

int main()
{
	setlocale(LC_ALL, "Russian");

	int n;
	cout << "Введите размер массива: ";
	cin >> n;
	int *a = new int[n];
	cout << "Введите элементы: ";
	for (int i = 0; i < n; i++)
		cin >> a[i];

	int x;
	cout << "Какой элемент добавить: ";
	cin >> x;
	addElem(a, n, x);
	cout << "После увеличения: ";
	printArr(a, n);

	if (n > 1)
	{
		delElem(a, n);
		cout << "После уменьшения: ";
		printArr(a, n);
	}

	delete[] a;
	return 0;
}
