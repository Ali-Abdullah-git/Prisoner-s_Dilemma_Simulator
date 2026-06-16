#pragma once

#include <iostream>
using namespace std;

int len(const char* _str);
int intLen(int num);

class String {

    int size;
    char* str;

    void pop(int idx);
    int cmp(const String& other) const;

public:
    String();
    String(const char ch);
    String(const int _size, const char ch);
    String(const char* _str);
    String(int num);
    String(const String& other);
    ~String();

    friend istream& operator>>(istream& in, String& str);
    friend ostream& operator<<(ostream& out, const String& str);
	void readField(istream& in);
    String& operator=(const String& other);

    static String trim(const char* p);

    void replaceFirst(const char ch);
    void print() const;
    int Length() const;

    static int stoi(const String& s);
    static String itos(int num);


    String& trim();
    bool isEqual(const String& other) const;
    bool isLess(const String& other) const;
    bool isGreater(const String& other) const;

    char& at(int idx);
    const char& at(int idx) const;
    char& operator[](int pos);
    const char& operator[](int pos) const;

    char& front();
    char& back();
    bool empty() const;

    String* split(char delim, int& count) const;
    String* tokenize(const char* delim, int& count) const;


    void pushBack(char ch);
    String& insert(int idx, const char ch);
    String& insert(int idx, const char* _str);
    String& operator+=(char c);
    String& operator+=(const String& other);

    String& reverse();
    int* allSubStrings(const char* sub, int& count) const;
    int findFirst(char ch) const;
    int findFirst(const String& sub) const;
    int findLast(char ch) const;
    int findLast(const String& sub) const;
    int* findAll(char ch, int& c);
    int* findAll(const String& sub, int& c);

    void removeAt(int idx);
    void insertAt(int idx, char ch);
    void insertAt(int idx, const String sub);
    void removeFirst(char ch);
    void removeLast(char ch);
    void removeAll(char ch);
    void clear();
    void toUpper();
    void toLower();

    char* c_str() const;
};

String operator+(const String& lhs, const String& rhs);
bool operator==(const String& lhs, const String& rhs);
bool operator!=(const String& lhs, const String& rhs);
bool operator>=(const String& lhs, const String& rhs);
bool operator<=(const String& lhs, const String& rhs);
bool operator> (const String& lhs, const String& rhs);
bool operator< (const String& lhs, const String& rhs);