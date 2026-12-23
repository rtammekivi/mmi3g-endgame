#include "scp.h"

typedef struct DiEntry {
    int state;
    void *key;
    void *value;
    struct DiEntry *next;
} DiEntry;

typedef struct DiSection {
    void *name;
    DiEntry *entries;
    struct DiSection *next;
} DiSection;

typedef struct ConfigMgr {
    StarRec_PAL_Mutex mutex;
    DiSection *head;
} ConfigMgr;

int dynstring_deInit(void *ds);
int sConfig_DropEntry(ConfigMgr *c, DiEntry **pe) __asm__("FUN_0000e7bc");

static __inline__ int sConfig_DropSection(ConfigMgr *c, DiSection **ps)
{
    DiSection *s = NULL;
    int ret = 9;
    DiEntry *e = NULL;
    DiSection *prev;

    if (c == NULL) {
        ret = 1;
    } else if (ps == NULL || *ps == NULL) {
        ret = 2;
    } else {
        s = c->head;
        prev = s;
        while (s != NULL && ret != 0) {
            if (s == *ps) {
                ret = 0;
            } else {
                prev = s;
                s = s->next;
            }
        }
        if (ret == 0 && s != NULL) {
            if (s == prev) {
                c->head = s->next;
            } else {
                prev->next = s->next;
            }
            while (s->entries != NULL && ret == 0) {
                e = s->entries;
                s->entries = e->next;
                ret = sConfig_DropEntry(c, &e);
            }
            if (ret == 0) {
                if (dynstring_deInit(s) != 0) {
                    ret = 3;
                }
                internStarRec_PAL_free(s);
                s = NULL;
                *ps = NULL;
            }
        }
    }
    return ret;
}

int sConfig_DropEntry(ConfigMgr *c, DiEntry **pe)
{
    DiSection *sec = NULL;
    int ret = 9;
    DiEntry *prev = NULL;
    DiEntry *e = NULL;

    if (c == NULL) {
        ret = 1;
    } else if (pe == NULL || *pe == NULL) {
        ret = 2;
    } else {
        sec = c->head;
        while (sec != NULL && ret != 0) {
            e = sec->entries;
            prev = e;
            while (e != NULL && ret != 0) {
                if (e == *pe) {
                    ret = 0;
                } else {
                    prev = e;
                    e = e->next;
                }
            }
            if (ret != 0) {
                sec = sec->next;
            }
        }
        if (ret == 0 && e != NULL) {
            if (prev != NULL && sec != NULL) {
                if (e == prev) {
                    sec->entries = e->next;
                    if (sec->entries == NULL) {
                        ret = sConfig_DropSection(c, &sec);
                    }
                } else {
                    prev->next = e->next;
                }
                if (dynstring_deInit(&e->key) != 0 || dynstring_deInit(&e->value) != 0) {
                    ret = 3;
                } else {
                    internStarRec_PAL_free(e);
                    e = NULL;
                    *pe = NULL;
                }
            }
        }
    }
    return ret;
}
