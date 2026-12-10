#include "scp.h"

int sRouter_AllocBuf(void *o, int size, char **out) __asm__("FUN_000093c0");
int sRouter_SendMsgBuf(void *o, void *key, char *buf, int timeout) __asm__("FUN_00009478");
int sMemMgr_Release(void *o, char *data) __asm__("FUN_00009288");

int GCFRouter_RouteCtrlMsg(void *router, void *key, const char *text, int timeout);

int GCFRouter_RouteCtrlMsg(void *router, void *key, const char *text, int timeout)
{
    int ret = 0;
    char *buf = NULL;

    if (router == NULL) {
        ret = 2;
    } else if (key == NULL) {
        ret = 2;
    } else if (text == NULL) {
        ret = 2;
    } else if (sRouter_AllocBuf(router, StarRec_PAL_strlen(text), &buf) != 0) {
        ret = 12;
    } else {
        StarRec_PAL_strcpy(buf, text);
        if (sRouter_SendMsgBuf(router, key, buf, timeout) != 0) {
            ret = 12;
        }
        if (ret != 0) {
            sMemMgr_Release(router, buf);
        }
    }
    return ret;
}
