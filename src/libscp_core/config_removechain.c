#include "scp.h"

typedef struct CrItem {
    void *data;
    struct CrItem *next;
} CrItem;

typedef struct CrChain {
    CrItem *items;
    struct CrChain *next;
} CrChain;

typedef struct ConfigMgr {
    StarRec_PAL_Mutex mutex;
    void *head;
    CrChain *chains;
} ConfigMgr;

int sConfig_DropItem(ConfigMgr *c, CrItem *item) __asm__("FUN_0000e7bc");
int sConfig_RemoveChain(ConfigMgr *c, void *data) __asm__("FUN_0000e980");

int sConfig_RemoveChain(ConfigMgr *c, void *data)
{
    int ret = 0;
    int found = 0;
    CrChain *chain;
    CrChain *prev;
    CrItem *it;
    CrItem *item;

    if (c == NULL) {
        ret = 1;
    } else if (data == NULL) {
        ret = 2;
    } else {
        chain = c->chains;
        prev = chain;
        while (chain != NULL && found != 1) {
            it = chain->items;
            while (it != NULL && found != 1) {
                if (data == it->data) {
                    found = 1;
                } else {
                    it = it->next;
                }
            }
            if (found != 1) {
                prev = chain;
                chain = chain->next;
            }
        }
        if (chain != NULL) {
            for (item = chain->items; item != NULL && ret == 0; item = chain->items) {
                chain->items = item->next;
                if (data != item->data) {
                    ret = sConfig_DropItem(c, item);
                }
                internStarRec_PAL_free(item);
            }
            if (ret == 0) {
                if (chain == prev) {
                    c->chains = chain->next;
                } else {
                    prev->next = chain->next;
                }
                internStarRec_PAL_free(chain);
            }
        }
    }
    return ret;
}
