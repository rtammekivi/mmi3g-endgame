#include "spm.h"

struct SPMResultItem {
    char **strings;
    unsigned index;
    int f8;
    unsigned flags;
    struct SPMResultItem *f16;
    struct SPMResultItem *next;
};

struct SPMResultEntry {
    char *str;
    int f4;
};

struct SPMResult {
    void *mutex;
    struct SPMResultItem *first;
    int count;
    int max;
    struct SPMResultItem *last;
    struct SPMResultItem *current;
    struct SPMResultItem *previous;
    int f28;
    unsigned bufferSize;
    char **buffer;
    int f40;
    int f44;
    int columns;
    struct SPMResultEntry *entries;
    char *f56;
    char *f60;
    char *f64;
    char separator;
};

int StarRec_PAL_MutexInit(void **mutex);
int StarRec_PAL_MutexDeInit(void **mutex);
void *internStarRec_PAL_malloc(unsigned size);
int SPMResult_Reset(struct SPMResult *result) __asm__("FUN_0808196c");
