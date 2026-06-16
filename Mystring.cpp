#include "MyString.h"

int len(const char* _str) {
    int l = 0;
    while (_str[l] != '\0')
        l++;
    return l;
}

int intLen(int num) {
    int l = (num <= 0);
    num = abs(num);
    while (num > 0) {
        num /= 10;
        l++;
    }
    return l;
}

void String::pop(int idx) {
    for (int i = idx; i < size; i++)
        str[i] = str[i + 1];
    size--;
}

int String::cmp(const String& other) const {
    int min = (size < other.size) ? size : other.size;
    for (int i = 0; i < min; i++) {
        if (str[i] > other.str[i]) return 1;
        if (str[i] < other.str[i]) return -1;
    }
    if (size == other.size) return 0;
    return (size > other.size) ? 1 : -1;
}

String::String() : size{ 0 }, str{ new char[1] {'\0'} } {}

String::String(const char ch) : size{ 1 }, str{ new char[2] {ch, '\0'} } {}

String::String(const int _size, const char ch) : size{ _size }, str{ new char[_size + 1] } {
    for (int i = 0; i < size; i++)
        str[i] = ch;
    str[size] = '\0';
}

String::String(const char* _str) : size{ len(_str) }, str{ new char[size + 1] } {
    for (int i = 0; i <= size; i++)
        str[i] = _str[i];
}

String::String(int num) : size{ intLen(num) }, str{ new char[intLen(num) + 1] } {
    str[size] = '\0';
    if (num == 0) { str[0] = '0'; return; }
    if (num < 0)  str[0] = '-';
    int tmp = abs(num);
    int i = size - 1;
    while (tmp != 0) {
        str[i--] = tmp % 10 + '0';
        tmp /= 10;
    }
}

String::String(const String& other) : size{ other.size }, str{ new char[other.size + 1] } {
    for (int i = 0; i <= size; i++)
        str[i] = other.str[i];
}

String::~String() {
    delete[] str;
}

void String::readField(istream& in) {
    clear();
    char ch;
    while ((ch = in.get()) != ',' && ch != '\n' && !in.eof())
        pushBack(ch);
}

istream& operator>>(istream& in, String& s) {
    s.clear();
    char ch;
    while ((ch = in.get()) != '\n' && !in.eof())
        s.pushBack(ch);
    return in;
}

ostream& operator<<(ostream& out, const String& s) {
    //out << "\"";
    for (int i = 0; i < s.Length(); i++)
        out << s[i];
    //out << "\"";
    return out;
}

String& String::operator=(const String& other) {
    if (this != &other) {
        delete[] str;
        size = other.size;
        str = new char[size + 1];
        for (int i = 0; i <= size; i++)
            str[i] = other.str[i];
    }
    return *this;
}

String String::trim(const char* p) {
    String temp(p);
    temp.trim();
    return temp;
}

String& String::trim() {
    while (size > 0 && (str[size - 1] == '\n' || str[size - 1] == ' ' || str[size - 1] == '\t'))
        pop(size - 1);
    while (size > 0 && (str[0] == '\n' || str[0] == ' ' || str[0] == '\t'))
        pop(0);
    return *this;
}

void String::replaceFirst(const char ch) { str[0] = ch; }

void String::print() const {
    cout << "\"";
    for (int i = 0; i < size; i++)
        cout << str[i];
    cout << "\"";
}

int String::Length() const { return size; }

int String::stoi(const String& s) {
    if (!s.str || s.size == 0) return 0;
    bool neg = (s.str[0] == '-');
    int num = 0;
    for (int i = neg; i < s.size; i++)
        num = num * 10 + (s.str[i] - '0');
    return neg ? -num : num;
}

String String::itos(int num) {
    return String(num);
}

bool String::isEqual(const String& other) const{ return cmp(other) == 0; }
bool String::isLess(const String& other) const{ return cmp(other) == -1; }
bool String::isGreater(const String& other) const{ return cmp(other) == 1; }

char& String::at(int idx) {
    if (idx < 0 || idx >= size) exit(1);
    return str[idx];
}
const char& String::at(int idx) const {
    if (idx < 0 || idx >= size) exit(1);
    return str[idx];
}

char& String::operator[](int pos) { return str[pos]; }
const char& String::operator[](int pos) const { return str[pos]; }
char& String::front() { return str[0]; }
char& String::back() { return str[size - 1]; }
bool  String::empty() const { return size == 0; }

String* String::split(char delim, int& count) const {
    char ch[] = { delim, '\0' };
    return tokenize(ch, count);
}

String* String::tokenize(const char* delim, int& count) const {
    count = 0;
    bool prevWasDelim = true;
    for (int i = 0; i < size; i++) {
        bool isDelim = false;
        for (int j = 0; delim[j] != '\0'; j++)
            if (str[i] == delim[j]) { isDelim = true; break; }
        if (prevWasDelim && !isDelim) count++;
        prevWasDelim = isDelim;
    }

    if(count==0) return nullptr;

    String* tokens = new String[count];
    int t = 0;
    prevWasDelim = true;
    for (int i = 0; i < size; i++) {
        bool isDelim = false;
        for (int j = 0; delim[j] != '\0'; j++)
            if (str[i] == delim[j]) { isDelim = true; break; }
        if (prevWasDelim && !isDelim) t++;
        if (!isDelim) tokens[t - 1].pushBack(str[i]);
        prevWasDelim = isDelim;
    }
    return tokens;
}

void String::pushBack(char ch) { insert(size, ch); }

String& String::insert(int idx, const char ch) {
    if (idx < 0 || idx > size) exit(1);
    char* res = new char[size + 2];
    for (int i = 0; i < idx; i++)     res[i] = str[i];
    res[idx] = ch;
    for (int i = idx; i <= size; i++) res[i + 1] = str[i];
    res[size + 1] = '\0';
    delete[] str;
    str = res;
    size++;
    return *this;
}

String& String::insert(int idx, const char* _str) {
    if (idx < 0 || idx > size) exit(1);
    int l = len(_str);
    char* res = new char[size + l + 1];
    for (int i = 0; i < idx; i++)     res[i] = str[i];
    for (int i = 0; i < l; i++)       res[idx + i] = _str[i];
    for (int i = idx; i <= size; i++) res[i + l] = str[i];
    delete[] str;
    str = res;
    size += l;
    return *this;
}

String& String::operator+=(char c) { return insert(size, c); }
String& String::operator+=(const String& other) { return insert(size, other.str); }

String& String::reverse() {
    for (int i = 0; i < size / 2; i++)
        swap(str[i], str[size - i - 1]);
    return *this;
}

int* String::allSubStrings(const char* sub, int& count) const {
    int l = len(sub);
    count = 0;
    int* temp = new int[size];
    int ongoing = 0;
    for (int i = 0; i < size; i++) {
        if (str[i] == sub[ongoing]) {
            ongoing++;
            if (ongoing == l) {
                temp[count++] = i - l + 1;
                i = i - l + 1;
                ongoing = 0;
            }
        }
        else {
            if (ongoing > 0) i = i - ongoing;
            ongoing = 0;
        }
    }
    int* result = new int[count];
    for (int j = 0; j < count; j++) result[j] = temp[j];
    delete[] temp;
    return result;
}

int String::findFirst(char ch) const {
    char ptr[] = { ch, '\0' };
    int count;
    int* res = allSubStrings(ptr, count);
    int idx = (count == 0) ? -1 : res[0];
    delete[] res;
    return idx;
}
int String::findFirst(const String& sub) const {
    int count;
    int* res = allSubStrings(sub.str, count);
    int idx = (count == 0) ? -1 : res[0];
    delete[] res;
    return idx;
}
int String::findLast(char ch) const {
    char ptr[] = { ch, '\0' };
    int count;
    int* res = allSubStrings(ptr, count);
    int idx = (count == 0) ? -1 : res[count - 1];
    delete[] res;
    return idx;
}
int String::findLast(const String& sub) const {
    int count;
    int* res = allSubStrings(sub.str, count);
    int idx = (count == 0) ? -1 : res[count - 1];
    delete[] res;
    return idx;
}
int* String::findAll(char ch, int& c) {
    char ptr[] = { ch, '\0' };
    return allSubStrings(ptr, c);
}
int* String::findAll(const String& sub, int& c) {
    return allSubStrings(sub.str, c);
}

void String::removeAt(int idx) {
    if (idx < 0 || idx >= size) return;
    pop(idx);
}

void String::insertAt(int idx, char ch) { insert(idx, ch); }
void String::insertAt(int idx, const String sub) { insert(idx, sub.str); }

void String::removeFirst(char ch) {
    int idx = findFirst(ch);
    if (idx != -1) removeAt(idx);
}
void String::removeLast(char ch) {
    int idx = findLast(ch);
    if (idx != -1) removeAt(idx);
}
void String::removeAll(char ch) {
    int count;
    int* ptr = findAll(ch, count);
    for (int i = count - 1; i >= 0; i--)
        removeAt(ptr[i]);
    delete[] ptr;
}

void String::clear() {
    delete[] str;
    str = new char[1] {'\0'};
    size = 0;
}

void String::toUpper() {
    for (int i = 0; i < size; i++)
        if (str[i] >= 'a' && str[i] <= 'z')
            str[i] -= 32;
}

void String::toLower() {
    for (int i = 0; i < size; i++)
        if (str[i] >= 'A' && str[i] <= 'Z')
            str[i] += 32;
}

char* String::c_str() const { return str; }

String operator+(const String& lhs, const String& rhs) {
    String copy(lhs);
    return copy += rhs;
}
bool operator==(const String& lhs, const String& rhs) { return lhs.isEqual(rhs); }
bool operator!=(const String& lhs, const String& rhs) { return !(lhs.isEqual(rhs)); }
bool operator>=(const String& lhs, const String& rhs) { return !(lhs.isLess(rhs)); }
bool operator<=(const String& lhs, const String& rhs) { return !(lhs.isGreater(rhs)); }
bool operator> (const String& lhs, const String& rhs) { return lhs.isGreater(rhs); }
bool operator< (const String& lhs, const String& rhs) { return lhs.isLess(rhs); }
