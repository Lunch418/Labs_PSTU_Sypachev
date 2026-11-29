#include <iostream>
#include <locale.h>
using namespace std;

struct Node
{
	int data;
	Node *next;
};

// добавление в конец
void push(Node *&head, Node *&tail, int x)
{
	Node *t = new Node;
	t->data = x;
	t->next = NULL;
	if (tail == NULL)
		head = t;
	else
		tail->next = t;
	tail = t;
}

// удаление из начала
int pop(Node *&head, Node *&tail)
{
	int x = head->data;
	Node *t = head;
	head = head->next;
	if (head == NULL)
		tail = NULL;
	delete t;
	return x;
}

void printQueue(Node *head)
{
	Node *p = head;
	while (p != NULL)
	{
		cout << p->data << " ";
		p = p->next;
	}
	cout << endl;
}

void clearQueue(Node *&head, Node *&tail)
{
	while (head != NULL)
		pop(head, tail);
}

int main()
{
	setlocale(LC_ALL, "Russian");

	Node *head = NULL, *tail = NULL;
	int n, x;
	cout << "Сколько чисел добавить в очередь: ";
	cin >> n;
	cout << "Введите числа: ";
	for (int i = 0; i < n; i++)
	{
		cin >> x;
		push(head, tail, x);
	}
	cout << "Очередь: ";
	printQueue(head);

	if (head != NULL)
	{
		x = pop(head, tail);
		cout << "Удалили: " << x << endl;
		cout << "Очередь после удаления: ";
		printQueue(head);
	}

	clearQueue(head, tail);
	if (head == NULL)
		cout << "Очередь очищена" << endl;
	return 0;
}
