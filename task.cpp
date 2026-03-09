#include <iostream>
#include <fstream>

using namespace std;

class Stack
{
private:
    struct TNode
    {
        int Data; //значение(число)
        TNode* Next; //указатель на след элемент
    };

    TNode* Head;   // указатель на вершину стека(top)

public:
    // Конструктор по умолчанию
    Stack()
    {
        Head = nullptr;
    }

   
    Stack(const Stack& source) // Конструктор копирования
    {
        Head = nullptr; //новый стек пока пустой

        if (source.Head == nullptr)//если исходный стек пустой то выходим
            return;

        TNode* src = source.Head; //указатель для прохода по исходному(старому) стеку

        // создаём первый узел
        TNode* newNode = new TNode; //выделяем память под новый узел
        newNode->Data = src->Data; //копируем значение Data
        newNode->Next = nullptr; //указываем, что это пока новый элемент

        Head = newNode; //новый стек теперь начинается с этого узла

        TNode* nw = Head; //указатель по новому стеку
        src = src->Next; //переход ко второму эл-ту

        while (src != nullptr) { //пока есть эл-ты в старом стеке то продолжнаем копировать
            newNode = new TNode;
            newNode->Data = src->Data;
            newNode->Next = nullptr;

            nw->Next = newNode; //предыдущ узел теперь указывает на только что созданный
            nw = newNode; //передвигаем указатель нового списка(указывает на послед эл нового стека)
            src = src->Next;  //передвигаем указатель старого списка(переход к след узлу старого списка)
        }
    }

    
    ~Stack()// Деструктор 
    {
        while (Head != nullptr) //пока стек не пустой продолжаем удалять эл-ты
        {
            TNode* temp = Head; //сохраняем адрес текщ узла во временную пер, тк дальше мы изменим Head
            Head = Head->Next;//передвигаем голову на след узел
            delete temp;//удаляем старый узел, чтобы освободить память
        }
    }

    int getIntInput(const string& message) //ФУНКЦИЯ БЕЗОПАСНОГО ВВОДА
    {
        int value;

        while (true)
        {
            cout << message;
            cin >> value;

            if (cin.fail())
            {
                cout << "Ошибка ввода! Введите целое число.\n";
                cin.clear();
                cin.ignore(10000, '\n');
            }
            else
            {
                return value;
            }
        }
    }

    void generateRandom()
    {
        int count = getIntInput("Сколько элементов сгенерировать: ");

        if (count <= 0)
        {
            cout << "Количество должно быть больше 0\n";
            return;
        }

        for (int i = 0; i < count; i++)
        {
            int num = rand() % 100;
            push(num);
        }
    }

    void loadFromFile()
    {
        string filename;
        cout << "Введите имя файла: ";
        cin >> filename;

        ifstream file(filename);

        if (!file.is_open())
        {
            cout << "Ошибка открытия файла!\n";
            return;
        }

        int num;
        if (!(file >> num))
        {
            cout << "Файл пуст!\n";
            file.close();
            return;
        }

        while (file >> num)
        {
            push(num);
        }

        file.close();
        cout << "Данные успешно загружены\n";
    }

    void push(int x) //Добавление 1 эл-та
    {
        TNode* newNode = new TNode; // создаём узел

        newNode->Data = x; // записываем значение
        newNode->Next = Head;//связываем с прежней вершиной

        Head = newNode;//обновляем вершину стека
    }
  

    void pushMultiple() //ДОБАВЛЕНИЕ НЕСК ЭЛ-ТОВ
    {
        int count = getIntInput("Сколько элементов добавить: ");

        if (count <= 0)
        {
            cout << "Количество должно быть больше 0\n";
            return;
        }

        for (int i = 0; i < count; i++)
        {
            int x = getIntInput("Введите число: ");
            push(x);
        }
    }

    
    void pop()// Удаление элемента
    {
        if (Head == nullptr)
        {
            cout << "Стек пуст\n";
            return;
        }
        TNode* temp = Head; //запоминаем адрес первого узла
        Head = Head->Next;//передвигаем голову на след эл-т
        delete temp;//удаляем первый узел
    }

    
    void search()
    {
        if (Head == nullptr)
        {
            cout << "Стек пуст\n";
            return;
        }

        int index = getIntInput("Введите номер элемента: ");

        if (index <= 0)
        {
            cout << "Некорректный номер\n";
            return;
        }

        TNode* temp = Head;
        int num = 1;

        while (temp != nullptr)
        {
            if (num == index)
            {
                cout << "Элемент под номером " << index << " = " << temp->Data << endl;
                return;
            }

            temp = temp->Next;
            num++;
        }

        cout << "Элемент с таким номером не существует\n";
    }
    

    
    void print() { // Вывод
        if (Head == nullptr)
        {
            cout << "Стек пуст\n";
            return;
        }
        
        TNode* temp = Head;
        while (temp != nullptr)
        {
            cout << temp->Data << " "; //печать занчения эл-та
            temp = temp->Next;//переход к след эл-ту
        }
        cout << endl;
    }
    
    TNode* get_top1() const // Вернуть указатель на вершину стека(конст означает что ф-я не изменяет объект)
    {
        return Head;
    }
    
    int get_top2() //Вернуть значение вершины стека
    {
        if (Head == nullptr)
            return 0;   // не используется, потому что проверяем выше
        return Head->Data;
    }

    void task1() //решение задачи
    {
        Stack even_stack, odd_stack; //создаем два новых стека(изначально они оба пустые)
        TNode* temp;

        while (Head != nullptr)
        {
            temp = Head; //берем верхний эл-т исх стека
            Head = Head->Next; //сдвигаем голову на след узел

            if (temp->Data % 2 == 0)//проверяем значение на четность
            {
                temp->Next = even_stack.Head; //ссылка на старую вершину
                even_stack.Head = temp;//новый эл-т становится головой
            }
            else
            {
                temp->Next = odd_stack.Head;
                odd_stack.Head = temp;
            }
        }
        
        cout << "Адрес вершины четного стека: ";
        if (even_stack.get_top1() == nullptr) {
            cout << "nullptr\n";
        }
        else {
            cout << even_stack.get_top1() << ", Значение: " << even_stack.get_top2() << endl;
            even_stack.print();
        }

        cout << "Адрес вершины нечетного стека: ";
        if (odd_stack.get_top1() == nullptr) {
            cout << "nullptr\n";
        }
        else {
            cout << odd_stack.get_top1() << ", Значение: " << odd_stack.get_top2() << endl;
            odd_stack.print();
        }
    }

};

class Queue
{
private:

    struct TNode
    {
        int Data;
        TNode* Next;
    };

    TNode* P1;   // указатель начала очереди
    TNode* P2;   // указатель конеца очереди

public:
    Queue() // Конструктор по умолчанию
    {
        P1 = nullptr;
        P2 = nullptr;
    }

    Queue(const Queue& source)// Конструктор копирования
    {
        P1 = nullptr; //обнуляем указатели, т.к. будем заново добавлять эл-ты через функцию
        P2 = nullptr; 

        TNode* temp = source.P1; //берем начало очереди, которую копируем

        while (temp != nullptr) //пока не долши до донца очереди
        {
            addition(temp->Data); //создаем новый узел и записываем туда знач, а потом добавляем его в конец очереди
            temp = temp->Next; //переход к след.эл-ту
        }
    }

    ~Queue() // Деструктор
    {
        while (P1 != nullptr)
        {
            TNode* temp = P1; //запоминаем адрес тек узла
            P1 = P1->Next; //сдвигаем начало очереди
            delete temp;
        }
        P2 = nullptr; //мы должны концу присвоить пустоту, т.к. после цикла начало будет концом - это будет корретно
    }

    int getIntInput(const string& message)
    {
        int value;

        while (true)
        {
            cout << message;
            cin >> value;

            if (cin.fail())
            {
                cout << "Ошибка ввода! Введите целое число.\n";
                cin.clear();
                cin.ignore(10000, '\n');
            }
            else
            {
                return value;
            }
        }
    }
    void generateRandom()
    {
        int count = getIntInput("Сколько элементов сгенерировать: ");

        if (count <= 0)
        {
            cout << "Количество должно быть больше 0\n";
            return;
        }

        for (int i = 0; i < count; i++)
        {
            int num = rand() % 100;
            addition(num);
        }
    }

    void loadFromFile()
    {
        string filename;
        cout << "Введите имя файла: ";
        cin >> filename;

        ifstream file(filename);

        if (!file.is_open())
        {
            cout << "Ошибка открытия файла!\n";
            return;
        }

        int num;
        bool isEmpty = true;

        while (file >> num)
        {
            addition(num);   // добавляем элемент в очередь
            isEmpty = false;
        }

        if (isEmpty)
            cout << "Файл пуст!\n";
        else
            cout << "Данные успешно загружены\n";

        file.close();
    }


    void addition(int D) //добавление 1 эл-та
    {
        TNode* NewNode = new TNode; //указатель на (выделяем память под) новый узел

        if (NewNode == nullptr)
        {
            cout << "Ошибка выделения памяти\n";
            return;
        }

        NewNode->Data = D; //в поле значения записываем значение D
        NewNode->Next = nullptr; //в поле ссылки записываем конец(т.к.новый эл-т будет последним)

        if (P1 == nullptr)//если очередь пустая, то первый эл-т(D) будет и первый и последний
        {
            P1 = NewNode; 
            P2 = NewNode;
        }
        else
        {
            P2->Next = NewNode;//последний элемент ссылается на новый 
            P2 = NewNode;//указатель теперь указывает на новый элемент
        }
    }

    void addition_s() //добавление нескольких эл-тов
    {
        int count = getIntInput("Сколько элементов добавить: ");

        if (count <= 0)
        {
            cout << "Количество должно быть больше 0\n";
            return;
        }

        for (int i = 0; i < count; i++)
        {
            int value = getIntInput("Введите значение: ");
            addition(value);
        }
    }

    void Remove()
    {
        if (P1 == nullptr)
        {
            cout << "Очередь пустая\n";
            return;
        }

        TNode* temp = P1;
        P1 = P1->Next;

        if (P1 == nullptr)
            P2 = nullptr;

        delete temp;

        cout << "Элемент удалён\n";
    }

    void Search()
    {
        if (P1 == nullptr)
        {
            cout << "Очередь пустая\n";
            return;
        }

        int x = getIntInput("Введите значение для поиска: ");

        TNode* temp = P1;

        while (temp != nullptr)
        {
            if (temp->Data == x)
            {
                cout << "Элемент найден\n";
                return;
            }
            temp = temp->Next;
        }

        cout << "Элемент не найден\n";
    }

    
    void Print() //показ очереди
    {
        if (P1 == nullptr)
        {
            cout << "Очередь пустая\n";
            return;
        }
        cout << "Очередь: ";

        TNode* temp = P1;

        while (temp != nullptr)
        {
            cout << temp->Data << " ";
            temp = temp->Next;
        }

        cout << endl;
    }

    void task2()
    {
       int D = getIntInput("Введите число D: ");

       addition(D);

       cout << "После добавления D:\n";
       Print();

       cout << "Адрес начала (P1): " << P1 << endl; //ДОБАВИТЬ ЗНАЧЕНИЯ 
       cout << "Адрес конца (P2): " << P2 << endl;
       cout << "Значение начала очереди: " << P1->Data << endl;
       cout << "Значение конца очереди: " << P2->Data << endl;

        
    }
};


// Класс для узла списка
class Node {
public:
    int Data; //число
    Node* Next;//указатель 

    Node(int value) : Data(value), Next(nullptr) {}
};

// Класс для односвязного списка
class SinglyLinkedList {
private:
    Node* Head; //указател первого узла

public:
    SinglyLinkedList() : Head(nullptr) {}

    ~SinglyLinkedList() {
        Node* current = Head;
        while (current) {
            Node* temp = current;
            current = current->Next;
            delete temp;
        }
    }

    int getIntInput(const string& message)
    {
        int value;

        while (true)
        {
            cout << message;
            cin >> value;

            if (cin.fail())
            {
                cout << "Ошибка ввода! Введите целое число.\n";
                cin.clear();
                cin.ignore(10000, '\n');
            }
            else
            {
                return value;
            }
        }
    }
    void generateRandom()
    {
        int count = getIntInput("Сколько элементов сгенерировать: ");

        if (count <= 0)
        {
            cout << "Количество должно быть больше 0\n";
            return;
        }

        for (int i = 0; i < count; i++)
        {
            int num = rand() % 100;
            Node* newNode = new Node(num);
            newNode->Next = Head;
            Head = newNode;
        }
    }
    void loadFromFile()
    {
        string filename;
        cout << "Введите имя файла: ";
        cin >> filename;

        ifstream file(filename);

        if (!file.is_open())
        {
            cout << "Ошибка открытия файла\n";
            return;
        }

        int value;
        bool isEmpty = true;

        while (file >> value)
        {
            Node* newNode = new Node(value);
            newNode->Next = Head;
            Head = newNode;
            isEmpty = false;
        }

        if (isEmpty)
            cout << "Файл пуст\n";
        else
            cout << "Данные загружены\n";

        file.close();
    }

    void add_element() //добавление эл-та в начало списка(т.к.если в конец, то сложность O(N), а так будет быстрее O(1))
    {
        int value;
        cin >> value;

        Node* newNode = new Node(value);

        newNode->Next = Head;  // новый узел указывает на старую голову
        Head = newNode;        // голова теперь — новый узел
    }

    void add_elements()
    {
        int n = getIntInput("Сколько элементов добавить: ");

        if (n <= 0)
        {
            cout << "Количество должно быть больше 0\n";
            return;
        }

        for (int i = 0; i < n; ++i)
        {
            int value = getIntInput("Введите значение: ");
            Node* newNode = new Node(value);
            newNode->Next = Head;
            Head = newNode;
        }
    }
   
    void delet() {  // Удаление элемента по номеру
        if (!Head) {
            cout << "Список пуст, удаление невозможно.\n";
            return;
        }

        int pos;
        cout << "Введите номер элемента для удаления: ";
        cin >> pos;

        if (pos == 1) { //если удаляем первый эл-т
            Node* temp = Head; //создаем вр переменную узла 
            Head = Head->Next; //ссылаемся на след эл-т который и будет головой
            delete temp; //удаляем старую гол
            cout << "Элемент удалён.\n";
            return;
        }

        Node* current = Head; //ищем эл-т перед удаляемым
        for (int i = 1; current && i < pos - 1; ++i) //urrent && - это защита от выхода за границы списка
            current = current->Next;

        if (!current || !current->Next) {
            cout << "Элемента с таким номером нет.\n";
            return;
        }

        Node* temp = current->Next;
        current->Next = temp->Next;
        delete temp;
        cout << "Элемент удалён.\n";
    }

    void Search() const { //поиск
        int n;
        cout << "Введите номер элемента для поиска: ";
        cin >> n;

        Node* temp = Head;
        int count = 1;
        while (temp && count < n) {
            temp = temp->Next;
            count++;
        }

        if (temp)
            cout << "Элемент с номером" << n << " = " << temp->Data << endl;
        else
            cout << "Элемента с таким номером нет.\n";
    }

 
    void print() const {// Показ списка
        if (!Head) {
            cout << "Список пуст.\n";
            return;
        }
        Node* temp = Head;
        while (temp) {
            cout << temp->Data << "  ";
            temp = temp->Next;
        }
    }

    void task3() const {
        Node* temp = Head;
        int count = 1;
        while (temp && count < 9) {
            temp = temp->Next;
            count++;
        }
        if (temp)
            cout << "Девятый элемент списка: " << temp->Data << endl;
        else
            cout << "В списке меньше 9 элементов.\n";
    }

    void task4()
{
    if (!Head || !Head->Next)
    {
        cout << "Список слишком короткий.\n";
        return;
    }

    int M;
    cout << "Введите значение M: ";
    cin >> M;

    Node* current = Head; //указатель , который копирует адрес из Head
    int position = 1; //счетчик

    while (current && current->Next)
    {
        if (position % 2 == 1)  // проверяем позицию
        {
            Node* newNode = new Node(M); //создаем новый узел

            newNode->Next = current->Next; //перестраиваем указатели
            current->Next = newNode;

            current = newNode->Next;  // перепрыгиваем вставленный узел
            position += 2;
        }
        else //если позиц четная идем дальше
        {
            current = current->Next;
            position++;
        }
    }

    Node* P2 = Head; //ищем послед эл-т//
    while (P2->Next)//идем до конца списка
        P2 = P2->Next;

    cout << "\nАдрес последнего элемента (P2): " << P2 << endl;
    cout << "Значение последнего элемента: " << P2->Data << endl;
}
 
    void sorting(int value) { // Вставка в список по убыванию
        Node* newNode = new Node(value);
        if (!Head || value >= Head->Data) {
            newNode->Next = Head;
            Head = newNode;
            return;
        }

        Node* current = Head;
        while (current->Next && current->Next->Data > value) {
            current = current->Next;
        }
        newNode->Next = current->Next;
        current->Next = newNode;
    }

    void clear()
    {
        Node* current = Head;

        while (current)
        {
            Node* temp = current;
            current = current->Next;
            delete temp;
        }

        Head = nullptr;
    }

    void loadFromFileSorted()
    {
        string filename;
        cout << "Введите имя файла: ";
        cin >> filename;

        ifstream file(filename);

        if (!file.is_open())
        {
            cout << "Ошибка открытия файла!\n";
            return;
        }

        int N;
        file >> N;

        if (file.fail() || N <= 0)
        {
            cout << "Некорректное значение N!\n";
            file.close();
            return;
        }

        clear();  // очищаем список

        int value;

        for (int i = 0; i < N; i++)
        {
            if (!(file >> value))
            {
                cout << "В файле меньше чисел, чем указано в N!\n";
                file.close();
                return;
            }

            sorting(value);
        }

        file.close();

        cout << "Список создан из файла и отсортирован по убыванию.\n";
    }
};