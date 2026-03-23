#include <iostream>
#include "CharLine.h"
#include <windows.h>

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    std::cout << "========================================\n";
    std::cout << "   Демонстрація роботи класу CharLine   \n";
    std::cout << "========================================\n\n";

    CharLine line1;
    CharLine line2(4, "Test");
    CharLine line3 = line2;

    std::cout << "[1] Створені базові об'єкти:\n";
    std::cout << "line1 (пуста): ";
    line1.Display();
    std::cout << "line2 (з текстом): ";
    line2.Display();
    std::cout << "line3 (копія line2): ";
    line3.Display();
    std::cout << "-> Загальна кількість об'єктів: " << Object::getCount() << "\n\n";

    std::cout << "========================================\n";
    std::cout << "[2] Робота з масивом та конкатенація:\n";
    CharLine* arr = new CharLine[3];
    arr[0].Init(5, "Hello");
    arr[1] = CharLine("World");
    arr[2] = arr[0] + CharLine(" ") + arr[1];

    for (int i = 0; i < 3; ++i) {
        std::cout << "arr[" << i << "]: " << arr[i] << "\n";
    }

    std::cout << "\n========================================\n";
    std::cout << "[3] Перевірка методів (arr[2]):\n";
    std::cout << "Символ під індексом 1: ";
    arr[2].printCharAt(1);
    std::cout << "Чи містить 'W'? : " << (arr[2].containsChar('W') ? "Так" : "Ні") << "\n";
    std::cout << "Чи містить 'orl'? : " << (arr[2].containsSubstring("orl") ? "Так" : "Ні") << "\n\n";

    std::cout << "========================================\n";
    std::cout << "[4] Перевантаження ++ та --:\n";
    std::cout << "Початкове line2: " << line2 << "\n";
    line2++;
    std::cout << "Після line2++: " << line2 << "\n";
    ++line2;
    std::cout << "Після ++line2: " << line2 << "\n";
    --line2;
    std::cout << "Після --line2: " << line2 << "\n\n";

    std::cout << "========================================\n";
    std::cout << "[5] Приведення типу та порівняння:\n";
    std::string strValue = (std::string)line2;
    std::cout << "std::string: " << strValue << "\n\n";

    std::cout << "Порівняння line2 (" << line2 << ") та line3 (" << line3 << "):\n";
    std::cout << "== : " << (line2 == line3 ? "Так" : "Ні") << "\n";
    std::cout << "!= : " << (line2 != line3 ? "Так" : "Ні") << "\n";
    std::cout << ">  : " << (line2 > line3 ? "Так" : "Ні") << "\n";
    std::cout << "<  : " << (line2 < line3 ? "Так" : "Ні") << "\n";
    std::cout << ">= : " << (line2 >= line3 ? "Так" : "Ні") << "\n";
    std::cout << "<= : " << (line2 <= line3 ? "Так" : "Ні") << "\n\n";

    std::cout << "========================================\n";
    std::cout << "[6] Розмір класів (#pragma pack):\n";
    std::cout << "sizeof(CharLine): " << sizeof(CharLine) << " байт\n";
    std::cout << "sizeof(CharLinePacked): " << sizeof(CharLinePacked) << " байт\n\n";

    std::cout << "========================================\n";
    std::cout << "[7] Введення з клавіатури:\n";
    CharLine line4;
    std::cout << "Введіть новий рядок: ";
    std::cin >> line4;
    std::cout << "Ви ввели: " << line4 << "\n\n";

    delete[] arr;
    std::cout << "-> Кількість об'єктів перед виходом: " << Object::getCount() << "\n";
    std::cout << "========================================\n";

    return 0;
}