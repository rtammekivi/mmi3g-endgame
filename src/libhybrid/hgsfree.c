#include "hgsdata.h"

void hgsFree(void *p)
{
    if (p != 0) {
        free(p);
        pthread_setspecific(hgsKey, 0);
    }
}
