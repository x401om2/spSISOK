#include <stdio.h>
#include <stdlib.h>
#include "spisok.h"

doubleList* constructorList(doubleList* list)
{
    list = (doubleList*) calloc(1, sizeof(doubleList));

    if (list == NULL)
    {
        printf("ошибка выделения памяти для структуры LIST\n");
        return NULL;
    }

    list -> capacityOfList = initCapacity;
    list -> countOfElements = 0;
    list -> freeHead = 1;

    list -> nodes = (Node*) calloc(list -> capacityOfList, sizeof(Node));

    if (!list -> nodes)
    {
        free(list);
        return NULL;
    }

    // Фиктивный элемент теперь представляет пустое кольцо
    list -> nodes[0].data = 0;
    list -> nodes[0].next = 0;  // указывает на себя
    list -> nodes[0].prev = 0;  // указывает на себя

    // инициализируем список свободных элементов
    for (int i = 1; i < list -> capacityOfList - 1; i++)
    {
        list -> nodes[i].data = 0;
        list -> nodes[i].next = i + 1;
        list -> nodes[i].prev = -1;
    }

    // последний элемент
    list->nodes[list -> capacityOfList - 1].data = 0;
    list->nodes[list -> capacityOfList - 1].next = 0;
    list->nodes[list -> capacityOfList - 1].prev = -1;

    return list;
}

int destructorList(doubleList* list)
{
    if (!list) return -1;

    free(list -> nodes);
    free(list);

    return 0;
}

int reallocList(doubleList* list)
{
    int oldCapacity = list -> capacityOfList;
    int newCapacity = oldCapacity * 2;

    Node* newNodes = (Node*) realloc(list -> nodes, newCapacity * sizeof(Node));
    if (newNodes == NULL)
    {
        return -1;
    }

    list -> nodes = newNodes;

    for (int i = oldCapacity; i < newCapacity; i++)
    {
        list -> nodes[i].data = 0;
        list -> nodes[i].prev = -1;
    }

    for (int i = oldCapacity; i < newCapacity - 1; i++)
    {
        list -> nodes[i].next = i + 1;
    }

    list -> nodes[newCapacity - 1].next = 0;

    if (list -> freeHead == 0)
    {
        list -> freeHead = oldCapacity;
    }
    else
    {
        int current = list -> freeHead;
        while (list -> nodes[current].next != 0)
        {
            current = list -> nodes[current].next;
        }
        list -> nodes[current].next = oldCapacity;
    }

    list -> capacityOfList = newCapacity;
    return 0;
}

int insertAfter(doubleList* list, int anchorIndex, int value)
{
    if (anchorIndex < 0 || anchorIndex >= list -> capacityOfList || list -> nodes[anchorIndex].prev == -1)
    {
        return -1;
    }

    if (list -> freeHead == 0 && reallocList(list) != 0)
    {
        return -1;
    }

    int newIndex = list -> freeHead;
    list -> freeHead = list -> nodes[newIndex].next;

    list -> nodes[newIndex].data = value;

    list -> nodes[newIndex].next = list -> nodes[anchorIndex].next;
    list -> nodes[newIndex].prev = anchorIndex;

    list -> nodes[list -> nodes[anchorIndex].next].prev = newIndex;
    list -> nodes[anchorIndex].next = newIndex;

    list -> countOfElements++;
    return newIndex;
}

int insertAfterTail(doubleList* list, int value)
{
    if (!list) return -1;

    return insertAfter(list, getTail(list), value);
}

int insertBeforeHead(doubleList* list, int value)
{
    if (!list) return -1;

    return insertAfter(list, 0, value);
}

int deleteElement(doubleList* list, int position)
{
    if (!list || position <= 0 || position >= list -> capacityOfList || list -> nodes[position].prev == -1)
    {
        return -1;
    }

    if (position == 0) return -1;

    int prevIndex = list -> nodes[position].prev;
    int nextIndex = list -> nodes[position].next;

    list -> nodes[prevIndex].next = nextIndex;                      // удаляем из кольцевого списка
    list -> nodes[nextIndex].prev = prevIndex;

    list -> nodes[position].next = list -> freeHead;
    list -> nodes[position].prev = -1;
    list -> nodes[position].data = 0;
    list -> freeHead = position;

    list -> countOfElements--;
    return 0;
}

void initDebugHTML()
{
    FILE* html = fopen("debug.htm", "w");
    if (html)
    {
        fprintf(html, "<!DOCTYPE html>\n");
        fprintf(html, "<html>\n");
        fprintf(html, "<head>\n");
        fprintf(html, "<title>List Debug History</title>\n");
        fprintf(html, "<style>\n");
        fprintf(html, "body { font-family: Arial, sans-serif; margin: 20px; }\n");
        fprintf(html, "pre { background: #f5f5f5; padding: 10px; border-radius: 5px; }\n");
        fprintf(html, "</style>\n");
        fprintf(html, "</head>\n");
        fprintf(html, "<body>\n");
        fprintf(html, "<h1>List Debug History</h1>\n");
        fprintf(html, "<p>All operations in chronological order:</p>\n");
        fclose(html);
    }
}

void generateDotAndPng(doubleList* list, int dumpCounter)
{
    char dotFilename[256] = {};
    snprintf(dotFilename, sizeof(dotFilename), "dump_%d.dot", dumpCounter);

    FILE* dotFile = fopen(dotFilename, "w");
    if (!dotFile) return;

    fprintf(dotFile, "digraph DoublyLinkedList {\n");
    fprintf(dotFile, "    rankdir=LR;\n");
    fprintf(dotFile, "    node [shape=Mrecord];\n");
    fprintf(dotFile, "    edge [fontsize=20];\n\n");

    int head = getHead(list);
    int tail = getTail(list);

    for (int i = 0; i < list -> capacityOfList; i++)
    {
        const char* fillcolor = "lightgray";
        const char* label = "FREE";
        const char* color = "black";

        if (i == 0)
        {
            fillcolor = "white";
            label = "FICTIVE";
            color = "gray";
        }
        else if (list -> nodes[i].prev != -1)
        {
            fillcolor = "pink";
            label = "USED";
            color = "darkred";

            if (i == head)
            {
                fillcolor = "lightblue";
                label = "HEAD";
                color = "darkblue";
            }
            else if (i == tail)
            {
                fillcolor = "lightgreen";
                label = "TAIL";
                color = "darkgreen";
            }
        }

        fprintf(dotFile, "    element%d [label=\"{%s|idx: %d|data: %d|next: %d|prev: %d}\", style=filled, fillcolor=%s, color=%s, fontname=Bold, fontsize=12];\n",
                i, label, i, list->nodes[i].data, list->nodes[i].next, list->nodes[i].prev, fillcolor, color);
    }

    fprintf(dotFile, "\n");

    // Невидимые связи
    for (int i = 0; i < list -> capacityOfList - 1; i++)
    {
        fprintf(dotFile, "    element%d -> element%d [weight=1000, style=invis];\n", i, i + 1);
    }

    // Next связи
    for (int i = 0; i < list -> capacityOfList; i++)
    {
        if (list -> nodes[i].prev != -1)
        {
            int nextIndex = list -> nodes[i].next;
            if (nextIndex >= 0 && nextIndex < list -> capacityOfList)
            {
                fprintf(dotFile, "    element%d -> element%d [color=blue, label=\"next\", penwidth=3.0];\n", i, nextIndex);
            }
        }
    }

    // Prev связи
    for (int i = 0; i < list -> capacityOfList; i++)
    {
        if (list -> nodes[i].prev != -1)
        {
            int prevIndex = list -> nodes[i].prev;
            if (prevIndex >= 0 && prevIndex < list -> capacityOfList && prevIndex != i)
            {
                fprintf(dotFile, "    element%d -> element%d [color=red, label=\"prev\", style=dashed, penwidth=3.0];\n", i, prevIndex);
            }
        }
    }

    // Свободный список
    int freeCurrent = list -> freeHead;
    int maxIterations = list -> capacityOfList;
    while (freeCurrent != 0 && freeCurrent != -1 && maxIterations-- > 0)
    {
        if (list -> nodes[freeCurrent].next != 0 && list -> nodes[freeCurrent].next != -1)
        {
            fprintf(dotFile, "    element%d -> element%d [color=gray, label=\"free\"];\n", freeCurrent, list -> nodes[freeCurrent].next);
        }
        freeCurrent = list -> nodes[freeCurrent].next;
    }

    // Указатели
    fprintf(dotFile, "\n    // Специальные указатели\n");
    fprintf(dotFile, "    head_ptr [shape=box, style=\"rounded,filled\", fillcolor=lightblue, label=\"head\", fontname=Bold, fontsize=40];\n");
    fprintf(dotFile, "    tail_ptr [shape=box, style=\"rounded,filled\", fillcolor=lightgreen, label=\"tail\", fontname=Bold, fontsize=40];\n");
    fprintf(dotFile, "    free_ptr [shape=box, style=\"rounded,filled\", fillcolor=lightgray, label=\"free\", fontname=Bold, fontsize=40];\n");

    if (head != 0 && head < list -> capacityOfList)
        fprintf(dotFile, "    head_ptr -> element%d [color=darkblue];\n", head);
    if (tail != 0 && tail < list -> capacityOfList)
        fprintf(dotFile, "    tail_ptr -> element%d [color=darkgreen];\n", tail);
    if (list -> freeHead != 0 && list -> freeHead != -1 && list -> freeHead < list -> capacityOfList)
        fprintf(dotFile, "    free_ptr -> element%d [color=black];\n", list -> freeHead);

    fprintf(dotFile, "}\n");
    fclose(dotFile);

    // Генерация PNG
    char pngFilename[256] = {};
    snprintf(pngFilename, sizeof(pngFilename), "dump_%d.png", dumpCounter);
    char command[512] = {};
    snprintf(command, sizeof(command), "dot -Tpng %s -o %s", dotFilename, pngFilename);
    system(command);
    remove(dotFilename); // Удаляем .dot после генерации
}

void appendHtmReport(doubleList* list, const char* title, int dumpCounter)
{
    char pngFilename[256] = {};
    snprintf(pngFilename, sizeof(pngFilename), "dump_%d.png", dumpCounter);

    FILE* htm = fopen("debug.htm", "a");
    if (!htm) return;

    fprintf(htm, "<div style='border:2px solid #ccc; margin:20px; padding:15px; background:#f9f9f9;'>\n");
    fprintf(htm, "<h2>%s</h2>\n", title);

    int head = getHead(list);
    int tail = getTail(list);
    fprintf(htm, "<p><b>Count:</b> %d, <b>Head:</b> %d, <b>Tail:</b> %d, <b>FreeHead:</b> %d, <b>Capacity:</b> %d</p>\n", list -> countOfElements, head, tail, list -> freeHead, list -> capacityOfList);

    fprintf(htm, "<div style='text-align:center;'>\n");
    fprintf(htm, "<img src='%s' style='max-width:100%%; border:1px solid #ddd;'>\n", pngFilename);
    fprintf(htm, "</div>\n");

    fprintf(htm, "<pre>\n");

    // Фиктивный элемент
    fprintf(htm, "FICTIVE [0]: HEAD=%d, TAIL=%d\n", head, tail);

    if (list->countOfElements > 0)
    {
        fprintf(htm, "\nMAIN LIST (%d elements):\n", list -> countOfElements);
        int current = list -> nodes[0].next;
        int visited[100] = {0};

        for (int i = 0; i < list -> countOfElements && current != 0; i++)
        {
            if (visited[current])
            {
                fprintf(htm, "CYCLE DETECTED at [%d]\n", current);
                break;
            }
            visited[current] = 1;

            fprintf(htm, "[%d] data=%d, next=%d, prev=%d", current, list -> nodes[current].data, list -> nodes[current].next, list -> nodes[current].prev);

            if (current == list -> nodes[0].next) fprintf(htm, " [HEAD]");
            if (current == list -> nodes[0].prev) fprintf(htm, " [TAIL]");
            fprintf(htm, "\n");

            current = list -> nodes[current].next;
        }
    }
    else
    {
        fprintf(htm, "\nList is EMPTY\n");
    }

    // Свободный список
    fprintf(htm, "\nFREE LIST: ");
    int current = list -> freeHead;
    int count = 0;
    while (current != 0 && current != -1 && count++ < list -> capacityOfList)
    {
        fprintf(htm, "[%d]", current);
        current = list -> nodes[current].next;
        if (current == 0)
        {
            fprintf(htm, "END");
            break;
        }
    }
    if (list -> freeHead == 0)
    {
        fprintf(htm, "Free list is EMPTY\n");
    }

    // Все элементы
    fprintf(htm, "\nALL ELEMENTS (0 to %d):\n", list -> capacityOfList - 1);
    for (int i = 0; i < list -> capacityOfList; i++)
    {
        const char* status = "USED";
        if (i == 0) status = "FICTIVE";
        else if (list -> nodes[i].prev == -1) status = "FREE";

        fprintf(htm, "[%d] %s: data=%d, next=%d, prev=%d", i, status, list -> nodes[i].data, list -> nodes[i].next, list -> nodes[i].prev);

        if (i == list -> nodes[0].next) fprintf(htm, " [HEAD]");
        if (i == list -> nodes[0].prev) fprintf(htm, " [TAIL]");
        if (i == list -> freeHead)      fprintf(htm, " [FREE_HEAD]");
        fprintf(htm, "\n");
    }

    fprintf(htm, "</pre>\n");
    fprintf(htm, "</div>\n\n");
    fclose(htm);
}


void listDump(doubleList* list, const char* title)
{
    if (!list) return;

    static int dumpCounter = 0;
    dumpCounter++;

    generateDotAndPng(list, dumpCounter);
    appendHtmReport(list, title, dumpCounter);

    printf("Dump %d added to debug.htm: %s\n", dumpCounter, title);
}

int getHead(doubleList* list)
{
    return list -> nodes[0].next;
}

int getTail(doubleList* list)
{
    return list -> nodes[0].prev;
}
