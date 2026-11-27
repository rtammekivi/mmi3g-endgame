/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DialUpProc {
    char *name;
    int pid;
    int fdIn;
    int fdOut;
};

struct DialUpProcList {
    unsigned int count;
    struct DialUpProc proc[10];
};

void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int DialUp_Terminate(int pid, int fdIn, int fdOut, int wait) __asm__("FUN_08161ad0");
int DialUp_ProcListDestroy(struct DialUpProcList **pl) __asm__("FUN_08161ca8");

int DialUp_ProcListDestroy(struct DialUpProcList **pl)
{
    struct DialUpProcList *l = *pl;
    unsigned int i;

    if (l == 0)
        return 0;
    for (i = 0; i < l->count; i++) {
        internStarRec_PAL_free(l->proc[i].name);
        DialUp_Terminate(l->proc[i].pid, l->proc[i].fdIn, l->proc[i].fdOut, 0);
    }
    internStarRec_PAL_free(l);
    *pl = 0;
    return 1;
}
