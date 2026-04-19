#include "pch.h"
#include "CppUnitTest.h"

#define UNIT_TESTING
#include "../Lab_12.2.rec/Lab_12.2.rec.cpp" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest
{
    TEST_CLASS(RecursiveListTests)
    {
    public:

        TEST_METHOD(TestRecursiveInsertionBeforeV1)
        {
            // 1. Arrange (Підготовка даних)
            Node* head = nullptr;
            int vals[] = { 1, 3, 2, 3, 5 };
            for (int v : vals) pushBack(head, v);

            // 2. Act (Дія) - Вставляємо 99 перед кожною 3
            insertBeforeV1(head, 3, 99);

            // 3. Assert (Перевірка результату)
            // Очікуваний результат: 1 -> 99 -> 3 -> 2 -> 99 -> 3 -> 5

            Assert::IsNotNull(head);
            Assert::AreEqual(1, head->info);

            Assert::IsNotNull(head->link);
            Assert::AreEqual(99, head->link->info);

            Assert::IsNotNull(head->link->link);
            Assert::AreEqual(3, head->link->link->info);

            Assert::IsNotNull(head->link->link->link);
            Assert::AreEqual(2, head->link->link->link->info);

            Assert::IsNotNull(head->link->link->link->link);
            Assert::AreEqual(99, head->link->link->link->link->info);

            Assert::IsNotNull(head->link->link->link->link->link);
            Assert::AreEqual(3, head->link->link->link->link->link->info);

            Assert::IsNotNull(head->link->link->link->link->link->link);
            Assert::AreEqual(5, head->link->link->link->link->link->link->info);

            // Перевірка кінця списку (nullptr)
            Assert::IsNull(head->link->link->link->link->link->link->link);

            // 4. Cleanup (Очищення пам'яті)
            freeList(head);
            Assert::IsNull(head, L"Голова списку має бути nullptr після freeList");
        }
    };
}