#ifndef TASK_H
#define TASK_H
#include <fstream>
#include <iostream>
#include "task.h"
using namespace std;
class Stack
{
private:
    struct TNode
    {
        int Data;
        TNode* Next;
    };

    TNode* Head;

public:
    // Конструкторы
    Stack();
    Stack(const Stack& source);

    // Деструктор
    ~Stack();

    // Основные операции
    void push(int x);
    void pushMultiple();
    void pop();
    void search();
    void print();
    int getIntInput(const string& message);
    void generateRandom();
    void loadFromFile();
    int get_top2();
    void task1();
};

class Queue
{
private:

    struct TNode
    {
        int Data;
        TNode* Next;
    };

    TNode* P1;   // начало очереди
    TNode* P2;   // конец очереди

public:

    // Конструкторы
    Queue();
    Queue(const Queue& source);

    // Деструктор
    ~Queue();

    // Основные операции
    void addition(int D);
    void addition_s();
    void Remove();
    void Search();
    void Print();
    void task2();
    int getIntInput(const string& message);
    void generateRandom();
    void loadFromFile();
};


class SinglyLinkedList
{
private:

    struct Node
    {
        int Data;
        Node* Next;

        Node(int value) : Data(value), Next(nullptr) {}
    };

    Node* Head;

public:

    // Конструктор
    SinglyLinkedList();

    // Деструктор
    ~SinglyLinkedList();

    // Основные методы
    void add_element();
    void add_elements();
    void delet();
    void Search() const;
    void print() const;
    int getIntInput(const string& message);
    void generateRandom();
    void loadFromFile();
    void task3() const;
    void task4();
    void clear();
    void sorting(int value);
    void loadFromFileSorted();
}; 

#endif

