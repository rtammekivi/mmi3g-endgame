#include "scp.h"

typedef struct PaText {
    const char *text;
    int len;
} PaText;

typedef struct PaItem {
    int a0;
    PaText *key;
    int a8;
    struct PaItem *next;
} PaItem;

typedef struct PaSec {
    PaText *name;
    PaItem *items;
    struct PaSec *next;
} PaSec;

typedef struct PaConfig {
    StarRec_PAL_Mutex mutex;
    PaSec *head;
} PaConfig;

int ConfigMgr_FreeStringArray(void *c, char ***array);

int ConfigMgr_GetPrefixArray(PaConfig *c, const char *name, char ***out)
{
    int ret = 9;
    int count = 0;
    PaSec *sec;
    PaItem *item;
    char **p;
    char *buf;

    if (c == NULL) {
        ret = 1;
    } else if (name == NULL) {
        ret = 2;
    } else if (*name == 0) {
        ret = 2;
    } else if (out == NULL) {
        ret = 2;
    } else if (*out != NULL) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait(c->mutex) != 0) {
        ret = 3;
    } else {
        for (sec = c->head; sec != NULL; sec = sec->next) {
            item = sec->items;
            while (item != NULL) {
                if (StarRec_PAL_strcmp(item->key->text, name) == 0) {
                    if (count == 0) {
                        ret = 0;
                    }
                    count++;
                    item = NULL;
                } else {
                    item = item->next;
                }
            }
        }
        if (count != 0) {
            if ((*out = internStarRec_PAL_calloc(count + 1, 4)) == NULL) {
                ret = 4;
            } else {
                p = *out;
                for (sec = c->head; sec != NULL && ret == 0; sec = sec->next) {
                    item = sec->items;
                    while (item != NULL && ret == 0) {
                        if (StarRec_PAL_strcmp(item->key->text, name) == 0) {
                            *p = buf = internStarRec_PAL_calloc(sec->name->len + 1, 1);
                            if (buf == NULL) {
                                ret = 4;
                            } else {
                                p++;
                                StarRec_PAL_strcpy(buf, sec->name->text);
                                item = NULL;
                            }
                        } else {
                            item = item->next;
                        }
                    }
                }
                if (ret != 0) {
                    ConfigMgr_FreeStringArray(c, out);
                }
            }
        }
        if (StarRec_PAL_MutexSignal(c->mutex) != 0) {
            ret = 3;
        }
    }
    return ret;
}
