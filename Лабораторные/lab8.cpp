#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <cstdio>
#include <windows.h>
using namespace std;

struct Buyer//создаем структуру покупатель
{
	char fio[100];//фио
	char adres[100];//адрем/с
	char phone[20];//номер телефона
	char card[20];//номер кредитной карты
};

Buyer input()//ввод одного покупателя
{
	Buyer person;
	cin.ignore(1000, '\n');
	cout << "фио: ";
	cin.getline(person.fio, 100);
	cout << "адрес: ";
	cin.getline(person.adres, 100);
	cout << "номер телефона: ";
	cin.getline(person.phone, 20);
	cout << "номер кредитной карты: ";
	cin.getline(person.card, 20);
	return person;//возвращаем заполненную структуру
}

void show(const char* name)//напечатать файл
{
	FILE* f = fopen(name, "rb");//открываем файл для чтения
	if (!f)//если не открылся
	{
		cout << "ошибка открытия файла!\n";
		return;
	}
	Buyer person;//читаем каждую запись сюда
	int i = 0;//счетчик
	while (fread(&person, sizeof(Buyer), 1, f) == 1)//читаем, пока можеи
	{
		i++;//увеличиваем счетчик
		cout << person.fio << " | " << person.adres << " | " << person.phone << " | " << person.card << endl;//печатаем запись
	}
	if (i == 0) //если ничего нет, закрываем файл
		cout << "(файл пуст)\n";
	fclose(f);
}

void Delete(const char* name)//удаление объектов
{
	FILE* in = fopen(name, "rb");//исходный файл для чтения
	FILE* out = fopen("temp.dat", "wb");//файл для записи
	if (!in || !out)//если хотя бы 1 файл не открывается, то ошибка 
	{ 
		cout << "ошибка открытия!\n";
		return;
	}
	Buyer person;
	int i = 0;//номер текущей записи
	while (fread(&person, sizeof(Buyer), 1, in) == 1) //читаем пока можем
	{
		if (i >= 3) //если это 4 и более запись
			fwrite(&person, sizeof(Buyer), 1, out);//то записываем в новый файл
		i++;//увеличиваем счетчик
	}
	fclose(in);//закрываем старый файл
	fclose(out);//закрывает новый файл
	remove(name);//удаляем старый файл
	rename("temp.dat", name);//переименновываем новый файл в старый
	cout << "Удалено 3 записи с начала.\n";
}

void Add(const char* name)//добавляем записи в конец
{
	FILE* f = fopen(name, "ab");//открываем файл для добавления
	if (!f)//если файл не открылся, то ошибка
	{
		cout << "Ошибка открытия!\n"; 
		return; 
	}
	for (int i = 0; i < 3; i++) //вводим 3-х покупателей
	{
		cout << "\nНовый покупатель #" << i + 1 << ":\n";
		Buyer n = input();//вводим нового
		fwrite(&n, sizeof(Buyer), 1, f);//записываем в конец файла
	}

	fclose(f);//закрываем файл
}

int main()
{
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	const char* file = "buyers.dat";//имя файла
	FILE* f = fopen(file, "wb");//открываем файл для записи
	if (!f)//если не открылся, то ошибка
	{
		cout << "Ошибка открытия!\n";
		return 1;
	}
	for (int i = 0; i < 5; i++)//вводим 5 покупателей
	{
		cout << "\nПокупатель #" << i + 1 << ":\n";
		Buyer person = input();//вводим
		fwrite(&person, sizeof(Buyer), 1, f);//записываем в файл
	}
	fclose(f);//закрываем файл
	show(file);//печатаем 5 покупателей
	Delete(file);//удаляем первых 3
	show(file);//печатаем кто остался
	Add(file);//добавляем 3-х покупателей в конец
	show(file);//печатаем итог
	
	return 0;
}