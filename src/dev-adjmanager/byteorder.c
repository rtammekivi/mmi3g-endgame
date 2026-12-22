#include <stdio.h>
#include "flash.h"
#include "util.h"

#define SWAP(v) (((v) >> 24) | (((v) & 0xff0000) >> 8) | ((((v) >> 8) & 0xff) << 16) | ((v) << 24))

unsigned readLong(unsigned *p)
{
    unsigned value;

    if (p == NULL) {
        if (verbose > 2)
            printf("** writelong: null pointer given to function \n");
        return 0;
    }
    value = *p;
    return SWAP(value);
}

void writeLong(unsigned *p, unsigned value)
{
    if (p == NULL) {
        if (verbose > 2)
            printf("** writelong: null pointer given to function \n");
        return;
    }
    *p = SWAP(value);
}
