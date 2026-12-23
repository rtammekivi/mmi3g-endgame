#include "scp.h"

typedef struct SmMsg {
    int a0;
    void *data;
    unsigned int len;
} SmMsg;

typedef struct SmStatus {
    int count;
    int a4;
    int a8;
} SmStatus;

typedef struct SmMon {
    MsgQueue *queue;
    int a4[5];
    int limit;
    int a28;
    int verbose;
    int a36;
    int a40;
    unsigned int pending;
    int lost;
    char lostType[4];
} SmMon;

extern SmMon *sssMonitor __asm__("d_00059c4c") __attribute__((visibility("hidden")));

void *memset(void *s, int c, unsigned int n);
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...);
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int size);
int MsgQueue_GetStatus(MsgQueue *queue, SmStatus *status);
int MsgQueue_TrySendMsg(MsgQueue *queue, void *msg, int size);
int sSSSMonitor_NewMsg(int type, int size, int textLen, SmMsg **out) __asm__("FUN_0001f1c0");
int sSSSMonitor_BuildMsg(SmMsg *msg, const char *name, int size, const char *idKey, const char *id, const char *key,
                         const char *value, int end) __asm__("FUN_0001ef68");
int sSSSMonitor_FreeMsg(SmMsg **msg) __asm__("FUN_0001f2d0");
int sSSSMonitor_Send(const char *name, const char *idKey, int id, const char *key, const char *value) __asm__("FUN_0001f39c");
int sSSSMonitor_SendData(const char *name, int size, const char *idKey, int id, const char *key, const char *value,
                         const void *data) __asm__("FUN_0001f4dc");

int sSSSMonitor_Send(const char *name, const char *idKey, int id, const char *key, const char *value)
{
    int ret = 0;
    SmMsg *msg = NULL;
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

int sSSSMonitor_SendData(const char *name, int size, const char *idKey, int id, const char *key, const char *value,
                         const void *data)
{
    int ret = 0;
    SmMsg *msg = NULL;
    int end = 0;
    char buf[11] = "";
    SmStatus status;
    int len;

    if (sssMonitor == NULL) {
        ret = 1;
    } else if (name == NULL) {
        ret = 2;
    } else {
        if (MsgQueue_GetStatus(sssMonitor->queue, &status) != 0) {
            ret = 3;
        } else if (status.count - (int)sssMonitor->pending >= sssMonitor->limit) {
            ret = 5;
            if (sssMonitor->lost == 0) {
                StarRec_PAL_strncpy(sssMonitor->lostType, name, 4);
                sssMonitor->lost = 1;
            } else if (StarRec_PAL_strncmp(name, sssMonitor->lostType, 4) == 0) {
                sssMonitor->lost++;
            } else if (sSSSMonitor_Send("LOST", "NR", sssMonitor->lost, "TY", sssMonitor->lostType) != 0) {
                ret = 3;
            } else {
                StarRec_PAL_strncpy(sssMonitor->lostType, name, 4);
                sssMonitor->lost = 1;
            }
        }
        if (ret == 0) {
            len = 13;
            if (sssMonitor->verbose != 0) {
                end = 1;
                len = 30;
            }
            if (idKey != NULL) {
                len += 7;
                len += StarRec_PAL_sprintf(buf, "%d", id);
            }
            if (key != NULL) {
                len += 7;
                len += StarRec_PAL_strlen(value);
            }
            if (sSSSMonitor_NewMsg(1, len, size, &msg) != 0) {
                ret = 4;
                if (sssMonitor->lost == 0) {
                    StarRec_PAL_strncpy(sssMonitor->lostType, name, 4);
                    sssMonitor->lost = 1;
                } else if (StarRec_PAL_strncmp(name, sssMonitor->lostType, 4) == 0) {
                    sssMonitor->lost++;
                } else if (sSSSMonitor_Send("LOST", "NR", sssMonitor->lost, "TY", sssMonitor->lostType) != 0) {
                    ret = 3;
                } else {
                    StarRec_PAL_strncpy(sssMonitor->lostType, name, 4);
                    sssMonitor->lost = 1;
                }
            }
            if (ret == 0) {
                if (sSSSMonitor_BuildMsg(msg, name, size, idKey, buf, key, value, end) != 0) {
                    ret = 3;
                } else if (data != NULL) {
                    if (StarRec_PAL_memcpy(msg->data, data, size) == NULL) {
                        ret = 3;
                    } else {
                        msg->len = size;
                    }
                } else {
                    msg->len = 0;
                }
                if (ret == 0) {
                    if (sssMonitor->lost != 0) {
                        if (sSSSMonitor_Send("LOST", "NR", sssMonitor->lost, "TY", sssMonitor->lostType) != 0) {
                            ret = 3;
                        }
                        sssMonitor->lost = 0;
                    }
                    if (ret == 0) {
                        if (MsgQueue_TrySendMsg(sssMonitor->queue, msg, 256) != 0) {
                            ret = 3;
                        }
                    }
                }
            }
            if (ret != 0 && msg != NULL) {
                if (sSSSMonitor_FreeMsg(&msg) != 0) {
                    ret = 3;
                }
            }
        }
    }
    return ret;
}
