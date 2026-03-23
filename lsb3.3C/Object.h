#pragma once

class Object {
private:
    static int count; // Лічильник створених об'єктів
public:
    Object();
    Object(const Object&);
    virtual ~Object();
    static int getCount(); // Метод для отримання кількості об'єктів
};