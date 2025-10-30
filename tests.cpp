#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "tests.h"
#include "spisok.h"


void verifyListState(doubleList* list, int expectedCount, int expectedHead, int expectedTail, const char* testName)
{
    printf("Testing: %s\n", testName);

    assert(list -> countOfElements == expectedCount);
    assert(getHead(list) == expectedHead);
    assert(getTail(list) == expectedTail);

    printf("%s passed\n", testName);
}


void verifyCyclicStructure(doubleList* list, const char* testName)
{
    printf("Verifying cyclic structure: %s\n", testName);

    if (list -> countOfElements > 0)
    {
        int head = getHead(list);
        int tail = getTail(list);

        assert(list -> nodes[0].next == head);                      // фикт указывает на head и tail
        assert(list -> nodes[0].prev == tail);

        assert(list -> nodes[tail].next == 0);                        // tail указывает на фиктивный элемент

        assert(list -> nodes[head].prev == 0);                        // head указывает на фиктивный элемент в prev

        int current = head;
        int count = 0;

        while (current != 0 && count < list -> countOfElements)
        {
            assert(count < list -> capacityOfList);
            count++;

            int next = list -> nodes[current].next;
            assert(next >= 0 && next < list -> capacityOfList);

            // Проверяем двустороннюю связь
            assert(list -> nodes[next].prev == current);

            current = next;
        }

        assert(count == list -> countOfElements);
    }
    else
    {
        assert(list -> nodes[0].next == 0);                         // пустой список
        assert(list -> nodes[0].prev == 0);
    }

    printf("%s cyclic structure passed\n", testName);
}


void testInsertToEmptyList()
{
    printf("\n=== Test 1: Insert to Empty List ===\n");

    doubleList* list = constructorList(NULL);
    listDump(list, "BEFORE: Empty list state");

    insertAfter(list, 0, 100);

    verifyListState(list, 1, 1, 1, "Empty list after first insert");
    verifyCyclicStructure(list, "First element cyclic");

    assert(list -> nodes[1].data == 100);
    assert(list -> nodes[1].next == 0);  // указывает на фиктивный
    assert(list -> nodes[1].prev == 0);  // указывает на фиктивный

    listDump(list, "AFTER: Insert to empty list");
    destructorList(list);
}


void testInsertAfterElement()
{
    printf("\n=== Test 2: Insert After Element ===\n");

    doubleList* list = constructorList(NULL);

    insertAfter(list, 0, 100);                              // [1] - head и tail
    insertAfter(list, 1, 200);                              // [2] - теперь tail
    listDump(list, "BEFORE: List with two elements");

    insertAfter(list, 1, 150);                              // элемент [3] между 1 и 2

    verifyListState(list, 3, 1, 2, "List after middle insert");
    verifyCyclicStructure(list, "Middle insert cyclic");

    assert(list->nodes[1].data == 100); // head
    assert(list->nodes[1].next == 3);   // указывает на новый средний элемент
    assert(list->nodes[1].prev == 0);   // указывает на фиктивный

    assert(list->nodes[3].data == 150); // новый средний элемент
    assert(list->nodes[3].next == 2);   // указывает на tail
    assert(list->nodes[3].prev == 1);   // указывает на head

    assert(list->nodes[2].data == 200); // tail
    assert(list->nodes[2].next == 0);   // указывает на фиктивный
    assert(list->nodes[2].prev == 3);   // указывает на средний элемент

    listDump(list, "AFTER: Insert 150 after head");
    destructorList(list);
}


void testDeleteByIndex()
{
    printf("\n=== Test 3: Delete by Index ===\n");

    doubleList* list = constructorList(NULL);

    insertAfter(list, 0, 100); // [1]
    insertAfter(list, 1, 200); // [2]
    insertAfter(list, 2, 300); // [3]
    listDump(list, "BEFORE: List with three elements");

    deleteElement(list, 2);

    verifyListState(list, 2, 1, 3, "List after middle deletion");
    verifyCyclicStructure(list, "After deletion cyclic");

    assert(list->nodes[1].data == 100);
    assert(list->nodes[1].next == 3);
    assert(list->nodes[1].prev == 0);

    assert(list->nodes[3].data == 300);
    assert(list->nodes[3].next == 0);
    assert(list->nodes[3].prev == 1);

    listDump(list, "AFTER: Delete middle element [2]");
    destructorList(list);
}


void testDeleteToEmpty()
{
    printf("\n=== Test 4: Delete to Empty List ===\n");

    doubleList* list = constructorList(NULL);

    insertAfter(list, 0, 100); // [1]
    insertAfter(list, 1, 200); // [2]
    listDump(list, "BEFORE: List with two elements");

    deleteElement(list, 1);
    deleteElement(list, 2);

    verifyListState(list, 0, 0, 0, "Empty list after all deletions");
    verifyCyclicStructure(list, "Empty list cyclic");

    assert(list -> freeHead != 0);

    listDump(list, "AFTER: Delete all elements");
    destructorList(list);
}


void testInsertAfterTail()
{
    printf("\n=== Test 5: Insert After Tail ===\n");

    doubleList* list = constructorList(NULL);

    insertAfter(list, 0, 100); // [1]
    insertAfter(list, 1, 200); // [2] - tail
    listDump(list, "BEFORE: List before insert after tail");

    insertAfterTail(list, 300); // [3] - новый tail

    verifyListState(list, 3, 1, 3, "List after tail insert");
    verifyCyclicStructure(list, "Tail insert cyclic");

    assert(list->nodes[1].data == 100); // head
    assert(list->nodes[1].next == 2);
    assert(list->nodes[1].prev == 0);

    assert(list->nodes[2].data == 200); // средний элемент
    assert(list->nodes[2].next == 3);
    assert(list->nodes[2].prev == 1);

    assert(list->nodes[3].data == 300); // новый tail
    assert(list->nodes[3].next == 0);
    assert(list->nodes[3].prev == 2);

    listDump(list, "AFTER: Insert 300 after tail");
    destructorList(list);
}


void testDeleteHead()
{
    printf("\n=== Test 6: Delete Head ===\n");

    doubleList* list = constructorList(NULL);

    insertAfter(list, 0, 100); // [1] - head
    insertAfter(list, 1, 200); // [2]
    insertAfter(list, 2, 300); // [3] - tail
    listDump(list, "BEFORE: List before deleting head");

    deleteElement(list, 1);

    verifyListState(list, 2, 2, 3, "List after head deletion");
    verifyCyclicStructure(list, "After head deletion cyclic");

    assert(list->nodes[2].data == 200); // новый head
    assert(list->nodes[2].next == 3);
    assert(list->nodes[2].prev == 0);

    assert(list->nodes[3].data == 300); // tail
    assert(list->nodes[3].next == 0);
    assert(list->nodes[3].prev == 2);

    listDump(list, "AFTER: Delete head element [1]");
    destructorList(list);
}


void testDeleteTail()
{
    printf("\n=== Test 7: Delete Tail ===\n");

    doubleList* list = constructorList(NULL);

    insertAfter(list, 0, 100); // [1] - head
    insertAfter(list, 1, 200); // [2]
    insertAfter(list, 2, 300); // [3] - tail
    listDump(list, "BEFORE: List before deleting tail");

    deleteElement(list, 3);

    verifyListState(list, 2, 1, 2, "List after tail deletion");
    verifyCyclicStructure(list, "After tail deletion cyclic");

    assert(list->nodes[1].data == 100); // head
    assert(list->nodes[1].next == 2);
    assert(list->nodes[1].prev == 0);

    assert(list->nodes[2].data == 200); // новый tail
    assert(list->nodes[2].next == 0);
    assert(list->nodes[2].prev == 1);

    listDump(list, "AFTER: Delete tail element [3]");
    destructorList(list);
}


void testInsertBeforeHead()
{
    printf("\n=== Test 8: Insert Before Head ===\n");

    doubleList* list = constructorList(NULL);

    insertAfter(list, 0, 200); // [1] - head
    insertAfter(list, 1, 300); // [2] - tail
    listDump(list, "BEFORE: List before insert before head");

    insertBeforeHead(list, 100);

    verifyListState(list, 3, 3, 2, "List after insert before head");
    verifyCyclicStructure(list, "Insert before head cyclic");

    assert(list->nodes[3].data == 100); // новый head
    assert(list->nodes[3].next == 1);
    assert(list->nodes[3].prev == 0);

    assert(list->nodes[1].data == 200); // старый head
    assert(list->nodes[1].next == 2);
    assert(list->nodes[1].prev == 3);

    assert(list->nodes[2].data == 300); // tail
    assert(list->nodes[2].next == 0);
    assert(list->nodes[2].prev == 1);

    listDump(list, "AFTER: Insert 100 before head");
    destructorList(list);
}


void testCapacityExpansion()
{
    printf("\n=== Test 9: Capacity Expansion ===\n");

    doubleList* list = constructorList(NULL);
    int initial_capacity = list -> capacityOfList;

    printf("Initial capacity: %d\n", initial_capacity);

    insertAfter(list, 0, 100);
    listDump(list, "BEFORE: Before capacity expansion");

    for (int i = 2; i <= initial_capacity + 2; i++)
    {
        insertAfter(list, i - 1, 100 + i * 10);
    }

    printf("Final capacity: %d\n", list -> capacityOfList);
    printf("Final count: %d\n", list -> countOfElements);

    assert(list -> capacityOfList > initial_capacity);
    assert(list -> countOfElements == initial_capacity + 2);

    verifyCyclicStructure(list, "After capacity expansion");

    listDump(list, "AFTER: After capacity expansion");
    destructorList(list);
}


void runAllTests()
{
    printf("=========================================\n");

    initDebugHTML();

    testInsertToEmptyList();
    testInsertAfterElement();
    testDeleteByIndex();
    testDeleteToEmpty();
    testInsertAfterTail();
    testDeleteHead();
    testDeleteTail();
    testInsertBeforeHead();
    testCapacityExpansion();

    printf("\n=========================================\n");
    printf("deal is done broo\n");
    printf("debug.htm for visualizations\n");
}
