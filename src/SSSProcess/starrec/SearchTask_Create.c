/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

struct SearchWindow {
    int f0[9];
    int f36[5];
    int *data;
    int *second;
    int *third;
};

void *internStarRec_PAL_malloc(int size);
void Window_Init(struct SearchWindow *window) __asm__("FUN_0810f43c");
void Chart_Start(struct Search *search, struct SearchWindow *input, void *model, int count,
    const char *(*text)(void *srec, int index), void *srec) __asm__("FUN_0810f468");
void Search_ClearMarks(struct Search *search) __asm__("FUN_0810f5fc");
void Search_TakeError(int *error, int *code) __asm__("FUN_080b21d8");
int SearchTask_Create(int *data, int size, struct SearchTask *task, void *model, const int count,
    const char *(*text)(void *srec, int index), void *srec) __asm__("FUN_080b2224");

int SearchTask_Create(int *data, int size, struct SearchTask *task, void *model, const int count,
    const char *(*text)(void *srec, int index), void *srec)
{
    struct SearchWindow *window = internStarRec_PAL_malloc(sizeof(struct SearchWindow));
    int error;
    int nthird;
    int nsecond;

    task->buffer = window;
    if (window == 0)
        return 0xc610;
    window->data = data;
    data += size;
    nthird = *--data;
    nsecond = *--data;
    window->f0[8] = *--data;
    window->f0[7] = *--data;
    window->f0[6] = *--data;
    window->f0[5] = *--data;
    window->f0[4] = *--data;
    window->f0[3] = *--data;
    window->f0[2] = *--data;
    window->f0[1] = *--data;
    window->f0[0] = *--data;
    window->second = window->data + nsecond;
    window->third = window->data + nsecond + nthird;
    Window_Init(window);
    if (task->search->error != 0) {
        Search_TakeError(&error, &task->search->error);
        return error;
    }
    Chart_Start(task->search, window, model, count, text, srec);
    if (task->search->error != 0) {
        Search_TakeError(&error, &task->search->error);
        return error;
    }
    Search_ClearMarks(task->search);
    if (task->search->error != 0) {
        Search_TakeError(&error, &task->search->error);
        return error;
    }
    return 0;
}
