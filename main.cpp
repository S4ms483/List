#include <stdio.h>

#include "list.h"
#include "dump.h"
#include "graph.h"
#include "site.h"

int main() 
{
    List list = ListCreate();

    int val1 = 0;
    int val2 = 0;
    int val3 = 0;
    printf("Enter three values to be added: ");
    scanf("%d %d %d", &val1, &val2, &val3);

    ListAddAfter(&list, val1, 0);

    ListAddAfter(&list, val2, 1);

    ListAddAfter(&list, val3, 2);
    
    SiteDump(list);

    ListDel(&list, 1);

    ListDump(list);

    SiteDump(list);

    ListDestroy(&list);
}