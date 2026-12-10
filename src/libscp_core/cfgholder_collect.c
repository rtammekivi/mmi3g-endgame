#include "scp.h"

typedef struct CcItem {
    void *name;
    unsigned int kind;
    struct CcItem *next;
} CcItem;

typedef struct CcHolder {
    int a[14];
    void *reg;
    int a60;
    int a64;
    CcItem *items;
} CcHolder;

int GCFStruct_InitListFV(void **list);
int GCFStruct_AppendStringListFV(void *list, void *text);
int GCFStruct_FreeFV(void *list);
int sCfgReg_Lookup(void *reg, void *name, int *out) __asm__("FUN_00031184");
int sCfgHolder_Collect(CcHolder *h, const char *name, unsigned int kind, void **out) __asm__("FUN_0002d8b0");

int sCfgHolder_Collect(CcHolder *h, const char *name, unsigned int kind, void **out)
{
    int ret = 0;
    int tmp = 0;
    CcItem *n;

    if (h == NULL) {
        ret = 1;
    } else if (name == NULL) {
        ret = 1;
    } else if (*name == 0) {
        ret = 1;
    } else if (kind > 3) {
        ret = 1;
    } else if (out == NULL) {
        ret = 1;
    } else if (GCFStruct_InitListFV(out) != 0) {
        ret = 7;
    } else {
        n = h->items;
        while (n != NULL && ret == 0) {
            if (kind == n->kind) {
                ret = sCfgReg_Lookup(h->reg, n->name, &tmp);
                if (ret == 6) {
                    ret = 0;
                    if (GCFStruct_AppendStringListFV(*out, n->name) != 0) {
                        ret = 7;
                    }
                }
            }
            n = n->next;
        }
        if (ret != 0) {
            if (*out != NULL) {
                GCFStruct_FreeFV(*out);
                *out = NULL;
            }
        }
    }
    return ret;
}
