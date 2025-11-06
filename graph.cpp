#include "graph.h"

#include <stdio.h>
#include <assert.h>

#include "list.h"

void VisualDump(List list, int nDump)
{
    char graph[50] = {0};

    sprintf(graph, "graph%d.txt", nDump);

    FILE* graphFile = fopen(graph, "w");
    assert(graphFile != NULL);

    fprintf(graphFile, "digraph G\n \t{\n\t\trankdir = LR;\n\t\t node [shape = record];\n\t\t edge [style = invis];\n");

    for (int i = 0; i < list.nodes[0].prev + 1; i++)
    {
        fprintf(graphFile, "\t\t%d [label = \"index = %d | element = %d | {next = %d | prev = %d}\"]; \n", 
                            i, i, list.nodes[i].element, list.nodes[i].next, list.nodes[i].prev);
        fprintf(graphFile, "\t\t%d [label = \"index = %d | element = %d | {next = %d | prev = %d}\"]; \n", 
                            i+1, i+1, list.nodes[i+1].element, list.nodes[i+1].next, list.nodes[i+1].prev);
        fprintf(graphFile, "\t\t%d -> %d [style = invis weight = 2];\n", i, i+1);
    }

    
    int i = 0;
    while (i < list.nodes[0].prev)
    {
        // fprintf(stderr, "current number = %d\n", i);
        
        int leftNext = list.nodes[i].next;
        int rightPrev = list.nodes[leftNext].prev;
        
        if (i == rightPrev)
        {
            fprintf(graphFile, "\t\t%d -> %d [style = filled dir = both color = limegreen weight = 0];\n", i, leftNext);
            i = leftNext;
            continue;
        }
        
        // fprintf(stderr, "left next = %d right prev = %d\n", leftNext, rightPrev);
        
        fprintf(graphFile, "\t\t%d -> %d [style = filled dir = forward color = coral weight = 0];\n", 
                i, leftNext);
        fprintf(graphFile, "\t\t%d -> %d [style = filled dir = back color = navy weight = 0];\n", 
                rightPrev, leftNext);
                
        i = leftNext;
    }
    fprintf(graphFile, "\t\t%d -> 0 [style = filled color = coral weight = 0];\n", i);
            
    fprintf(graphFile, "\n\t\tfree [label = \"free | index = %d\"]; \n", list.free);
    fprintf(graphFile, "\t\tfree -> %d [style = filled color = gold]; \n", list.free);

    i = list.free;

    fprintf(stderr, "next free = %d\n", i);
    while (i < list.nodes[0].prev)
    {
        int next = list.nodes[i].next;
        fprintf(graphFile, "\t\t%d -> %d [style = filled color = gold]; \n", i, next);

        i = next;
    }

    fprintf(graphFile, "}");

    fclose(graphFile);
}