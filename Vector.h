#pragma once
#include <iostream>
using namespace std;

template<typename T>

class Vector {
    T* data;
    int size;
    int cap;

    void double_cap() {
        int newCap = cap * 2;
        T* temp = new T [newCap];
        for (int i = 0; i < size; i++)
            temp[i] = data[i];
        delete[] data;
        data = temp;
        cap = newCap;
    }

public:

    Vector() : data{ new T[2] }, size{ 0 }, cap{ 2 } {}
    Vector(const int _c) : size{ 0 }, cap{ _c }, data{ new T[_c] } {}
    Vector(const int _s, const T _v) : data{ new T[_s] }, size{ _s }, cap{ _s } {
        for (int i = 0; i < _s; i++)
            data[i] = _v;
    }
    Vector(const int _s, const T* arr) : data{ new T[_s] }, size{ _s }, cap{ _s } {
        for (int i = 0; i < _s; i++)
            data[i] = arr[i];
    }
    Vector(const Vector& other) : data{ new T[other.cap] }, size{ other.size }, cap{ other.cap } {
        for (int i = 0; i < other.size; i++)
            data[i] = other.data[i];
    }
    ~Vector() { delete[] data; } 

    Vector& operator=(const Vector& other) {
        if (this != &other) {
            delete[] data;
            size = other.size;
            cap = other.cap;
            data = new T[cap];
            for (int i = 0; i < size; i++)
                data[i] = other.data[i];
        }
        return *this;
    }

    T& at(int idx) {
        if (idx < 0 || idx >= size) throw std::out_of_range("Invalid index");
        return data[idx];
    }
    const T& at(int idx) const {
        if (idx < 0 || idx >= size) throw "Invalid Index";
        return data[idx];
    }
    T& operator[](int idx) { return data[idx]; }
    const T& operator[](int idx) const { return data[idx]; }
    T& front() { return data[0]; }
    const T& front() const { return data[0]; }
    T& back() { return data[size - 1]; }
    const T& back()  const { return data[size - 1]; }

    bool empty() const { return size == 0; }
    int  Size()  const { return size; }
    int  Cap()   const { return cap; }
    T* Data()  const { return data; }

    void shrink_to_fit() {
        if (size == 0) { 
            delete[] data;
            data = new T[2];
            cap = 2; return; }
        T* temp = new T[size];
        for (int i = 0; i < size; i++)
            temp[i] = data[i];
        delete[] data;
        data = temp;
        cap = size;
    }

    void clear() { size = 0; }

    void insert(int idx, T val) {
        if (idx < 0 || idx > size) exit(1);
        if (cap == size) double_cap();
        for (int i = size; i > idx; i--)
            data[i] = data[i - 1];
        data[idx] = val;
        size++;
    }

    int count(T val) const {
        int c = 0;
        for (int i = 0; i < size; i++)
            if (data[i] == val)
                c++;
        return c;
    }

    void erase_idx(int idx) {
        if (idx < 0 || idx >= size) exit(1);
        for (int i = idx; i < size - 1; i++)
            data[i] = data[i + 1];
        size--;
    }

    void push_back(T val) { insert(size, val); }
    void pop_back() { erase_idx(size - 1); }

    void reserve(int count) {
        if (count <= cap) return;
        T* temp = new T[count] {};
        for (int i = 0; i < size; i++)
            temp[i] = data[i];
        delete[] data;
        data = temp;
        cap = count;
    }

    void resize(int count) {
        if (count == size) return;
        if (count < size) { size = count; return; }
        reserve(count);
        for (int i = size; i < count; i++)
            data[i] = T{};
        size = count;
    }

    void swap(Vector& other) {
        T* tmpData = data;  data = other.data;  other.data = tmpData;
        int  tmpSize = size;  size = other.size;  other.size = tmpSize;
        int  tmpCap = cap;  cap = other.cap;   other.cap = tmpCap;
    }

    friend ostream& operator<<(ostream& out, const Vector<T>& v) {
        out << "< ";
        for (int i = 0; i < v.size; i++)
            out << v.data[i] << " ";
        out << ">\n size=" << v.size << " cap=" << v.cap << endl;
        return out;
    }
    friend istream& operator>>(istream& in, Vector<T>& v) {
        int n;
        T val;
        cout << "Enter number of elements: ";
        in >> n;
        cout << "Enter " << n << " elements: ";
        for (int i = 0; i < n; i++) {
            in >> val;
            v.push_back(val);
        }
        return in;
    }
};

template<typename T>
int vectorCmp(const Vector<T>& v1, const Vector<T>& v2) {
    int  s1 = v1.Size(), s2 = v2.Size();
    T* d1 = v1.Data(), * d2 = v2.Data();
    int  mn = (s1 < s2) ? s1 : s2;
    for (int i = 0; i < mn; i++) {
        if (d1[i] > d2[i]) return  1;
        if (d1[i] < d2[i]) return -1;
    }
    if (s1 == s2) return 0;
    return (s1 > s2) ? 1 : -1;
}

template<typename T>
bool operator==(const Vector<T>& v1, const Vector<T>& v2) { return vectorCmp(v1, v2) == 0; }
template<typename T>
bool operator!=(const Vector<T>& v1, const Vector<T>& v2) { return vectorCmp(v1, v2) != 0; }
template<typename T>
bool operator> (const Vector<T>& v1, const Vector<T>& v2) { return vectorCmp(v1, v2) == 1; }
template<typename T>
bool operator< (const Vector<T>& v1, const Vector<T>& v2) { return vectorCmp(v1, v2) == -1; }
template<typename T>
bool operator>=(const Vector<T>& v1, const Vector<T>& v2) { return vectorCmp(v1, v2) != -1; }
template<typename T>
bool operator<=(const Vector<T>& v1, const Vector<T>& v2) { return vectorCmp(v1, v2) != 1; }

template<typename T>
void eraseAll(Vector<T>& vec, T val) {
    for (int i = 0; i < vec.Size(); i++)
        if (vec.Data()[i] == val)
            vec.erase_idx(i--);
}