/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int StarRec_PAL_SemaSignal(void *sema) __asm__("FUN_08049844");

extern void *main_sema __asm__("d_0817f4ac");

int Main_SamStopCB(void) __asm__("FUN_0804b6dc");

int Main_SamStopCB(void)
{
    if (main_sema != 0)
        StarRec_PAL_SemaSignal(main_sema);
}
