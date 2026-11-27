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
int GPhoneTask_Clear(struct GPhoneTaskList *l, int idx) __asm__("FUN_0816334e");

int GPhoneTask_Remove(struct GPhoneTaskList *l, int id, unsigned int delay) __asm__("FUN_08163518");

int GPhoneTask_Remove(struct GPhoneTaskList *l, int id, unsigned int delay)
{
    int i = 0;
    int ret = 3;

    if (l == 0)
        ret = 2;
    else if (id == 0)
        ret = 2;
    else if (l->notify == 0)
        ret = 2;
    else {
        for (i = 0; i < l->count; i++) {
            if (l->tasks[i].id == id) {
                ret = 1;
                if (l->notify(id, 5) != 0) {
                    ret = GPhoneTask_Clear(l, i);
                    if (ret == 0) {
                        if (l->current == i)
                            l->current = -1;
                        if (delay != 0) {
                            l->deadline = GPhoneTimer_Deadline(delay);
                            l->pending = 1;
                        }
                    }
                }
                i = l->count;
            }
        }
    }
    return ret;
}
