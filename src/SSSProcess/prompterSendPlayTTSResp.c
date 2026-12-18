/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

int CDispatcher_SendError2Router(void *disp, const char *msg);
int FUN_0805b004();
extern char s_081296c0[], s_08129710[], s_0812975c[], s_0812976c[];

int prompterSendPlayTTSResp(void *resp, void *disp, void *err) __asm__("FUN_0805ba78");

int prompterSendPlayTTSResp(void *resp, void *disp, void *err)
{
    int r = 1;

    if (disp == 0)
        r = 6;
    else if (resp == 0) {
        CDispatcher_SendError2Router(disp, s_081296c0);
        r = 6;
    } else if (err == 0) {
        CDispatcher_SendError2Router(disp, s_08129710);
        r = 6;
    } else if (FUN_0805b004(disp, resp, s_0812975c, err) != 1) {
        CDispatcher_SendError2Router(disp, s_0812976c);
        r = 9;
    }
    return r;
}
