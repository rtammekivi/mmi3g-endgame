#include <stdio.h>
#include <stdlib.h>
#include "GLayermanagerHMI.h"

int main(int argc, char *argv[])
{
    static const int MAXCIDS = 256;
    int cids[MAXCIDS];
    unsigned int displayNumber;
    unsigned int count;
    int i;

    if (argc < 2)
    {
        puts("Usage: ShowDisplayables DisplayNumber [Cid]...");
        return 0;
    }
    if (argc - 2 > MAXCIDS)
    {
        puts("Cid list too long");
        return 0;
    }
    count = argc - 2;
    displayNumber = strtol(argv[1], NULL, 0);
    for (i = 2; i < argc; i++)
    {
        cids[i - 2] = strtol(argv[i], NULL, 0);
    }
    if (lmgrHMIConnect() != 0)
    {
        puts("An error occured while connecting to the layer manager.");
        return 1;
    }
    if (lmgrShowDisplayables(cids, count, displayNumber) != 0)
    {
        puts("An error occured while talking to the layer manager.");
        return 1;
    }
    lmgrHMIDisconnect();
    return 0;
}
