#include <iostream>
#include "task.cpp"
using namespace std;

int main()
{
    setlocale(LC_ALL, "RU");
    srand(time(0));

    int structureChoice;

    do
    {
        cout << "\nВыберите структуру:\n";
        cout << "1 - Стек\n";
        cout << "2 - Очередь\n";
        cout << "3 - Список\n";
        cout << "0 - Выход\n";
        cout << "Ваш выбор: ";
        cin >> structureChoice;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Введите число!\n";
            continue;
        }

        switch (structureChoice)
        {
        case 1:
        {
            Stack st;
            int taskChoice;

            do
            {
                cout << "\n--- МЕНЮ СТЕКА ---\n";
                cout << "1 - Добавление элементов\n";
                cout << "2 - Удаление элемента\n";
                cout << "3 - Поиск элемента\n";
                cout << "4 - Решение задачи\n";
                cout << "0 - Назад\n";
                cout << "Выбор: ";
                cin >> taskChoice;

                if (cin.fail())
                {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Введите число!\n";
                    continue;
                }

                if (taskChoice == 0)
                    break;

                switch (taskChoice)
                {
                case 1:
                {
                    int inputChoice;

                    cout << "\nСпособ ввода:\n";
                    cout << "1 - С клавиатуры\n";
                    cout << "2 - Генерация случайных чисел\n";
                    cout << "3 - Из файла\n";
                    cout << "Выбор: ";
                    cin >> inputChoice;

                    if (cin.fail())
                    {
                        cin.clear();
                        cin.ignore(10000, '\n');
                        cout << "Введите число!\n";
                        continue;
                    }

                    switch (inputChoice)
                    {
                    case 1:
                        st.pushMultiple();
                        break;
                    case 2:
                        st.generateRandom();
                        break;
                    case 3:
                        st.loadFromFile();
                        break;
                    default:
                        cout << "Неверный выбор способа ввода\n";
                    }

                    cout << "\nТекущий стек:\n";
                    st.print();
                    break;
                }

                case 2:
                    st.pop();
                    cout << "\nТекущий стек:\n";
                    st.print();
                    break;

                case 3:
                    st.search();
                    cout << "\nТекущий стек:\n";
                    st.print();
                    break;

                case 4:
                    st.task1();
                    cout << "\nСтек после выполнения задачи:\n";
                    st.print();
                    break;

                default:
                    cout << "Неверный пункт меню\n";
                }

            } while (true);

            break;
        }

        case 2:
        {
            Queue q;
            int taskChoice;

            do
            {
                cout << "\n--- МЕНЮ ОЧЕРЕДИ ---\n";
                cout << "1 - Добавление элементов\n";
                cout << "2 - Удаление элемента\n";
                cout << "3 - Поиск элемента\n";
                cout << "4 - Решение задачи\n";
                cout << "0 - Назад\n";
                cout << "Выбор: ";
                cin >> taskChoice;

                if (cin.fail())
                {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Введите число!\n";
                    continue;
                }

                if (taskChoice == 0)
                    break;

                switch (taskChoice)
                {
                case 1:
                {
                    int inputChoice;

                    cout << "\nСпособ ввода:\n";
                    cout << "1 - С клавиатуры\n";
                    cout << "2 - Генерация случайных чисел\n";
                    cout << "3 - Из файла\n";
                    cout << "Выбор: ";
                    cin >> inputChoice;

                    if (cin.fail())
                    {
                        cin.clear();
                        cin.ignore(10000, '\n');
                        cout << "Введите число!\n";
                        continue;
                    }

                    switch (inputChoice)
                    {
                    case 1: q.addition_s(); break;
                    case 2: q.generateRandom(); break;
                    case 3: q.loadFromFile(); break;
                    default: cout << "Неверный выбор\n";
                    }

                    q.Print();
                    break;
                }

                case 2:
                    q.Remove();
                    q.Print();
                    break;

                case 3:
                    q.Search();
                    q.Print();
                    break;

                case 4:
                    q.task2();
                    break;

                default:
                    cout << "Неверный пункт меню\n";
                }

            } while (true);

            break;
        }
            break;

        case 3:
        {
            SinglyLinkedList list;
            int taskChoice;

            do
            {
                cout << "\n--- МЕНЮ СПИСКА ---\n";
                cout << "1 - Добавление элементов\n";
                cout << "2 - Удаление элемента\n";
                cout << "3 - Поиск элемента\n";
                cout << "4 - Задача 3 (9-й элемент)\n";
                cout << "5 - Задача 4 (вставка M)\n";
                cout << "6 - Задача 5 (cоздание из файла с сортировкой)\n";
                cout << "0 - Назад\n";
                cout << "Выбор: ";
                cin >> taskChoice;

                if (cin.fail())
                {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Введите число!\n";
                    continue;
                }

                if (taskChoice == 0)
                    break;

                switch (taskChoice)
                {
                case 1:
                {
                    int inputChoice;

                    cout << "\nСпособ ввода:\n";
                    cout << "1 - С клавиатуры\n";
                    cout << "2 - Генерация случайных чисел\n";
                    cout << "3 - Из файла\n";
                    cout << "Выбор: ";
                    cin >> inputChoice;

                    if (cin.fail())
                    {
                        cin.clear();
                        cin.ignore(10000, '\n');
                        cout << "Введите число!\n";
                        continue;
                    }

                    switch (inputChoice)
                    {
                    case 1: list.add_elements(); break;
                    case 2: list.generateRandom(); break;
                    case 3: list.loadFromFile(); break;
                    default: cout << "Неверный выбор\n";
                    }

                    cout << "\nТекущий список:\n";
                    list.print();
                    cout << endl;
                    break;
                }

                case 2:
                    list.delet();
                    cout << "\nТекущий список:\n";
                    list.print();
                    cout << endl;
                    break;

                case 3:
                    list.Search();
                    cout << "\nТекущий список:\n";
                    list.print();
                    cout << endl;
                    break;

                case 4:
                    list.task3();
                    break;

                case 5:
                    list.task4();
                    cout << "\nСписок после вставки:\n";
                    list.print();
                    cout << endl;
                    break;

                case 6:
                {
                    list.loadFromFileSorted();
                    list.print();
                    break;
                }

                default:
                    cout << "Неверный пункт меню\n";
                }

            } while (true);

            break;
        }
            break;

        case 0:
            cout << "Выход из программы...\n";
            break;

        default:
            cout << "Неверный выбор\n";
        }

    } while (structureChoice != 0);

    return 0;
}