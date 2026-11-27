/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
struct GPhoneTask {
    int id;
    unsigned int arg;
    unsigned int arg2;
    unsigned int timeout;
    unsigned int deadline;
};

struct GPhoneTaskList {
    struct GPhoneTask *tasks;
    int count;
    int current;
    int (*getState)(int id, int *state);
    int (*notify)(int id, int event);
    unsigned int deadline;
    int pending;
};

int GPhoneTask_GetCurrent(struct GPhoneTaskList *l, int *out) __asm__("FUN_08163820");

int GPhoneTask_GetCurrent(struct GPhoneTaskList *l, int *out)
{
    int ret = 0;

    if (l == 0)
        ret = 2;
    else if (out == 0)
        ret = 2;
    else if (l->current == -1)
        *out = 0;
    else if (l->current >= l->count) {
        *out = 0;
        ret = 1;
    } else
        *out = l->tasks[l->current].id;
    return ret;
}
