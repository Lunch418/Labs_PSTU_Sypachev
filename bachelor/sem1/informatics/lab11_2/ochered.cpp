#include <iostream>
using namespace std;

// Очередь: добавляем в хвост, забираем из головы.
// Начало очереди - голова, конец - хвост, индексы с 0 от головы.
// Чтобы вставить или удалить элемент внутри, прокручиваем очередь:
// забираем элемент из головы и сразу ставим его в хвост.

struct Node1
{
	int data;
	Node1 *next;
};

struct Queue1
{
	Node1 *head;
	Node1 *tail;
	int size;
};

struct Node2
{
	int data;
	Node2 *prev;
	Node2 *next;
};

struct Queue2
{
	Node2 *head;
	Node2 *tail;
	int size;
};

// ===== однонаправленная очередь =====

void init1(Queue1 &q)
{
	q.head = NULL;
	q.tail = NULL;
	q.size = 0;
}

void push1(Queue1 &q, int x)
{
	Node1 *p = new Node1;
	p->data = x;
	p->next = NULL;
	if (q.tail == NULL)
		q.head = p;
	else
		q.tail->next = p;
	q.tail = p;
	q.size++;
}

int pop1(Queue1 &q)
{
	Node1 *t = q.head;
	int x = t->data;
	q.head = t->next;
	if (q.head == NULL)
		q.tail = NULL;
	delete t;
	q.size--;
	return x;
}

void print1(Queue1 q)
{
	if (q.head == NULL)
	{
		cout << "очередь пустая" << endl;
		return;
	}
	for (Node1 *p = q.head; p != NULL; p = p->next)
		cout << p->data << " ";
	cout << endl;
}

void addIndex1(Queue1 &q, int ind, int x)
{
	int n = q.size;
	for (int i = 0; i < n; i++)
	{
		if (i == ind)
			push1(q, x);
		push1(q, pop1(q));
	}
	if (ind >= n)
		push1(q, x);
}

void addFirst1(Queue1 &q, int x)
{
	addIndex1(q, 0, x);
}

void addBefore1(Queue1 &q, int key, int x)
{
	int n = q.size;
	bool f = false;
	for (int i = 0; i < n; i++)
	{
		int y = pop1(q);
		if (y == key && !f)
		{
			push1(q, x);
			f = true;
		}
		push1(q, y);
	}
	if (!f)
		cout << "элемента " << key << " нет" << endl;
}

void addAfter1(Queue1 &q, int key, int x)
{
	int n = q.size;
	bool f = false;
	for (int i = 0; i < n; i++)
	{
		int y = pop1(q);
		push1(q, y);
		if (y == key && !f)
		{
			push1(q, x);
			f = true;
		}
	}
	if (!f)
		cout << "элемента " << key << " нет" << endl;
}

void delK1(Queue1 &q, int ind, int k)
{
	int n = q.size;
	for (int i = 0; i < n; i++)
	{
		int y = pop1(q);
		if (i < ind || i >= ind + k)
			push1(q, y);
	}
}

void addK1(Queue1 &q, int ind, int k, int *a)
{
	int n = q.size;
	for (int i = 0; i < n; i++)
	{
		if (i == ind)
			for (int j = 0; j < k; j++)
				push1(q, a[j]);
		push1(q, pop1(q));
	}
	if (ind >= n)
		for (int j = 0; j < k; j++)
			push1(q, a[j]);
}

// сортировка вставками: берем элементы по одному и ставим
// в новую очередь перед первым элементом, который больше
void sort1(Queue1 &q)
{
	Queue1 res;
	init1(res);
	while (q.size > 0)
	{
		int x = pop1(q);
		int n = res.size;
		bool f = false;
		for (int i = 0; i < n; i++)
		{
			int y = pop1(res);
			if (!f && y > x)
			{
				push1(res, x);
				f = true;
			}
			push1(res, y);
		}
		if (!f)
			push1(res, x);
	}
	q = res;
}

void delQueue1(Queue1 &q)
{
	while (q.size > 0)
		pop1(q);
}

// ===== двунаправленная очередь =====

void init2(Queue2 &q)
{
	q.head = NULL;
	q.tail = NULL;
	q.size = 0;
}

void push2(Queue2 &q, int x)
{
	Node2 *p = new Node2;
	p->data = x;
	p->next = NULL;
	p->prev = q.tail;
	if (q.tail == NULL)
		q.head = p;
	else
		q.tail->next = p;
	q.tail = p;
	q.size++;
}

int pop2(Queue2 &q)
{
	Node2 *t = q.head;
	int x = t->data;
	q.head = t->next;
	if (q.head == NULL)
		q.tail = NULL;
	else
		q.head->prev = NULL;
	delete t;
	q.size--;
	return x;
}

void print2(Queue2 q)
{
	if (q.head == NULL)
	{
		cout << "очередь пустая" << endl;
		return;
	}
	for (Node2 *p = q.head; p != NULL; p = p->next)
		cout << p->data << " ";
	cout << endl;
}

// вывод от хвоста по prev
void printBack2(Queue2 q)
{
	cout << "с хвоста: ";
	for (Node2 *p = q.tail; p != NULL; p = p->prev)
		cout << p->data << " ";
	cout << endl;
}

void addIndex2(Queue2 &q, int ind, int x)
{
	int n = q.size;
	for (int i = 0; i < n; i++)
	{
		if (i == ind)
			push2(q, x);
		push2(q, pop2(q));
	}
	if (ind >= n)
		push2(q, x);
}

void addFirst2(Queue2 &q, int x)
{
	addIndex2(q, 0, x);
}

void addBefore2(Queue2 &q, int key, int x)
{
	int n = q.size;
	bool f = false;
	for (int i = 0; i < n; i++)
	{
		int y = pop2(q);
		if (y == key && !f)
		{
			push2(q, x);
			f = true;
		}
		push2(q, y);
	}
	if (!f)
		cout << "элемента " << key << " нет" << endl;
}

void addAfter2(Queue2 &q, int key, int x)
{
	int n = q.size;
	bool f = false;
	for (int i = 0; i < n; i++)
	{
		int y = pop2(q);
		push2(q, y);
		if (y == key && !f)
		{
			push2(q, x);
			f = true;
		}
	}
	if (!f)
		cout << "элемента " << key << " нет" << endl;
}

void delK2(Queue2 &q, int ind, int k)
{
	int n = q.size;
	for (int i = 0; i < n; i++)
	{
		int y = pop2(q);
		if (i < ind || i >= ind + k)
			push2(q, y);
	}
}

void addK2(Queue2 &q, int ind, int k, int *a)
{
	int n = q.size;
	for (int i = 0; i < n; i++)
	{
		if (i == ind)
			for (int j = 0; j < k; j++)
				push2(q, a[j]);
		push2(q, pop2(q));
	}
	if (ind >= n)
		for (int j = 0; j < k; j++)
			push2(q, a[j]);
}

void sort2(Queue2 &q)
{
	Queue2 res;
	init2(res);
	while (q.size > 0)
	{
		int x = pop2(q);
		int n = res.size;
		bool f = false;
		for (int i = 0; i < n; i++)
		{
			int y = pop2(res);
			if (!f && y > x)
			{
				push2(res, x);
				f = true;
			}
			push2(res, y);
		}
		if (!f)
			push2(res, x);
	}
	q = res;
}

void delQueue2(Queue2 &q)
{
	while (q.size > 0)
		pop2(q);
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

	cout << endl << "--- Однонаправленная очередь (с головы) ---" << endl;
	Queue1 q1;
	init1(q1);
	for (int i = 0; i < n; i++)
		push1(q1, a[i]);
	cout << "создана: ";
	print1(q1);
	addFirst1(q1, x);
	cout << "добавили " << x << " в начало: ";
	print1(q1);
	push1(q1, x);
	cout << "добавили " << x << " в конец: ";
	print1(q1);
	addIndex1(q1, ind, x);
	cout << "добавили " << x << " по индексу " << ind << ": ";
	print1(q1);
	addBefore1(q1, key, x);
	cout << "добавили " << x << " перед " << key << ": ";
	print1(q1);
	addAfter1(q1, key, x);
	cout << "добавили " << x << " после " << key << ": ";
	print1(q1);
	delK1(q1, ind, k);
	cout << "удалили " << k << " эл. с индекса " << ind << ": ";
	print1(q1);
	addK1(q1, ind, k, b);
	cout << "добавили " << k << " эл. с индекса " << ind << ": ";
	print1(q1);
	sort1(q1);
	cout << "после сортировки: ";
	print1(q1);
	delQueue1(q1);
	cout << "после удаления: ";
	print1(q1);

	cout << endl << "--- Двунаправленная очередь (с головы) ---" << endl;
	Queue2 q2;
	init2(q2);
	for (int i = 0; i < n; i++)
		push2(q2, a[i]);
	cout << "создана: ";
	print2(q2);
	addFirst2(q2, x);
	cout << "добавили " << x << " в начало: ";
	print2(q2);
	push2(q2, x);
	cout << "добавили " << x << " в конец: ";
	print2(q2);
	addIndex2(q2, ind, x);
	cout << "добавили " << x << " по индексу " << ind << ": ";
	print2(q2);
	addBefore2(q2, key, x);
	cout << "добавили " << x << " перед " << key << ": ";
	print2(q2);
	addAfter2(q2, key, x);
	cout << "добавили " << x << " после " << key << ": ";
	print2(q2);
	delK2(q2, ind, k);
	cout << "удалили " << k << " эл. с индекса " << ind << ": ";
	print2(q2);
	addK2(q2, ind, k, b);
	cout << "добавили " << k << " эл. с индекса " << ind << ": ";
	print2(q2);
	sort2(q2);
	cout << "после сортировки: ";
	print2(q2);
	printBack2(q2);
	delQueue2(q2);
	cout << "после удаления: ";
	print2(q2);

	delete[] a;
	delete[] b;
	return 0;
}
