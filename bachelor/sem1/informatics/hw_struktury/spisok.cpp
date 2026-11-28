#include <iostream>
#include <locale.h>
using namespace std;

struct Node
{
	int data;
	Node *next;
};

void printList(Node *head)
{
	Node *p = head;
	while (p != NULL)
	{
		cout << p->data << " ";
		p = p->next;
	}
	cout << endl;
}

// вставка x на позицию pos (с 1)
void insertPos(Node *&head, int pos, int x)
{
	Node *t = new Node;
	t->data = x;
	if (pos <= 1 || head == NULL)
	{
		t->next = head;
		head = t;
		return;
	}
	Node *p = head;
	int k = 1;
	while (k < pos - 1 && p->next != NULL)
	{
		p = p->next;
		k++;
	}
	t->next = p->next;
	p->next = t;
}

// удаление первого элемента равного x
void deleteValue(Node *&head, int x)
{
	if (head == NULL)
		return;
	if (head->data == x)
	{
		Node *t = head;
		head = head->next;
		delete t;
		return;
	}
	Node *p = head;
	while (p->next != NULL && p->next->data != x)
		p = p->next;
	if (p->next != NULL)
	{
		Node *t = p->next;
		p->next = t->next;
		delete t;
	}
	else
		cout << "Такого элемента нет" << endl;
}

void clearList(Node *&head)
{
	while (head != NULL)
	{
		Node *t = head;
		head = head->next;
		delete t;
	}
}

int main()
{
	setlocale(LC_ALL, "Russian");

	Node *head = NULL;
	int n, x;
	cout << "Сколько элементов в списке: ";
	cin >> n;
	cout << "Введите элементы: ";
	for (int i = 1; i <= n; i++)
	{
		cin >> x;
		insertPos(head, i, x);
	}
	cout << "Список: ";
	printList(head);

	int pos;
	cout << "Введите позицию и число для вставки: ";
	cin >> pos >> x;
	insertPos(head, pos, x);
	cout << "После вставки: ";
	printList(head);

	cout << "Какое число удалить: ";
	cin >> x;
	deleteValue(head, x);
	cout << "После удаления: ";
	printList(head);

	clearList(head);
	return 0;
}
