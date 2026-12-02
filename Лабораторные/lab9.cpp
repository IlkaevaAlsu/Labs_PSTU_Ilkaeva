#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>
using namespace std;

int main()
{
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	string s;//создаем строку для чтения и записи
	int A=0;//счетчик строк с буквы А
	ofstream f1("F1.txt");//открываем файл для записи
	if (!f1.is_open()) //проверяем, открывается ли он
	{
		cout << "не удалось создать файл" << endl;
		return 1;
	}
	cout << "введите 10 строк:" << endl;
	for (int i = 0; i < 10; i++)//вводим 10 строк
	{
		cout << i + 1 << ": ";
		getline(cin, s);
		f1 << s << '\n';
	}
	f1.close();//закрываем этот файл
	cout << endl;
	ifstream in("F1.txt");// открываем файл для чтения
	ofstream f2("F2.txt");//открываем файл 2 для записи
	while (getline(in, s))//построчно читаем f1
	{
		bool Digit = false;//флажок указывает, есть ли цифра в строке
		for (int i = 0; i < s.size();i++)//проходимся по всем символам
		{
			if (s[i] >= '0' && s[i] <= '9')//если цифра есть
			{
				Digit = true;//то перекидываем флажлок
				break;//прекращаем
			}
		}
		if (!Digit)//если после прохода цифр нет
		{
			cout << s << endl;//выводим на экран
			f2 << s << endl;//записиваем в f2
		}
	}
	in.close();//закрываем файл
	f2.close();//закрываем файл
	cout << endl;
	ifstream in2("F2.txt");//открываем файл f2 для чтения
	while (getline(in2, s))//построчно читаем файл
	{
		if (s[0] == 'А')//если строка начинается с А
		{
			A++;//увеличиваем счетчик
			cout << s << endl;//выводим эту строку
		}
	}
	in2.close();//закрываем f2
	cout << "итог: " << A << endl;//выводим количество строк, начинающиеся с А
	return 0;
}