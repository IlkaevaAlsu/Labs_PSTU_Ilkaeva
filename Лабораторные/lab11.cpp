#include <iostream>
using namespace std;

//структура односвязного списка
struct Node
{
    int data;//поле с данными
    Node* next;//указатель на следдующий узел
    Node(int value)
    {
        data = value;
        next = nullptr;
    }
};

//классодносвязного списка
class List
{
public:
    Node* head = nullptr;//указатель на первый узел
    Node* tail = nullptr;//указатель на последний узел

    void pushFrom(int value)//добавление элемента в начало списка
    {
        Node* newNode = new Node(value);//создаем новый узел
        newNode->next = head;//новый узел цепляем к голове
        head = newNode;//голова - новый узел
        if (tail == nullptr)//если бы список был пустой, то хвост - тоже новый узел
            tail = newNode;
    }

    void pushBack(int value)//добавление элемента в конец списка
    {
        Node* newNode = new Node(value);//создаем новый узел
        if (head == nullptr)//если список пуст, то голова и хвост - новый узел
        {
            head = newNode;
            tail = newNode;
            return;
        }
        Node* current = head;//начинаем с головы
        while (current->next != nullptr)//до тех пор пока узел не будет указывать на nullptr
        {
            current = current->next;//переходим к следующему
        }
        current->next = newNode;//прицепляем новый узел к последнему
        tail = newNode; //обновляем хвост
    }

    Node* getAt(int k)//найти элемент по индексу к
    {
        if (k < 0)
            return nullptr;
        int i = 0;
        Node* temp = head;//начинаем с головы
        while (temp != nullptr && i != k)//Идем, пока не дошли до k или ло последнего узла
        {
            temp = temp->next;//переходим к следующему
            i++;//увеличиваем счетчик
        }
        if (i != k)//если не нашли к, то выходим
            return nullptr;
        return temp;//возвращаем найденный узел
    }

    void inserAfter(int k, int data)//добавляем элемент после узла с индексом k
    {
        Node* left = getAt(k); //находим узел, после которого вставляем
        if (left == nullptr)//если такого нет, то выходим
            return;
        Node* temp = new Node(data);//создаем новый узел
        temp->next = left->next;//цепляем новый узел к тому, кто был после найденного
        left->next = temp;//найденный узел цепляем к новому
        if (temp->next == nullptr) //если этот узел последний, то новый узел будет хвостом
            tail = temp;
    }

    void insertBefore(int k, int data)//добавляем элемент перед узлом с индексом к
    {
        if (k <= 0)
        {
            pushFrom(data);
            return;
        }
        Node* left = getAt(k - 1);//те же самые действия, но находим элемент с индексом к-1
        if (left == nullptr)
            return;
        Node* temp = new Node(data);
        temp->next = left->next;
        left->next = temp;
        if (temp->next == nullptr) 
            tail = temp;
    }

    void erase(int k)//удаляем узел с индексом к
    {
        Node* left = getAt(k - 1);//находим узел перед удаляемым
        if (left == nullptr || left->next == nullptr)//если такого нет, то выходим
            return;
        Node* toDelete = left->next;//запоминаем удаляемый элемент
        left->next = toDelete->next;//узел перед удаляемым привязываем к элементу после удаляемого
        delete toDelete;// удаляем элемент
    }

    void removeK(int start, int k)//удалить к элементов начиная со start
    {
        while (k > 0 && getAt(start) != nullptr)//пока есть количество удаляемых элементов
        {
            erase(start);//удаляем элемент
            k--;//уменьшаем количество удаляемых элементов
        }
    }

    void addK(int start, int k)//добавить к элементов начиная со start
    {
        if (start == 0)//если нужно вставить в начало
        {
            for (int i = k - 1; i >= 0; i--)//вставляем в обратном порядке
                pushFrom(100 + i);
            return;
        }
        for (int i = 0; i < k; i++)//иначе вставляем после нужных
        {
            inserAfter(start + i - 1, 100 + i);
        }
    }

    void sort()//сортируем методом вставки по возрастанию
    {
        if (head == nullptr || head->next == nullptr)
            return;
        Node* sorted = nullptr;
        while (head != nullptr)
        {
            Node* current = head;
            head = head->next;
            if (sorted == nullptr || sorted->data >= current->data) 
            {
                current->next = sorted;
                sorted = current;
            }
            else
            {
                Node* temp = sorted;
                while (temp->next != nullptr && temp->next->data < current->data)
                {
                    temp = temp->next;
                }
                current->next = temp->next;
                temp->next = current;
            }
        }
        head = sorted;
        tail = head;
        while (tail != nullptr && tail->next != nullptr) tail = tail->next;
    }

    void Delete()//удаляем весь список
    {
        while (head != nullptr)//пока элементы есть
        {
            Node* temp = head;
            head = head->next;//сдвигаем голову
            delete temp;//удаляем элемент
        }
        tail = nullptr;//обнуляем хвост
    }

    void print()//выводим список на экран
    {
        Node* node = head;//начинаем с головы
        while (node != nullptr)//пока элементы есть
        {
            cout << node->data << " ";//выводим элемент
            node = node->next;//переходим к следующему
        }
        cout << endl;
    }
};

int main()
{
    setlocale(LC_ALL, "RU");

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

    cout << "Удаление 2 элементов с 1 индекса:" << endl;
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