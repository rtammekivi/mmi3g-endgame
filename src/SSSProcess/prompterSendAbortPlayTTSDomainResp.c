/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

int CDispatcher_SendError2Router(void *disp, const char *msg);
int FUN_0805b004();
extern char s_08128d20[], s_08128d84[], s_08128de8[], s_08128e04[];

int prompterSendAbortPlayTTSDomainResp(void *resp, void *disp, void *err) __asm__("FUN_0805b538");

int prompterSendAbortPlayTTSDomainResp(void *resp, void *disp, void *err)
{
    int r = 1;

    if (disp == 0)
        r = 6;
    else if (resp == 0) {
        CDispatcher_SendError2Router(disp, s_08128d20);
        r = 6;
    } else if (err == 0) {
        CDispatcher_SendError2Router(disp, s_08128d84);
        r = 6;
    } else if (FUN_0805b004(disp, resp, s_08128de8, err) != 1) {
        CDispatcher_SendError2Router(disp, s_08128e04);
        r = 9;
    }
    return r;
}
