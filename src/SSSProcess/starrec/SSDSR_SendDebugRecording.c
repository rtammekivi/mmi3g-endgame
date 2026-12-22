/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

struct DsrRecording {
    unsigned short size;
    void *data;
};

struct SSDsr {
    void *dispatcher;
    int f4[51];
    int (*monitorWrite)(const char *id, int size, const char *type, int dataType, int a, int b, void *data);
};

extern char s_08170088[], s_081700dc[], s_0817012c[], s_0817017c[], s_081701e4[], s_081683fc[], s_08170250[],
    s_08170254[];

int CDispatcher_SendError2Router(void *cdispatcher, const char *msg);
void SSDSR_SendDebugRecording(int handle, int dataType, struct DsrRecording *result, struct SSDsr *dsr)
    __asm__("FUN_080eff84");

void SSDSR_SendDebugRecording(int handle, int dataType, struct DsrRecording *result, struct SSDsr *dsr)
{
    if (dsr == 0 || dsr->dispatcher == 0)
        return;
    if (handle < 0)
        CDispatcher_SendError2Router(dsr->dispatcher, s_08170088);
    else if (dataType <= 0)
        CDispatcher_SendError2Router(dsr->dispatcher, s_081700dc);
    else if (result == 0)
        CDispatcher_SendError2Router(dsr->dispatcher, s_0817012c);
    else if (result->data == 0)
        CDispatcher_SendError2Router(dsr->dispatcher, s_0817017c);
    else if (result->size == 0)
        CDispatcher_SendError2Router(dsr->dispatcher, s_081701e4);
    else if (dsr->monitorWrite != 0) {
        if (dsr->monitorWrite(s_081683fc, result->size, s_08170250, dataType, 0, 0, result->data) != 0)
            CDispatcher_SendError2Router(dsr->dispatcher, s_08170254);
    }
}
