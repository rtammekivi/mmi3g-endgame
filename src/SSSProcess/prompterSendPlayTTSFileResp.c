/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

int CDispatcher_SendError2Router(void *disp, const char *msg);
int FUN_0805b004();
extern char s_08129a90[], s_08129ae8[], s_08129b3c[], s_08129b50[];

int prompterSendPlayTTSFileResp(void *resp, void *disp, void *err) __asm__("FUN_0805bd94");

int prompterSendPlayTTSFileResp(void *resp, void *disp, void *err)
{
    int r = 1;

    if (disp == 0)
        r = 6;
    else if (resp == 0) {
        CDispatcher_SendError2Router(disp, s_08129a90);
        r = 6;
    } else if (err == 0) {
        CDispatcher_SendError2Router(disp, s_08129ae8);
        r = 6;
    } else if (FUN_0805b004(disp, resp, s_08129b3c, err) != 1) {
        CDispatcher_SendError2Router(disp, s_08129b50);
        r = 9;
    }
    return r;
}
