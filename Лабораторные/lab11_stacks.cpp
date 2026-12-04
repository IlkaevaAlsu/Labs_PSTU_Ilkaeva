#include <iostream>
using namespace std;

struct SNode//структура узла односвязного стека
{
    int data;
    SNode* next;
    SNode(int value)
    {
        data = value;
        next = nullptr;
    }
};

class SingleStack//класс стека на основе односвязного списка
{
public:
    SNode* top = nullptr;
    int size = 0;

    void push(int value)//добавить на вершину
    {
        SNode* newNode = new SNode(value);
        newNode->next = top;
        top = newNode;
        size++;
    }

    void pushBack(int value)//добавить в конец (в низ стека)
    {
        SNode* newNode = new SNode(value);
        if (top == nullptr)
        {
            top = newNode;
            size++;
            return;
        }
        SNode* current = top;
        while (current->next != nullptr)
        {
            current = current->next;
        }
        current->next = newNode;
        size++;
    }

    SNode* getAt(int k)//найти элемент по индексу
    {
        if (k < 0 || k >= size) return nullptr;
        int i = 0;
        SNode* temp = top;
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
        size++;
    }

    void insertBefore(int k, int data)//добавить перед индексом k
    {
        if (k <= 0)
        {
            push(data);
            return;
        }
        SNode* left = getAt(k - 1);
        if (left == nullptr) return;
        SNode* temp = new SNode(data);
        temp->next = left->next;
        left->next = temp;
        size++;
    }

    void erase(int k)//удалить элемент с индексом k
    {
        if (k < 0 || k >= size) return;
        if (k == 0)
        {
            pop();
            return;
        }
        SNode* left = getAt(k - 1);
        if (left == nullptr || left->next == nullptr) return;
        SNode* toDelete = left->next;
        left->next = toDelete->next;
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
                push(100 + i);
            return;
        }
        for (int i = 0; i < k; i++)
        {
            insertAfter(start + i - 1, 100 + i);
        }
    }

    void pop()//удалить с вершины
    {
        if (top == nullptr) return;
        SNode* temp = top;
        top = top->next;
        delete temp;
        size--;
    }

    void sort()//сортировка вставкой по возрастанию
    {
        if (top == nullptr || top->next == nullptr) return;
        SNode* sorted = nullptr;
        while (top != nullptr)
        {
            SNode* current = top;
            top = top->next;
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
        top = sorted;
    }

    void Delete()//удалить весь стек
    {
        while (top != nullptr)
        {
            SNode* temp = top;
            top = top->next;
            delete temp;
        }
        size = 0;
    }

    void print()//вывод на экран
    {
        SNode* node = top;
        while (node != nullptr)
        {
            cout << node->data << " ";
            node = node->next;
        }
        cout << endl;
    }
};

struct DNode//структура узла двусвязного стека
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

class DoubleStack//класс стека на основе двусвязного списка
{
public:
    DNode* top = nullptr;
    DNode* bottom = nullptr;
    int size = 0;

    void push(int value)//добавить на вершину
    {
        DNode* newNode = new DNode(value);
        newNode->next = top;
        if (top != nullptr) top->prev = newNode;
        else bottom = newNode;
        top = newNode;
        size++;
    }

    void pushBack(int value)//добавить в конец (в низ стека)
    {
        DNode* newNode = new DNode(value);
        if (top == nullptr)
        {
            top = newNode;
            bottom = newNode;
            size++;
            return;
        }
        bottom->next = newNode;
        newNode->prev = bottom;
        bottom = newNode;
        size++;
    }

    DNode* getAt(int k)//найти элемент по индексу
    {
        if (k < 0 || k >= size) return nullptr;
        int i = 0;
        DNode* temp = top;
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
        else bottom = temp;
        size++;
    }

    void insertBefore(int k, int data)//добавить перед индексом k
    {
        if (k <= 0)
        {
            push(data);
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
        else bottom = temp;
        size++;
    }

    void erase(int k)//удалить элемент с индексом k
    {
        DNode* temp = getAt(k);
        if (temp == nullptr) return;

        DNode* left = temp->prev;
        DNode* right = temp->next;

        if (left != nullptr) left->next = right;
        else top = right;

        if (right != nullptr) right->prev = left;
        else bottom = left;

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
                push(100 + i);
            return;
        }
        for (int i = 0; i < k; i++)
        {
            insertAfter(start + i - 1, 100 + i);
        }
    }

    void pop()//удалить с вершины
    {
        if (top == nullptr) return;
        DNode* temp = top;
        top = top->next;
        if (top != nullptr) top->prev = nullptr;
        else bottom = nullptr;
        delete temp;
        size--;
    }

    void sort()//сортировка вставкой по возрастанию
    {
        if (top == nullptr || top->next == nullptr) return;
        DNode* sorted = nullptr;
        while (top != nullptr)
        {
            DNode* current = top;
            top = top->next;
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
        top = sorted;
        bottom = top;
        while (bottom != nullptr && bottom->next != nullptr) bottom = bottom->next;
    }

    void Delete()//удалить весь стек
    {
        while (top != nullptr)
        {
            DNode* temp = top;
            top = top->next;
            delete temp;
        }
        bottom = nullptr;
        size = 0;
    }

    void print()//вывод на экран
    {
        DNode* node = top;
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

    SingleStack s1;

    cout << "Добавление на вершину:" << endl;
    s1.push(10);
    s1.push(20);
    s1.push(30);
    s1.print();

    cout << "Добавление в конец:" << endl;
    s1.pushBack(5);
    s1.print();

    cout << "Добавление после индекса 1:" << endl;
    s1.insertAfter(1, 99);
    s1.print();

    cout << "Добавление перед индексом 2:" << endl;
    s1.insertBefore(2, 77);
    s1.print();

    cout << "Добавление 3 элементов с индекса 1:" << endl;
    s1.addK(1, 3);
    s1.print();

    cout << "Удаление элемента с индексом 2:" << endl;
    s1.erase(2);
    s1.print();

    cout << "Удаление 2 элементов с индекса 1:" << endl;
    s1.removeK(1, 2);
    s1.print();

    cout << "Сортировка:" << endl;
    s1.sort();
    s1.print();

    cout << "Удаление стека:" << endl;
    s1.Delete();
    s1.print();

    DoubleStack s2;

    cout << "Добавление на вершину:" << endl;
    s2.push(10);
    s2.push(20);
    s2.push(30);
    s2.print();

    cout << "Добавление в конец:" << endl;
    s2.pushBack(5);
    s2.print();

    cout << "Добавление после индекса 1:" << endl;
    s2.insertAfter(1, 99);
    s2.print();

    cout << "Добавление перед индексом 2:" << endl;
    s2.insertBefore(2, 77);
    s2.print();

    cout << "Добавление 3 элементов с индекса 1:" << endl;
    s2.addK(1, 3);
    s2.print();

    cout << "Удаление элемента с индексом 2:" << endl;
    s2.erase(2);
    s2.print();

    cout << "Удаление 2 элементов с индекса 1:" << endl;
    s2.removeK(1, 2);
    s2.print();

    cout << "Сортировка:" << endl;
    s2.sort();
    s2.print();

    cout << "Удаление стека:" << endl;
    s2.Delete();
    s2.print();

    return 0;
}