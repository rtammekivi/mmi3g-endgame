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
int GPhoneTimer_Pending(unsigned int deadline) __asm__("FUN_0815ce04");

int GPhoneTask_Process(struct GPhoneTaskList *l, int *out) __asm__("FUN_0816364c");

int GPhoneTask_Process(struct GPhoneTaskList *l, int *out)
{
    int ret = 0;
    int state = 0;
    int i;
    int j;
    int state2;
    long state3;
    unsigned int best;
    int idx;

    if (out != 0)
        *out = 0;
    if (l == 0)
        ret = 2;
    else if (out == 0)
        ret = 2;
    else if (l->getState == 0)
        ret = 2;
    else if (l->notify == 0)
        ret = 2;
    else {
        if (l->pending != 0 && GPhoneTimer_Pending(l->deadline) == 0)
            l->pending = 0;
        for (i = 0; i < l->count; i++) {
            if (l->tasks[i].id == 0)
                continue;
            if (l->getState(l->tasks[i].id, &state) == 0) {
                i = l->count;
                ret = 1;
            } else if (state == 1 && GPhoneTimer_Pending(l->tasks[i].deadline) == 0
                       && l->notify(l->tasks[i].id, 2) == 0) {
                i = l->count;
                ret = 1;
            }
        }
        if (ret == 0) {
            __asm__ ("" : "+r" (ret));
            if (l->current != -1) {
                if (GPhoneTimer_Pending(l->tasks[l->current].deadline) == 0
                    && l->notify(l->tasks[l->current].id, 4) == 0)
                    ret = 1;
            } else {
                if (l->pending != 0)
                    l->current = -1;
                else {
                    best = 0;
                    idx = -1;
                    state2 = ret;
                    for (j = ret; j < l->count; j++) {
                        if (l->tasks[j].id == 0)
                            continue;
                        if (l->getState(l->tasks[j].id, &state2) == 0) {
                            j = l->count;
                            idx = -1;
                        } else if (state2 == 2 && l->tasks[j].arg >= best) {
                            best = l->tasks[j].arg;
                            idx = j;
                        }
                    }
                    l->current = idx;
                }
                if (l->current != -1) {
                    ret = 1;
                    if (l->notify(l->tasks[l->current].id, 3) != 0) {
                        l->tasks[l->current].deadline = GPhoneTimer_Deadline(l->tasks[l->current].timeout);
                        *out = l->tasks[l->current].id;
                        i = 0;
                        state3 = i;
                        ret = 0;
                        for (; i < l->count; i++) {
                            if (l->tasks[i].id == 0)
                                continue;
                            if (l->getState(l->tasks[i].id, (int *)&state3) == 0) {
                                i = l->count;
                                ret = 1;
                            } else if (state3 == 2) {
                                struct GPhoneTask *t = &l->tasks[i];
                                unsigned int a = t->arg + t->arg2;

                                if (a > t->arg)
                                    t->arg = a;
                            }
                        }
                    }
                }
            }
        }
    }
    return ret;
}
