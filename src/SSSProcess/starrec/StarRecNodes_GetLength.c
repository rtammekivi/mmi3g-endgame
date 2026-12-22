/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

int StarRecNodes_GetLength(int node, struct StarRecNode *nodes, char *marks, short *syms, struct StarRecSpans *spans)
{
    unsigned short *base = spans->spans;
    int total = 0;
    int sym;
    int len;

    while (node >= 0) {
        if (marks == 0 || marks[node] != 0) {
            sym = syms[nodes[node].sym];
            if (sym < 0)
                sym = ~sym;
            len = base[sym * 3 + 4] - base[sym * 3 + 1];
            if (len == 0)
                len = 1;
            total += len;
        }
        node = nodes[node].next;
    }
    return total;
}
