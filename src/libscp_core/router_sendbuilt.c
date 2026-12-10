#include "scp.h"

typedef struct SbOwner {
    int a[6];
    void *router;
} SbOwner;

int sRouter_Build(SbOwner *o, const char *b, void *c, int d, unsigned int e, char **out) __asm__("FUN_00009580");
int sRouter_SendMsgBuf(SbOwner *o, void *key, char *buf, int timeout) __asm__("FUN_00009478");
int sMemMgr_Release(void *o, char *data) __asm__("FUN_00009288");
int sRouter_SendBuilt(SbOwner *o, void *a, const char *b, void *c, int d, unsigned int e) __asm__("FUN_0000978c");

int sRouter_SendBuilt(SbOwner *o, void *a, const char *b, void *c, int d, unsigned int e)
{
    int ret = 0;
    char *buf = NULL;

    if (o == NULL) {
        ret = 2;
    } else if (a == NULL) {
        ret = 2;
    } else if (b == NULL) {
        ret = 2;
    } else if (*b == 0) {
        ret = 2;
    } else if (c == NULL) {
        ret = 2;
    } else if (e > 1) {
        ret = 2;
    } else {
        if (o->router == NULL) {
            ret = 2;
        }
        if (sRouter_Build(o, b, c, d, e, &buf) != 0) {
            ret = 12;
        } else if (sRouter_SendMsgBuf(o, a, buf, 256) != 0) {
            sMemMgr_Release(o, buf);
            ret = 12;
        }
    }
    return ret;
}
