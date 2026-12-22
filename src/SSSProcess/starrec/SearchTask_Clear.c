/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

void Search_Clear(struct Search *search) __asm__("FUN_0810f7a8");
int SearchTask_Clear(struct SearchTask *task) __asm__("FUN_080b21b0");

int SearchTask_Clear(struct SearchTask *task)
{
    task->pending = 0;
    if (task->search != 0)
        Search_Clear(task->search);
    return 0;
}
