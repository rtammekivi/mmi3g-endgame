/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

int CDispatcher_SendError2Router(void *disp, const char *msg);
int FUN_0805b004();
extern char s_08128600[], s_08128664[], s_081286c4[], s_081286dc[];

int prompterSendPlayTTSWaitDomainResp(void *resp, void *disp, void *err) __asm__("FUN_0805b098");

int prompterSendPlayTTSWaitDomainResp(void *resp, void *disp, void *err)
{
    int r = 1;

    if (disp == 0)
        r = 6;
    else if (resp == 0) {
        CDispatcher_SendError2Router(disp, s_08128600);
        r = 6;
    } else if (err == 0) {
        CDispatcher_SendError2Router(disp, s_08128664);
        r = 6;
    } else if (FUN_0805b004(disp, resp, s_081286c4, err) != 1) {
        CDispatcher_SendError2Router(disp, s_081286dc);
        r = 9;
    }
    return r;
}
