#include <iostream>
#include <locale.h>
using namespace std;

struct Node
{
	int data;
	Node *next;
};

void push(Node *&top, int x)
{
	Node *t = new Node;
	t->data = x;
	t->next = top;
	top = t;
}

int pop(Node *&top)
{
	int x = top->data;
	Node *t = top;
	top = top->next;
	delete t;
	return x;
}

void printStack(Node *top)
{
	Node *p = top;
	while (p != NULL)
	{
		cout << p->data << " ";
		p = p->next;
	}
	cout << endl;
}

void clearStack(Node *&top)
{
	while (top != NULL)
		pop(top);
}

int main()
{
	setlocale(LC_ALL, "Russian");

	Node *top = NULL;
	int n, x;
	cout << "Сколько чисел положить в стек: ";
	cin >> n;
	cout << "Введите числа: ";
	for (int i = 0; i < n; i++)
	{
		cin >> x;
		push(top, x);
	}
	cout << "Стек (с вершины): ";
	printStack(top);

	if (top != NULL)
	{
		x = pop(top);
		cout << "Извлекли: " << x << endl;
		cout << "Стек после извлечения: ";
		printStack(top);
	}

	clearStack(top);
	if (top == NULL)
		cout << "Стек очищен" << endl;
	return 0;
}
