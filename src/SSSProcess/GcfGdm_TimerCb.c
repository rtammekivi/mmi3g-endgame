/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

struct GdmChan {
    int f0;
    int f4;
    int f8;
    int f12;
    struct GdmData *ctx;
};

struct MsgQueueStatus {
    int count;
    int f4;
    int size;
};

unsigned int StarRec_PAL_strlen(const char *s);
void *internStarRec_PAL_malloc(unsigned int n);
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n);
int MsgQueue_GetStatus(void *queue, struct MsgQueueStatus *st);
int MsgQueue_SendMsg(void *queue, void *msg, int prio);
int GcfGdmData_GetQueue(struct GdmData *d, void **out) __asm__("FUN_0804e610");
int GcfGdmData_GetF72(struct GdmData *d, int *out) __asm__("FUN_0804f148");

extern const char str_internalTimer[] __asm__("s_0811be5c");

int GcfGdm_TimerCb(int id, struct GdmChan *c) __asm__("FUN_0804cdc8");

int GcfGdm_TimerCb(int id, struct GdmChan *c)
{
    void *queue = 0;
    char *msg = 0;
    int busy = 0;
    struct MsgQueueStatus st;
    struct GdmData *d;
    const char *s;
    unsigned int n;

    if (c == 0)
        return 0;
    d = c->ctx;
    GcfGdmData_GetQueue(d, &queue);
    GcfGdmData_GetF72(d, &busy);
    if (busy != 1 && MsgQueue_GetStatus(queue, &st) == 0 && st.size - 1 > st.count) {
        s = str_internalTimer;
        n = StarRec_PAL_strlen(s) + 1;
        msg = internStarRec_PAL_malloc(n);
        if (msg == 0)
            return 0;
        if (StarRec_PAL_strncpy(msg, s, n) == 0)
            return 0;
        if (MsgQueue_SendMsg(queue, msg, 256) != 0)
            return 0;
    }
    return 0;
}
