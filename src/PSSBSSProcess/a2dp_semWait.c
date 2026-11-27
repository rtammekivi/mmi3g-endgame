/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int StarRec_PAL_SemaTryWait(void *sema) __asm__("FUN_08048524");
void StarRec_PAL_msleep(int ms) __asm__("FUN_08046b70");

int a2dp_semWait(void *sema, int *running) __asm__("FUN_08206d94");

int a2dp_semWait(void *sema, int *running)
{
    int ret = 0;

    for (;;) {
        if (StarRec_PAL_SemaTryWait(sema) != 1)
            break;
        if (running != 0 && *running == 0) {
            ret = 4;
            break;
        }
        StarRec_PAL_msleep(10);
    }
    return ret;
}
