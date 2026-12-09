#include "scp.h"

typedef struct BuiltGCF {
    int a0;
    int a4;
    int a8;
    void *to;
    void *from;
} BuiltGCF;

int GCFStruct_Init(void **gcf);
int GCFStruct_AddGCFAddr(void **addr, const char *name);
int GCFStruct_FreeGCFStruct(void *gcf);
int sGCFStruct_Build(const char *from, const char *to, int c, int d, BuiltGCF **pp) __asm__("FUN_00035208");

int sGCFStruct_Build(const char *from, const char *to, int c, int d, BuiltGCF **pp)
{
    int ret = 0;

    if (pp == NULL || *pp != NULL) {
        ret = 1;
    } else if (from == NULL) {
        ret = 1;
    } else if (to == NULL) {
        ret = 1;
    } else if (GCFStruct_Init((void **)pp) != 0) {
        ret = 5;
    } else if (GCFStruct_AddGCFAddr(&(*pp)->from, to) != 0) {
        ret = 2;
        GCFStruct_FreeGCFStruct(*pp);
    } else if (GCFStruct_AddGCFAddr(&(*pp)->to, from) != 0) {
        ret = 2;
        GCFStruct_FreeGCFStruct(*pp);
    } else {
        (*pp)->a8 = c;
        (*pp)->a0 = d;
    }
    return ret;
}
