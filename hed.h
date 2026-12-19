#pragma once
#include <stdexcept>
#include <climits>

template<class T>
class DoublyLinkedList {
public:
    struct Node {
        T value;
        Node* prev;
        Node* next;
    };

private:
    Node* head = nullptr;
    Node* tail = nullptr;
    int size = 0;

    Node* Release() {
        Node* result = head;
        head = tail = nullptr;
        size = 0;
        return result;
    }

    bool Contains(const T& value) const {
        for (const Node* p = head; p; p = p->next)
            if (p->value == value) return true;
        return false;
    }

public:
    DoublyLinkedList() = default;

    DoublyLinkedList(const DoublyLinkedList& other) : DoublyLinkedList() {
        for (const Node* p = other.head; p; p = p->next)
            PushBack(p->value);
    }

    DoublyLinkedList& operator=(const DoublyLinkedList& other) {
        if (this == &other) return *this;

        while (head != nullptr)
            PopFront();

        for (const Node* p = other.head; p; p = p->next)
            PushBack(p->value);
        return *this;
    }

    ~DoublyLinkedList() { Destroy(head); }

    int GetSize() const { return size; }
    const Node* Head() const { return head; }
private:
    Node* FindNode(int index) const {
        if (index < 0 || index >= size)
            throw std::out_of_range("List index");
        Node* p;
        if (index < size / 2) {
            p = head;
            for (int i = 0; i < index; i++)
                p = p->next;
        } else {
            p = tail;
            for (int i = size - 1; i > index; i--)
                p = p->prev;
        }
        return p;
    }

public:
    Node* NodeAt(int index) { return FindNode(index); }
    const Node* NodeAt(int index) const { return FindNode(index); }

    void PushBack(const T& value) {
        Node* p = new Node{value, tail, nullptr};
        if (tail) tail->next = p;
        else head = p;
        tail = p;
        ++size;
    }

    void PopFront() {
        if (!head) throw std::out_of_range("Empty list");
        Node* old = head;
        head = head->next;
        if (head) head->prev = nullptr;
        else tail = nullptr;
        delete old;
        --size;
    }

    void PopBack() {
        if (!tail) throw std::out_of_range("Empty list");
        Node* old = tail;
        tail = tail->prev;
        if (tail) tail->next = nullptr;
        else head = nullptr;
        delete old;
        --size;
    }

    static void Destroy(Node* first) {
        while (first) {
            Node* next = first->next;
            delete first;
            first = next;
        }
    }

    Node* Clone() const {
        DoublyLinkedList copy(*this);
        return copy.Release();
    }

    Node* operator+(const DoublyLinkedList& other) const {
        DoublyLinkedList result(*this);
        for (const Node* p = other.head; p; p = p->next)
            result.PushBack(p->value);
        return result.Release();
    }

    Node* operator*(const DoublyLinkedList& other) const {
        DoublyLinkedList result;
        for (const Node* p = head; p; p = p->next)
            if (other.Contains(p->value) && !result.Contains(p->value))
                result.PushBack(p->value);
        return result.Release();
    }
};

template<class T>
class Queue {
    DoublyLinkedList<T> items;

public:
    bool IsEmpty() const { return items.GetSize() == 0; }
    int GetSize() const { return items.GetSize(); }
    void Enqueue(const T& value) { items.PushBack(value); }

    const T& Front() const {
        if (IsEmpty()) throw std::out_of_range("Empty queue");
        return items.Head()->value;
    }

    T Dequeue() {
        T value = Front();
        items.PopFront();
        return value;
    }
};

template<class T>
class Array {
    DoublyLinkedList<T> list;
    int count = 0;
    int grow = 1;
    mutable T* data = nullptr;

    void CheckIndex(int index) const {
        if (index < 0 || index >= count)
            throw std::out_of_range("Invalid array index");
    }

public:
    Array() = default;

    Array(const Array& other)
        : list(other.list), count(other.count), grow(other.grow) {}

    ~Array() {
        delete[] data;
    }

    Array& operator=(const Array& other) {
        if (this != &other) {
            list = other.list;
            count = other.count;
            grow = other.grow;
            delete[] data;
            data = nullptr;
        }
        return *this;
    }

    int GetSize() const {
        return list.GetSize();
    }

    void SetSize(int size, int step = 1) {
        if (size < 0 || step <= 0)
            throw std::invalid_argument("Invalid size or growth step");

        grow = step;
        while (GetSize() < size)
            list.PushBack(T());

        while (GetSize() > size)
            list.PopBack();

        if (count > size)
            count = size;

        delete[] data;
        data = nullptr;
    }

    int GetUpperBound() const {
        return count - 1;
    }

    bool IsEmpty() const {
        return count == 0;
    }

    void FreeExtra() {
        SetSize(count, grow);
    }

    void RemoveAll() {
        SetSize(0, grow);
    }

    const T& GetAt(int index) const {
        CheckIndex(index);
        return list.NodeAt(index)->value;
    }

    void SetAt(int index, const T& value) {
        list.NodeAt(index)->value = value;
        if (index >= count)
            count = index + 1;
    }

    T& operator[](int index) {
        CheckIndex(index);
        return list.NodeAt(index)->value;
    }

    const T& operator[](int index) const {
        return GetAt(index);
    }

    int Add(T value) {
        if (count == GetSize()) {
            if (count > INT_MAX - grow)
                throw std::length_error("Array is too large");
            SetSize(count + grow, grow);
        }

        SetAt(count, value);
        return count - 1;
    }

    void Append(const Array& other) {
        int n = other.count;
        auto p = other.list.Head();
        for (int i = 0; i < n; i++) {
            Add(p->value);
            p = p->next;
        }
    }

    const T* GetData() const {
        delete[] data;
        data = nullptr;
        if (IsEmpty()) return nullptr;

        data = new T[count];
        auto p = list.Head();
        for (int i = 0; i < count; i++) {
            data[i] = p->value;
            p = p->next;
        }
        return data;
    }

    void InsertAt(int index, T value, int n = 1) {
        if (index < 0 || index > count || n < 0)
            throw std::out_of_range("Invalid insertion range");
        if (n == 0) return;

        int oldCount = count;
        for (int i = 0; i < n; i++)
            Add(value);

        if (index == oldCount) return;

        auto from = list.NodeAt(oldCount - 1);
        auto to = list.NodeAt(count - 1);
        for (int i = oldCount - 1; i >= index; i--) {
            to->value = from->value;
            from = from->prev;
            to = to->prev;
        }

        for (int i = 0; i < n; i++) {
            to->value = value;
            to = to->prev;
        }
    }

    void RemoveAt(int index, int n = 1) {
        if (index < 0 || index > count || n < 0 || n > count - index)
            throw std::out_of_range("Invalid removal range");
        if (n == 0) return;

        auto to = list.NodeAt(index);
        if (index + n < count) {
            auto from = list.NodeAt(index + n);
            for (int i = index + n; i < count; i++) {
                to->value = from->value;
                from = from->next;
                to = to->next;
            }
        }

        for (int i = 0; i < n; i++) {
            to->value = T();
            to = to->next;
        }
        count -= n;
    }
};
