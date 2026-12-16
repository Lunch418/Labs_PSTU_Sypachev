#include <iostream>
using namespace std;

// элемент однонаправленного списка
struct Node1
{
	int data;
	Node1 *next;
};

// элемент двунаправленного списка
struct Node2
{
	int data;
	Node2 *prev;
	Node2 *next;
};

// ===== однонаправленный список =====

void print1(Node1 *head)
{
	if (head == NULL)
	{
		cout << "список пустой" << endl;
		return;
	}
	for (Node1 *p = head; p != NULL; p = p->next)
		cout << p->data << " ";
	cout << endl;
}

void addFirst1(Node1 *&head, int x)
{
	Node1 *p = new Node1;
	p->data = x;
	p->next = head;
	head = p;
}

void addLast1(Node1 *&head, int x)
{
	Node1 *p = new Node1;
	p->data = x;
	p->next = NULL;
	if (head == NULL)
	{
		head = p;
		return;
	}
	Node1 *q = head;
	while (q->next != NULL)
		q = q->next;
	q->next = p;
}

// индексы с 0, если индекс больше длины - в конец
void addIndex1(Node1 *&head, int ind, int x)
{
	if (ind <= 0 || head == NULL)
	{
		addFirst1(head, x);
		return;
	}
	Node1 *q = head;
	for (int i = 0; i < ind - 1 && q->next != NULL; i++)
		q = q->next;
	Node1 *p = new Node1;
	p->data = x;
	p->next = q->next;
	q->next = p;
}

// перед первым элементом со значением key
void addBefore1(Node1 *&head, int key, int x)
{
	if (head == NULL)
		return;
	if (head->data == key)
	{
		addFirst1(head, x);
		return;
	}
	Node1 *q = head;
	while (q->next != NULL && q->next->data != key)
		q = q->next;
	if (q->next == NULL)
	{
		cout << "элемента " << key << " нет" << endl;
		return;
	}
	Node1 *p = new Node1;
	p->data = x;
	p->next = q->next;
	q->next = p;
}

// после первого элемента со значением key
void addAfter1(Node1 *head, int key, int x)
{
	Node1 *q = head;
	while (q != NULL && q->data != key)
		q = q->next;
	if (q == NULL)
	{
		cout << "элемента " << key << " нет" << endl;
		return;
	}
	Node1 *p = new Node1;
	p->data = x;
	p->next = q->next;
	q->next = p;
}

void delIndex1(Node1 *&head, int ind)
{
	if (head == NULL)
		return;
	if (ind == 0)
	{
		Node1 *t = head;
		head = head->next;
		delete t;
		return;
	}
	Node1 *q = head;
	for (int i = 0; i < ind - 1 && q != NULL; i++)
		q = q->next;
	if (q == NULL || q->next == NULL)
		return;
	Node1 *t = q->next;
	q->next = t->next;
	delete t;
}

// удалить k элементов начиная с индекса ind
void delK1(Node1 *&head, int ind, int k)
{
	for (int i = 0; i < k; i++)
		delIndex1(head, ind);
}

// добавить k элементов начиная с индекса ind
void addK1(Node1 *&head, int ind, int k, int *a)
{
	for (int i = 0; i < k; i++)
		addIndex1(head, ind + i, a[i]);
}

// сортировка вставками по возрастанию
void sort1(Node1 *&head)
{
	Node1 *res = NULL;
	while (head != NULL)
	{
		Node1 *p = head;
		head = head->next;
		if (res == NULL || p->data < res->data)
		{
			p->next = res;
			res = p;
		}
		else
		{
			Node1 *q = res;
			while (q->next != NULL && q->next->data <= p->data)
				q = q->next;
			p->next = q->next;
			q->next = p;
		}
	}
	head = res;
}

void delList1(Node1 *&head)
{
	while (head != NULL)
	{
		Node1 *t = head;
		head = head->next;
		delete t;
	}
}

// ===== двунаправленный список =====

void print2(Node2 *head)
{
	if (head == NULL)
	{
		cout << "список пустой" << endl;
		return;
	}
	for (Node2 *p = head; p != NULL; p = p->next)
		cout << p->data << " ";
	cout << endl;
}

// вывод с конца, чтобы проверить prev
void printBack2(Node2 *head)
{
	if (head == NULL)
		return;
	Node2 *p = head;
	while (p->next != NULL)
		p = p->next;
	cout << "с конца: ";
	for (; p != NULL; p = p->prev)
		cout << p->data << " ";
	cout << endl;
}

void addFirst2(Node2 *&head, int x)
{
	Node2 *p = new Node2;
	p->data = x;
	p->prev = NULL;
	p->next = head;
	if (head != NULL)
		head->prev = p;
	head = p;
}

void addLast2(Node2 *&head, int x)
{
	Node2 *p = new Node2;
	p->data = x;
	p->next = NULL;
	p->prev = NULL;
	if (head == NULL)
	{
		head = p;
		return;
	}
	Node2 *q = head;
	while (q->next != NULL)
		q = q->next;
	q->next = p;
	p->prev = q;
}

// вставка нового элемента после q
void insertAfter2(Node2 *q, int x)
{
	Node2 *p = new Node2;
	p->data = x;
	p->prev = q;
	p->next = q->next;
	if (q->next != NULL)
		q->next->prev = p;
	q->next = p;
}

void addIndex2(Node2 *&head, int ind, int x)
{
	if (ind <= 0 || head == NULL)
	{
		addFirst2(head, x);
		return;
	}
	Node2 *q = head;
	for (int i = 0; i < ind - 1 && q->next != NULL; i++)
		q = q->next;
	insertAfter2(q, x);
}

void addBefore2(Node2 *&head, int key, int x)
{
	Node2 *q = head;
	while (q != NULL && q->data != key)
		q = q->next;
	if (q == NULL)
	{
		cout << "элемента " << key << " нет" << endl;
		return;
	}
	if (q->prev == NULL)
		addFirst2(head, x);
	else
		insertAfter2(q->prev, x);
}

void addAfter2(Node2 *head, int key, int x)
{
	Node2 *q = head;
	while (q != NULL && q->data != key)
		q = q->next;
	if (q == NULL)
	{
		cout << "элемента " << key << " нет" << endl;
		return;
	}
	insertAfter2(q, x);
}

void delIndex2(Node2 *&head, int ind)
{
	Node2 *q = head;
	for (int i = 0; i < ind && q != NULL; i++)
		q = q->next;
	if (q == NULL)
		return;
	if (q->prev != NULL)
		q->prev->next = q->next;
	else
		head = q->next;
	if (q->next != NULL)
		q->next->prev = q->prev;
	delete q;
}

void delK2(Node2 *&head, int ind, int k)
{
	for (int i = 0; i < k; i++)
		delIndex2(head, ind);
}

void addK2(Node2 *&head, int ind, int k, int *a)
{
	for (int i = 0; i < k; i++)
		addIndex2(head, ind + i, a[i]);
}

// сортировка вставками: элементы не переставляем, а меняем значения
void sort2(Node2 *head)
{
	if (head == NULL)
		return;
	for (Node2 *p = head->next; p != NULL; p = p->next)
	{
		int x = p->data;
		Node2 *q = p->prev;
		while (q != NULL && q->data > x)
		{
			q->next->data = q->data;
			q = q->prev;
		}
		if (q == NULL)
			head->data = x;
		else
			q->next->data = x;
	}
}

void delList2(Node2 *&head)
{
	while (head != NULL)
	{
		Node2 *t = head;
		head = head->next;
		delete t;
	}
}

int main()
{
	int n;
	cout << "Количество элементов: ";
	cin >> n;
	int *a = new int[n];
	cout << "Элементы: ";
	for (int i = 0; i < n; i++)
		cin >> a[i];

	int x, ind, key, k;
	cout << "Новый элемент: ";
	cin >> x;
	cout << "Индекс для вставки: ";
	cin >> ind;
	cout << "Заданный элемент: ";
	cin >> key;
	cout << "k: ";
	cin >> k;
	int *b = new int[k];
	cout << "k элементов для добавления: ";
	for (int i = 0; i < k; i++)
		cin >> b[i];

	cout << endl << "--- Однонаправленный список ---" << endl;
	Node1 *h1 = NULL;
	for (int i = 0; i < n; i++)
		addLast1(h1, a[i]);
	cout << "создан: ";
	print1(h1);
	addFirst1(h1, x);
	cout << "добавили " << x << " в начало: ";
	print1(h1);
	addLast1(h1, x);
	cout << "добавили " << x << " в конец: ";
	print1(h1);
	addIndex1(h1, ind, x);
	cout << "добавили " << x << " по индексу " << ind << ": ";
	print1(h1);
	addBefore1(h1, key, x);
	cout << "добавили " << x << " перед " << key << ": ";
	print1(h1);
	addAfter1(h1, key, x);
	cout << "добавили " << x << " после " << key << ": ";
	print1(h1);
	delK1(h1, ind, k);
	cout << "удалили " << k << " эл. с индекса " << ind << ": ";
	print1(h1);
	addK1(h1, ind, k, b);
	cout << "добавили " << k << " эл. с индекса " << ind << ": ";
	print1(h1);
	sort1(h1);
	cout << "после сортировки: ";
	print1(h1);
	delList1(h1);
	cout << "после удаления: ";
	print1(h1);

	cout << endl << "--- Двунаправленный список ---" << endl;
	Node2 *h2 = NULL;
	for (int i = 0; i < n; i++)
		addLast2(h2, a[i]);
	cout << "создан: ";
	print2(h2);
	addFirst2(h2, x);
	cout << "добавили " << x << " в начало: ";
	print2(h2);
	addLast2(h2, x);
	cout << "добавили " << x << " в конец: ";
	print2(h2);
	addIndex2(h2, ind, x);
	cout << "добавили " << x << " по индексу " << ind << ": ";
	print2(h2);
	addBefore2(h2, key, x);
	cout << "добавили " << x << " перед " << key << ": ";
	print2(h2);
	addAfter2(h2, key, x);
	cout << "добавили " << x << " после " << key << ": ";
	print2(h2);
	delK2(h2, ind, k);
	cout << "удалили " << k << " эл. с индекса " << ind << ": ";
	print2(h2);
	addK2(h2, ind, k, b);
	cout << "добавили " << k << " эл. с индекса " << ind << ": ";
	print2(h2);
	sort2(h2);
	cout << "после сортировки: ";
	print2(h2);
	printBack2(h2);
	delList2(h2);
	cout << "после удаления: ";
	print2(h2);

	delete[] a;
	delete[] b;
	return 0;
}
