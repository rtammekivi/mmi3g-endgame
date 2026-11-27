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
int GPhoneTask_Clear(struct GPhoneTaskList *l, int idx) __asm__("FUN_0816334e");

int GPhoneTask_Init(struct GPhoneTaskList *l, struct GPhoneTask *tasks, int count,
                    int (*getState)(int id, int *state), int (*notify)(int id, int event)) __asm__("FUN_0816337c");

int GPhoneTask_Init(struct GPhoneTaskList *l, struct GPhoneTask *tasks, int count,
                    int (*getState)(int id, int *state), int (*notify)(int id, int event))
{
    int ret = 0;
    int i;

    if (l == 0)
        ret = 2;
    else {
        GPhoneTask_Reset(l);
        if (tasks == 0)
            ret = 2;
        else if (count == 0)
            ret = 2;
        else if (getState == 0)
            ret = 2;
        else if (notify == 0)
            ret = 2;
        else {
            l->tasks = tasks;
            l->count = count;
            l->current = -1;
            l->getState = getState;
            l->notify = notify;
            for (i = 0; i < l->count; i++) {
                ret = GPhoneTask_Clear(l, i);
                if (ret != 0)
                    i = l->count;
            }
        }
        if (ret != 0)
            GPhoneTask_Reset(l);
    }
    return ret;
}
