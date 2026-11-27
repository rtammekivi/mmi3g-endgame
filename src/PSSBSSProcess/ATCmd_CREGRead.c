/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

struct ATCtx;

int AT_Exec(struct ATCtx *at, unsigned int cmd) __asm__("FUN_08114c40");
int ATCmd_CREGRead(struct ATCtx *at, void *arg) __asm__("FUN_081154d8");

int ATCmd_CREGRead(struct ATCtx *at, void *arg)
{
    return AT_Exec(at, 116);
}
