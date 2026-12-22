/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

void Search_ClearMarks(struct Search *search) __asm__("FUN_0810f5fc");
void Search_MarkRecord(struct Search *search, int index) __asm__("FUN_0810f594");
void Search_TakeError(int *error, int *code) __asm__("FUN_080b21d8");
int SearchTask_MarkRecords(struct SearchTask *task, int count, const int *records) __asm__("FUN_080b2328");

int SearchTask_MarkRecords(struct SearchTask *task, int count, const int *records)
{
    int i;
    int error;

    Search_ClearMarks(task->search);
    if (task->search->error != 0) {
        Search_TakeError(&error, &task->search->error);
        return error;
    }
    for (i = 0; i < count; i++) {
        Search_MarkRecord(task->search, records[i]);
        if (task->search->error != 0) {
            Search_TakeError(&error, &task->search->error);
            return error;
        }
    }
    return 0;
}
