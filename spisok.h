#ifndef SPISOK_H
#define SPISOK_H

const int initCapacity = 10;

typedef struct Node {
    int data;
    int next;
    int prev;
} Node;

typedef struct {
    Node* nodes;           // nodes = массив структур Node

    int countOfElements;
    int capacityOfList;

    int head;
    int tail;
    int freeHead;          // индекс первой свободной ячейки

} doubleList;

doubleList* constructorList(doubleList* list);
int destructorList(doubleList* list);
int reallocList(doubleList* list);

int insertAfter(doubleList* list, int anchorIndex, int value);
int insertAfterTail(doubleList* list, int value);
int insertBeforeHead(doubleList* list, int value);

int deleteElement(doubleList* list, int position);

int getHead(doubleList* list);
int getTail(doubleList* list);

void listDump(doubleList* list, const char* filename);
void generateDotAndPng(doubleList* list, int dumpCounter);
void appendHtmReport(doubleList* list, const char* title, int dumpCounter);
void initDebugHTML();

#endif
