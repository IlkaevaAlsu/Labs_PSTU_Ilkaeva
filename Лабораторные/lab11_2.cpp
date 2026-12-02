#include <iostream>
using namespace std;

//структура двусвязного списка
struct Node
{
    int data;//поле с данными
    Node* next;//указатель на следующий узел
    Node* prev;//указатель на предыдущий узел
    Node(int value)
    {
        data = value;
        next = nullptr;
        prev = nullptr;
    }
};

//класс двусвязного списка
class List
{
public:
    Node* head = nullptr;//указатель на первый узел
    Node* tail = nullptr;//указатель на последний узел

    void pushFrom(int value)//добавить в начало
    {
        Node* newNode = new Node(value);//создаем новый узел
        newNode->next = head;//новый узел цепляем к голове
        if (head != nullptr)//если старый первый узел существует
            head->prev = newNode;//то его prev цепляем к новому узлу
        else//если список был пустой
            tail = newNode;//то хвост тоже новый узел
        head = newNode;//голова - новый узел
    }

    void pushBack(int value)//добавить в конец
    {
        Node* newNode = new Node(value);//создаем новый узел
        if (head == nullptr)//если список пуст
        {
            head = newNode;//голова - новый узел
            tail = newNode;//хвост - новый узел
            return;
        }
        tail->next = newNode;//старый хвост цепляем к новому узлу
        newNode->prev = tail;//новый узел цепляем назад к старому хвосту
        tail = newNode;//новый узел становится хвостом
    }

    Node* getAt(int k)//найти элемент по индексу k
    {
        if (k < 0)//если индекс отрицательный
            return nullptr;//возвращаем пустоту
        int i = 0;
        Node* temp = head;//начинаем с головы
        while (temp != nullptr && i != k)//идем, пока не дошли до k или до конца
        {
            temp = temp->next;//переходим к следующему
            i++;//увеличиваем счетчик
        }
        if (i != k)//если не нашли k
            return nullptr;//возвращаем пустоту
        return temp;//возвращаем найденный узел
    }

    void inserAfter(int k, int data)//добавить элемент после элемента с индексом k
    {
        Node* left = getAt(k);//находим узел, после которого вставляем
        if (left == nullptr)//если такого нет
            return;//выходим

        Node* temp = new Node(data);//создаем новый узел
        Node* right = left->next;//запоминаем правый элемент

        temp->next = right;//новый узел цепляем вперед к правому
        temp->prev = left;//новый узел цепляем назад к левому
        left->next = temp;//левый узел цепляем вперед к новому
        if (right != nullptr)//если правый существует
            right->prev = temp;//то его prev цепляем к новому
        else//если правого нет
            tail = temp;//новый узел - хвост
    }

    void insertBefore(int k, int data)//добавить элемент перед элементом с индексом k
    {
        if (k <= 0)//если вставляем в начало
        {
            pushFrom(data);
            return;
        }
        Node* left = getAt(k - 1);//то же самое, но с индексом к-1
        if (left == nullptr)
            return;

        Node* temp = new Node(data);
        Node* right = left->next;

        temp->next = right;
        temp->prev = left;
        left->next = temp;
        if (right != nullptr)
            right->prev = temp;
        else
            tail = temp;
    }

    void erase(int k)//удалить элемент с индексом k
    {
        Node* temp = getAt(k);//находим удаляемый узел
        if (temp == nullptr)//если такого нет
            return;//выходим

        Node* left = temp->prev;//берем левый элемент
        Node* right = temp->next;///берем правый элемент

        if (left != nullptr)//если левый существует
            left->next = right;//цепляем его вперед через удаляемый к правому
        else//если левого нет 
            head = right;//головой становится правый

        if (right != nullptr)//если правый существует
            right->prev = left;//цепляем его назад через удаляемый к левому
        else//если правого нет 
            tail = left;//хвостом становится левый

        delete temp;//удаляем узел
    }

    void removeK(int start, int k)//удалить k элементов начиная с индекса start
    {
        while (k > 0 && getAt(start) != nullptr) //пока есть что удалять
        {
            erase(start);//удаляем элемент с индексом start
            k--;//уменьшаем количество
        }
    }

    void addK(int start, int k)//добавить k элементов начиная с индекса start
    {
        if (start == 0)//если вставляем в начало
        {
            for (int i = k - 1; i >= 0; i--)//вставляем в обратном порядке
                pushFrom(100 + i);
            return;
        }
        for (int i = 0; i < k; i++)//иначе вставляем после нужных узлов
        {
            inserAfter(start + i - 1, 100 + i);
        }
    }

    void sort()//сортировка методом вставки по возрастанию
    {
        if (head == nullptr || head->next == nullptr) //если 0 или 1 элемент
            return;//уже отсортировано
        Node* sorted = nullptr;//голова нового (отсортированного) списка
        while (head != nullptr)//пока есть элементы в исходном списке
        {
            Node* current = head;//берем текущий узел
            head = head->next;//отцепляем его от исходного списка

            if (sorted == nullptr || sorted->data >= current->data) //если место в начале
            {
                current->next = sorted;//вставляем перед sorted
                current->prev = nullptr;//prev нового первого - пусто
                if (sorted != nullptr)//если sorted существует
                    sorted->prev = current; //его prev цепляем к current
                sorted = current;//новый узел становится головой sorted
            }
            else//иначе ищем место в середине
            {
                Node* temp = sorted;
                while (temp->next != nullptr && temp->next->data < current->data)
                {
                    temp = temp->next;//идем, пока следующий меньше current
                }
                current->next = temp->next; //вставляем current после temp
                current->prev = temp;//prev current - это temp
                if (temp->next != nullptr)  //если следующий существует
                    temp->next->prev = current; //его prev цепляем к current
                temp->next = current;//temp цепляем к current
            }
        }
        head = sorted;//обновляем голову
        tail = head;//обновляем хвост
        while (tail != nullptr && tail->next != nullptr) tail = tail->next;
    }

    void Delete()//удалить весь список
    {
        while (head != nullptr)//пока есть узлы
        {
            Node* temp = head;//запоминаем текущий
            head = head->next;//сдвигаем голову
            delete temp;//удаляем старый
        }
        tail = nullptr;//обнуляем хвост
    }

    void print()//вывести список на экран
    {
        Node* node = head;//начинаем с головы
        while (node != nullptr)//пока есть узлы
        {
            cout << node->data << " ";//печатаем данные
            node = node->next;//переходим к следующему
        }
        cout << endl;
    }
};

int main()
{
    setlocale(LC_ALL, "ru");

    List list;

    cout << "Добавление в конец:" << endl;
    list.pushBack(10);
    list.pushBack(20);
    list.pushBack(30);
    list.print();

    cout << "Добавление в начало:" << endl;
    list.pushFrom(5);
    list.pushFrom(1);
    list.print();

    cout << "Добавление после индекса 1:" << endl;
    list.inserAfter(1, 99);
    list.print();

    cout << "Добавление перед индексом 2:" << endl;
    list.insertBefore(2, 77);
    list.print();

    cout << "Добавление 3 элементов с индекса 1:" << endl;
    list.addK(1, 3);
    list.print();

    cout << "Удаление элемента с индексом 2:" << endl;
    list.erase(2);
    list.print();

    cout << "Удаление 2 элементов с индекса 1:" << endl;
    list.removeK(1, 2);
    list.print();

    cout << "Сортировка:" << endl;
    list.sort();
    list.print();

    cout << "Удаление списка:" << endl;
    list.Delete();
    list.print();

    return 0;
}