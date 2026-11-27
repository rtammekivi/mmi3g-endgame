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

int GPhoneTask_Restart(struct GPhoneTaskList *l, int id) __asm__("FUN_081635b0");

int GPhoneTask_Restart(struct GPhoneTaskList *l, int id)
{
    int i = 0;
    int ret = 3;
    int state = 0;

    if (l == 0)
        ret = 2;
    else if (id == 0)
        ret = 2;
    else if (l->getState == 0)
        ret = 2;
    else if (l->notify == 0)
        ret = 2;
    else {
        for (i = 0; i < l->count; i++) {
            if (l->tasks[i].id == id) {
                if (l->getState(id, &state) == 0)
                    ret = 1;
                else if (state != 3 && state != 4)
                    ret = 1;
                else if (l->notify(id, 3) == 0)
                    ret = 1;
                else {
                    l->tasks[i].deadline = GPhoneTimer_Deadline(l->tasks[i].timeout);
                    ret = 0;
                }
                i = l->count;
            }
        }
    }
    return ret;
}
