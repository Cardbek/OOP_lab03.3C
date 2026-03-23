#include "CharLine.h"
#include <cstring>
#include <stdexcept>

//  Реалізація конструкторів 
CharLine::CharLine() : N(0), s(nullptr) {}
CharLine::CharLine(int n, const char* str) : N(0), s(nullptr) { Init(n, str); }
CharLine::CharLine(const char* str) : N(0), s(nullptr) {
    if (str) Init(strlen(str), str);
}
CharLine::CharLine(const CharLine& other) : Object(other), N(other.N) {
    if (other.s) {
        s = new char[N + 1];
        strcpy(s, other.s);
    }
    else s = nullptr;
}
CharLine::~CharLine() { delete[] s; }

//  Реалізація методів доступу (інкапсуляція) 
int CharLine::getN() const { return N; }
void CharLine::setN(int n) {
    if (n < 0) return; // Лаб 1.3: контроль значення аргументу на коректність
    char* new_s = new char[n + 1];
    if (s) { strncpy(new_s, s, n); new_s[n] = '\0'; delete[] s; }
    else new_s[0] = '\0';
    s = new_s;
    N = n;
}
const char* CharLine::getS() const { return s ? s : ""; }
void CharLine::setS(const char* str) {
    delete[] s;
    if (str) {
        N = strlen(str);
        s = new char[N + 1];
        strcpy(s, str);
    }
    else { N = 0; s = nullptr; }
}

// Реалізація базових методів 
void CharLine::Init(int n, const char* str) {
    if (n < 0) n = 0;
    delete[] s;
    N = n;
    s = new char[N + 1];
    if (str) { strncpy(s, str, N); s[N] = '\0'; }
    else s[0] = '\0';
}
void CharLine::Read() {
    char buffer[1024];
    std::cin.getline(buffer, 1024);
    setS(buffer);
}
void CharLine::Display() const { std::cout << (s ? s : "") << std::endl; }
std::string CharLine::toString() const { return std::string(s ? s : ""); }

void CharLine::printCharAt(int index) const {
    if (index >= 0 && index < N) std::cout << s[index] << std::endl;
}
bool CharLine::containsChar(char c) const {
    if (!s) return false;
    return strchr(s, c) != nullptr;
}
bool CharLine::containsSubstring(const char* sub) const {
    if (!s || !sub) return false;
    return strstr(s, sub) != nullptr;
}

// Реалізація перевантаження операцій (Методи класу) 
CharLine& CharLine::operator=(const CharLine& other) {
    if (this != &other) { // Захист від самоприсвоєння
        delete[] s;
        N = other.N;
        if (other.s) { s = new char[N + 1]; strcpy(s, other.s); }
        else s = nullptr;
    }
    return *this;
}
CharLine::operator std::string() const { return toString(); }

// Зміст інкременту/декременту
CharLine& CharLine::operator++() { // Префіксний: додає '!' в кінець
    char* new_s = new char[N + 2];
    if (s) strcpy(new_s, s); else new_s[0] = '\0';
    new_s[N] = '!'; new_s[N + 1] = '\0';
    delete[] s; s = new_s; N++;
    return *this;
}
CharLine CharLine::operator++(int) { // Постфіксний
    CharLine temp(*this); ++(*this); return temp;
}
CharLine& CharLine::operator--() { // Префіксний: видаляє останній символ
    if (N > 0) { s[N - 1] = '\0'; N--; }
    return *this;
}
CharLine CharLine::operator--(int) { // Постфіксний
    CharLine temp(*this); --(*this); return temp;
}

// --- Лаб 2.3: Реалізація перевантаження операцій (Дружні функції) ---
std::ostream& operator<<(std::ostream& out, const CharLine& obj) {
    out << (obj.s ? obj.s : ""); return out;
}
std::istream& operator>>(std::istream& in, CharLine& obj) {
    char buffer[1024]; in.getline(buffer, 1024); obj.setS(buffer); return in;
}
CharLine operator+(const CharLine& lhs, const CharLine& rhs) { // Конкатенація
    CharLine result;
    result.N = lhs.N + rhs.N;
    result.s = new char[result.N + 1];
    if (lhs.s) strcpy(result.s, lhs.s); else result.s[0] = '\0';
    if (rhs.s) strcat(result.s, rhs.s);
    return result;
}

// Порівняння рядків 
bool operator==(const CharLine& lhs, const CharLine& rhs) {
    const char* str1 = lhs.s ? lhs.s : ""; const char* str2 = rhs.s ? rhs.s : "";
    return strcmp(str1, str2) == 0;
}
bool operator!=(const CharLine& lhs, const CharLine& rhs) { return !(lhs == rhs); }
bool operator>(const CharLine& lhs, const CharLine& rhs) {
    const char* str1 = lhs.s ? lhs.s : ""; const char* str2 = rhs.s ? rhs.s : "";
    return strcmp(str1, str2) > 0;
}
bool operator<(const CharLine& lhs, const CharLine& rhs) {
    const char* str1 = lhs.s ? lhs.s : ""; const char* str2 = rhs.s ? rhs.s : "";
    return strcmp(str1, str2) < 0;
}
bool operator>=(const CharLine& lhs, const CharLine& rhs) { return !(lhs < rhs); }
bool operator<=(const CharLine& lhs, const CharLine& rhs) { return !(lhs > rhs); }