/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08049454();
void FUN_08049454_v() __asm__("FUN_08049454");

int TtsUtil_1860(void) __asm__("FUN_080d9790");

int TtsUtil_1860(void)
{
    FUN_08049454_v();
    return 0;
}
