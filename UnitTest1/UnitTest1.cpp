#include "pch.h"
#include "CppUnitTest.h"
#include "../lsb3.3C/CharLine.h"
#include "../lsb3.3C/CharLine.cpp"
#include "../lsb3.3C/Object.h"
#include "../lsb3.3C/Object.cpp"
 
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:

        TEST_METHOD(TestConstructors)
        {
            // Перевірка конструктора без аргументів
            CharLine emptyLine;
            Assert::AreEqual(0, emptyLine.getN());
            Assert::AreEqual("", emptyLine.getS());

            // Перевірка конструктора ініціалізації
            CharLine textLine("Test");
            Assert::AreEqual(4, textLine.getN());
            Assert::AreEqual("Test", textLine.getS());

            // Перевірка конструктора копіювання
            CharLine copyLine(textLine);
            Assert::AreEqual(4, copyLine.getN());
            Assert::AreEqual("Test", copyLine.getS());
        }

        TEST_METHOD(TestSpecificMethods)
        {
            CharLine line("Hello World");

            // Перевірка входження символу
            Assert::IsTrue(line.containsChar('W'));
            Assert::IsTrue(line.containsChar(' '));
            Assert::IsFalse(line.containsChar('x'));

            // Перевірка входження підрядка
            Assert::IsTrue(line.containsSubstring("World"));
            Assert::IsTrue(line.containsSubstring("Hello"));
            Assert::IsFalse(line.containsSubstring("Planet"));
        }

        TEST_METHOD(TestConcatenation)
        {
            CharLine part1("Hello");
            CharLine part2("World");
            CharLine space(" ");

            CharLine result = part1 + space + part2;

            Assert::AreEqual(11, result.getN());
            Assert::AreEqual("Hello World", result.getS());
        }

        TEST_METHOD(TestComparisonOperators)
        {
            CharLine a("Apple");
            CharLine b("Banana");
            CharLine c("Apple");

            // Перевірка рівності та нерівності
            Assert::IsTrue(a == c);
            Assert::IsTrue(a != b);
            Assert::IsFalse(a == b);

            // Перевірка більше/менше (лексикографічно 'A' йде перед 'B')
            Assert::IsTrue(a < b);
            Assert::IsTrue(b > a);
            Assert::IsTrue(a <= c);
            Assert::IsTrue(a >= c);
            Assert::IsTrue(a <= b);
        }

        TEST_METHOD(TestIncrementDecrement)
        {
            CharLine line("Test");

            // Префіксний інкремент (++ додає '!')
            ++line;
            Assert::AreEqual(5, line.getN());
            Assert::AreEqual("Test!", line.getS());

            // Постфіксний інкремент
            CharLine oldLine = line++;
            Assert::AreEqual("Test!", oldLine.getS());
            Assert::AreEqual("Test!!", line.getS());

            // Префіксний декремент (-- видаляє останній символ)
            --line;
            Assert::AreEqual("Test!", line.getS());

            // Постфіксний декремент
            oldLine = line--;
            Assert::AreEqual("Test!", oldLine.getS());
            Assert::AreEqual("Test", line.getS());
        }

        TEST_METHOD(TestObjectCounter)
        {
            // Оскільки тести можуть виконуватися у довільному порядку, 
            // ми просто перевіряємо, чи правильно рахуються об'єкти в межах одного блоку
            int initialCount = Object::getCount();

            {
                CharLine temp1;
                CharLine temp2("Temp");
                Assert::AreEqual(initialCount + 2, Object::getCount());
            } // Тут temp1 і temp2 знищуються деструкторами

            Assert::AreEqual(initialCount, Object::getCount());
        }
    };
}