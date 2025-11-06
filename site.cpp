#include "site.h"

#include <stdio.h>
#include <assert.h>

#include "list.h"
#include "graph.h"

void SiteDump(List list)
{
    static int nDump = 0;
    
    nDump ++;

    FILE* logFile = fopen(LogF, "a");
    assert(logFile != NULL);

    VisualDump(list, nDump);

    fprintf(logFile, "<!DOCTYPE html>\n<html>\n<body>\n<pre>");
    
    fprintf(logFile, "<h3> <font color = red> Dump number %d </font> </h3>\n", nDump);

    fprintf(logFile, "Nodes address = %p\n", list.nodes);

    for (int i = 0; i < list.nodes[0].prev + 1; i++)
    {
        fprintf(logFile, "list[%d] = %d | next = %d | prev = %d\n", i, list.nodes[i].element, list.nodes[i].next, list.nodes[i].prev);
    }

    fprintf(logFile, "free element = %d\n", list.free);
    fprintf(logFile, "</pre>\n");


    fprintf(logFile, "Image:\n");
    fprintf(logFile, "<img src=dump%d.png width = 1500px>\n", nDump);

    fclose(logFile);
}