#include <iostream>
#include <string>
#include <stack>
#include <locale.h>
using namespace std;

int main()
{
	setlocale(LC_ALL, "Russian");

	string s;
	cout << "Введите строку: ";
	getline(cin, s);

	stack<char> st;
	bool ok = true;
	int n = s.length();

	for (int i = 0; i < n; i++)
	{
		// открывающую скобку кладем в стек
		if (s[i] == '(' || s[i] == '[' || s[i] == '{')
		{
			st.push(s[i]);
		}
		else if (s[i] == ')' || s[i] == ']' || s[i] == '}')
		{
			if (st.empty())
			{
				ok = false;
			}
			else
			{
				// сравниваем с вершиной стека
				char c = st.top();
				if ((c == '(' && s[i] == ')') || (c == '[' && s[i] == ']') || (c == '{' && s[i] == '}'))
					st.pop();
				else
					ok = false;
			}
		}
	}

	if (!st.empty())
		ok = false;

	if (ok)
		cout << "Скобки расположены верно" << endl;
	else
		cout << "Скобки расположены неверно" << endl;

	return 0;
}
