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

void GPhoneTask_Reset(struct GPhoneTaskList *l) __asm__("FUN_0816332c");

int GPhoneTask_Deinit(struct GPhoneTaskList *l) __asm__("FUN_08163410");

int GPhoneTask_Deinit(struct GPhoneTaskList *l)
{
    int ret = 0;

    if (l == 0)
        ret = 2;
    else
        GPhoneTask_Reset(l);
    return ret;
}
