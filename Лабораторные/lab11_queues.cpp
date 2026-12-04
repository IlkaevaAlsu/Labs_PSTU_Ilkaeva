#include <iostream>
using namespace std;

struct SNode//структура узла односвязной очереди
{
    int data;
    SNode* next;
    SNode(int value)
    {
        data = value;
        next = nullptr;
    }
};

class SingleQueue//класс очереди на основе односвязного списка
{
public:
    SNode* front = nullptr; // начало очереди 
    SNode* back = nullptr;  // конец очереди 
    int size = 0;

    void enqueue(int value)//добавить в конец очереди
    {
        SNode* newNode = new SNode(value);
        if (back == nullptr)
        {
            front = newNode;
            back = newNode;
        }
        else
        {
            back->next = newNode;
            back = newNode;
        }
        size++;
    }

    void pushFront(int value)//добавить в начало очереди
    {
        SNode* newNode = new SNode(value);
        newNode->next = front;
        front = newNode;
        if (back == nullptr) back = newNode;
        size++;
    }

    SNode* getAt(int k)//найти элемент по индексу
    {
        if (k < 0 || k >= size) return nullptr;
        int i = 0;
        SNode* temp = front;
        while (temp != nullptr && i != k)
        {
            temp = temp->next;
            i++;
        }
        return temp;
    }

    void insertAfter(int k, int data)//добавить после индекса k
    {
        SNode* left = getAt(k);
        if (left == nullptr) return;
        SNode* temp = new SNode(data);
        temp->next = left->next;
        left->next = temp;
        if (temp->next == nullptr) back = temp;
        size++;
    }

    void insertBefore(int k, int data)//добавить перед индексом k
    {
        if (k <= 0)
        {
            pushFront(data);
            return;
        }
        SNode* left = getAt(k - 1);
        if (left == nullptr) return;
        SNode* temp = new SNode(data);
        temp->next = left->next;
        left->next = temp;
        if (temp->next == nullptr) back = temp;
        size++;
    }

    void erase(int k)//удалить элемент с индексом k
    {
        if (k < 0 || k >= size) return;
        if (k == 0)
        {
            dequeue();
            return;
        }
        SNode* left = getAt(k - 1);
        if (left == nullptr || left->next == nullptr) return;
        SNode* toDelete = left->next;
        left->next = toDelete->next;
        if (toDelete == back) back = left;
        delete toDelete;
        size--;
    }

    void removeK(int start, int k)//удалить k элементов с индекса start
    {
        while (k > 0 && getAt(start) != nullptr)
        {
            erase(start);
            k--;
        }
    }

    void addK(int start, int k)//добавить k элементов с индекса start
    {
        if (start == 0)
        {
            for (int i = k - 1; i >= 0; i--)
                pushFront(100 + i);
            return;
        }
        for (int i = 0; i < k; i++)
        {
            insertAfter(start + i - 1, 100 + i);
        }
    }

    void dequeue()//удалить из начала очереди
    {
        if (front == nullptr) return;
        SNode* temp = front;
        front = front->next;
        if (front == nullptr) back = nullptr;
        delete temp;
        size--;
    }

    void sort()//сортировка вставкой по возрастанию
    {
        if (front == nullptr || front->next == nullptr) return;
        SNode* sorted = nullptr;
        while (front != nullptr)
        {
            SNode* current = front;
            front = front->next;
            if (sorted == nullptr || sorted->data >= current->data)
            {
                current->next = sorted;
                sorted = current;
            }
            else
            {
                SNode* temp = sorted;
                while (temp->next != nullptr && temp->next->data < current->data)
                {
                    temp = temp->next;
                }
                current->next = temp->next;
                temp->next = current;
            }
        }
        front = sorted;
        back = front;
        while (back != nullptr && back->next != nullptr) back = back->next;
    }

    void Delete()//удалить всю очередь
    {
        while (front != nullptr)
        {
            SNode* temp = front;
            front = front->next;
            delete temp;
        }
        back = nullptr;
        size = 0;
    }

    void print()//вывод на экран
    {
        SNode* node = front;
        while (node != nullptr)
        {
            cout << node->data << " ";
            node = node->next;
        }
        cout << endl;
    }
};

struct DNode//структура узла двусвязной очереди
{
    int data;
    DNode* next;
    DNode* prev;
    DNode(int value)
    {
        data = value;
        next = nullptr;
        prev = nullptr;
    }
};

class DoubleQueue//класс очереди на основе двусвязного списка
{
public:
    DNode* front = nullptr;
    DNode* back = nullptr;
    int size = 0;

    void enqueue(int value)//добавить в конец очереди
    {
        DNode* newNode = new DNode(value);
        if (back == nullptr)
        {
            front = newNode;
            back = newNode;
        }
        else
        {
            back->next = newNode;
            newNode->prev = back;
            back = newNode;
        }
        size++;
    }

    void pushFront(int value)//добавить в начало очереди
    {
        DNode* newNode = new DNode(value);
        newNode->next = front;
        if (front != nullptr) front->prev = newNode;
        else back = newNode;
        front = newNode;
        size++;
    }

    DNode* getAt(int k)//найти элемент по индексу
    {
        if (k < 0 || k >= size) return nullptr;
        int i = 0;
        DNode* temp = front;
        while (temp != nullptr && i != k)
        {
            temp = temp->next;
            i++;
        }
        return temp;
    }

    void insertAfter(int k, int data)//добавить после индекса k
    {
        DNode* left = getAt(k);
        if (left == nullptr) return;

        DNode* temp = new DNode(data);
        DNode* right = left->next;

        temp->next = right;
        temp->prev = left;
        left->next = temp;
        if (right != nullptr) right->prev = temp;
        else back = temp;
        size++;
    }

    void insertBefore(int k, int data)//добавить перед индексом k
    {
        if (k <= 0)
        {
            pushFront(data);
            return;
        }
        DNode* left = getAt(k - 1);
        if (left == nullptr) return;

        DNode* temp = new DNode(data);
        DNode* right = left->next;

        temp->next = right;
        temp->prev = left;
        left->next = temp;
        if (right != nullptr) right->prev = temp;
        else back = temp;
        size++;
    }

    void erase(int k)//удалить элемент с индексом k
    {
        DNode* temp = getAt(k);
        if (temp == nullptr) return;

        DNode* left = temp->prev;
        DNode* right = temp->next;

        if (left != nullptr) left->next = right;
        else front = right;

        if (right != nullptr) right->prev = left;
        else back = left;

        delete temp;
        size--;
    }

    void removeK(int start, int k)//удалить k элементов с индекса start
    {
        while (k > 0 && getAt(start) != nullptr)
        {
            erase(start);
            k--;
        }
    }

    void addK(int start, int k)//добавить k элементов с индекса start
    {
        if (start == 0)
        {
            for (int i = k - 1; i >= 0; i--)
                pushFront(100 + i);
            return;
        }
        for (int i = 0; i < k; i++)
        {
            insertAfter(start + i - 1, 100 + i);
        }
    }

    void dequeue()//удалить из начала очереди
    {
        if (front == nullptr) return;
        DNode* temp = front;
        front = front->next;
        if (front != nullptr) front->prev = nullptr;
        else back = nullptr;
        delete temp;
        size--;
    }

    void sort()//сортировка вставкой по возрастанию
    {
        if (front == nullptr || front->next == nullptr) return;
        DNode* sorted = nullptr;
        while (front != nullptr)
        {
            DNode* current = front;
            front = front->next;
            if (sorted == nullptr || sorted->data >= current->data)
            {
                current->next = sorted;
                current->prev = nullptr;
                if (sorted != nullptr) sorted->prev = current;
                sorted = current;
            }
            else
            {
                DNode* temp = sorted;
                while (temp->next != nullptr && temp->next->data < current->data)
                {
                    temp = temp->next;
                }
                current->next = temp->next;
                current->prev = temp;
                if (temp->next != nullptr) temp->next->prev = current;
                temp->next = current;
            }
        }
        front = sorted;
        back = front;
        while (back != nullptr && back->next != nullptr) back = back->next;
    }

    void Delete()//удалить всю очередь
    {
        while (front != nullptr)
        {
            DNode* temp = front;
            front = front->next;
            delete temp;
        }
        back = nullptr;
        size = 0;
    }

    void print()//вывод на экран
    {
        DNode* node = front;
        while (node != nullptr)
        {
            cout << node->data << " ";
            node = node->next;
        }
        cout << endl;
    }
};

int main()
{
    setlocale(LC_ALL, "ru");

    SingleQueue q1;

    cout << "Добавление в конец очереди:" << endl;
    q1.enqueue(10);
    q1.enqueue(20);
    q1.enqueue(30);
    q1.print();

    cout << "Добавление в начало очереди:" << endl;
    q1.pushFront(5);
    q1.print();

    cout << "Добавление после индекса 1:" << endl;
    q1.insertAfter(1, 99);
    q1.print();

    cout << "Добавление перед индексом 2:" << endl;
    q1.insertBefore(2, 77);
    q1.print();

    cout << "Добавление 3 элементов с индекса 1:" << endl;
    q1.addK(1, 3);
    q1.print();

    cout << "Удаление элемента с индексом 2:" << endl;
    q1.erase(2);
    q1.print();

    cout << "Удаление 2 элементов с индекса 1:" << endl;
    q1.removeK(1, 2);
    q1.print();

    cout << "Сортировка:" << endl;
    q1.sort();
    q1.print();

    cout << "Удаление очереди:" << endl;
    q1.Delete();
    q1.print();

    DoubleQueue q2;

    cout << "Добавление в конец очереди:" << endl;
    q2.enqueue(10);
    q2.enqueue(20);
    q2.enqueue(30);
    q2.print();

    cout << "Добавление в начало очереди:" << endl;
    q2.pushFront(5);
    q2.print();

    cout << "Добавление после индекса 1:" << endl;
    q2.insertAfter(1, 99);
    q2.print();

    cout << "Добавление перед индексом 2:" << endl;
    q2.insertBefore(2, 77);
    q2.print();

    cout << "Добавление 3 элементов с индекса 1:" << endl;
    q2.addK(1, 3);
    q2.print();

    cout << "Удаление элемента с индексом 2:" << endl;
    q2.erase(2);
    q2.print();

    cout << "Удаление 2 элементов с индекса 1:" << endl;
    q2.removeK(1, 2);
    q2.print();

    cout << "Сортировка:" << endl;
    q2.sort();
    q2.print();

    cout << "Удаление очереди:" << endl;
    q2.Delete();
    q2.print();

    return 0;
}