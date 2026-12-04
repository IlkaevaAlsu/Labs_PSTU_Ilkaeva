#include <iostream>
#include <windows.h>
#include<string>
using namespace std;

struct Node//структура узел
{
	int data;//данные узла
	Node* next_ptr;//указатель на следующий узел
};

struct Stack//структура стека
{
	Node* head;//вершина стека
	int size = 0;//количество элементов
};


void SetNode(Node*& temp, int data, Node* next_ptr)//функция создания узла
{
	temp = new Node;// выделяем память под новый узел
	temp->next_ptr = next_ptr;// устанавливаем указатель на следующий узел
	temp->data = data;// сохраняем данные
	return;
}
void SetStack(Stack& MyStack)//функция инициализации стека
{
	MyStack.head = nullptr;// стек пуст, вершина nullptr
	MyStack.size = 0;//размер 0
	return;
}

void Push(Stack& MyStack, const int& data)//функция добавления элемента в стек
{
	Node* new_node;// указатель на новый узел
	SetNode(new_node, data, MyStack.head);// создаём узел, ссылаемся на текущую вершину
	MyStack.head = new_node;// новый узел становится вершиной
	MyStack.size++;// увеличиваем размер
	return;
}

void Pop(Stack& MyStack)//функция удаления элемента с вершины
{
	if (MyStack.head != nullptr)// если стек не пуст
	{
		Node* delete_element = MyStack.head;// запоминаем текущую вершину
		MyStack.head = MyStack.head->next_ptr;// сдвигаем вершину на следующий
		delete delete_element;// освобождаем память
		MyStack.size--;// уменьшаем размер
		return;
	}
}

void ClearStack(Stack& MyStack)// функция очистки стека
{
	while (MyStack.head != NULL)// пока стек не пуст
	{
		Node* delete_element = MyStack.head;// запоминаем вершину
		MyStack.head = MyStack.head->next_ptr;// сдвигаем вершину
		delete delete_element;// удаляем узел
		MyStack.size--;// уменьшаем размер
	}
	return;
}

void Show(Stack& MyStack) //функция вывода стека на экран
{
	Node* temp = MyStack.head;// начинаем с вершины
	while (temp != NULL) // пока не дошли до конца
	{
		cout << temp->data << " ";// выводим данные
		temp = temp->next_ptr;// переходим к следующему
	}
	return;
}
int main()
{
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	Stack MyStack;
	SetStack(MyStack);
	string str;
	cout << "Введите строку из скобок: ";
	cin >> str;
	bool f = false;
	for (int i = 0; i < str.size();i++)// проходим по каждому символу строки
	{
		char c = str[i];
		if (c == '(' || c == '[' || c == '{')//если открывающая скобка, то заносим в стек
		{
			Push(MyStack, c);
		}
		else if (c == ')' || c == ']' || c == '}') //если закрывающая, то проверяем вершину
		{
			if (MyStack.head == nullptr)//если стек пуст, то сразу ошибка
			{
				f = false;
				break;
			}

			char top = MyStack.head->data;// берём вершину
			Pop(MyStack);//удаляем ее
			if ((c == ')' && top != '(') || (c == ']' && top != '[') || (c == '}' && top != '{'))//проверяем соответстсвие скобок
			{
				f = false;
				break;
			}
		}
	}

	if (MyStack.head == nullptr) //если после прохода стек пуст — всё правильно
	{
		f = true;
	}
	else f = false;

	if (f)
		cout << "Скобки расставлены правильно." << endl;
	else
		cout << "Ошибка в расстановке скобок." << endl;
	
	ClearStack(MyStack);

	return 0;
}

