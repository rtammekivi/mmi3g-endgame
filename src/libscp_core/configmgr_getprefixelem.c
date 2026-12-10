#include "scp.h"

typedef struct CpText {
    const char *text;
    int len;
} CpText;

typedef struct CpItem {
    int type;
    int a4[2];
    struct CpItem *next;
} CpItem;

typedef struct CpSection {
    CpText *name;
    CpItem *items;
    struct CpSection *next;
} CpSection;

typedef struct CpConfig {
    StarRec_PAL_Mutex mutex;
    CpSection *sections;
} CpConfig;

int ConfigMgr_GetPrefixElem(CpConfig *c, int index, const char **value, int *len)
{
    CpSection *sec = NULL;
    int ret = 9;
    int i = 0;
    CpItem *item;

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
        sec = c->sections;
        while (sec != NULL && i != index) {
            sec = sec->next;
            i++;
        }
        if (sec != NULL) {
            item = sec->items;
            while (item != NULL && item->type == 2) {
                item = item->next;
            }
            if (item != NULL) {
                ret = 0;
                if (sec->name != NULL) {
                    *value = sec->name->text;
                    *len = sec->name->len;
                }
            }
        }
        if (StarRec_PAL_MutexSignal(c->mutex) != 0) {
            ret = 3;
        }
    }
    return ret;
}
