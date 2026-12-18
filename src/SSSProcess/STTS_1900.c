/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

extern char s_08164b48[];
int FUN_08048830();

int STTS_1900(int a0) __asm__("FUN_080dced0");

int STTS_1900(int a0)
{
    FUN_08048830((int)s_08164b48, a0);
    return 1;
}
