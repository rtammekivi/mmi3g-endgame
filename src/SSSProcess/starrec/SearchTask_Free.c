/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

void Search_ClearMarks(struct Search *search) __asm__("FUN_0810f5fc");
void Search_FreeWindow(struct Search *search) __asm__("FUN_0810f534");
void Search_Clear(struct Search *search) __asm__("FUN_0810f7a8");
void SearchTask_Free(struct SearchTask *task) __asm__("FUN_080b2090");

void SearchTask_Free(struct SearchTask *task)
{
    if (task != 0) {
        if (task->buffer != 0) {
            Search_ClearMarks(task->search);
            Search_FreeWindow(task->search);
            internStarRec_PAL_free(task->buffer);
            task->buffer = 0;
        }
        if (task->records != 0) {
            internStarRec_PAL_free(task->records);
            task->records = 0;
        }
        if (task->search != 0)
            Search_Clear(task->search);
    }
}
