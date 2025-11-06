#include "list.h"

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

List ListCreate()
{
    List list = {{}, 0};

    size_t nodeSize = sizeof(List);

    Node* array = (Node*)calloc(capacity, nodeSize);
    assert(array != NULL);

    list.nodes = array;

    list.free = 1;

    for (size_t i = 0; i < capacity; i++)
    {
        list.nodes[i].next = i + 1;
        list.nodes[i].prev = -1;
    }

    list.nodes[0].prev = 0;
    list.nodes[0].next = 0;

    return list;
}


void ListAddAfter(List* list, int val, int addInd)
{
    assert(list != NULL);
    assert(list->free != 0);

    list->nodes[list->free].element = val;
    list->nodes[list->free].next = 0;
    list->nodes[list->free].prev = addInd;

    list->nodes[addInd].next = list->free;
    list->nodes[0].prev = list->free;
    
    list->free++;
    // fprintf(stderr, "Free = %d\n", list->free);
}


void ListDel(List* list, int delInd)
{
    list->nodes[delInd].element = 0;

    int previous = list->nodes[delInd].prev;
    int next = list->nodes[delInd].next;

    list->nodes[previous].next = next;
    list->nodes[next].prev = previous;

    list->nodes[delInd].prev = -1;
    list->nodes[delInd].next = list->free;

    list->free = delInd;
}


int GetHead(List list)
{
    return list.nodes[0].next;
}


int GetTail(List list)
{
    return list.nodes[0].prev;
}


int GetPrev(List list, int ind)
{
    return list.nodes[ind].prev;
}


int GetNext(List list, int ind)
{
    return list.nodes[ind].next;
}


void ListDestroy(List* list)
{
    free(list->nodes);
    list->free = 0;
}