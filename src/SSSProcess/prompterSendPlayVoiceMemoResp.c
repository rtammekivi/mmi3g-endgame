/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

int CDispatcher_SendError2Router(void *disp, const char *msg);
int FUN_0805b004();
extern char s_08129f34[], s_08129f90[], s_08129fe8[], s_08129ffc[];

int prompterSendPlayVoiceMemoResp(void *resp, void *disp, void *err) __asm__("FUN_0805c140");

int prompterSendPlayVoiceMemoResp(void *resp, void *disp, void *err)
{
    int r = 1;

    if (disp == 0)
        r = 6;
    else if (resp == 0) {
        CDispatcher_SendError2Router(disp, s_08129f34);
        r = 6;
    } else if (err == 0) {
        CDispatcher_SendError2Router(disp, s_08129f90);
        r = 6;
    } else if (FUN_0805b004(disp, resp, s_08129fe8, err) != 1) {
        CDispatcher_SendError2Router(disp, s_08129ffc);
        r = 9;
    }
    return r;
}
