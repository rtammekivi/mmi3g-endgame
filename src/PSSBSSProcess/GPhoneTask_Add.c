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

unsigned int GPhoneTimer_Deadline(unsigned int ms) __asm__("FUN_0815cde4");

int GPhoneTask_Add(struct GPhoneTaskList *l, int id, unsigned int arg, unsigned int delay, const unsigned int timeout) __asm__("FUN_08163438");

int GPhoneTask_Add(struct GPhoneTaskList *l, int id, unsigned int arg, unsigned int delay, const unsigned int timeout)
{
    int i = 0;
    int ret = 4;
    int state = 0;

    if (l == 0)
        ret = 2;
    else if (id == 0)
        ret = 2;
    else if (l->getState == 0)
        ret = 2;
    else if (l->notify == 0)
        ret = 2;
    else if (l->getState(id, &state) == 0 || state != 0)
        ret = 1;
    else {
        for (i = 0; i < l->count; i++) {
            if (l->tasks[i].id == id) {
                ret = 1;
                i = l->count;
            }
        }
        if (ret != 1) {
            for (i = 0; i < l->count; i++) {
                if (l->tasks[i].id == 0) {
                    l->tasks[i].timeout = timeout;
                    l->tasks[i].id = id;
                    l->tasks[i].arg = arg;
                    l->tasks[i].arg2 = arg;
                    if (delay != 0) {
                        l->tasks[i].deadline = GPhoneTimer_Deadline(delay);
                        state = 1;
                    } else
                        state = 2;
                    ret = l->notify(id, state) == 0;
                    i = l->count;
                }
            }
        }
    }
    return ret;
}
