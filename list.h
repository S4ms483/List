#ifndef LIST_H_
#define LIST_H_

#include <stdio.h>

typedef struct Node
{
    int element;
    int next;
    int prev;
} Node;

enum listError
{
    NoError,
    InvalidIndex,
};

typedef struct List
{
    Node* nodes;
    int free;
} List;

const size_t capacity = 100;

List ListCreate();
void ListAddAfter(List* list, int val, int addInd);
void ListDel(List* list, int delInd);
void ListDestroy(List* list);

#endif //LIST_H_