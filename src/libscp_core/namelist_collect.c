#include "scp.h"

typedef struct NcNode {
    const char *name;
    int a4;
    int key;
    struct NcNode *next;
} NcNode;

typedef struct NcList {
    int a[2];
    NcNode *head;
} NcList;

void *internStarRec_PAL_realloc(void *p, unsigned int size);
void sNcList_Cleanup(NcList *l, int *count, char ***out) __asm__("FUN_0000c560");
int sNcList_Collect(NcList *l, int key, int *count, char ***out) __asm__("FUN_0000c5e4");

int sNcList_Collect(NcList *l, int key, int *count, char ***out)
{
    int ret = 0;
    int n = 0;
    NcNode *p;

    if (l == NULL) {
        ret = 2;
    } else if (key == 0) {
        ret = 2;
    } else if (count == NULL) {
        ret = 2;
    } else if (*count != 0) {
        ret = 2;
    } else if (out == NULL) {
        ret = 2;
    } else if (*out != NULL) {
        ret = 2;
    } else {
        p = l->head;
        while (p != NULL && ret == 0) {
            if (p->key == key) {
                *count = *count + 1;
                *out = internStarRec_PAL_realloc(*out, *count * 4);
                if (*out == NULL) {
                    ret = 5;
                } else {
                    (*out)[n] = internStarRec_PAL_calloc(StarRec_PAL_strlen(p->name) + 1, 1);
                    if ((*out)[n] == NULL) {
                        ret = 5;
                    } else {
                        StarRec_PAL_strcpy((*out)[n], p->name);
                        n++;
                    }
                }
            }
            p = p->next;
        }
        if (ret == 0) {
            if (*count == 0) {
                ret = 3;
            }
        } else {
            sNcList_Cleanup(l, count, out);
        }
    }
    return ret;
}
