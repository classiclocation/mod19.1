#include "hed.h"
#include <iostream>

using List = DoublyLinkedList<int>;

void PrintList(List::Node* head) {
    while (head != nullptr) {
        std::cout << head->value << " ";
        head = head->next;
    }
    std::cout << std::endl;
}

int main() {
    Queue<int> queue;
    queue.Enqueue(10);
    queue.Enqueue(20);
    std::cout << "Queue: ";
    while (!queue.IsEmpty())
        std::cout << queue.Dequeue() << " ";
    std::cout << std::endl;

    List a, b;
    for (int i = 1; i <= 3; i++) {
        a.PushBack(i);
        b.PushBack(i + 1);
    }

    List::Node* copy = a.Clone();
    List::Node* sum = a + b;
    List::Node* common = a * b;

    std::cout << "Copy: ";
    PrintList(copy);
    std::cout << "Combined list: ";
    PrintList(sum);
    std::cout << "Common elements: ";
    PrintList(common);

    List::Destroy(copy);
    List::Destroy(sum);
    List::Destroy(common);

    Array<int> array;
    array.SetSize(5, 5);
    for (int i = 1; i <= 6; i++)
        array.Add(i);
    array.InsertAt(1, 10);
    array.RemoveAt(0);
    std::cout << "Array: ";
    for (int i = 0; i <= array.GetUpperBound(); i++)
        std::cout << array[i] << " ";
    std::cout << std::endl;
    std::cout << "Capacity: " << array.GetSize() << std::endl;
    return 0;
}
