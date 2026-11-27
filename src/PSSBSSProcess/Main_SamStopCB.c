/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int StarRec_PAL_SemaSignal(void *sema) __asm__("FUN_08047e24");

extern void *main_sema __asm__("d_0839ecfc");

int Main_SamStopCB(void) __asm__("FUN_0804980c");

int Main_SamStopCB(void)
{
    if (main_sema != 0)
        StarRec_PAL_SemaSignal(main_sema);
}
