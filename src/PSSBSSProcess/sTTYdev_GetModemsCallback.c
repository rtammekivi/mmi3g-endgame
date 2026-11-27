/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
unsigned char TTYdev_PhoneCtrlGetModemsResp(void *a, void *b, void *c) __asm__("FUN_08160bb8");
int sTTYdev_GetModemsCallback(void *ctx, void *a, void *b, void *c) __asm__("FUN_0815f140");

int sTTYdev_GetModemsCallback(void *ctx, void *a, void *b, void *c)
{
    return TTYdev_PhoneCtrlGetModemsResp(a, b, c);
}
