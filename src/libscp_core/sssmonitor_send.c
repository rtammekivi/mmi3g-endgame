#include "scp.h"

typedef struct SmMon {
    MsgQueue *queue;
    int a4[7];
    int verbose;
    int a36;
    int a40;
    unsigned int pending;
} SmMon;

extern SmMon *sssMonitor __asm__("d_00059c4c") __attribute__((visibility("hidden")));

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...);
int MsgQueue_TrySendMsg(MsgQueue *queue, void *msg, int size);
int sSSSMonitor_NewMsg(int type, int size, int textLen, void **out) __asm__("FUN_0001f1c0");
int sSSSMonitor_BuildMsg(void *msg, const char *name, int unused, const char *idKey, const char *id, const char *key,
                         const char *value, int end) __asm__("FUN_0001ef68");
int sSSSMonitor_FreeMsg(void **msg) __asm__("FUN_0001f2d0");
int sSSSMonitor_Send(const char *name, const char *idKey, int id, const char *key, const char *value) __asm__("FUN_0001f39c");

int sSSSMonitor_Send(const char *name, const char *idKey, int id, const char *key, const char *value)
{
    int ret = 0;
    void *msg = NULL;
    char buf[11] = "";
    SmMon **pm = &sssMonitor;
    int size;

    if (*pm == NULL) {
        ret = 1;
    } else if (name == NULL) {
        ret = 2;
    } else if ((*pm)->pending > 9) {
        ret = 5;
    } else {
        size = 13;
        if ((*pm)->verbose != 0) {
            size = 30;
        }
        if (idKey != NULL) {
            size += 7;
            size += StarRec_PAL_sprintf(buf, "%d", id);
        }
        if (key != NULL) {
            size += 7;
            size += StarRec_PAL_strlen(value);
        }
        if (sSSSMonitor_NewMsg(0, size, 0, &msg) != 0) {
            ret = 4;
        } else if (sSSSMonitor_BuildMsg(msg, name, 0, idKey, buf, key, value, 0) != 0 ||
                   MsgQueue_TrySendMsg((*pm)->queue, msg, 256) != 0) {
            ret = 3;
        } else {
            (*pm)->pending++;
        }
        if (ret != 0 && msg != NULL) {
            if (sSSSMonitor_FreeMsg(&msg) != 0) {
                ret = 3;
            }
        }
    }
    return ret;
}
