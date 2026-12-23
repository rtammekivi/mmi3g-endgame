#include "scp.h"

int sGCFRouter_ReadLock(GCFRouterData *r);
int sGCFRouter_ReadUnlock(GCFRouterData *r);
int sRouter_SendBuilt(void *o, void *a, const char *b, void *c, int d, int e) __asm__("FUN_0000978c");
extern const char gcfRouterName[] __attribute__((visibility("hidden")));

int sRouter_PostMsg(GCFRouterIf *router, void *key, const char *name, const char *text) __asm__("FUN_0000b230");
int sRouter_PostMsgSync(GCFRouterIf *router, void *key, const char *name, const char *text) __asm__("FUN_0000b2e4");

int sRouter_PostMsg(GCFRouterIf *router, void *key, const char *name, const char *text)
{
    int ret = 0;
    GCFRouterData *d;

    if (router == NULL) {
        ret = 1;
    } else if (key == NULL) {
        ret = 1;
    } else if (text == NULL) {
        ret = 2;
    } else if (*text == 0) {
        ret = 2;
    } else {
        d = router->data;
        if (d == NULL) {
            ret = 2;
        }
        if (sGCFRouter_ReadLock(d) != 0) {
            ret = 12;
        } else {
            if (name == NULL || *name == 0) {
                name = gcfRouterName;
            }
            if (sRouter_SendBuilt(router, key, name, (void *)text, 0, 0) != 0) {
                ret = 12;
            }
            if (sGCFRouter_ReadUnlock(d) != 0) {
                ret = 12;
            }
        }
    }
    return ret;
}

int sRouter_PostMsgSync(GCFRouterIf *router, void *key, const char *name, const char *text)
{
    int ret = 0;
    GCFRouterData *d;

    if (router == NULL) {
        ret = 1;
    } else if (key == NULL) {
        ret = 1;
    } else if (text == NULL) {
        ret = 2;
    } else if (*text == 0) {
        ret = 2;
    } else {
        d = router->data;
        if (d == NULL) {
            ret = 2;
        }
        if (sGCFRouter_ReadLock(d) != 0) {
            ret = 12;
        } else {
            if (name == NULL || *name == 0) {
                name = gcfRouterName;
            }
            if (sRouter_SendBuilt(router, key, name, (void *)text, 0, 1) != 0) {
                ret = 12;
            }
            if (sGCFRouter_ReadUnlock(d) != 0) {
                ret = 12;
            }
        }
    }
    return ret;
}
