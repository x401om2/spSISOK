#ifndef TESTS_H
#define TESTS_H

#include "spisok.h"

void verifyListState(doubleList* list, int expected_count, int expected_head, int expected_tail, const char* test_name);
void verifyCyclicStructure(doubleList* list, const char* test_name);



void testInsertToEmptyList();
void testInsertAfterElement();
void testDeleteByIndex();
void testDeleteToEmpty();
void testInsertAfterTail();
void testDeleteHead();
void testDeleteTail();
void testInsertBeforeHead();
void testCapacityExpansion();

void runAllTests();

#endif
