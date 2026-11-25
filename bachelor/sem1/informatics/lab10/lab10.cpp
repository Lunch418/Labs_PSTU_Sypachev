#include <iostream>
#include <cstring>
#include <locale.h>
using namespace std;

const int MAXLEN = 256;

// ввод массива строк
char **makeArray(int n)
{
	char **arr = new char *[n];
	char buf[MAXLEN];
	for (int i = 0; i < n; i++)
	{
		cout << "  строка " << i + 1 << ": ";
		cin.getline(buf, MAXLEN);
		arr[i] = new char[strlen(buf) + 1];
		strcpy(arr[i], buf);
	}
	return arr;
}

void printArray(char **arr, int n)
{
	for (int i = 0; i < n; i++)
		cout << i + 1 << ") " << arr[i] << endl;
}

// вставка строки на место k
char **insertString(char **arr, int &n, int k, const char *s)
{
	char **res = new char *[n + 1];
	for (int i = 0; i < k - 1; i++)
		res[i] = arr[i];
	res[k - 1] = new char[strlen(s) + 1];
	strcpy(res[k - 1], s);
	for (int i = k - 1; i < n; i++)
		res[i + 1] = arr[i];
	delete[] arr;
	n++;
	return res;
}

void deleteArray(char **arr, int n)
{
	for (int i = 0; i < n; i++)
		delete[] arr[i];
	delete[] arr;
}

int main()
{
	setlocale(LC_ALL, "Russian");

	// вариант 25
	int n;
	cout << "Введите количество строк: ";
	cin >> n;
	cin.ignore();
	char **arr = makeArray(n);

	cout << "Исходный массив:" << endl;
	printArray(arr, n);

	int k;
	cout << "Введите номер новой строки (от 1 до " << n + 1 << "): ";
	cin >> k;
	cin.ignore();
	while (k < 1 || k > n + 1)
	{
		cout << "Неверный номер, введите еще раз: ";
		cin >> k;
		cin.ignore();
	}
	char buf[MAXLEN];
	cout << "Введите новую строку: ";
	cin.getline(buf, MAXLEN);

	arr = insertString(arr, n, k, buf);
	cout << "Массив после добавления:" << endl;
	printArray(arr, n);

	deleteArray(arr, n);
	return 0;
}
