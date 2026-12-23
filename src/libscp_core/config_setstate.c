#include "scp.h"

typedef struct CsEntry {
    int state;
    int a4;
    int a8;
    struct CsEntry *next;
} CsEntry;

typedef struct CsSection {
    void *name;
    CsEntry *entries;
    struct CsSection *next;
} CsSection;

typedef struct ConfigMgr {
    StarRec_PAL_Mutex mutex;
    CsSection *head;
} ConfigMgr;

int sKeyList_Find(ConfigMgr *c, const unsigned char *text, CsSection **out) __asm__("FUN_0000df90");
int sPrefixList_Find(CsSection *o, const char *text, CsEntry **out) __asm__("FUN_0000e050");
int sConfig_SetState(ConfigMgr *c, const unsigned char *prefix, const char *key, int state) __asm__("FUN_0000ea80");

int sConfig_SetState(ConfigMgr *c, const unsigned char *prefix, const char *key, int state)
{
    int ret = 0;
    CsSection *sec = NULL;
    CsEntry *e = NULL;

    if (c == NULL) {
        ret = 1;
    } else if (state != 1 && state != 2) {
        ret = 2;
    } else if (prefix != NULL && *prefix == '*') {
        if (c->head == NULL) {
            ret = 9;
        } else {
            for (sec = c->head; sec != NULL; sec = sec->next) {
                for (e = sec->entries; e != NULL; e = e->next) {
                    if (e->state != 2) {
                        e->state = state;
                    }
                }
            }
        }
    } else {
        if (prefix != NULL && *prefix != 0) {
            ret = sKeyList_Find(c, prefix, &sec);
        } else {
            ret = sKeyList_Find(c, NULL, &sec);
        }
        if (sec == NULL) {
            ret = 9;
        } else if (key == NULL || *key == 0) {
            for (e = sec->entries; e != NULL; e = e->next) {
                if (e->state != 2) {
                    e->state = state;
                }
            }
        } else {
            ret = sPrefixList_Find(sec, key, &e);
            if (ret == 0) {
                if (e != NULL) {
                    if (e->state != 2) {
                        e->state = state;
                    }
                } else {
                    ret = 9;
                }
            }
        }
    }
    return ret;
}
