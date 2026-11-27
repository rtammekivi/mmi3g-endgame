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

void GPhoneTask_Reset(struct GPhoneTaskList *l) __asm__("FUN_0816332c");

void GPhoneTask_Reset(struct GPhoneTaskList *l)
{
    if (l != 0) {
        l->current = -1;
        l->tasks = 0;
        l->count = 0;
        l->getState = 0;
        l->notify = 0;
        l->pending = 0;
    }
}
