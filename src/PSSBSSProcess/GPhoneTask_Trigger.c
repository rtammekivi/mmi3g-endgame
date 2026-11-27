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

int GPhoneTask_Trigger(struct GPhoneTaskList *l, int id) __asm__("FUN_08163862");

int GPhoneTask_Trigger(struct GPhoneTaskList *l, int id)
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
                else if (state != 1)
                    ret = 0;
                else
                    ret = l->notify(id, 2) == 0;
                i = l->count;
            }
        }
    }
    return ret;
}
