#include "dump.h"

#include <stdio.h>
#include <graphviz/cgraph.h>

#include "list.h"

void ListDump(List list)
{
    fprintf(stderr, "Nodes address = %p\n", list.nodes);

    for (int i = 0; i < list.nodes[0].prev + 1; i++)
    {
        fprintf(stderr, "list[%d] = %d | next = %d | prev = %d\n", i, list.nodes[i].element, list.nodes[i].next, list.nodes[i].prev);
    }

    fprintf(stderr, "free element = %d\n", list.free);
}