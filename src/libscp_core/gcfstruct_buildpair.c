#include "scp.h"

int GCFStruct_InitListFV();
int GCFStruct_AppendStringListFV(void *list, const char *text);
int GCFStruct_AppendListFV(void *list, void *sub);
int GCFStruct_FreeFV(void *list);
int sGCFStruct_BuildPair(void *p, const char *name, const char *a, const char *b, void **out) __asm__("FUN_0002bc08");

int sGCFStruct_BuildPair(void *p, const char *name, const char *a, const char *b, void **out)
{
    int ret = 0;
    void *sub = NULL;
    void *list = NULL;

    if (p == NULL) {
        ret = 1;
    } else if (name == NULL) {
        ret = 1;
    } else if (*name == 0) {
        ret = 1;
    } else if (a == NULL && b != NULL) {
        ret = 1;
    } else if (b == NULL && a != NULL) {
        ret = 1;
    } else if (out == NULL) {
        ret = 1;
    } else if (GCFStruct_InitListFV(&list) != 0) {
        ret = 4;
    } else if (GCFStruct_InitListFV(&sub, 0) != 0) {
        ret = 4;
    } else {
        if (a != NULL) {
            if (GCFStruct_AppendStringListFV(sub, a) != 0 || GCFStruct_AppendStringListFV(sub, b) != 0) {
                ret = 4;
            }
        }
        if (ret == 0) {
            if (GCFStruct_AppendListFV(list, sub) != 0) {
                ret = 4;
            } else {
                *out = list;
            }
        }
    }
    if (ret != 0) {
        if (sub != NULL) {
            GCFStruct_FreeFV(sub);
        }
        if (list != NULL) {
            GCFStruct_FreeFV(list);
        }
    }
    return ret;
}
