#include "scp.h"

typedef struct GkText {
    const char *text;
    int len;
} GkText;

typedef struct GkItem {
    int type;
    GkText *name;
    int a8;
    struct GkItem *next;
} GkItem;

typedef struct GkSection {
    int a0;
    GkItem *items;
} GkSection;

typedef struct GkConfig {
    StarRec_PAL_Mutex mutex;
} GkConfig;

int sKeyList_Find(GkConfig *c, const char *text, GkSection **out) __asm__("FUN_0000df90");

int ConfigMgr_GetKeyElem(GkConfig *c, const char *prefix, int index, const char **value, int *len)
{
    int ret = 0;
    int done = 0;
    GkSection *sec = NULL;
    int i = 0;
    GkItem *item;

    if (c == NULL) {
        ret = 1;
    } else if (value == NULL) {
        ret = 2;
    } else if (len == NULL) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait(c->mutex) != 0) {
        ret = 3;
    } else {
        *value = NULL;
        *len = 0;
        if (prefix == NULL || *prefix == 0) {
            ret = sKeyList_Find(c, NULL, &sec);
        } else {
            ret = sKeyList_Find(c, prefix, &sec);
        }
        if (ret != 0) {
        } else if (sec == NULL) {
            ret = 9;
        } else {
            item = sec->items;
            while (item != NULL && done != 1) {
                if (i == index && item->type != 2) {
                    done = 1;
                } else {
                    if (item->type != 2) {
                        i++;
                    }
                    item = item->next;
                }
            }
            if (item == NULL) {
                ret = 9;
            } else {
                ret = 0;
                *value = item->name->text;
                *len = item->name->len;
            }
        }
        if (StarRec_PAL_MutexSignal(c->mutex) != 0) {
            ret = 3;
        }
    }
    return ret;
}
