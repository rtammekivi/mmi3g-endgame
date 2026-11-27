/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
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

int GPhoneTask_Clear(struct GPhoneTaskList *l, int idx) __asm__("FUN_0816334e");

int GPhoneTask_Clear(struct GPhoneTaskList *l, int idx)
{
    int ret = 1;

    if (idx < l->count) {
        l->tasks[idx].id = 0;
        l->tasks[idx].arg = 0;
        l->tasks[idx].arg2 = 0;
        l->tasks[idx].deadline = 0;
        l->tasks[idx].timeout = 0;
        ret = 0;
    }
    return ret;
}
