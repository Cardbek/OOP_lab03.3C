#pragma once
#include "Object.h"
#include <iostream>
#include <string>

#pragma pack(push, 1)
class CharLinePacked : public Object {
    int N;
    char* s;
};
#pragma pack(pop)

class CharLine : public Object {
private:
    int N;   // довжина рядка
    char* s; // масив символів

public:
    // Конструктори
    CharLine();                               // Конструктор без аргументів
    CharLine(int n, const char* str);         // Конструктор ініціалізації
    CharLine(const char* str);                // Конструктор ініціалізації (перевантажений)
    CharLine(const CharLine& other);          // Конструктор копіювання
    ~CharLine();

    // Методи доступу (з контролем значень у методах запису)
    int getN() const;
    void setN(int n);
    const char* getS() const;
    void setS(const char* str);

    void Init(int n, const char* str);        // Метод ініціалізації
    void Read();                              // Метод введення з клавіатури
    void Display() const;                     // Метод виведення на екран
    std::string toString() const;             // Метод перетворення до літерного рядку

    void printCharAt(int index) const;        // Виведення символу у вказаній позиції
    bool containsChar(char c) const;          // Перевірка входження заданого символу
    bool containsSubstring(const char* sub) const; // Перевірка входження підрядка

    CharLine& operator=(const CharLine& other); // Присвоєння 
    operator std::string() const;             // Приведення типу до рядка 

    //  Операції інкременту/декременту
    CharLine& operator++();                   // Префіксний інкремент
    CharLine operator++(int);                 // Постфіксний інкремент
    CharLine& operator--();                   // Префіксний декремент
    CharLine operator--(int);                 // Постфіксний декремент

    friend std::ostream& operator<<(std::ostream& out, const CharLine& obj); // Вивід
    friend std::istream& operator>>(std::istream& in, CharLine& obj);        // Введення

    // Завдання варіанту: Конкатенація та порівняння (бінарні -> зовнішні дружні)
    friend CharLine operator+(const CharLine& lhs, const CharLine& rhs);
    friend bool operator==(const CharLine& lhs, const CharLine& rhs);
    friend bool operator!=(const CharLine& lhs, const CharLine& rhs);
    friend bool operator>(const CharLine& lhs, const CharLine& rhs);
    friend bool operator<(const CharLine& lhs, const CharLine& rhs);
    friend bool operator>=(const CharLine& lhs, const CharLine& rhs);
    friend bool operator<=(const CharLine& lhs, const CharLine& rhs);
};